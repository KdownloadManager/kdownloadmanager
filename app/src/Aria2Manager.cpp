// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Aria2Manager.h"
#include "Database.h"
#include "DownloadModel.h"
#include "kdownloadmanager.h"

#include <KIO/JobUiDelegateFactory>
#include <KIO/OpenFileManagerWindowJob>
#include <KIO/OpenUrlJob>
#include <KLocalizedString>

#include <QClipboard>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonDocument>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTcpServer>
#include <QUrl>

namespace KDownloadManager
{

namespace
{
constexpr int kVisiblePollIntervalMs = 1000;
constexpr int kHiddenPollIntervalMs = 3000;
constexpr int kReconnectIntervalMs = 150;
constexpr int kMaxReconnectAttempts = 40;
} // namespace

Aria2Manager::Aria2Manager(QObject *parent)
    : QObject(parent)
    , m_model(DownloadModel::instance())
{
    m_pollTimer.setInterval(kVisiblePollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, this, &Aria2Manager::pollStatus);

    m_reconnectTimer.setSingleShot(true);
    m_reconnectTimer.setInterval(kReconnectIntervalMs);
    connect(&m_reconnectTimer, &QTimer::timeout, this, &Aria2Manager::connectWebSocket);

    connect(&m_socket, &QWebSocket::connected, this, &Aria2Manager::onSocketConnected);
    connect(&m_socket, &QWebSocket::disconnected, this, &Aria2Manager::onSocketDisconnected);
    connect(&m_socket, &QWebSocket::textMessageReceived, this, &Aria2Manager::onSocketTextMessageReceived);
    connect(&m_socket, &QWebSocket::errorOccurred, this, &Aria2Manager::onSocketError);

    connect(&m_process, &QProcess::errorOccurred, this, &Aria2Manager::onProcessError);
    connect(&m_process, &QProcess::finished, this, &Aria2Manager::onProcessFinished);

    Settings *settings = Settings::self();
    connect(settings, &Settings::maxConcurrentChanged, this, &Aria2Manager::applyGlobalOptions);
    connect(settings, &Settings::speedLimitKiBpsChanged, this, &Aria2Manager::applyGlobalOptions);
}

Aria2Manager::~Aria2Manager()
{
    shutdown();
}

Aria2Manager *Aria2Manager::create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    auto *inst = instance();
    ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
    return inst;
}

Aria2Manager *Aria2Manager::instance()
{
    static Aria2Manager inst;
    return &inst;
}

bool Aria2Manager::rpcConnected() const
{
    return m_rpcConnected;
}

QString Aria2Manager::aria2Error() const
{
    return m_aria2Error;
}

