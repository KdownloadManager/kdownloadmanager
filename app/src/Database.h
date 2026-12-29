// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "DownloadItem.h"

#include <QSet>
#include <QSqlDatabase>
#include <QVector>

#include <optional>

namespace KDownloadManager
{

class Database
{
public:
    static Database *instance();

    bool open();
    void close();
    bool isOpen() const;

    QVector<DownloadItem> loadDownloads() const;
    qint64 insertDownload(const DownloadItem &item);
    bool updateDownload(const DownloadItem &item);
    bool markRemoved(qint64 id);
    bool markCompletedRemoved();
    // Gids that only belong to completed or removed rows; nullopt if the query fails.
    std::optional<QSet<QString>> finishedGids() const;

private:
    Database() = default;
    ~Database();

    bool ensureSchema();

    QSqlDatabase m_db;
    bool m_open = false;
};

} // namespace KDownloadManager
