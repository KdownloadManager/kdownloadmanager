// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DownloadModel.h"
#include "kdownloadmanager.h"

#include <QClipboard>
#include <QGuiApplication>
#include <QStandardPaths>
#include <QUrl>

namespace KDownloadManager
{

DownloadModel::DownloadModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

DownloadModel *DownloadModel::create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    auto *inst = instance();
    ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
    return inst;
}

DownloadModel *DownloadModel::instance()
{
    static DownloadModel inst;
    return &inst;
}

int DownloadModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_items.size();
}

QVariant DownloadModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) {
        return {};
    }

    const DownloadItem &item = m_items.at(index.row());
    switch (role) {
    case IdRole:
        return item.id;
    case GidRole:
        return item.gid;
    case UrlRole:
        return item.url;
    case FilenameRole:
        return item.filename.isEmpty() ? item.url : item.filename;
    case DirRole:
        return item.dir;
    case TotalBytesRole:
        return item.totalBytes;
    case CompletedBytesRole:
        return item.completedBytes;
    case SpeedRole:
        return item.speed;
    case StatusRole:
        return item.status;
    case ErrorMessageRole:
        return item.errorMessage;
    case ProgressRole:
        return item.progress();
    case EtaSecondsRole:
        return item.etaSeconds();
    case IconNameRole:
        return item.iconName();
    case LinkExpiredRole:
        return item.isLinkExpired();
    default:
        return {};
    }
}

QHash<int, QByteArray> DownloadModel::roleNames() const
{
    return {
        {IdRole, "id"},
        {GidRole, "gid"},
        {UrlRole, "url"},
        {FilenameRole, "filename"},
        {DirRole, "dir"},
        {TotalBytesRole, "totalBytes"},
        {CompletedBytesRole, "completedBytes"},
        {SpeedRole, "speed"},
        {StatusRole, "status"},
        {ErrorMessageRole, "errorMessage"},
        {ProgressRole, "progress"},
        {EtaSecondsRole, "etaSeconds"},
        {IconNameRole, "iconName"},
        {LinkExpiredRole, "linkExpired"},
    };
}

int DownloadModel::totalCount() const
{
    return m_items.size();
}

int DownloadModel::activeCount() const
{
    return m_activeCount;
}

int DownloadModel::queuedCount() const
{
    return m_queuedCount;
}

int DownloadModel::pausedCount() const
{
    return m_pausedCount;
}

int DownloadModel::completedCount() const
{
    return m_completedCount;
}

int DownloadModel::errorCount() const
{
    return m_errorCount;
}

qint64 DownloadModel::totalSpeed() const
{
    return m_totalSpeed;
}

qint64 DownloadModel::nextId()
{
    return m_nextId++;
}

void DownloadModel::setInitialItems(const QVector<DownloadItem> &items)
{
    beginResetModel();
    m_items = items;
    m_idIndex.clear();
    m_gidIndex.clear();
    qint64 maxId = 0;
    for (int i = 0; i < m_items.size(); ++i) {
        const DownloadItem &item = m_items.at(i);
        m_idIndex.insert(item.id, i);
        if (!item.gid.isEmpty()) {
            m_gidIndex.insert(item.gid, i);
        }
        if (item.id > maxId) {
            maxId = item.id;
        }
    }
    m_nextId = maxId + 1;
    endResetModel();
    recalculateCounts();
}

QVector<DownloadItem> DownloadModel::allItems() const
{
    return m_items;
}

void DownloadModel::addOrUpdateItem(const DownloadItem &item)
{
    if (m_idIndex.contains(item.id)) {
        const int row = m_idIndex.value(item.id);
        const QString oldGid = m_items[row].gid;
        if (!oldGid.isEmpty() && oldGid != item.gid) {
            m_gidIndex.remove(oldGid);
        }
        m_items[row] = item;
        if (!item.gid.isEmpty()) {
            m_gidIndex.insert(item.gid, row);
        }
        const QModelIndex idx = index(row);
        Q_EMIT dataChanged(idx, idx);
        recalculateCounts();
        return;
    }

    if (!item.gid.isEmpty() && m_gidIndex.contains(item.gid)) {
        const int row = m_gidIndex.value(item.gid);
        m_items[row] = item;
        m_idIndex.insert(item.id, row);
        const QModelIndex idx = index(row);
        Q_EMIT dataChanged(idx, idx);
        recalculateCounts();
        return;
    }

    beginInsertRows(QModelIndex(), 0, 0);
    m_items.prepend(item);
    m_idIndex.clear();
    m_gidIndex.clear();
    for (int i = 0; i < m_items.size(); ++i) {
        m_idIndex.insert(m_items.at(i).id, i);
        if (!m_items.at(i).gid.isEmpty()) {
            m_gidIndex.insert(m_items.at(i).gid, i);
        }
    }
    if (item.id >= m_nextId) {
        m_nextId = item.id + 1;
    }
    endInsertRows();
    recalculateCounts();
}

bool DownloadModel::updateById(qint64 id, const std::function<void(DownloadItem &)> &updater)
{
    auto it = m_idIndex.constFind(id);
    if (it == m_idIndex.constEnd()) {
        return false;
    }
    const int row = it.value();
    const QString oldGid = m_items[row].gid;
    updater(m_items[row]);
    if (!oldGid.isEmpty() && oldGid != m_items[row].gid) {
        m_gidIndex.remove(oldGid);
    }
    if (!m_items[row].gid.isEmpty()) {
        m_gidIndex.insert(m_items[row].gid, row);
    }
    const QModelIndex idx = index(row);
    Q_EMIT dataChanged(idx, idx);
    recalculateCounts();
    return true;
}