void Aria2Manager::start()
{
    if (m_process.state() != QProcess::NotRunning) {
        return;
    }

    m_shuttingDown = false;
    m_reconnectAttempts = 0;
    m_initialReconcilePending = true;
    m_dbSyncTimer.start();

    Database *db = Database::instance();
    if (!db->open()) {
        m_aria2Error = i18n("No se pudo abrir la base de datos de descargas");
        Q_EMIT aria2ErrorChanged();
    } else {
        m_model->setInitialItems(db->loadDownloads());
    }

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/kdownloadmanager");
    QDir dir;
    if (!dir.mkpath(dataDir)) {
        m_aria2Error = i18n("No se pudo crear el directorio de datos de KDownloadManager");
        Q_EMIT aria2ErrorChanged();
        return;
    }

    QFile::setPermissions(dataDir,
                          QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    m_sessionFile = dataDir + QStringLiteral("/aria2.session");
    if (!QFile::exists(m_sessionFile)) {
        QFile session(m_sessionFile);
        if (!session.open(QIODevice::WriteOnly)) {
            m_aria2Error = i18n("No se pudo crear el archivo de sesión de aria2");
            Q_EMIT aria2ErrorChanged();
            return;
        }
        session.close();
    }
    QFile::setPermissions(m_sessionFile, QFileDevice::ReadOwner | QFileDevice::WriteOwner);

    m_port = findFreePort();
    if (m_port == 0) {
        m_aria2Error = i18n("No se pudo asignar un puerto local para aria2c");
        Q_EMIT aria2ErrorChanged();
        return;
    }

    m_secret = generateSecret(32);

    const Settings *settings = Settings::self();
    const int maxConcurrent = qBound(1, settings->maxConcurrent(), 10);
    const int connectionsPerServer = qBound(1, settings->connectionsPerServer(), 16);
    const int speedLimitKiBps = qMax(0, settings->speedLimitKiBps());

    QStringList args{
        QStringLiteral("--enable-rpc=true"),
        QStringLiteral("--rpc-listen-port=%1").arg(m_port),
        QStringLiteral("--rpc-secret=%1").arg(m_secret),
        QStringLiteral("--rpc-listen-all=false"),
        QStringLiteral("--continue=true"),
        QStringLiteral("--auto-file-renaming=true"),
        QStringLiteral("--allow-overwrite=false"),
        QStringLiteral("--split=8"),
        QStringLiteral("--max-connection-per-server=%1").arg(connectionsPerServer),
        QStringLiteral("--min-split-size=1M"),
        QStringLiteral("--max-concurrent-downloads=%1").arg(maxConcurrent),
        QStringLiteral("--file-allocation=none"),
        QStringLiteral("--save-session=%1").arg(m_sessionFile),
        QStringLiteral("--input-file=%1").arg(m_sessionFile),
        QStringLiteral("--save-session-interval=30"),
        QStringLiteral("--stop-with-process=%1").arg(QCoreApplication::applicationPid()),
        QStringLiteral("--console-log-level=warn"),
    };
    if (speedLimitKiBps > 0) {
        args.append(QStringLiteral("--max-overall-download-limit=%1K").arg(speedLimitKiBps));
    }

    m_process.setProcessChannelMode(QProcess::ForwardedErrorChannel);
    m_process.start(QStringLiteral("aria2c"), args);
    m_reconnectTimer.start();
}

void Aria2Manager::shutdown()
{
    if (m_shuttingDown) {
        return;
    }
    m_shuttingDown = true;
    m_pollTimer.stop();
    m_reconnectTimer.stop();

    if (m_rpcConnected) {
        sendRpcCall(QStringLiteral("aria2.saveSession"), QJsonArray{QStringLiteral("token:%1").arg(m_secret)});
        m_socket.flush();
    }

    Database *db = Database::instance();
    if (db->isOpen()) {
        const auto items = m_model->allItems();
        for (const DownloadItem &item : items) {
            db->updateDownload(item);
        }
        db->close();
    }

    if (m_socket.state() != QAbstractSocket::UnconnectedState) {
        m_socket.close();
    }

    if (m_process.state() != QProcess::NotRunning) {
        m_process.terminate();
        if (!m_process.waitForFinished(2000)) {
            m_process.kill();
            m_process.waitForFinished(1000);
        }
    }

    if (!m_sessionFile.isEmpty() && QFile::exists(m_sessionFile)) {
        QFile::setPermissions(m_sessionFile, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    }
}

void Aria2Manager::setWindowVisible(bool visible)
{
    m_pollTimer.setInterval(visible ? kVisiblePollIntervalMs : kHiddenPollIntervalMs);
    if (visible && m_rpcConnected) {
        pollStatus();
    }
}

void Aria2Manager::addDownloads(const QStringList &urls, const QString &dir, const QString &filename)
{
    QStringList validUrls;
    for (const QString &raw : urls) {
        const QString trimmed = raw.trimmed();
        if (trimmed.isEmpty()) {
            continue;
        }
        const QUrl parsed(trimmed);
        if (parsed.isValid() && !parsed.host().isEmpty()
            && (parsed.scheme() == QStringLiteral("http") || parsed.scheme() == QStringLiteral("https"))) {
            validUrls.append(trimmed);
        }
    }

    const QString effectiveDir = dir.trimmed().isEmpty() ? m_model->defaultDownloadDir() : dir.trimmed();
    const QString singleName = (validUrls.size() == 1) ? sanitizeFilename(filename) : QString();

    for (const QString &url : validUrls) {
        addDownload(url, effectiveDir, singleName);
    }
}

qint64 Aria2Manager::addDownload(const QString &url,
                                 const QString &dir,
                                 const QString &filename,
                                 const QString &referrer,
                                 const QString &userAgent,
                                 const QString &cookies,
                                 const QString &mime,
                                 qint64 fileSize,
                                 const QString &finalUrl)
{
    const QString effectiveUrl = !finalUrl.trimmed().isEmpty() ? finalUrl.trimmed() : url.trimmed();
    const QUrl parsed(effectiveUrl);
    if (!parsed.isValid() || parsed.host().isEmpty()
        || (parsed.scheme() != QStringLiteral("http") && parsed.scheme() != QStringLiteral("https"))) {
        return -1;
    }

    const QString targetDir = dir.trimmed().isEmpty() ? m_model->defaultDownloadDir() : dir.trimmed();
    const QString workDir = stagingDirFor(targetDir);
    QDir().mkpath(workDir);

    const QString cleanName = sanitizeFilename(filename);
    const QString displayName = cleanName.isEmpty()
        ? (parsed.fileName().isEmpty() ? parsed.host() : parsed.fileName())
        : cleanName;

    DownloadItem item;
    item.url = url.trimmed().isEmpty() ? parsed.toString() : url.trimmed();
    item.finalUrl = !finalUrl.trimmed().isEmpty() ? parsed.toString() : QString();
    item.referrer = referrer;
    item.userAgent = userAgent;
    item.filename = displayName;
    item.dir = workDir;
    item.mime = mime;
    item.totalBytes = fileSize > 0 ? fileSize : 0;
    item.status = QStringLiteral("queued");
    item.addedAt = QDateTime::currentSecsSinceEpoch();

    Database *db = Database::instance();
    if (db->isOpen()) {
        const qint64 dbId = db->insertDownload(item);
        item.id = (dbId > 0) ? dbId : m_model->nextId();
    } else {
        item.id = m_model->nextId();
    }

    m_model->addOrUpdateItem(item);
    m_pendingStartNotifications.insert(item.id);

    PendingAddRequest req;
    req.itemId = item.id;
    req.url = parsed.toString();
    req.dir = workDir;
    req.filename = cleanName;
    req.referrer = referrer;
    req.userAgent = userAgent;
    req.cookies = cookies;

    if (m_rpcConnected) {
        sendAddUriRequest(req);
    } else {
        m_pendingAdds.append(req);
    }

    return item.id;
}

void Aria2Manager::pauseDownload(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt || itemOpt->gid.isEmpty()) {
        return;
    }
    sendRpcCall(QStringLiteral("aria2.pause"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret), itemOpt->gid},
                [this, id](const QJsonValue &, const QJsonObject &error) {
                    if (error.isEmpty()) {
                        m_model->updateById(id, [](DownloadItem &item) {
                            item.status = QStringLiteral("paused");
                            item.speed = 0;
                        });
                        persistItem(id);
                        pollStatus();
                    }
                });
}

