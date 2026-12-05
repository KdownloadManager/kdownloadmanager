// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QObject>
#include <QProcess>
#include <QQmlEngine>
#include <QTimer>
#include <QWebSocket>

#include <functional>

namespace KDownloadManager
{

class DownloadModel;

class Aria2Manager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool rpcConnected READ rpcConnected NOTIFY rpcConnectedChanged)
    Q_PROPERTY(QString aria2Error READ aria2Error NOTIFY aria2ErrorChanged)

public:
    explicit Aria2Manager(QObject *parent = nullptr);
    ~Aria2Manager() override;

    static Aria2Manager *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine);
    static Aria2Manager *instance();

    bool rpcConnected() const;
    QString aria2Error() const;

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
                       qint64 fileSize = -1);

    Q_INVOKABLE void pauseDownload(qint64 id);
    Q_INVOKABLE void resumeDownload(qint64 id);
    Q_INVOKABLE void cancelDownload(qint64 id);
    Q_INVOKABLE void retryDownload(qint64 id);
    Q_INVOKABLE void removeFromList(qint64 id);
    Q_INVOKABLE void deleteFileFromDisk(qint64 id);

    Q_INVOKABLE void pauseAll();
    Q_INVOKABLE void resumeAll();
    Q_INVOKABLE void clearCompleted();

    Q_INVOKABLE void openFile(qint64 id);
    Q_INVOKABLE void showInFolder(qint64 id);
    Q_INVOKABLE void copyUrl(qint64 id);

    static QString sanitizeFilename(const QString &filename);

Q_SIGNALS:
    void rpcConnectedChanged();
    void aria2ErrorChanged();

private Q_SLOTS:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketTextMessageReceived(const QString &message);
    void onSocketError(QAbstractSocket::SocketError error);
    void onProcessError(QProcess::ProcessError error);
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void pollStatus();

private:
    struct PendingAddRequest {
        qint64 itemId = 0;
        QString url;
        QString dir;
        QString filename;
        QString referrer;
        QString userAgent;
        QString cookies;
    };

    using RpcCallback = std::function<void(const QJsonValue &result, const QJsonObject &error)>;

    void connectWebSocket();
    void sendRpcCall(const QString &method, const QJsonArray &params, RpcCallback callback = nullptr);
    void sendAddUriRequest(const PendingAddRequest &req);
    void flushPendingAdds();
    void handleNotification(const QString &method, const QJsonArray &params);
    void applyAria2StatusList(const QJsonArray &entries);
    static QString mapAria2Status(const QString &aria2Status);
    static QString generateSecret(int length);
    static quint16 findFreePort();

    DownloadModel *m_model = nullptr;
    QProcess m_process;
    QWebSocket m_socket;
    QTimer m_pollTimer;
    QTimer m_reconnectTimer;

    QString m_secret;
    QString m_sessionFile;
    quint16 m_port = 0;
    bool m_rpcConnected = false;
    bool m_shuttingDown = false;
    int m_reconnectAttempts = 0;
    qint64 m_rpcSeq = 0;
    QString m_aria2Error;

    QHash<QString, RpcCallback> m_pendingCalls;
    QList<PendingAddRequest> m_pendingAdds;
};

} // namespace KDownloadManager
