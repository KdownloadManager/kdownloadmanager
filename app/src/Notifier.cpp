// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Notifier.h"
#include "Aria2Manager.h"
#include "DownloadModel.h"
#include "TrayIcon.h"
#include "kdownloadmanager.h"

#include <KLocalizedString>
#include <KNotification>
#include <KNotifyConfig>

#include <QDir>
#include <QFile>
#include <QStandardPaths>

namespace KDownloadManager
{

Notifier::Notifier(QObject *parent)
    : QObject(parent)
{
    ensureNotifyRcAvailable();

    Aria2Manager *aria2 = Aria2Manager::instance();
    connect(aria2, &Aria2Manager::downloadStarted, this, &Notifier::onDownloadStarted);
    connect(aria2, &Aria2Manager::downloadCompleted, this, &Notifier::onDownloadCompleted);
    connect(aria2, &Aria2Manager::downloadFailed, this, &Notifier::onDownloadFailed);
}

void Notifier::ensureNotifyRcAvailable()
{
    const QString targetDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/knotifications6");
    const QString targetFile = targetDir + QStringLiteral("/kdownloadmanager.notifyrc");

    const QString existing = QStandardPaths::locate(QStandardPaths::GenericDataLocation,
                                                    QStringLiteral("knotifications6/kdownloadmanager.notifyrc"));
    if (!existing.isEmpty() && existing != targetFile) {
        return;
    }

    if (QFile::exists(targetFile)) {
        QFile file(targetFile);
        if (file.open(QIODevice::ReadOnly)) {
            const QByteArray current = file.readAll();
            if (current.contains("[Event/downloadStarted]")
                && current.contains("[Event/linkExpired]")
                && current.contains("IconName=io.github.kdownloadmanager.KDownloadManager")) {
                return;
            }
        }
        QFile::remove(targetFile);
    }

    if (!QDir().mkpath(targetDir)) {
        return;
    }

    if (QFile::copy(QStringLiteral(":/kdownloadmanager/kdownloadmanager.notifyrc"), targetFile)) {
        QFile::setPermissions(targetFile,
                              QFileDevice::ReadOwner | QFileDevice::WriteOwner
                                  | QFileDevice::ReadGroup | QFileDevice::ReadOther);
        KNotifyConfig::reparseSingleConfiguration(QStringLiteral("kdownloadmanager"));
    }
}

void Notifier::onDownloadStarted(qint64 id)
{
    const auto itemOpt = DownloadModel::instance()->findById(id);
    if (!itemOpt) {
        return;
    }

    auto *notification = new KNotification(QStringLiteral("downloadStarted"), KNotification::CloseOnTimeout, this);
    notification->setComponentName(QStringLiteral("kdownloadmanager"));
    notification->setTitle(i18n("Descarga iniciada"));
    notification->setText(itemOpt->filename);
    notification->setIconName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"));

    auto *defaultAction = notification->addDefaultAction(i18n("Mostrar"));
    connect(defaultAction, &KNotificationAction::activated, this, [notification]() {
        TrayIcon::instance()->showWindow(notification->xdgActivationToken());
    });

    auto *showAction = notification->addAction(i18n("Mostrar"));
    connect(showAction, &KNotificationAction::activated, this, [notification]() {
        TrayIcon::instance()->showWindow(notification->xdgActivationToken());
    });

    notification->sendEvent();
}

void Notifier::onDownloadCompleted(qint64 id)
{
    if (!Settings::self()->notifyOnFinish()) {
        return;
    }

    const auto itemOpt = DownloadModel::instance()->findById(id);
    if (!itemOpt) {
        return;
    }

    auto *notification = new KNotification(QStringLiteral("downloadCompleted"), KNotification::CloseOnTimeout, this);
    notification->setComponentName(QStringLiteral("kdownloadmanager"));
    notification->setTitle(i18n("Descarga completada"));
    notification->setText(itemOpt->filename);
    notification->setIconName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"));

    auto *defaultAction = notification->addDefaultAction(i18n("Abrir"));
    connect(defaultAction, &KNotificationAction::activated, this, [id]() {
        Aria2Manager::instance()->openFile(id);
    });

    auto *openAction = notification->addAction(i18n("Abrir"));
    connect(openAction, &KNotificationAction::activated, this, [id]() {
        Aria2Manager::instance()->openFile(id);
    });

    auto *folderAction = notification->addAction(i18n("Mostrar en carpeta"));
    connect(folderAction, &KNotificationAction::activated, this, [id]() {
        Aria2Manager::instance()->showInFolder(id);
    });

    notification->sendEvent();
}

void Notifier::onDownloadFailed(qint64 id)
{
    if (!Settings::self()->notifyOnError()) {
        return;
    }

    const auto itemOpt = DownloadModel::instance()->findById(id);
    if (!itemOpt) {
        return;
    }

    if (itemOpt->isLinkExpired()) {
        auto *notification = new KNotification(QStringLiteral("linkExpired"), KNotification::CloseOnTimeout, this);
        notification->setComponentName(QStringLiteral("kdownloadmanager"));
        notification->setTitle(i18n("Enlace caducado"));
        notification->setText(itemOpt->errorMessage.isEmpty()
                                  ? itemOpt->filename
                                  : i18n("%1 — %2", itemOpt->filename, itemOpt->errorMessage));
        notification->setIconName(QStringLiteral("view-refresh"));
        notification->setUrgency(KNotification::HighUrgency);

        auto *updateAction = notification->addAction(i18n("Actualizar enlace"));
        connect(updateAction, &KNotificationAction::activated, this, [notification, id]() {
            TrayIcon::instance()->showWindow(notification->xdgActivationToken());
            Q_EMIT Aria2Manager::instance()->openUpdateLinkRequested(id);
        });

        auto *defaultAction = notification->addDefaultAction(i18n("Actualizar enlace"));
        connect(defaultAction, &KNotificationAction::activated, this, [notification, id]() {
            TrayIcon::instance()->showWindow(notification->xdgActivationToken());
            Q_EMIT Aria2Manager::instance()->openUpdateLinkRequested(id);
        });

        notification->sendEvent();
        return;
    }

    auto *notification = new KNotification(QStringLiteral("downloadFailed"), KNotification::CloseOnTimeout, this);
    notification->setComponentName(QStringLiteral("kdownloadmanager"));
    notification->setTitle(i18n("Descarga fallida"));
    notification->setText(itemOpt->errorMessage.isEmpty()
                              ? itemOpt->filename
                              : i18n("%1 — %2", itemOpt->filename, itemOpt->errorMessage));
    notification->setIconName(QStringLiteral("dialog-error"));
    notification->setUrgency(KNotification::HighUrgency);

    notification->sendEvent();
}

} // namespace KDownloadManager
