// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Database.h"

#include <QDir>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QVariant>

namespace KDownloadManager
{

namespace
{
constexpr auto kConnectionName = "kdownloadmanager_sqlite";
} // namespace

Database *Database::instance()
{
    static Database inst;
    return &inst;
}

Database::~Database()
{
    close();
}

bool Database::open()
{
    if (m_open && m_db.isOpen()) {
        return true;
    }

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/kdownloadmanager");
    QDir dir;
    if (!dir.mkpath(dataDir)) {
        return false;
    }
    QFile::setPermissions(dataDir,
                          QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    const QString dbPath = dataDir + QStringLiteral("/kdownloadmanager.db");

    if (QSqlDatabase::contains(QLatin1StringView(kConnectionName))) {
        m_db = QSqlDatabase::database(QLatin1StringView(kConnectionName));
    } else {
        m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QLatin1StringView(kConnectionName));
        m_db.setDatabaseName(dbPath);
    }

    if (!m_db.open()) {
        return false;
    }

    QFile::setPermissions(dbPath, QFileDevice::ReadOwner | QFileDevice::WriteOwner);

    if (!ensureSchema()) {
        close();
        return false;
    }

    m_open = true;
    return true;
}

void Database::close()
{
    if (m_open) {
        m_db.close();
        m_open = false;
    }
}

bool Database::isOpen() const
{
    return m_open && m_db.isOpen();
}

bool Database::ensureSchema()
{
    QSqlQuery pragma(m_db);
    pragma.exec(QStringLiteral("PRAGMA journal_mode=WAL;"));

    QSqlQuery query(m_db);
    const bool ok = query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS downloads ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "gid TEXT, "
        "url TEXT, "
        "final_url TEXT, "
        "referrer TEXT, "
        "filename TEXT, "
        "dir TEXT, "
        "mime TEXT, "
        "total_bytes INTEGER, "
        "completed_bytes INTEGER, "
        "status TEXT, "
        "error_code TEXT, "
        "error_message TEXT, "
        "added_at INTEGER, "
        "finished_at INTEGER"
        ")"));
    if (!ok) {
        return false;
    }

    // Databases created up to 0.1.2 have no user_agent column.
    if (!query.exec(QStringLiteral("SELECT 1 FROM pragma_table_info('downloads') WHERE name = 'user_agent'"))) {
        return false;
    }
    const bool hasUserAgent = query.next();
    query.finish();
    if (!hasUserAgent && !query.exec(QStringLiteral("ALTER TABLE downloads ADD COLUMN user_agent TEXT"))) {
        return false;
    }

    query.exec(QStringLiteral("CREATE INDEX IF NOT EXISTS idx_downloads_status ON downloads(status)"));
    query.exec(QStringLiteral("CREATE INDEX IF NOT EXISTS idx_downloads_gid ON downloads(gid)"));
    return true;
}

QVector<DownloadItem> Database::loadDownloads() const
{
    QVector<DownloadItem> items;
    if (!isOpen()) {
        return items;
    }

    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral(
            "SELECT id, gid, url, final_url, referrer, filename, dir, mime, "
            "total_bytes, completed_bytes, status, error_code, error_message, added_at, finished_at, user_agent "
            "FROM downloads WHERE status != 'removed' ORDER BY id DESC"))) {
        return items;
    }

    while (query.next()) {
        DownloadItem item;
        item.id = query.value(0).toLongLong();
        item.gid = query.value(1).toString();
        item.url = query.value(2).toString();
        item.finalUrl = query.value(3).toString();
        item.referrer = query.value(4).toString();
        item.filename = query.value(5).toString();
        item.dir = query.value(6).toString();
        item.mime = query.value(7).toString();
        item.totalBytes = query.value(8).toLongLong();
        item.completedBytes = query.value(9).toLongLong();
        item.status = query.value(10).toString();
        item.errorCode = query.value(11).toString();
        item.errorMessage = query.value(12).toString();
        item.addedAt = query.value(13).toLongLong();
        item.finishedAt = query.value(14).toLongLong();
        item.userAgent = query.value(15).toString();
        items.append(item);
    }
    return items;
}