void Aria2Manager::resumeDownload(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt || itemOpt->gid.isEmpty()) {
        return;
    }
    sendRpcCall(QStringLiteral("aria2.unpause"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret), itemOpt->gid},
                [this, id](const QJsonValue &, const QJsonObject &error) {
                    if (error.isEmpty()) {
                        m_model->updateById(id, [](DownloadItem &item) {
                            item.status = QStringLiteral("queued");
                        });
                        persistItem(id);
                        pollStatus();
                    }
                });
}

void Aria2Manager::cancelDownload(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }

    const QString gid = itemOpt->gid;
    const QString itemDir = itemOpt->dir;
    const QString itemFilename = itemOpt->filename;
    m_pendingStartNotifications.remove(id);
    m_model->removeById(id);
    Database::instance()->markRemoved(id);

    if (!gid.isEmpty() && m_rpcConnected) {
        sendRpcCall(QStringLiteral("aria2.forceRemove"),
                    QJsonArray{QStringLiteral("token:%1").arg(m_secret), gid},
                    [this, gid, itemDir, itemFilename](const QJsonValue &, const QJsonObject &) {
                        cleanupPartialFiles(itemDir, itemFilename);
                        sendRpcCall(QStringLiteral("aria2.removeDownloadResult"),
                                    QJsonArray{QStringLiteral("token:%1").arg(m_secret), gid});
                    });
    } else {
        cleanupPartialFiles(itemDir, itemFilename);
    }
}

void Aria2Manager::retryDownload(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }

    const QString oldGid = itemOpt->gid;
    if (!oldGid.isEmpty() && m_rpcConnected) {
        sendRpcCall(QStringLiteral("aria2.removeDownloadResult"),
                    QJsonArray{QStringLiteral("token:%1").arg(m_secret), oldGid});
    }

    const QString workDir = stagingDirFor(itemOpt->dir.isEmpty() ? m_model->defaultDownloadDir() : itemOpt->dir);
    QDir().mkpath(workDir);

    m_model->updateById(id, [&workDir](DownloadItem &item) {
        item.gid.clear();
        item.dir = workDir;
        item.status = QStringLiteral("queued");
        item.errorCode.clear();
        item.errorMessage.clear();
        item.speed = 0;
    });
    persistItem(id);

    PendingAddRequest req;
    req.itemId = itemOpt->id;
    req.url = !itemOpt->finalUrl.isEmpty() ? itemOpt->finalUrl : itemOpt->url;
    req.dir = workDir;
    req.filename = sanitizeFilename(itemOpt->filename);
    req.referrer = itemOpt->referrer;
    req.userAgent = itemOpt->userAgent;

    if (m_rpcConnected) {
        sendAddUriRequest(req);
    } else {
        m_pendingAdds.append(req);
    }
}

void Aria2Manager::removeFromList(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }
    const QString gid = itemOpt->gid;
    m_model->removeById(id);
    Database::instance()->markRemoved(id);

    if (!gid.isEmpty() && m_rpcConnected) {
        sendRpcCall(QStringLiteral("aria2.removeDownloadResult"),
                    QJsonArray{QStringLiteral("token:%1").arg(m_secret), gid});
    }
}

void Aria2Manager::deleteFileFromDisk(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }
    const QString path = itemOpt->filePath();
    cancelDownload(id);

    if (!path.isEmpty()) {
        QFile::remove(path);
        QFile::remove(path + QStringLiteral(".aria2"));
    }
}

void Aria2Manager::pauseAll()
{
    if (!m_rpcConnected) {
        return;
    }
    sendRpcCall(QStringLiteral("aria2.pauseAll"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret)},
                [this](const QJsonValue &, const QJsonObject &) {
                    pollStatus();
                });
}

void Aria2Manager::resumeAll()
{
    if (!m_rpcConnected) {
        return;
    }
    sendRpcCall(QStringLiteral("aria2.unpauseAll"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret)},
                [this](const QJsonValue &, const QJsonObject &) {
                    pollStatus();
                });
}

