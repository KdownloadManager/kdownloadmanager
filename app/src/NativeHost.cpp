// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "NativeHost.h"

#include <KLocalizedString>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusPendingCall>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonDocument>
#include <QSocketNotifier>
#include <QUrl>
#include <QVariantMap>

#include <cerrno>
#include <cstring>
#include <unistd.h>

namespace KDownloadManager
{

namespace
{
constexpr auto kDbusService = "io.github.kdownloadmanager.KDownloadManager";
constexpr auto kDbusPath = "/KDownloadManager";
constexpr auto kDbusInterface = "io.github.kdownloadmanager.KDownloadManager1";
constexpr quint32 kMaxFrameBytes = 16U * 1024U * 1024U;
} // namespace

NativeHost::NativeHost(QObject *parent)
    : QObject(parent)
{
}

void NativeHost::start()
{
    if (m_notifier) {
        return;
    }
    m_notifier = new QSocketNotifier(STDIN_FILENO, QSocketNotifier::Read, this);
    connect(m_notifier, &QSocketNotifier::activated, this, &NativeHost::onStdinActivated);
}

void NativeHost::onStdinActivated()
{
    char chunk[65536];
    ssize_t bytesRead = -1;
    do {
        bytesRead = ::read(STDIN_FILENO, chunk, sizeof(chunk));
    } while (bytesRead < 0 && errno == EINTR);

    if (bytesRead == 0) {
        m_eof = true;
        m_notifier->setEnabled(false);
        checkExit();
        return;
    }

    if (bytesRead < 0) {
        if (errno == EAGAIN) {
            return;
        }
        m_eof = true;
        m_notifier->setEnabled(false);
        checkExit();
        return;
    }

    m_buffer.append(chunk, static_cast<qsizetype>(bytesRead));
    processBuffer();
}

void NativeHost::processBuffer()
{
    while (m_buffer.size() >= 4) {
        quint32 frameLength = 0;
        std::memcpy(&frameLength, m_buffer.constData(), sizeof(frameLength));

        if (frameLength == 0 || frameLength > kMaxFrameBytes) {
            m_eof = true;
            if (m_notifier) {
                m_notifier->setEnabled(false);
            }
            QCoreApplication::exit(1);
            return;
        }

        const qsizetype totalSize = 4 + static_cast<qsizetype>(frameLength);
        if (m_buffer.size() < totalSize) {
            return;
        }

        const QByteArray payload = m_buffer.mid(4, static_cast<qsizetype>(frameLength));
        m_buffer.remove(0, totalSize);

        const QJsonDocument doc = QJsonDocument::fromJson(payload);
        if (doc.isObject()) {
            handleMessage(doc.object());
        }
    }
}

void NativeHost::handleMessage(const QJsonObject &message)
{
    const QString type = message.value(QStringLiteral("type")).toString();
    if (type == QStringLiteral("ping")) {
        handlePing();
        return;
    }
    if (type == QStringLiteral("add")) {
        handleAdd(message);
        return;
    }

    const QString reqId = message.value(QStringLiteral("reqId")).toString();
    if (!reqId.isEmpty()) {
        sendError(reqId,
                  QStringLiteral("INVALID_REQUEST"),
                  i18n("Tipo de mensaje desconocido: %1", type));
    }
}

QJsonObject NativeHost::buildPongMessage(const QString &version,
                                          bool appRunning,
                                          qint64 pendingRefreshId,
                                          const QString &pendingRefreshFilename)
{
    QJsonValue pendingVal = QJsonValue::Null;
    if (appRunning && pendingRefreshId > 0) {
        pendingVal = QJsonObject{
            {QStringLiteral("downloadId"), pendingRefreshId},
            {QStringLiteral("filename"), pendingRefreshFilename},
        };
    }
    return QJsonObject{
        {QStringLiteral("type"), QStringLiteral("pong")},
        {QStringLiteral("version"), version},
        {QStringLiteral("appRunning"), appRunning},
        {QStringLiteral("pendingRefresh"), pendingVal},
    };
}

void NativeHost::handlePing()
{
    const QString version = QCoreApplication::applicationVersion();
    const QDBusConnection bus = QDBusConnection::sessionBus();
    const QString service = QString::fromLatin1(kDbusService);

    if (!bus.isConnected() || !bus.interface() || !bus.interface()->isServiceRegistered(service)) {
        writeMessage(buildPongMessage(version, false));
        checkExit();
        return;
    }

    ++m_inFlightRequests;
    const QDBusMessage call = QDBusMessage::createMethodCall(
        service,
        QString::fromLatin1(kDbusPath),
        QString::fromLatin1(kDbusInterface),
        QStringLiteral("Ping"));

    const QDBusPendingCall pending = bus.asyncCall(call, 1000);
    auto *watcher = new QDBusPendingCallWatcher(pending, this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher, version, bus, service]() {
        watcher->deleteLater();
        --m_inFlightRequests;

        const QDBusPendingReply<QString> reply = *watcher;
        if (reply.isError()) {
            writeMessage(buildPongMessage(version, false));
            checkExit();
            return;
        }

        const QString remoteVersion = reply.value().isEmpty() ? version : reply.value();
        ++m_inFlightRequests;
        const QDBusMessage pendingCall = QDBusMessage::createMethodCall(
            service,
            QString::fromLatin1(kDbusPath),
            QString::fromLatin1(kDbusInterface),
            QStringLiteral("PendingRefresh"));
        auto *pendingWatcher = new QDBusPendingCallWatcher(bus.asyncCall(pendingCall, 400), this);
        connect(pendingWatcher, &QDBusPendingCallWatcher::finished, this, [this, pendingWatcher, remoteVersion]() {
            pendingWatcher->deleteLater();
            --m_inFlightRequests;

            const QDBusPendingReply<QVariantMap> pendingReply = *pendingWatcher;
            if (!pendingReply.isError()) {
                const QVariantMap map = pendingReply.value();
                const qint64 refreshId = map.value(QStringLiteral("downloadId"), -1).toLongLong();
                const QString refreshName = map.value(QStringLiteral("filename")).toString();
                writeMessage(buildPongMessage(remoteVersion, true, refreshId, refreshName));
            } else {
                writeMessage(buildPongMessage(remoteVersion, true));
            }
            checkExit();
        });
    });
}

