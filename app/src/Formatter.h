// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <KFormat>

#include <QObject>
#include <QJSEngine>
#include <QQmlEngine>

namespace KDownloadManager
{

class Formatter : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static Formatter *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine);
    static Formatter *instance();

    Q_INVOKABLE QString formatBytes(qint64 bytes) const;
    Q_INVOKABLE QString formatSpeed(qint64 bytesPerSecond) const;
    Q_INVOKABLE QString formatDuration(qint64 seconds) const;

private:
    explicit Formatter(QObject *parent = nullptr);
    KFormat m_format;
};

} // namespace KDownloadManager
