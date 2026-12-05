// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Aria2Manager.h"

#include <KAboutData>
#include <KDBusService>
#include <KLocalizedQmlContext>
#include <KLocalizedString>
#include <KWindowSystem>

#include <QApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QWindow>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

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

    auto *aria2 = KDownloadManager::Aria2Manager::instance();
    aria2->start();
    QObject::connect(&app, &QCoreApplication::aboutToQuit, aria2, &KDownloadManager::Aria2Manager::shutdown);

    QQmlApplicationEngine engine;
    KLocalization::setupLocalizedContext(&engine);

    QObject::connect(&service, &KDBusService::activateRequested, &engine,
        [&engine](const QStringList &arguments, const QString &workingDirectory) {
            Q_UNUSED(arguments)
            Q_UNUSED(workingDirectory)
            const auto rootObjects = engine.rootObjects();
            if (rootObjects.isEmpty()) {
                return;
            }
            if (auto *window = qobject_cast<QWindow *>(rootObjects.constFirst())) {
                window->show();
                window->raise();
                KWindowSystem::activateWindow(window);
            }
        });

    engine.loadFromModule("io.github.kdownloadmanager", "Main");
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}