void Aria2Manager::pauseAllAndQuit()
{
    if (!m_rpcConnected) {
        QCoreApplication::quit();
        return;
    }

    auto *safetyTimer = new QTimer(this);
    safetyTimer->setSingleShot(true);
    safetyTimer->setInterval(1500);
    connect(safetyTimer, &QTimer::timeout, qApp, &QCoreApplication::quit);
    safetyTimer->start();

    sendRpcCall(QStringLiteral("aria2.pauseAll"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret)},
                [this, safetyTimer](const QJsonValue &, const QJsonObject &) {
                    const auto items = m_model->allItems();
                    for (const DownloadItem &item : items) {
                        if (item.status == QStringLiteral("active") || item.status == QStringLiteral("queued")) {
                            m_model->updateById(item.id, [](DownloadItem &entry) {
                                entry.status = QStringLiteral("paused");
                                entry.speed = 0;
                            });
                            persistItem(item.id);
                        }
                    }
                    sendRpcCall(QStringLiteral("aria2.saveSession"),
                                QJsonArray{QStringLiteral("token:%1").arg(m_secret)},
                                [safetyTimer](const QJsonValue &, const QJsonObject &) {
                                    safetyTimer->stop();
                                    safetyTimer->deleteLater();
                                    QCoreApplication::quit();
                                });
                });
}

void Aria2Manager::clearCompleted()
{
    m_model->clearByStatus(QStringLiteral("completed"));
    Database::instance()->markCompletedRemoved();
    if (m_rpcConnected) {
        sendRpcCall(QStringLiteral("aria2.purgeDownloadResult"),
                    QJsonArray{QStringLiteral("token:%1").arg(m_secret)});
    }
}

void Aria2Manager::openFile(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }
    const QString path = itemOpt->filePath();
    if (path.isEmpty() || !QFileInfo::exists(path)) {
        return;
    }
    auto *job = new KIO::OpenUrlJob(QUrl::fromLocalFile(path), this);
    job->setUiDelegate(KIO::createDefaultJobUiDelegate(KJobUiDelegate::AutoHandlingDisabled, nullptr));
    job->start();
}

void Aria2Manager::showInFolder(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }
    const QString path = itemOpt->filePath();
    if (!path.isEmpty() && QFileInfo::exists(path)) {
        KIO::highlightInFileManager({QUrl::fromLocalFile(path)});
        return;
    }
    if (!itemOpt->dir.isEmpty() && QFileInfo::exists(itemOpt->dir)) {
        auto *job = new KIO::OpenUrlJob(QUrl::fromLocalFile(itemOpt->dir), this);
        job->setUiDelegate(KIO::createDefaultJobUiDelegate(KJobUiDelegate::AutoHandlingDisabled, nullptr));
        job->start();
    }
}

void Aria2Manager::copyUrl(qint64 id)
{
    const auto itemOpt = m_model->findById(id);
    if (!itemOpt) {
        return;
    }
    if (QClipboard *clipboard = QGuiApplication::clipboard()) {
        clipboard->setText(itemOpt->url);
    }
}

QString Aria2Manager::sanitizeFilename(const QString &filename)
{
    QString clean = filename.trimmed();
    clean.replace(QLatin1Char('/'), QLatin1Char('_'));
    clean.replace(QLatin1Char('\\'), QLatin1Char('_'));
    clean.remove(QRegularExpression(QStringLiteral("[\\x00-\\x1f\\x7f]")));
    while (clean.contains(QStringLiteral(".."))) {
        clean.replace(QStringLiteral(".."), QStringLiteral("."));
    }
    while (clean.startsWith(QLatin1Char('.'))) {
        clean.remove(0, 1);
    }
    clean = clean.trimmed();
    if (clean == QStringLiteral(".") || clean == QStringLiteral("..")) {
        return {};
    }
    return clean;
}

void Aria2Manager::connectWebSocket()
{
    if (m_shuttingDown || m_port == 0) {
        return;
    }
    if (m_socket.state() == QAbstractSocket::ConnectedState
        || m_socket.state() == QAbstractSocket::ConnectingState) {
        return;
    }
    const QUrl url(QStringLiteral("ws://127.0.0.1:%1/jsonrpc").arg(m_port));
    m_socket.open(url);
}

void Aria2Manager::onSocketConnected()
{
    m_reconnectAttempts = 0;
    m_rpcConnected = true;
    if (!m_aria2Error.isEmpty()) {
        m_aria2Error.clear();
        Q_EMIT aria2ErrorChanged();
    }
    Q_EMIT rpcConnectedChanged();

    flushPendingAdds();
    pollStatus();
    m_pollTimer.start();
}

void Aria2Manager::onSocketDisconnected()
{
    const bool wasConnected = m_rpcConnected;
    m_rpcConnected = false;
    m_pollTimer.stop();
    if (wasConnected) {
        Q_EMIT rpcConnectedChanged();
    }
    if (!m_shuttingDown && m_process.state() != QProcess::NotRunning && m_reconnectAttempts < kMaxReconnectAttempts) {
        ++m_reconnectAttempts;
        m_reconnectTimer.start();
    }
}