void NativeHost::handleAdd(const QJsonObject &message)
{
    const QString reqId = message.value(QStringLiteral("reqId")).toString();
    const QString rawUrl = message.value(QStringLiteral("url")).toString().trimmed();
    const QString finalUrl = message.value(QStringLiteral("finalUrl")).toString().trimmed();
    const QString effectiveUrl = !finalUrl.isEmpty() ? finalUrl : rawUrl;

    if (effectiveUrl.isEmpty()) {
        sendError(reqId, QStringLiteral("INVALID_URL"), i18n("La URL de descarga está vacía"));
        checkExit();
        return;
    }

    const QUrl parsed(effectiveUrl);
    if (!parsed.isValid() || parsed.scheme().isEmpty()) {
        sendError(reqId, QStringLiteral("INVALID_URL"), i18n("La URL proporcionada no es válida"));
        checkExit();
        return;
    }

    if (parsed.scheme() != QStringLiteral("http") && parsed.scheme() != QStringLiteral("https")) {
        sendError(reqId,
                  QStringLiteral("UNSUPPORTED_SCHEME"),
                  i18n("Esquema no compatible: %1", parsed.scheme()));
        checkExit();
        return;
    }

    if (parsed.host().isEmpty()) {
        sendError(reqId, QStringLiteral("INVALID_URL"), i18n("La URL no contiene un nombre de host válido"));
        checkExit();
        return;
    }

    const QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) {
        sendError(reqId,
                  QStringLiteral("APP_UNAVAILABLE"),
                  i18n("No hay conexión con el bus de sesión D-Bus"));
        checkExit();
        return;
    }

    QVariantMap params;
    params.insert(QStringLiteral("url"), rawUrl);
    params.insert(QStringLiteral("finalUrl"), finalUrl);
    params.insert(QStringLiteral("referrer"), message.value(QStringLiteral("referrer")).toString());
    params.insert(QStringLiteral("userAgent"), message.value(QStringLiteral("userAgent")).toString());
    params.insert(QStringLiteral("cookies"), message.value(QStringLiteral("cookies")).toString());
    params.insert(QStringLiteral("filename"), message.value(QStringLiteral("filename")).toString());
    params.insert(QStringLiteral("mime"), message.value(QStringLiteral("mime")).toString());
    params.insert(QStringLiteral("fileSize"), message.value(QStringLiteral("fileSize")).toInteger(-1));

    const bool hasRefreshFor = message.contains(QStringLiteral("refreshFor"))
        && !message.value(QStringLiteral("refreshFor")).isNull();
    if (hasRefreshFor) {
        params.insert(QStringLiteral("refreshFor"), message.value(QStringLiteral("refreshFor")).toInteger(-1));
    }

    ++m_inFlightRequests;
    QDBusMessage call = QDBusMessage::createMethodCall(
        QString::fromLatin1(kDbusService),
        QString::fromLatin1(kDbusPath),
        QString::fromLatin1(kDbusInterface),
        hasRefreshFor ? QStringLiteral("RefreshDownload") : QStringLiteral("AddDownload"));
    call << QVariant::fromValue(params);

    const QDBusPendingCall pending = bus.asyncCall(call, 4500);
    auto *watcher = new QDBusPendingCallWatcher(pending, this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher, reqId]() {
        watcher->deleteLater();
        --m_inFlightRequests;

        const QDBusMessage reply = watcher->reply();
        if (reply.type() == QDBusMessage::ErrorMessage) {
            sendError(reqId, QStringLiteral("APP_UNAVAILABLE"), reply.errorMessage());
            checkExit();
            return;
        }

        const QList<QVariant> args = reply.arguments();
        if (args.size() < 2) {
            sendError(reqId,
                      QStringLiteral("APP_UNAVAILABLE"),
                      i18n("Respuesta D-Bus inesperada de KDownloadManager"));
            checkExit();
            return;
        }

        const bool ok = args.at(0).toBool();
        const QString info = args.at(1).toString();
        if (ok) {
            writeMessage(QJsonObject{
                {QStringLiteral("type"), QStringLiteral("added")},
                {QStringLiteral("reqId"), reqId},
                {QStringLiteral("downloadId"), info},
            });
            checkExit();
            return;
        }

        QString code = QStringLiteral("ARIA2_ERROR");
        QString errMessage = info;
        const qsizetype sep = info.indexOf(QLatin1Char(':'));
        if (sep > 0) {
            const QString prefix = info.left(sep);
            if (prefix == QStringLiteral("INVALID_URL")
                || prefix == QStringLiteral("UNSUPPORTED_SCHEME")
                || prefix == QStringLiteral("ARIA2_ERROR")
                || prefix == QStringLiteral("APP_UNAVAILABLE")
                || prefix == QStringLiteral("NO_PENDING_REFRESH")
                || prefix == QStringLiteral("REFRESH_MISMATCH")) {
                code = prefix;
                errMessage = info.mid(sep + 1);
            }
        }
        sendError(reqId, code, errMessage);
        checkExit();
    });
}

void NativeHost::sendError(const QString &reqId, const QString &code, const QString &message)
{
    writeMessage(QJsonObject{
        {QStringLiteral("type"), QStringLiteral("error")},
        {QStringLiteral("reqId"), reqId},
        {QStringLiteral("code"), code},
        {QStringLiteral("message"), message},
    });
}

void NativeHost::writeMessage(const QJsonObject &message)
{
    const QByteArray payload = QJsonDocument(message).toJson(QJsonDocument::Compact);
    const quint32 len = static_cast<quint32>(payload.size());

    QByteArray frame;
    frame.reserve(4 + payload.size());
    frame.append(reinterpret_cast<const char *>(&len), sizeof(len));
    frame.append(payload);

    const char *ptr = frame.constData();
    qsizetype remaining = frame.size();
    while (remaining > 0) {
        const ssize_t written = ::write(STDOUT_FILENO, ptr, static_cast<size_t>(remaining));
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        ptr += written;
        remaining -= written;
    }
}

void NativeHost::checkExit()
{
    if (m_eof && m_inFlightRequests <= 0) {
        QCoreApplication::quit();
    }
}

} // namespace KDownloadManager
