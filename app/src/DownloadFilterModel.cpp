// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DownloadFilterModel.h"
#include "DownloadModel.h"

namespace KDownloadManager
{

DownloadFilterModel::DownloadFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
    setSourceModel(DownloadModel::instance());
    setDynamicSortFilter(true);
}

DownloadFilterModel *DownloadFilterModel::create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    auto *inst = instance();
    ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
    return inst;
}

DownloadFilterModel *DownloadFilterModel::instance()
{
    static DownloadFilterModel inst;
    return &inst;
}

QString DownloadFilterModel::statusFilter() const
{
    return m_statusFilter;
}

void DownloadFilterModel::setStatusFilter(const QString &filter)
{
    const QString normalized = filter.isEmpty() ? QStringLiteral("all") : filter;
    if (m_statusFilter == normalized) {
        return;
    }
    beginFilterChange();
    m_statusFilter = normalized;
    endFilterChange(QSortFilterProxyModel::Direction::Rows);
    Q_EMIT statusFilterChanged();
}

QString DownloadFilterModel::searchQuery() const
{
    return m_searchQuery;
}

void DownloadFilterModel::setSearchQuery(const QString &query)
{
    if (m_searchQuery == query) {
        return;
    }
    beginFilterChange();
    m_searchQuery = query;
    endFilterChange(QSortFilterProxyModel::Direction::Rows);
    Q_EMIT searchQueryChanged();
}

QVariantMap DownloadFilterModel::get(int proxyRow) const
{
    const QModelIndex proxyIdx = index(proxyRow, 0);
    if (!proxyIdx.isValid()) {
        return {};
    }
    const QModelIndex sourceIdx = mapToSource(proxyIdx);
    return DownloadModel::instance()->get(sourceIdx.row());
}

bool DownloadFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    const QModelIndex idx = sourceModel()->index(sourceRow, 0, sourceParent);
    if (!idx.isValid()) {
        return false;
    }

    if (m_statusFilter != QStringLiteral("all")) {
        const QString status = idx.data(DownloadModel::StatusRole).toString();
        if (status != m_statusFilter) {
            return false;
        }
    }

    if (!m_searchQuery.isEmpty()) {
        const QString filename = idx.data(DownloadModel::FilenameRole).toString();
        const QString url = idx.data(DownloadModel::UrlRole).toString();
        if (!filename.contains(m_searchQuery, Qt::CaseInsensitive)
            && !url.contains(m_searchQuery, Qt::CaseInsensitive)) {
            return false;
        }
    }

    return true;
}

} // namespace KDownloadManager