void Aria2Manager::onSocketError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    if (!m_shuttingDown && !m_rpcConnected && m_process.state() != QProcess::NotRunning) {
        if (m_reconnectAttempts < kMaxReconnectAttempts) {
            ++m_reconnectAttempts;
            m_reconnectTimer.start();
        } else {
            m_aria2Error = i18n("No se pudo conectar al servicio RPC de aria2c");
            Q_EMIT aria2ErrorChanged();
        }
    }
}

void Aria2Manager::onProcessError(QProcess::ProcessError error)
{
    if (m_shuttingDown) {
        return;
    }
    if (error == QProcess::FailedToStart) {
        m_aria2Error = i18n("No se encontró o no se pudo iniciar aria2c");
    } else {
        m_aria2Error = i18n("Error en el proceso aria2c: %1", m_process.errorString());
    }
    Q_EMIT aria2ErrorChanged();
}

void Aria2Manager::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitCode)
    if (m_shuttingDown) {
        return;
    }
    if (exitStatus == QProcess::CrashExit) {
        m_aria2Error = i18n("El proceso aria2c finalizó de forma inesperada");
        Q_EMIT aria2ErrorChanged();
    }
}

void Aria2Manager::sendRpcCall(const QString &method, const QJsonArray &params, RpcCallback callback)
{
    if (!m_rpcConnected) {
        if (callback) {
            QJsonObject err;
            err.insert(QStringLiteral("message"), i18n("Sin conexión RPC con aria2"));
            callback(QJsonValue(), err);
        }
        return;
    }

    const QString id = QString::number(++m_rpcSeq);
    if (callback) {
        m_pendingCalls.insert(id, std::move(callback));
    }

    QJsonObject req;
    req.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
    req.insert(QStringLiteral("id"), id);
    req.insert(QStringLiteral("method"), method);
    req.insert(QStringLiteral("params"), params);

    m_socket.sendTextMessage(QString::fromUtf8(QJsonDocument(req).toJson(QJsonDocument::Compact)));
}

void Aria2Manager::sendAddUriRequest(const PendingAddRequest &req)
{
    QJsonObject options;
    options.insert(QStringLiteral("dir"), req.dir);
    options.insert(QStringLiteral("max-connection-per-server"),
                   QString::number(qBound(1, Settings::self()->connectionsPerServer(), 16)));
    if (!req.filename.isEmpty()) {
        options.insert(QStringLiteral("out"), req.filename);
    }
    if (!req.referrer.isEmpty()) {
        options.insert(QStringLiteral("referer"), req.referrer);
    }
    if (!req.userAgent.isEmpty()) {
        options.insert(QStringLiteral("user-agent"), req.userAgent);
    }
    if (!req.cookies.isEmpty()) {
        options.insert(QStringLiteral("header"), QJsonArray{QStringLiteral("Cookie: %1").arg(req.cookies)});
    }
    if (req.startPaused) {
        options.insert(QStringLiteral("pause"), QStringLiteral("true"));
    }

    const QJsonArray params{
        QStringLiteral("token:%1").arg(m_secret),
        QJsonArray{req.url},
        options,
    };

    const qint64 itemId = req.itemId;
    sendRpcCall(QStringLiteral("aria2.addUri"), params, [this, itemId](const QJsonValue &result, const QJsonObject &error) {
        if (!error.isEmpty()) {
            m_pendingStartNotifications.remove(itemId);
            const QString msg = error.value(QStringLiteral("message")).toString();
            m_model->updateById(itemId, [&msg](DownloadItem &item) {
                item.status = QStringLiteral("error");
                item.errorMessage = msg;
            });
            persistItem(itemId);
            Q_EMIT downloadFailed(itemId);
            return;
        }
        const QString gid = result.toString();
        m_model->updateById(itemId, [&gid](DownloadItem &item) {
            item.gid = gid;
        });
        persistItem(itemId);
        if (m_pendingStartNotifications.remove(itemId)) {
            Q_EMIT downloadStarted(itemId);
        }
        pollStatus();
    });
}

void Aria2Manager::flushPendingAdds()
{
    const QList<PendingAddRequest> pending = std::move(m_pendingAdds);
    m_pendingAdds.clear();
    for (const PendingAddRequest &req : pending) {
        sendAddUriRequest(req);
    }
}

void Aria2Manager::onSocketTextMessageReceived(const QString &message)
{
    const QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject()) {
        return;
    }

    const QJsonObject obj = doc.object();
    if (!obj.contains(QStringLiteral("id")) && obj.contains(QStringLiteral("method"))) {
        handleNotification(obj.value(QStringLiteral("method")).toString(),
                           obj.value(QStringLiteral("params")).toArray());
        return;
    }

    const QString id = obj.value(QStringLiteral("id")).toString();
    auto it = m_pendingCalls.find(id);
    if (it == m_pendingCalls.end()) {
        return;
    }
    RpcCallback cb = std::move(it.value());
    m_pendingCalls.erase(it);

    cb(obj.value(QStringLiteral("result")), obj.value(QStringLiteral("error")).toObject());
}

