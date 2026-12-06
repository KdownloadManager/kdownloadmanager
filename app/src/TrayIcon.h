// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QJSEngine>
#include <QQmlEngine>

class KStatusNotifierItem;
class QAction;
class QMenu;
class QWindow;

namespace KDownloadManager
{

class TrayIcon : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool startHidden READ startHidden CONSTANT)

public:
    static TrayIcon *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine);
    static TrayIcon *instance();

    bool startHidden() const;
    void setStartHidden(bool hidden);

    void initialize(QWindow *window);
    void shutdown();
    void showWindow(const QString &xdgActivationToken = QString());
    void hideWindow();
    void toggleWindow(const QString &xdgActivationToken = QString());

    Q_INVOKABLE void requestQuit();

Q_SIGNALS:
    void quitConfirmationRequested();

private:
    explicit TrayIcon(QObject *parent = nullptr);
    ~TrayIcon() override;

    void updateTrayState();

    bool m_startHidden = false;
    QWindow *m_window = nullptr;
    KStatusNotifierItem *m_sni = nullptr;
    QMenu *m_menu = nullptr;
    QAction *m_toggleAction = nullptr;
    QAction *m_pauseAllAction = nullptr;
    QAction *m_resumeAllAction = nullptr;
    QAction *m_quitAction = nullptr;
};

} // namespace KDownloadManager
