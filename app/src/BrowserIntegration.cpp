// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "BrowserIntegration.h"

#include <KLocalizedString>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

namespace KDownloadManager
{

namespace
{
const QString kHostFile = QStringLiteral("io.github.kdownloadmanager.host.json");
const QString kFirefoxId = QStringLiteral("kdownloadmanager@kdownloadmanager.github.io");
// Derivado del campo "key" de extension/manifest.chromium.json
const QString kChromiumOrigin = QStringLiteral("chrome-extension://doogcjoghoanmbabdnpffegpbcpgbpcj/");
const QString kDbusFile = QStringLiteral("io.github.kdownloadmanager.KDownloadManager.service");

QJsonObject readJson(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QJsonDocument::fromJson(file.readAll()).object();
}

bool writeFile(const QString &path, const QByteArray &data)
{
    if (!QDir().mkpath(QFileInfo(path).path())) {
        return false;
    }
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(data) == data.size() && file.commit();
}
} // namespace

BrowserIntegration::BrowserIntegration(QObject *parent)
    : BrowserIntegration(QDir::homePath(), QCoreApplication::applicationDirPath(), QString(), parent)
{
}

BrowserIntegration::BrowserIntegration(const QString &home, const QString &binDir, const QString &root, QObject *parent)
    : QObject(parent)
    , m_home(home)
    , m_binDir(binDir)
    , m_root(root)
{
    check();
}

QStringList BrowserIntegration::problems() const
{
    return m_problems;
}

QString BrowserIntegration::repairError() const
{
    return m_repairError;
}

QString BrowserIntegration::wrapperPath() const
{
    return m_binDir + QStringLiteral("/kdownloadmanager-native-host");
}

QList<BrowserIntegration::Browser> BrowserIntegration::browsers() const
{
    const auto chromium = [this](const QString &name, const QString &dir, const QStringList &system) {
        const QString profile = m_home + QStringLiteral("/.config/") + dir;
        return Browser{name, profile, profile + QStringLiteral("/NativeMessagingHosts"), system, false};
    };
    const QString etcChromium = QStringLiteral("/etc/chromium/native-messaging-hosts");
    return {
        {QStringLiteral("Firefox"),
         m_home + QStringLiteral("/.mozilla"),
         m_home + QStringLiteral("/.mozilla/native-messaging-hosts"),
         {QStringLiteral("/usr/lib64/mozilla/native-messaging-hosts"),
          QStringLiteral("/usr/lib/mozilla/native-messaging-hosts")},
         true},
        chromium(QStringLiteral("Google Chrome"), QStringLiteral("google-chrome"),
                 {QStringLiteral("/etc/opt/chrome/native-messaging-hosts")}),
        chromium(QStringLiteral("Chromium"), QStringLiteral("chromium"), {etcChromium}),
        chromium(QStringLiteral("Brave"), QStringLiteral("BraveSoftware/Brave-Browser"), {etcChromium}),
        chromium(QStringLiteral("Microsoft Edge"), QStringLiteral("microsoft-edge"),
                 {QStringLiteral("/etc/opt/edge/native-messaging-hosts")}),
    };
}

bool BrowserIntegration::manifestIsValid(const QString &file, bool firefox) const
{
    const QJsonObject json = readJson(file);
    const QFileInfo host(json.value(QStringLiteral("path")).toString());
    if (!host.isAbsolute() || !host.isFile() || !host.isExecutable()) {
        return false;
    }
    const QString key = firefox ? QStringLiteral("allowed_extensions") : QStringLiteral("allowed_origins");
    return json.value(key).toArray().contains(firefox ? kFirefoxId : kChromiumOrigin);
}

void BrowserIntegration::check()
{
    m_problems.clear();
    if (QStandardPaths::findExecutable(QStringLiteral("aria2c")).isEmpty()) {
        m_problems << i18n("Falta aria2c. Instala el paquete «aria2» y reinicia KDownloadManager.");
    }
    for (const Browser &browser : browsers()) {
        if (!QFileInfo::exists(browser.profileDir)) {
            continue;
        }
        // El manifiesto del usuario tiene prioridad sobre el del sistema.
        QString manifest = browser.userHostDir + QLatin1Char('/') + kHostFile;
        for (const QString &dir : browser.systemHostDirs) {
            if (QFileInfo::exists(manifest)) {
                break;
            }
            manifest = m_root + dir + QLatin1Char('/') + kHostFile;
        }
        if (!QFileInfo::exists(manifest)) {
            m_problems << i18n("%1: la conexión con la extensión no está registrada.", browser.name);
        } else if (!manifestIsValid(manifest, browser.firefox)) {
            m_problems << i18n("%1: el registro está roto o apunta a un archivo que no existe (%2).",
                               browser.name, manifest);
        }
    }
    Q_EMIT changed();
}

bool BrowserIntegration::repair()
{
    m_repairError.clear();
    const QFileInfo wrapper(wrapperPath());
    if (!wrapper.isFile() || !wrapper.isExecutable()) {
        m_repairError = i18n("No se encontró %1. Reinstala KDownloadManager.", wrapperPath());
        Q_EMIT changed();
        return false;
    }

    for (const Browser &browser : browsers()) {
        if (!QFileInfo::exists(browser.profileDir)) {
            continue;
        }
        const QString path = browser.userHostDir + QLatin1Char('/') + kHostFile;
        const QString key = browser.firefox ? QStringLiteral("allowed_extensions") : QStringLiteral("allowed_origins");
        const QString own = browser.firefox ? kFirefoxId : kChromiumOrigin;
        // Conserva los identificadores que el usuario ya hubiera autorizado.
        QJsonArray allowed = readJson(path).value(key).toArray();
        if (!allowed.contains(own)) {
            allowed.append(own);
        }
        const QJsonObject json{
            {QStringLiteral("name"), QStringLiteral("io.github.kdownloadmanager.host")},
            {QStringLiteral("description"), QStringLiteral("KDownloadManager Native Messaging Host")},
            {QStringLiteral("path"), wrapperPath()},
            {QStringLiteral("type"), QStringLiteral("stdio")},
            {key, allowed},
        };
        if (!writeFile(path, QJsonDocument(json).toJson())) {
            m_repairError = i18n("No se pudo escribir %1. Revisa los permisos.", path);
        }
    }

    // Sin paquete del sistema (tar.gz) también hay que registrar el arranque por D-Bus.
    const QString userService = m_home + QStringLiteral("/.local/share/dbus-1/services/") + kDbusFile;
    const bool hasSystemService = QFileInfo::exists(m_root + QStringLiteral("/usr/share/dbus-1/services/") + kDbusFile);
    if (!hasSystemService || QFileInfo::exists(userService)) {
        const QString service = QStringLiteral("[D-BUS Service]\nName=io.github.kdownloadmanager.KDownloadManager\n"
                                               "Exec=\"%1/kdownloadmanager\" --background\n")
                                    .arg(m_binDir);
        if (!writeFile(userService, service.toUtf8())) {
            m_repairError = i18n("No se pudo escribir %1. Revisa los permisos.", userService);
        }
    }

    check();
    return m_repairError.isEmpty();
}

} // namespace KDownloadManager