void Aria2Manager::handleNotification(const QString &method, const QJsonArray &params)
{
    if (params.isEmpty()) {
        return;
    }
    const QString gid = params.first().toObject().value(QStringLiteral("gid")).toString();
    if (gid.isEmpty()) {
        return;
    }

    bool emitCompleted = false;
    qint64 completedId = -1;

    if (method == QStringLiteral("aria2.onDownloadStart")) {
        m_model->updateByGid(gid, [](DownloadItem &item) {
            item.status = QStringLiteral("active");
        });
    } else if (method == QStringLiteral("aria2.onDownloadPause")) {
        m_model->updateByGid(gid, [](DownloadItem &item) {
            item.status = QStringLiteral("paused");
            item.speed = 0;
        });
    } else if (method == QStringLiteral("aria2.onDownloadStop")) {
        m_model->updateByGid(gid, [](DownloadItem &item) {
            item.status = QStringLiteral("removed");
            item.speed = 0;
        });
    } else if (method == QStringLiteral("aria2.onDownloadComplete")) {
        m_model->updateByGid(gid, [&emitCompleted, &completedId](DownloadItem &item) {
            if (item.status != QStringLiteral("completed")) {
                emitCompleted = true;
                completedId = item.id;
            }
            item.status = QStringLiteral("completed");
            item.speed = 0;
            if (item.finishedAt == 0) {
                item.finishedAt = QDateTime::currentSecsSinceEpoch();
            }
            finalizeCompletedItem(item);
        });
    } else if (method == QStringLiteral("aria2.onDownloadError")) {
        // Wait for pollStatus() so errorCode and errorMessage are populated before notifying.
    }

    if (const auto itemOpt = m_model->findByGid(gid)) {
        persistItem(itemOpt->id);
    }

    if (emitCompleted && completedId > 0) {
        Q_EMIT downloadCompleted(completedId);
    }

    pollStatus();
}

void Aria2Manager::pollStatus()
{
    if (!m_rpcConnected) {
        return;
    }

    const QJsonArray keys{
        QStringLiteral("gid"),
        QStringLiteral("status"),
        QStringLiteral("totalLength"),
        QStringLiteral("completedLength"),
        QStringLiteral("downloadSpeed"),
        QStringLiteral("dir"),
        QStringLiteral("files"),
        QStringLiteral("errorCode"),
        QStringLiteral("errorMessage"),
    };

    const QString token = QStringLiteral("token:%1").arg(m_secret);
    const QJsonArray calls{
        QJsonObject{
            {QStringLiteral("methodName"), QStringLiteral("aria2.tellActive")},
            {QStringLiteral("params"), QJsonArray{token, keys}},
        },
        QJsonObject{
            {QStringLiteral("methodName"), QStringLiteral("aria2.tellWaiting")},
            {QStringLiteral("params"), QJsonArray{token, 0, 100, keys}},
        },
        QJsonObject{
            {QStringLiteral("methodName"), QStringLiteral("aria2.tellStopped")},
            {QStringLiteral("params"), QJsonArray{token, 0, 100, keys}},
        },
    };

    sendRpcCall(QStringLiteral("system.multicall"),
                QJsonArray{calls},
                [this](const QJsonValue &result, const QJsonObject &error) {
                    if (!error.isEmpty() || !result.isArray()) {
                        return;
                    }
                    QSet<QString> seenGids;
                    const QJsonArray results = result.toArray();
                    for (const QJsonValue &callResult : results) {
                        if (!callResult.isArray()) {
                            continue;
                        }
                        const QJsonArray inner = callResult.toArray();
                        if (!inner.isEmpty() && inner.first().isArray()) {
                            applyAria2StatusList(inner.first().toArray(), &seenGids);
                        }
                    }

                    if (m_initialReconcilePending) {
                        m_initialReconcilePending = false;
                        reconcileSessionAfterStartup(seenGids);
                    }

                    if (m_dbSyncTimer.elapsed() >= 5000) {
                        m_dbSyncTimer.restart();
                        Database *db = Database::instance();
                        if (db->isOpen()) {
                            const auto activeItems = m_model->itemsByStatus(QStringLiteral("active"));
                            for (const DownloadItem &item : activeItems) {
                                db->updateDownload(item);
                            }
                        }
                    }
                });
}

