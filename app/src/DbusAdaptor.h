// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDBusAbstractAdaptor>
#include <QString>
#include <QVariantMap>

namespace KDownloadManager
{

class DbusAdaptor : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "io.github.kdownloadmanager.KDownloadManager1")

public:
    explicit DbusAdaptor(QObject *parent);
    ~DbusAdaptor() override = default;

public Q_SLOTS:
    QString Ping();
    bool AddDownload(const QVariantMap &params, QString &result);
    bool RefreshDownload(const QVariantMap &params, QString &result);
    bool ArmRefresh(int downloadId);
    void CancelRefresh();
    QVariantMap PendingRefresh();
    void ShowWindow();
};

} // namespace KDownloadManager
