// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "DownloadItem.h"

#include <QAbstractListModel>
#include <QHash>
#include <QJSEngine>
#include <QQmlEngine>
#include <QVector>

#include <optional>

namespace KDownloadManager
{

class DownloadModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int totalCount READ totalCount NOTIFY countsChanged)
    Q_PROPERTY(int activeCount READ activeCount NOTIFY countsChanged)
    Q_PROPERTY(int queuedCount READ queuedCount NOTIFY countsChanged)
    Q_PROPERTY(int pausedCount READ pausedCount NOTIFY countsChanged)
    Q_PROPERTY(int completedCount READ completedCount NOTIFY countsChanged)
    Q_PROPERTY(int errorCount READ errorCount NOTIFY countsChanged)
    Q_PROPERTY(qint64 totalSpeed READ totalSpeed NOTIFY countsChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        GidRole,
        UrlRole,
        FilenameRole,
        DirRole,
        TotalBytesRole,
        CompletedBytesRole,
        SpeedRole,
        StatusRole,
        ErrorMessageRole,
        ProgressRole,
        EtaSecondsRole,
        IconNameRole,
        LinkExpiredRole,
    };
    Q_ENUM(Roles)

    static DownloadModel *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine);
    static DownloadModel *instance();

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int totalCount() const;
    int activeCount() const;
    int queuedCount() const;
    int pausedCount() const;
    int completedCount() const;
    int errorCount() const;
    qint64 totalSpeed() const;

    qint64 nextId();
    void setInitialItems(const QVector<DownloadItem> &items);
    QVector<DownloadItem> allItems() const;
    void addOrUpdateItem(const DownloadItem &item);
    bool updateById(qint64 id, const std::function<void(DownloadItem &)> &updater);
    bool updateByGid(const QString &gid, const std::function<void(DownloadItem &)> &updater);
    bool removeById(qint64 id);
    void clearByStatus(const QString &status);

    std::optional<DownloadItem> findById(qint64 id) const;
    std::optional<DownloadItem> findByGid(const QString &gid) const;
    QVector<DownloadItem> itemsByStatus(const QString &status) const;

    Q_INVOKABLE QVariantMap get(int row) const;
    Q_INVOKABLE QString defaultDownloadDir() const;
    Q_INVOKABLE QString clipboardHttpUrls() const;
    Q_INVOKABLE QString localFileFromUrl(const QUrl &url) const;

Q_SIGNALS:
    void countsChanged();

private:
    explicit DownloadModel(QObject *parent = nullptr);
    void recalculateCounts();

    QVector<DownloadItem> m_items;
    QHash<qint64, int> m_idIndex;
    QHash<QString, int> m_gidIndex;
    qint64 m_nextId = 1;

    int m_activeCount = 0;
    int m_queuedCount = 0;
    int m_pausedCount = 0;
    int m_completedCount = 0;
    int m_errorCount = 0;
    qint64 m_totalSpeed = 0;
};

} // namespace KDownloadManager
