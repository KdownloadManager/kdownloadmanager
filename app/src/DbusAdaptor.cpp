// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DbusAdaptor.h"
#include "Aria2Manager.h"
#include "DownloadModel.h"
#include "TrayIcon.h"

#include <KLocalizedString>

#include <QCoreApplication>
#include <QUrl>

namespace KDownloadManager
{

DbusAdaptor::DbusAdaptor(QObject *parent)
    : QDBusAbstractAdaptor(parent)
{
}

QString DbusAdaptor::Ping()
{
    return QCoreApplication::applicationVersion();
}

bool DbusAdaptor::AddDownload(const QVariantMap &params, QString &result)
{
    const QString rawUrl = params.value(QStringLiteral("url")).toString().trimmed();
    const QString finalUrl = params.value(QStringLiteral("finalUrl")).toString().trimmed();
    const QString effectiveUrl = !finalUrl.isEmpty() ? finalUrl : rawUrl;

    if (effectiveUrl.isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL de descarga está vacía");
        return false;
    }

    const QUrl parsed(effectiveUrl);
    if (!parsed.isValid() || parsed.scheme().isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL proporcionada no es válida");
        return false;
    }

    if (parsed.scheme() != QStringLiteral("http") && parsed.scheme() != QStringLiteral("https")) {
        result = QStringLiteral("UNSUPPORTED_SCHEME:")
            + i18n("Esquema no compatible: %1", parsed.scheme());
        return false;
    }

    if (parsed.host().isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL no contiene un nombre de host válido");
        return false;
    }

    Aria2Manager *aria2 = Aria2Manager::instance();
    if (!aria2->aria2Error().isEmpty()) {
        result = QStringLiteral("ARIA2_ERROR:") + aria2->aria2Error();
        return false;
    }

    const QString dir = params.value(QStringLiteral("dir")).toString().trimmed();
    const QString effectiveDir = dir.isEmpty() ? DownloadModel::instance()->defaultDownloadDir() : dir;
    const QString filename = params.value(QStringLiteral("filename")).toString();
    const QString referrer = params.value(QStringLiteral("referrer")).toString();
    const QString userAgent = params.value(QStringLiteral("userAgent")).toString();
    const QString cookies = params.value(QStringLiteral("cookies")).toString();
    const QString mime = params.value(QStringLiteral("mime")).toString();
    const qint64 fileSize = params.contains(QStringLiteral("fileSize"))
        ? params.value(QStringLiteral("fileSize")).toLongLong()
        : -1;

    const qint64 pendingId = aria2->pendingRefreshId();
    if (pendingId > 0) {
        if (const auto targetOpt = DownloadModel::instance()->findById(pendingId)) {
            const bool supportsRange = aria2->probeRangeSync(effectiveUrl, userAgent, 1500, cookies);
            QVariantMap eval = Aria2Manager::evaluateRefreshLink(*targetOpt, effectiveUrl, filename, fileSize, supportsRange);
            if (eval.value(QStringLiteral("matches")).toBool()) {
                if (aria2->applyRefreshLink(pendingId,
                                            rawUrl.isEmpty() ? effectiveUrl : rawUrl,
                                            referrer,
                                            userAgent,
                                            cookies,
                                            finalUrl)) {
                    aria2->cancelRefresh();
                    aria2->notifyBrowserRefreshCompleted(pendingId);
                    result = QString::number(pendingId);
                    return true;
                }
            } else if (!(eval.value(QStringLiteral("nameMismatch")).toBool()
                         && eval.value(QStringLiteral("sizeMismatch")).toBool())) {
                // Puede ser el enlace buscado: se pregunta en la app, pero el
                // navegador conserva su descarga para que no se pierda nada.
                eval.insert(QStringLiteral("rawUrl"), rawUrl.isEmpty() ? effectiveUrl : rawUrl);
                eval.insert(QStringLiteral("finalUrl"), finalUrl);
                eval.insert(QStringLiteral("referrer"), referrer);
                eval.insert(QStringLiteral("userAgent"), userAgent);
                eval.insert(QStringLiteral("cookies"), cookies);
                eval.insert(QStringLiteral("filename"), filename);
                eval.insert(QStringLiteral("mime"), mime);
                eval.insert(QStringLiteral("fileSize"), fileSize);
                aria2->notifyBrowserMismatch(pendingId, eval);
                result = QStringLiteral("REFRESH_MISMATCH:")
                    + i18n("El enlace no coincide del todo. Decide en KDownloadManager.");
                return false;
            }
        }
    }

    const qint64 id = aria2->addDownload(rawUrl.isEmpty() ? effectiveUrl : rawUrl,
                                         effectiveDir,
                                         filename,
                                         referrer,
                                         userAgent,
                                         cookies,
                                         mime,
                                         fileSize,
                                         finalUrl);
    if (id <= 0) {
        result = QStringLiteral("ARIA2_ERROR:") + i18n("No se pudo añadir la descarga a aria2");
        return false;
    }

    result = QString::number(id);
    return true;
}

bool DbusAdaptor::RefreshDownload(const QVariantMap &params, QString &result)
{
    const QString rawUrl = params.value(QStringLiteral("url")).toString().trimmed();
    const QString finalUrl = params.value(QStringLiteral("finalUrl")).toString().trimmed();
    const QString effectiveUrl = !finalUrl.isEmpty() ? finalUrl : rawUrl;

    if (effectiveUrl.isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL de descarga está vacía");
        return false;
    }

    const QUrl parsed(effectiveUrl);
    if (!parsed.isValid() || (parsed.scheme() != QStringLiteral("http") && parsed.scheme() != QStringLiteral("https"))
        || parsed.host().isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL proporcionada no es válida");
        return false;
    }

    const qint64 targetId = params.value(QStringLiteral("refreshFor"), -1).toLongLong();
    const auto itemOpt = DownloadModel::instance()->findById(targetId);
    if (!itemOpt || itemOpt->status != QStringLiteral("error")) {
        result = QStringLiteral("NO_PENDING_REFRESH:") + i18n("No hay ninguna descarga en error para actualizar");
        return false;
    }

    Aria2Manager *aria2 = Aria2Manager::instance();
    if (!aria2->aria2Error().isEmpty()) {
        result = QStringLiteral("ARIA2_ERROR:") + aria2->aria2Error();
        return false;
    }

    const QString referrer = params.value(QStringLiteral("referrer")).toString();
    const QString userAgent = params.value(QStringLiteral("userAgent")).toString();
    const QString cookies = params.value(QStringLiteral("cookies")).toString();
    if (!aria2->applyRefreshLink(targetId,
                                 rawUrl.isEmpty() ? effectiveUrl : rawUrl,
                                 referrer,
                                 userAgent,
                                 cookies,
                                 finalUrl)) {
        result = QStringLiteral("ARIA2_ERROR:") + i18n("No se pudo actualizar el enlace en aria2");
        return false;
    }

    if (aria2->pendingRefreshId() == targetId) {
        aria2->cancelRefresh();
        aria2->notifyBrowserRefreshCompleted(targetId);
    }
    result = QString::number(targetId);
    return true;
}

bool DbusAdaptor::ArmRefresh(int downloadId)
{
    return Aria2Manager::instance()->armRefresh(downloadId);
}

void DbusAdaptor::CancelRefresh()
{
    Aria2Manager::instance()->cancelRefresh();
}

QVariantMap DbusAdaptor::PendingRefresh()
{
    Aria2Manager *aria2 = Aria2Manager::instance();
    if (aria2->pendingRefreshId() <= 0) {
        return {};
    }
    return {
        {QStringLiteral("downloadId"), aria2->pendingRefreshId()},
        {QStringLiteral("filename"), aria2->pendingRefreshFilename()},
    };
}

void DbusAdaptor::ShowWindow()
{
    TrayIcon::instance()->showWindow();
}

} // namespace KDownloadManager
