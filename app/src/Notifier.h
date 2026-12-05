// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

namespace KDownloadManager
{

class Notifier : public QObject
{
    Q_OBJECT

public:
    explicit Notifier(QObject *parent = nullptr);

private Q_SLOTS:
    void onDownloadStarted(qint64 id);
    void onDownloadCompleted(qint64 id);
    void onDownloadFailed(qint64 id);

private:
    void ensureNotifyRcAvailable();
};

} // namespace KDownloadManager