bool DownloadModel::updateByGid(const QString &gid, const std::function<void(DownloadItem &)> &updater)
{
    auto it = m_gidIndex.constFind(gid);
    if (it == m_gidIndex.constEnd()) {
        return false;
    }
    const int row = it.value();
    updater(m_items[row]);
    const QModelIndex idx = index(row);
    Q_EMIT dataChanged(idx, idx);
    recalculateCounts();
    return true;
}

bool DownloadModel::removeById(qint64 id)
{
    auto it = m_idIndex.constFind(id);
    if (it == m_idIndex.constEnd()) {
        return false;
    }
    const int row = it.value();
    beginRemoveRows(QModelIndex(), row, row);
    m_items.removeAt(row);
    m_idIndex.clear();
    m_gidIndex.clear();
    for (int i = 0; i < m_items.size(); ++i) {
        m_idIndex.insert(m_items.at(i).id, i);
        if (!m_items.at(i).gid.isEmpty()) {
            m_gidIndex.insert(m_items.at(i).gid, i);
        }
    }
    endRemoveRows();
    recalculateCounts();
    return true;
}

void DownloadModel::clearByStatus(const QString &status)
{
    for (int row = m_items.size() - 1; row >= 0; --row) {
        if (m_items.at(row).status == status) {
            beginRemoveRows(QModelIndex(), row, row);
            m_items.removeAt(row);
            endRemoveRows();
        }
    }
    m_idIndex.clear();
    m_gidIndex.clear();
    for (int i = 0; i < m_items.size(); ++i) {
        m_idIndex.insert(m_items.at(i).id, i);
        if (!m_items.at(i).gid.isEmpty()) {
            m_gidIndex.insert(m_items.at(i).gid, i);
        }
    }
    recalculateCounts();
}

std::optional<DownloadItem> DownloadModel::findById(qint64 id) const
{
    auto it = m_idIndex.constFind(id);
    if (it == m_idIndex.constEnd()) {
        return std::nullopt;
    }
    return m_items.at(it.value());
}

std::optional<DownloadItem> DownloadModel::findByGid(const QString &gid) const
{
    auto it = m_gidIndex.constFind(gid);
    if (it == m_gidIndex.constEnd()) {
        return std::nullopt;
    }
    return m_items.at(it.value());
}

QVector<DownloadItem> DownloadModel::itemsByStatus(const QString &status) const
{
    QVector<DownloadItem> result;
    for (const auto &item : m_items) {
        if (item.status == status) {
            result.append(item);
        }
    }
    return result;
}

QVariantMap DownloadModel::get(int row) const
{
    if (row < 0 || row >= m_items.size()) {
        return {};
    }
    const DownloadItem &item = m_items.at(row);
    return {
        {QStringLiteral("id"), item.id},
        {QStringLiteral("gid"), item.gid},
        {QStringLiteral("url"), item.url},
        {QStringLiteral("filename"), item.filename.isEmpty() ? item.url : item.filename},
        {QStringLiteral("dir"), item.dir},
        {QStringLiteral("totalBytes"), item.totalBytes},
        {QStringLiteral("completedBytes"), item.completedBytes},
        {QStringLiteral("speed"), item.speed},
        {QStringLiteral("status"), item.status},
        {QStringLiteral("errorMessage"), item.errorMessage},
        {QStringLiteral("progress"), item.progress()},
        {QStringLiteral("etaSeconds"), item.etaSeconds()},
        {QStringLiteral("iconName"), item.iconName()},
        {QStringLiteral("linkExpired"), item.isLinkExpired()},
    };
}

QString DownloadModel::defaultDownloadDir() const
{
    const QString configuredDir = Settings::self()->downloadDir().trimmed();
    if (!configuredDir.isEmpty()) {
        return configuredDir;
    }
    QString dir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    if (dir.isEmpty()) {
        dir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
    }
    return dir;
}

QString DownloadModel::clipboardHttpUrls() const
{
    const QClipboard *clipboard = QGuiApplication::clipboard();
    if (!clipboard) {
        return {};
    }
    const QString text = clipboard->text().trimmed();
    if (text.isEmpty()) {
        return {};
    }

    QStringList validLines;
    const QStringList lines = text.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        const QString trimmed = line.trimmed();
        const QUrl url(trimmed);
        if (url.isValid() && !url.host().isEmpty()
            && (url.scheme() == QStringLiteral("http") || url.scheme() == QStringLiteral("https"))) {
            validLines.append(trimmed);
        }
    }
    return validLines.join(QLatin1Char('\n'));
}

QString DownloadModel::localFileFromUrl(const QUrl &url) const
{
    return url.toLocalFile();
}

void DownloadModel::recalculateCounts()
{
    int active = 0;
    int queued = 0;
    int paused = 0;
    int completed = 0;
    int error = 0;
    qint64 speed = 0;

    for (const auto &item : m_items) {
        if (item.status == QStringLiteral("active")) {
            ++active;
            speed += item.speed;
        } else if (item.status == QStringLiteral("queued")) {
            ++queued;
        } else if (item.status == QStringLiteral("paused")) {
            ++paused;
        } else if (item.status == QStringLiteral("completed")) {
            ++completed;
        } else if (item.status == QStringLiteral("error")) {
            ++error;
        }
    }

    m_activeCount = active;
    m_queuedCount = queued;
    m_pausedCount = paused;
    m_completedCount = completed;
    m_errorCount = error;
    m_totalSpeed = speed;
    Q_EMIT countsChanged();
}

} // namespace KDownloadManager
