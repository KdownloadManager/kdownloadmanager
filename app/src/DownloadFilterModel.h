// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QJSEngine>
#include <QQmlEngine>
#include <QSortFilterProxyModel>
#include <QString>
#include <QVariantMap>

namespace KDownloadManager
{

class DownloadFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString statusFilter READ statusFilter WRITE setStatusFilter NOTIFY statusFilterChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)

public:
    static DownloadFilterModel *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine);
    static DownloadFilterModel *instance();

    QString statusFilter() const;
    void setStatusFilter(const QString &filter);

    QString searchQuery() const;
    void setSearchQuery(const QString &query);

    Q_INVOKABLE QVariantMap get(int proxyRow) const;

Q_SIGNALS:
    void statusFilterChanged();
    void searchQueryChanged();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    explicit DownloadFilterModel(QObject *parent = nullptr);
    QString m_statusFilter = QStringLiteral("all");
    QString m_searchQuery;
};

} // namespace KDownloadManager
