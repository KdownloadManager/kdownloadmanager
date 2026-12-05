// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Notifier.h"
#include "Aria2Manager.h"
#include "DownloadModel.h"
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
    connect(aria2, &Aria2Manager::downloadCompleted, this, &Notifier::onDownloadCompleted);
    connect(aria2, &Aria2Manager::downloadFailed, this, &Notifier::onDownloadFailed);
}

void Notifier::ensureNotifyRcAvailable()
{
    const QString existing = QStandardPaths::locate(QStandardPaths::GenericDataLocation,
                                                    QStringLiteral("knotifications6/kdownloadmanager.notifyrc"));
    if (!existing.isEmpty()) {
        return;
    }

    const QString targetDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/knotifications6");
    if (!QDir().mkpath(targetDir)) {
        return;
    }

    const QString targetFile = targetDir + QStringLiteral("/kdownloadmanager.notifyrc");
    if (QFile::copy(QStringLiteral(":/kdownloadmanager/kdownloadmanager.notifyrc"), targetFile)) {
        QFile::setPermissions(targetFile,
                              QFileDevice::ReadOwner | QFileDevice::WriteOwner
                                  | QFileDevice::ReadGroup | QFileDevice::ReadOther);
        KNotifyConfig::reparseSingleConfiguration(QStringLiteral("kdownloadmanager"));
    }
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
    notification->setIconName(QStringLiteral("folder-download"));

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
