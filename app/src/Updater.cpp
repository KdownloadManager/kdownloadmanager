// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later
#include "Updater.h"

#include <KLocalizedString>

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QProcess>
#include <QStandardPaths>
#include <QSysInfo>
#include <QTemporaryDir>
#include <QVersionNumber>

namespace KDownloadManager
{
void Updater::get(const QUrl &url, void (Updater::*next)(const QByteArray &))
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("KDownloadManager"));
    request.setTransferTimeout(60000);
    QNetworkReply *reply = m_net.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, next]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            fail(reply->errorString());
            return;
        }
        (this->*next)(reply->readAll());
    });
}

void Updater::fail(const QString &message)
{
    m_busy = false;
    m_error = message;
    Q_EMIT changed();
}

void Updater::check()
{
    if (m_busy || m_installed) {
        return;
    }
    get(QUrl(QStringLiteral("https://api.github.com/repos/KdownloadManager/kdownloadmanager/releases/latest")),
        &Updater::onRelease);
}

void Updater::onRelease(const QByteArray &data)
{
    const QJsonObject release = QJsonDocument::fromJson(data).object();
    QString tag = release.value(QLatin1String("tag_name")).toString();
    if (tag.startsWith(QLatin1Char('v'))) {
        tag.remove(0, 1);
    }
    const auto latest = QVersionNumber::fromString(tag);
    const auto current = QVersionNumber::fromString(QCoreApplication::applicationVersion());
    if (latest.isNull() || latest <= current) {
        return;
    }

    // Pick the package matching the distro and architecture
    QString suffix;
    const QString arch = QSysInfo::currentCpuArchitecture();
    if (!QStandardPaths::findExecutable(QStringLiteral("dnf")).isEmpty()) {
        suffix = QLatin1Char('.') + arch + QStringLiteral(".rpm");
    } else if (!QStandardPaths::findExecutable(QStringLiteral("apt-get")).isEmpty()) {
        suffix = arch == QLatin1String("x86_64") ? QStringLiteral("_amd64.deb") : QStringLiteral("_arm64.deb");
    }

    m_packageUrl.clear();
    m_sumsUrl.clear();
    const QJsonArray assets = release.value(QLatin1String("assets")).toArray();
    for (const QJsonValue &value : assets) {
        const QJsonObject asset = value.toObject();
        const QString name = asset.value(QLatin1String("name")).toString();
        const QUrl url(asset.value(QLatin1String("browser_download_url")).toString());
        if (name == QLatin1String("SHA256SUMS.txt")) {
            m_sumsUrl = url;
        } else if (!suffix.isEmpty() && name.endsWith(suffix)) {
            m_packageUrl = url;
            m_packageName = name;
        }
    }
    m_pageUrl = QUrl(release.value(QLatin1String("html_url")).toString());
    m_latest = tag;
    m_available = true;
    Q_EMIT changed();
}

void Updater::install()
{
    if (m_busy) {
        return;
    }
    // No compatible package (e.g. Arch): open the release page
    if (!m_packageUrl.isValid() || !m_sumsUrl.isValid()) {
        QDesktopServices::openUrl(m_pageUrl);
        return;
    }
    m_busy = true;
    m_error.clear();
    Q_EMIT changed();
    get(m_sumsUrl, &Updater::onSums);
}

void Updater::onSums(const QByteArray &data)
{
    m_hash.clear();
    const QList<QByteArray> lines = data.split('\n');
    for (const QByteArray &line : lines) {
        const QList<QByteArray> parts = line.simplified().split(' ');
        if (parts.size() == 2 && QString::fromUtf8(parts[1]) == m_packageName) {
            m_hash = parts[0];
        }
    }
    if (m_hash.isEmpty()) {
        fail(i18n("La release no tiene la suma SHA256 del paquete"));
        return;
    }
    get(m_packageUrl, &Updater::onPackage);
}

void Updater::onPackage(const QByteArray &data)
{
    if (QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex() != m_hash) {
        fail(i18n("La descarga está dañada, inténtalo de nuevo"));
        return;
    }
    auto *dir = new QTemporaryDir;
    const QString path = dir->filePath(m_packageName);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size()) {
        delete dir;
        fail(i18n("No se pudo guardar el paquete"));
        return;
    }
    file.close();

    const QString manager = m_packageName.endsWith(QLatin1String(".rpm"))
        ? QStandardPaths::findExecutable(QStringLiteral("dnf"))
        : QStandardPaths::findExecutable(QStringLiteral("apt-get"));

    // pkexec shows the graphical password prompt
    auto *process = new QProcess(this);
    connect(process, &QProcess::finished, this, [this, process, dir](int code, QProcess::ExitStatus status) {
        process->deleteLater();
        delete dir;
        if (status != QProcess::NormalExit || code != 0) {
            fail(i18n("No se instaló la actualización"));
            return;
        }
        m_busy = false;
        m_available = false;
        m_installed = true;
        Q_EMIT changed();
    });
    connect(process, &QProcess::errorOccurred, this, [this, process, dir](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            process->deleteLater();
            delete dir;
            fail(i18n("No se encontró pkexec"));
        }
    });
    process->start(QStringLiteral("pkexec"), {manager, QStringLiteral("install"), QStringLiteral("-y"), path});
}

void Updater::restart()
{
    // Relaunch only after this process is gone, so the single-instance D-Bus name is free.
    // A plain quit (no pausing) lets aboutToQuit save the session and database,
    // and active downloads resume in the new version.
    QProcess::startDetached(QStringLiteral("sh"),
        {QStringLiteral("-c"),
         QStringLiteral("while kill -0 \"$1\" 2>/dev/null; do sleep 0.2; done; exec /usr/bin/kdownloadmanager"),
         QStringLiteral("sh"),
         QString::number(QCoreApplication::applicationPid())});
    QCoreApplication::quit();
}
}
