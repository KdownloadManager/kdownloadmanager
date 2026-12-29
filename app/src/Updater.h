// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QNetworkAccessManager>
#include <QObject>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

namespace KDownloadManager
{
class Updater : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool available READ available NOTIFY changed)
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    Q_PROPERTY(bool installed READ installed NOTIFY changed)
    Q_PROPERTY(QString latestVersion READ latestVersion NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)

public:
    explicit Updater(QObject *parent = nullptr) : QObject(parent) {}

    bool available() const { return m_available; }
    bool busy() const { return m_busy; }
    bool installed() const { return m_installed; }
    QString latestVersion() const { return m_latest; }
    QString error() const { return m_error; }

    Q_INVOKABLE void check();
    Q_INVOKABLE void install();
    Q_INVOKABLE void restart();

Q_SIGNALS:
    void changed();

private:
    void get(const QUrl &url, void (Updater::*next)(const QByteArray &));
    void onRelease(const QByteArray &data);
    void onSums(const QByteArray &data);
    void onPackage(const QByteArray &data);
    void fail(const QString &message);

    QNetworkAccessManager m_net;
    QUrl m_packageUrl, m_sumsUrl, m_pageUrl;
    QString m_packageName, m_latest, m_error;
    QByteArray m_hash;
    bool m_available = false, m_busy = false, m_installed = false;
};
}