qint64 Database::insertDownload(const DownloadItem &item)
{
    if (!isOpen()) {
        return -1;
    }

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral(
        "INSERT INTO downloads "
        "(gid, url, final_url, referrer, filename, dir, mime, total_bytes, completed_bytes, "
        "status, error_code, error_message, added_at, finished_at, user_agent) "
        "VALUES (:gid, :url, :final_url, :referrer, :filename, :dir, :mime, :total_bytes, :completed_bytes, "
        ":status, :error_code, :error_message, :added_at, :finished_at, :user_agent)"));

    query.bindValue(QStringLiteral(":gid"), item.gid);
    query.bindValue(QStringLiteral(":url"), item.url);
    query.bindValue(QStringLiteral(":final_url"), item.finalUrl);
    query.bindValue(QStringLiteral(":referrer"), item.referrer);
    query.bindValue(QStringLiteral(":filename"), item.filename);
    query.bindValue(QStringLiteral(":dir"), item.dir);
    query.bindValue(QStringLiteral(":mime"), item.mime);
    query.bindValue(QStringLiteral(":total_bytes"), item.totalBytes);
    query.bindValue(QStringLiteral(":completed_bytes"), item.completedBytes);
    query.bindValue(QStringLiteral(":status"), item.status);
    query.bindValue(QStringLiteral(":error_code"), item.errorCode);
    query.bindValue(QStringLiteral(":error_message"), item.errorMessage);
    query.bindValue(QStringLiteral(":added_at"), item.addedAt);
    query.bindValue(QStringLiteral(":finished_at"), item.finishedAt);
    query.bindValue(QStringLiteral(":user_agent"), item.userAgent);

    if (!query.exec()) {
        return -1;
    }
    return query.lastInsertId().toLongLong();
}

bool Database::updateDownload(const DownloadItem &item)
{
    if (!isOpen() || item.id <= 0) {
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral(
        "UPDATE downloads SET "
        "gid = :gid, url = :url, referrer = :referrer, user_agent = :user_agent, final_url = :final_url, filename = :filename, dir = :dir, mime = :mime, "
        "total_bytes = :total_bytes, completed_bytes = :completed_bytes, status = :status, "
        "error_code = :error_code, error_message = :error_message, finished_at = :finished_at "
        "WHERE id = :id"));

    query.bindValue(QStringLiteral(":gid"), item.gid);
    query.bindValue(QStringLiteral(":url"), item.url);
    query.bindValue(QStringLiteral(":referrer"), item.referrer);
    query.bindValue(QStringLiteral(":user_agent"), item.userAgent);
    query.bindValue(QStringLiteral(":final_url"), item.finalUrl);
    query.bindValue(QStringLiteral(":filename"), item.filename);
    query.bindValue(QStringLiteral(":dir"), item.dir);
    query.bindValue(QStringLiteral(":mime"), item.mime);
    query.bindValue(QStringLiteral(":total_bytes"), item.totalBytes);
    query.bindValue(QStringLiteral(":completed_bytes"), item.completedBytes);
    query.bindValue(QStringLiteral(":status"), item.status);
    query.bindValue(QStringLiteral(":error_code"), item.errorCode);
    query.bindValue(QStringLiteral(":error_message"), item.errorMessage);
    query.bindValue(QStringLiteral(":finished_at"), item.finishedAt);
    query.bindValue(QStringLiteral(":id"), item.id);

    return query.exec();
}

bool Database::markRemoved(qint64 id)
{
    if (!isOpen() || id <= 0) {
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("UPDATE downloads SET status = 'removed' WHERE id = :id"));
    query.bindValue(QStringLiteral(":id"), id);
    return query.exec();
}

bool Database::markCompletedRemoved()
{
    if (!isOpen()) {
        return false;
    }

    QSqlQuery query(m_db);
    return query.exec(QStringLiteral("UPDATE downloads SET status = 'removed' WHERE status = 'completed'"));
}

std::optional<QSet<QString>> Database::finishedGids() const
{
    if (!isOpen()) {
        return std::nullopt;
    }

    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral(
            "SELECT gid FROM downloads WHERE gid != '' GROUP BY gid "
            "HAVING SUM(status NOT IN ('completed', 'removed')) = 0"))) {
        return std::nullopt;
    }

    QSet<QString> gids;
    while (query.next()) {
        gids.insert(query.value(0).toString());
    }
    // A partial result must not be used to rewrite the session.
    if (query.lastError().isValid()) {
        return std::nullopt;
    }
    return gids;
}

} // namespace KDownloadManager