void Aria2Manager::applyAria2StatusList(const QJsonArray &entries, QSet<QString> *seenGids)
{
    for (const QJsonValue &val : entries) {
        if (!val.isObject()) {
            continue;
        }
        const QJsonObject obj = val.toObject();
        const QString gid = obj.value(QStringLiteral("gid")).toString();
        if (gid.isEmpty()) {
            continue;
        }
        if (seenGids) {
            seenGids->insert(gid);
        }

        const QString mappedStatus = mapAria2Status(obj.value(QStringLiteral("status")).toString());
        const qint64 totalBytes = obj.value(QStringLiteral("totalLength")).toString().toLongLong();
        const qint64 completedBytes = obj.value(QStringLiteral("completedLength")).toString().toLongLong();
        const qint64 speed = obj.value(QStringLiteral("downloadSpeed")).toString().toLongLong();
        const QString dir = obj.value(QStringLiteral("dir")).toString();
        const QString errorCode = obj.value(QStringLiteral("errorCode")).toString();
        const QString errorMessage = obj.value(QStringLiteral("errorMessage")).toString();

        QString filename;
        QString uri;
        const QJsonArray files = obj.value(QStringLiteral("files")).toArray();
        if (!files.isEmpty()) {
            const QJsonObject firstFile = files.first().toObject();
            const QString filePath = firstFile.value(QStringLiteral("path")).toString();
            if (!filePath.isEmpty()) {
                filename = QFileInfo(filePath).fileName();
            }
            const QJsonArray uris = firstFile.value(QStringLiteral("uris")).toArray();
            if (!uris.isEmpty()) {
                uri = uris.first().toObject().value(QStringLiteral("uri")).toString();
            }
        }

        bool significantChange = false;
        bool transitionedToCompleted = false;
        bool transitionedToError = false;
        qint64 updatedId = -1;
        const bool updated = m_model->updateByGid(gid, [&](DownloadItem &item) {
            updatedId = item.id;
            const QString previousStatus = item.status;
            const bool alreadyFinalized = (previousStatus == QStringLiteral("completed")
                && QFileInfo(item.dir).fileName() != QStringLiteral(".kdownloadmanager"));

            if (previousStatus != mappedStatus
                || (!alreadyFinalized && !filename.isEmpty() && item.filename != filename)
                || item.errorMessage != errorMessage) {
                significantChange = true;
            }
            if (previousStatus != QStringLiteral("completed") && mappedStatus == QStringLiteral("completed")) {
                transitionedToCompleted = true;
            }
            if (previousStatus != QStringLiteral("error") && mappedStatus == QStringLiteral("error")) {
                transitionedToError = true;
            }
            item.status = mappedStatus;
            if (totalBytes > 0) {
                item.totalBytes = totalBytes;
            }
            if (completedBytes > 0 || (totalBytes > 0 && mappedStatus == QStringLiteral("active"))) {
                item.completedBytes = completedBytes;
            }
            item.speed = (mappedStatus == QStringLiteral("active")) ? speed : 0;
            if (!alreadyFinalized) {
                if (!dir.isEmpty()) {
                    item.dir = dir;
                }
                if (!filename.isEmpty()) {
                    item.filename = filename;
                }
            }
            item.errorCode = errorCode;
            item.errorMessage = errorMessage;
            if (mappedStatus == QStringLiteral("completed")) {
                if (item.finishedAt == 0) {
                    item.finishedAt = QDateTime::currentSecsSinceEpoch();
                    significantChange = true;
                }
                const QString prevDir = item.dir;
                finalizeCompletedItem(item);
                if (item.dir != prevDir) {
                    significantChange = true;
                }
            }
        });

        if (updated && significantChange && updatedId > 0) {
            persistItem(updatedId);
        }

        if (updated && !m_initialReconcilePending && updatedId > 0) {
            if (transitionedToCompleted) {
                Q_EMIT downloadCompleted(updatedId);
            } else if (transitionedToError) {
                Q_EMIT downloadFailed(updatedId);
            }
        }

        if (!updated && mappedStatus != QStringLiteral("removed")) {
            DownloadItem adopted;
            adopted.gid = gid;
            adopted.url = uri;
            adopted.filename = filename.isEmpty() ? QUrl(uri).fileName() : filename;
            adopted.dir = dir;
            adopted.totalBytes = totalBytes;
            adopted.completedBytes = completedBytes;
            adopted.speed = (mappedStatus == QStringLiteral("active")) ? speed : 0;
            adopted.status = mappedStatus;
            adopted.errorCode = errorCode;
            adopted.errorMessage = errorMessage;
            adopted.addedAt = QDateTime::currentSecsSinceEpoch();
            if (mappedStatus == QStringLiteral("completed")) {
                adopted.finishedAt = adopted.addedAt;
            }
            Database *db = Database::instance();
            if (db->isOpen()) {
                const qint64 dbId = db->insertDownload(adopted);
                adopted.id = (dbId > 0) ? dbId : m_model->nextId();
            } else {
                adopted.id = m_model->nextId();
            }
            m_model->addOrUpdateItem(adopted);
        }
    }
}

void Aria2Manager::applyGlobalOptions()
{
    if (!m_rpcConnected) {
        return;
    }

    const Settings *settings = Settings::self();
    const int maxConcurrent = qBound(1, settings->maxConcurrent(), 10);
    const int speedLimitKiBps = qMax(0, settings->speedLimitKiBps());

    QJsonObject options;
    options.insert(QStringLiteral("max-concurrent-downloads"), QString::number(maxConcurrent));
    options.insert(QStringLiteral("max-overall-download-limit"),
                   speedLimitKiBps > 0 ? QStringLiteral("%1K").arg(speedLimitKiBps) : QStringLiteral("0"));

    sendRpcCall(QStringLiteral("aria2.changeGlobalOption"),
                QJsonArray{QStringLiteral("token:%1").arg(m_secret), options});
}

