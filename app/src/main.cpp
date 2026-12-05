// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Aria2Manager.h"
#include "Notifier.h"
#include "kdownloadmanager.h"
#include "TrayIcon.h"

#include <KAboutData>
#include <KDBusService>
#include <KLocalizedQmlContext>
#include <KLocalizedString>

#include <QApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QWindow>

int main(int argc, char *argv[])
{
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
        i18n("© 2026 KDownloadManager Contributors"),
        QString(),
        QStringLiteral("https://github.com/kdownloadmanager/kdownloadmanager"),
        QStringLiteral("https://github.com/kdownloadmanager/kdownloadmanager/issues")
    );
    aboutData.setOrganizationDomain(QByteArrayLiteral("kdownloadmanager.github.io"));
    aboutData.setDesktopFileName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"));
    KAboutData::setApplicationData(aboutData);

    QApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("folder-download")));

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

    QQmlApplicationEngine engine;
    KLocalization::setupLocalizedContext(&engine);

    QObject::connect(&service, &KDBusService::activateRequested, &app,
        [](const QStringList &arguments, const QString &workingDirectory) {
            Q_UNUSED(arguments)
            Q_UNUSED(workingDirectory)
            KDownloadManager::TrayIcon::instance()->showWindow();
        });

    engine.loadFromModule("io.github.kdownloadmanager", "Main");
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    auto *window = qobject_cast<QWindow *>(engine.rootObjects().constFirst());
    KDownloadManager::TrayIcon::instance()->initialize(window);
    aria2->setWindowVisible(!settings->startMinimized());

    return app.exec();
}
