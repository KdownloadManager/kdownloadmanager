// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Aria2Manager.h"
#include "DbusAdaptor.h"
#include "NativeHost.h"
#include "Notifier.h"
#include "TrayIcon.h"
#include "kdownloadmanager.h"

#include <KAboutData>
#include <KDBusService>
#include <KLocalizedQmlContext>
#include <KLocalizedString>

#include <QApplication>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QDBusConnection>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QWindow>

#include <cstring>

namespace
{
bool hasNativeHostFlag(int argc, char *argv[])
{
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--native-host") == 0) {
            return true;
        }
    }
    return false;
}
} // namespace

int main(int argc, char *argv[])
{
    if (hasNativeHostFlag(argc, argv)) {
        QCoreApplication app(argc, argv);
        KLocalizedString::setApplicationDomain(QByteArrayLiteral("kdownloadmanager"));
        QCoreApplication::setApplicationName(QStringLiteral("KDownloadManager"));
        QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));
        QCoreApplication::setOrganizationDomain(QStringLiteral("kdownloadmanager.github.io"));

        KDownloadManager::NativeHost host;
        host.start();
        return app.exec();
    }

    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    KLocalizedString::setApplicationDomain(QByteArrayLiteral("kdownloadmanager"));

    if (qEnvironmentVariableIsEmpty("QT_QUICK_CONTROLS_STYLE")) {
        QQuickStyle::setStyle(QStringLiteral("org.kde.desktop"));
    }

    KAboutData aboutData(
        QStringLiteral("KDownloadManager"),
        i18n("KDownloadManager"),
        QStringLiteral("0.1.0"),
        i18n("Gestor de descargas nativo para KDE Plasma"),
        KAboutLicense::GPL_V3,
        i18n("© 2026 TheMrAleX"),
        QString(),
        QStringLiteral("https://github.com/kdownloadmanager/kdownloadmanager"),
        QStringLiteral("https://github.com/kdownloadmanager/kdownloadmanager/issues")
    );
    aboutData.addAuthor(
        QStringLiteral("TheMrAleX"),
        i18n("Desarrollador principal"),
        QString(),
        QStringLiteral("https://github.com/TheMrAleX"));
    aboutData.addCredit(
        QStringLiteral("aria2"),
        i18n("Motor de descargas multiprotocolo utilizado en segundo plano"),
        QString(),
        QStringLiteral("https://aria2.github.io/"));
    aboutData.setOrganizationDomain(QByteArrayLiteral("kdownloadmanager.github.io"));
    aboutData.setDesktopFileName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"));
    KAboutData::setApplicationData(aboutData);
    QGuiApplication::setDesktopFileName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"));

    QCommandLineParser parser;
    aboutData.setupCommandLine(&parser);
    const QCommandLineOption backgroundOption(
        QStringLiteral("background"),
        i18n("Iniciar en segundo plano en la bandeja del sistema"));
    parser.addOption(backgroundOption);
    parser.process(app);
    aboutData.processCommandLine(&parser);
    const bool startInBackground = parser.isSet(backgroundOption);

    QApplication::setWindowIcon(QIcon::fromTheme(
        QStringLiteral("io.github.kdownloadmanager.KDownloadManager"),
        QIcon::fromTheme(QStringLiteral("folder-download"))));

    QObject dbusObject;
    new KDownloadManager::DbusAdaptor(&dbusObject);
    QDBusConnection::sessionBus().registerObject(
        QStringLiteral("/KDownloadManager"),
        &dbusObject,
        QDBusConnection::ExportAdaptors);

    KDBusService service(KDBusService::Unique);

    auto *settings = KDownloadManager::Settings::self();
    const auto saveSettings = [settings]() {
        settings->save();
    };
    QObject::connect(settings, &KDownloadManager::Settings::downloadDirChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::closeToTrayChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::startMinimizedChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::maxConcurrentChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::connectionsPerServerChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::speedLimitKiBpsChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::notifyOnFinishChanged, &app, saveSettings);
    QObject::connect(settings, &KDownloadManager::Settings::notifyOnErrorChanged, &app, saveSettings);
    QObject::connect(&app, &QCoreApplication::aboutToQuit, settings, &KDownloadManager::Settings::save);

    auto *aria2 = KDownloadManager::Aria2Manager::instance();
    aria2->start();
    QObject::connect(&app, &QCoreApplication::aboutToQuit, aria2, &KDownloadManager::Aria2Manager::shutdown);

    KDownloadManager::Notifier notifier;
    KDownloadManager::TrayIcon::instance()->setStartHidden(startInBackground);

    QQmlApplicationEngine engine;
    KLocalization::setupLocalizedContext(&engine);

    QObject::connect(&service, &KDBusService::activateRequested, &app,
        [](const QStringList &arguments, const QString &workingDirectory) {
            Q_UNUSED(workingDirectory)
            if (!arguments.contains(QStringLiteral("--background"))) {
                KDownloadManager::TrayIcon::instance()->showWindow();
            }
        });

    engine.loadFromModule("io.github.kdownloadmanager", "Main");
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    auto *window = qobject_cast<QWindow *>(engine.rootObjects().constFirst());
    auto *tray = KDownloadManager::TrayIcon::instance();
    tray->initialize(window);
    QObject::connect(&app, &QCoreApplication::aboutToQuit, tray, &KDownloadManager::TrayIcon::shutdown);
    aria2->setWindowVisible(!settings->startMinimized() && !startInBackground);

    return app.exec();
}
