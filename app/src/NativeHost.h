// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QObject>

class QSocketNotifier;

namespace KDownloadManager
{

class NativeHost : public QObject
{
    Q_OBJECT

public:
    explicit NativeHost(QObject *parent = nullptr);
    ~NativeHost() override = default;

    void start();

    static QJsonObject buildPongMessage(const QString &version,
                                        bool appRunning,
                                        qint64 pendingRefreshId = -1,
                                        const QString &pendingRefreshFilename = QString());

private Q_SLOTS:
    void onStdinActivated();

private:
    void processBuffer();
    void handleMessage(const QJsonObject &message);
    void handlePing();
    void handleAdd(const QJsonObject &message);
    void sendError(const QString &reqId, const QString &code, const QString &message);
    void writeMessage(const QJsonObject &message);
    void checkExit();

    QSocketNotifier *m_notifier = nullptr;
    QByteArray m_buffer;
    bool m_eof = false;
    int m_inFlightRequests = 0;
};

} // namespace KDownloadManager