void Aria2Manager::reconcileSessionAfterStartup(const QSet<QString> &seenGids)
{
    const auto items = m_model->allItems();
    for (const DownloadItem &item : items) {
        if (item.status != QStringLiteral("active")
            && item.status != QStringLiteral("queued")
            && item.status != QStringLiteral("paused")) {
            continue;
        }
        if (!item.gid.isEmpty() && seenGids.contains(item.gid)) {
            continue;
        }
        if (item.url.isEmpty()) {
            continue;
        }

        PendingAddRequest req;
        req.itemId = item.id;
        req.url = !item.finalUrl.isEmpty() ? item.finalUrl : item.url;
        req.dir = item.dir.isEmpty() ? stagingDirFor(m_model->defaultDownloadDir()) : item.dir;
        QDir().mkpath(req.dir);
        req.filename = sanitizeFilename(item.filename);
        req.referrer = item.referrer;
        req.userAgent = item.userAgent;
        req.startPaused = (item.status == QStringLiteral("paused"));
        sendAddUriRequest(req);
    }
}

QString Aria2Manager::stagingDirFor(const QString &targetDir)
{
    const QString clean = QDir::cleanPath(targetDir);
    if (QFileInfo(clean).fileName() == QStringLiteral(".kdownloadmanager")) {
        return clean;
    }
    return QDir(clean).filePath(QStringLiteral(".kdownloadmanager"));
}

void Aria2Manager::finalizeCompletedItem(DownloadItem &item)
{
    if (QFileInfo(item.dir).fileName() != QStringLiteral(".kdownloadmanager")) {
        return;
    }

    const QString stagingDir = item.dir;
    const QString targetDir = QFileInfo(stagingDir).path();
    const QString srcPath = item.filePath();
    if (srcPath.isEmpty() || !QFileInfo::exists(srcPath)) {
        return;
    }

    QDir().mkpath(targetDir);

    const QFileInfo srcInfo(srcPath);
    const QString baseName = srcInfo.completeBaseName();
    const QString suffix = srcInfo.suffix();
    QString destName = srcInfo.fileName();
    QString destPath = QDir(targetDir).filePath(destName);

    int counter = 1;
    while (QFileInfo::exists(destPath)) {
        destName = suffix.isEmpty()
            ? QStringLiteral("%1 (%2)").arg(baseName).arg(counter)
            : QStringLiteral("%1 (%2).%3").arg(baseName).arg(counter).arg(suffix);
        destPath = QDir(targetDir).filePath(destName);
        ++counter;
    }

    if (QFile::rename(srcPath, destPath)) {
        QFile::remove(srcPath + QStringLiteral(".aria2"));
        item.dir = targetDir;
        item.filename = destName;
        QDir().rmdir(stagingDir);
    }
}

void Aria2Manager::cleanupPartialFiles(const QString &dir, const QString &filename)
{
    if (dir.isEmpty() || filename.isEmpty()) {
        return;
    }
    const QString path = QDir(dir).filePath(filename);
    QFile::remove(path);
    QFile::remove(path + QStringLiteral(".aria2"));

    if (QFileInfo(dir).fileName() == QStringLiteral(".kdownloadmanager")) {
        QDir().rmdir(dir);
    }
}

void Aria2Manager::persistItem(qint64 id)
{
    Database *db = Database::instance();
    if (!db->isOpen()) {
        return;
    }
    if (const auto itemOpt = m_model->findById(id)) {
        db->updateDownload(*itemOpt);
    }
}

QString Aria2Manager::mapAria2Status(const QString &aria2Status)
{
    if (aria2Status == QStringLiteral("waiting")) {
        return QStringLiteral("queued");
    }
    if (aria2Status == QStringLiteral("complete")) {
        return QStringLiteral("completed");
    }
    if (aria2Status == QStringLiteral("active")
        || aria2Status == QStringLiteral("paused")
        || aria2Status == QStringLiteral("error")
        || aria2Status == QStringLiteral("removed")) {
        return aria2Status;
    }
    return QStringLiteral("queued");
}

QString Aria2Manager::generateSecret(int length)
{
    static constexpr char kChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    constexpr int kCharCount = sizeof(kChars) - 1;
    QString out;
    out.reserve(length);
    for (int i = 0; i < length; ++i) {
        out.append(QLatin1Char(kChars[QRandomGenerator::global()->bounded(kCharCount)]));
    }
    return out;
}

quint16 Aria2Manager::findFreePort()
{
    QTcpServer server;
    if (!server.listen(QHostAddress::LocalHost, 0)) {
        return 0;
    }
    const quint16 port = server.serverPort();
    server.close();
    return port;
}

} // namespace KDownloadManager
