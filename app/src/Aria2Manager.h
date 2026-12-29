// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QHash>
#include <QObject>
#include <QProcess>
#include <QJSEngine>
#include <QQmlEngine>
#include <QSet>
#include <QTimer>
#include <QVariantMap>
#include <QWebSocket>

#include <functional>

namespace KDownloadManager
{

class DownloadModel;
struct DownloadItem;

class Aria2Manager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool rpcConnected READ rpcConnected NOTIFY rpcConnectedChanged)
    Q_PROPERTY(QString aria2Error READ aria2Error NOTIFY aria2ErrorChanged)
    Q_PROPERTY(qint64 pendingRefreshId READ pendingRefreshId NOTIFY pendingRefreshChanged)
    Q_PROPERTY(QString pendingRefreshFilename READ pendingRefreshFilename NOTIFY pendingRefreshChanged)
    Q_PROPERTY(int pendingRefreshSecondsLeft READ pendingRefreshSecondsLeft NOTIFY pendingRefreshCountdownChanged)

public:
    ~Aria2Manager() override;

    static Aria2Manager *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine);
    static Aria2Manager *instance();

    bool rpcConnected() const;
    QString aria2Error() const;
    qint64 pendingRefreshId() const;
    QString pendingRefreshFilename() const;
    int pendingRefreshSecondsLeft() const;

    void start();
    void shutdown();

    Q_INVOKABLE void setWindowVisible(bool visible);
    Q_INVOKABLE void addDownloads(const QStringList &urls, const QString &dir, const QString &filename = QString());
    qint64 addDownload(const QString &url,
                       const QString &dir,
                       const QString &filename = QString(),
                       const QString &referrer = QString(),
                       const QString &userAgent = QString(),
                       const QString &cookies = QString(),
                       const QString &mime = QString(),
                       qint64 fileSize = -1,
                       const QString &finalUrl = QString());

    Q_INVOKABLE void pauseDownload(qint64 id);
    Q_INVOKABLE void resumeDownload(qint64 id);
    Q_INVOKABLE void cancelDownload(qint64 id);
    Q_INVOKABLE void retryDownload(qint64 id);
    Q_INVOKABLE void removeFromList(qint64 id);
    Q_INVOKABLE void deleteFileFromDisk(qint64 id);

    Q_INVOKABLE void pauseAll();
    Q_INVOKABLE void resumeAll();
    Q_INVOKABLE void pauseAllAndQuit();
    Q_INVOKABLE void clearCompleted();

    Q_INVOKABLE void openFile(qint64 id);
    Q_INVOKABLE void showInFolder(qint64 id);
    Q_INVOKABLE void copyUrl(qint64 id);

    Q_INVOKABLE bool armRefresh(qint64 downloadId);
    Q_INVOKABLE void cancelRefresh();
    Q_INVOKABLE void probeRefreshLink(qint64 downloadId, const QString &newUrl);
    Q_INVOKABLE bool applyRefreshLink(qint64 downloadId,
                                      const QString &newUrl,
                                      const QString &referrer = QString(),
                                      const QString &userAgent = QString(),
                                      const QString &cookies = QString(),
                                      const QString &finalUrl = QString());
    bool probeRangeSync(const QString &url, const QString &userAgent, int timeoutMs = 1500, const QString &cookies = QString());
    void notifyBrowserMismatch(qint64 downloadId, const QVariantMap &candidate);
    void notifyBrowserRefreshCompleted(qint64 downloadId);

    static QString sanitizeFilename(const QString &filename);
    static bool isExpiredLinkError(const QString &aria2ErrorCode, const QString &aria2ErrorMessage);
    static QVariantMap evaluateRefreshLink(const DownloadItem &item,
                                             const QString &candidateUrl,
                                             const QString &remoteFilename,
                                             qint64 remoteSize,
                                             bool supportsRange);

Q_SIGNALS:
    void rpcConnectedChanged();
    void aria2ErrorChanged();
    void downloadStarted(qint64 id);
    void downloadCompleted(qint64 id);
    void downloadFailed(qint64 id);
    void refreshProbeFinished(qint64 downloadId, const QVariantMap &result);
    void pendingRefreshChanged();
    void pendingRefreshCountdownChanged();
    void refreshFromBrowserCompleted(qint64 downloadId);
    void refreshBrowserMismatch(qint64 downloadId, const QVariantMap &candidate);
    void openUpdateLinkRequested(qint64 downloadId);

private Q_SLOTS:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketTextMessageReceived(const QString &message);
    void onSocketError(QAbstractSocket::SocketError error);
    void onProcessError(QProcess::ProcessError error);
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void pollStatus();

private:
    static bool writeRpcConfig(const QString &path, const QString &secret);
    // Las cookies solo viven en memoria: nunca van a la base de datos.
    QHash<qint64, QString> m_cookies;
    QString cookiesFor(qint64 id, const QString &url) const;

    explicit Aria2Manager(QObject *parent = nullptr);

    struct PendingAddRequest {
        qint64 itemId = 0;
        QString url;
        QString dir;
        QString filename;
        QString referrer;
        QString userAgent;
        QString cookies;
        bool startPaused = false;
    };

    using RpcCallback = std::function<void(const QJsonValue &result, const QJsonObject &error)>;

    void connectWebSocket();
    void sendRpcCall(const QString &method, const QJsonArray &params, RpcCallback callback = nullptr);
    void sendAddUriRequest(const PendingAddRequest &req);
    void flushPendingAdds();
    void handleNotification(const QString &method, const QJsonArray &params);
    void applyGlobalOptions();
    void applyAria2StatusList(const QJsonArray &entries, QSet<QString> *seenGids = nullptr);
    void reconcileSessionAfterStartup(const QSet<QString> &seenGids);
    void persistItem(qint64 id);
    void saveSession();
    static QString stagingDirFor(const QString &targetDir);
    static void finalizeCompletedItem(DownloadItem &item);
    static void cleanupPartialFiles(const QString &dir, const QString &filename);
    static QString mapAria2Status(const QString &aria2Status);
    static QString generateSecret(int length);
    static quint16 findFreePort();

    DownloadModel *m_model = nullptr;
    QProcess m_process;
    QWebSocket m_socket;
    QTimer m_pollTimer;
    QTimer m_reconnectTimer;
    QTimer m_refreshTimer;
    QElapsedTimer m_dbSyncTimer;
    QNetworkAccessManager m_nam;
    qint64 m_pendingRefreshId = -1;
    QString m_pendingRefreshFilename;
    int m_pendingRefreshSecondsLeft = 0;

    QString m_secret;
    QString m_sessionFile;
    quint16 m_port = 0;
    bool m_rpcConnected = false;
    bool m_shuttingDown = false;
    bool m_initialReconcilePending = false;
    int m_reconnectAttempts = 0;
    qint64 m_rpcSeq = 0;
    QString m_aria2Error;

    QHash<QString, RpcCallback> m_pendingCalls;
    QList<PendingAddRequest> m_pendingAdds;
    QSet<qint64> m_pendingStartNotifications;
    QSet<QString> m_retiredGids;
};

} // namespace KDownloadManager
