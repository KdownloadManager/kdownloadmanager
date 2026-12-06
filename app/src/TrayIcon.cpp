// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "TrayIcon.h"
#include "Aria2Manager.h"
#include "DownloadModel.h"
#include "Formatter.h"

#include <KLocalizedString>
#include <KStatusNotifierItem>
#include <KWindowSystem>

#include <QAction>
#include <QCoreApplication>
#include <QMenu>
#include <QWindow>

namespace KDownloadManager
{

TrayIcon::TrayIcon(QObject *parent)
    : QObject(parent)
{
}

TrayIcon::~TrayIcon()
{
    shutdown();
}

void TrayIcon::shutdown()
{
    if (m_sni) {
        delete m_sni;
        m_sni = nullptr;
        // KStatusNotifierItem owns m_menu and deletes it on destruction.
        m_menu = nullptr;
        m_toggleAction = nullptr;
        m_pauseAllAction = nullptr;
        m_resumeAllAction = nullptr;
        m_quitAction = nullptr;
    }
    m_window = nullptr;
}

TrayIcon *TrayIcon::create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    auto *inst = instance();
    ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
    return inst;
}

TrayIcon *TrayIcon::instance()
{
    static TrayIcon inst;
    return &inst;
}

bool TrayIcon::startHidden() const
{
    return m_startHidden;
}

void TrayIcon::setStartHidden(bool hidden)
{
    m_startHidden = hidden;
}

void TrayIcon::initialize(QWindow *window)
{
    m_window = window;

    if (m_sni) {
        return;
    }

    m_sni = new KStatusNotifierItem(QStringLiteral("kdownloadmanager"), this);
    m_sni->setCategory(KStatusNotifierItem::ApplicationStatus);
    m_sni->setStatus(KStatusNotifierItem::Active);
    m_sni->setIconByName(QStringLiteral("io.github.kdownloadmanager.KDownloadManager-symbolic"));
    m_sni->setTitle(i18n("KDownloadManager"));
    m_sni->setStandardActionsEnabled(false);

    m_menu = new QMenu();
    m_toggleAction = m_menu->addAction(QIcon::fromTheme(QStringLiteral("view-restore")), i18n("Mostrar/Ocultar"));
    m_pauseAllAction = m_menu->addAction(QIcon::fromTheme(QStringLiteral("media-playback-pause")), i18n("Pausar todo"));
    m_resumeAllAction = m_menu->addAction(QIcon::fromTheme(QStringLiteral("media-playback-start")), i18n("Reanudar todo"));
    m_menu->addSeparator();
    m_quitAction = m_menu->addAction(QIcon::fromTheme(QStringLiteral("application-exit")), i18n("Salir"));

    connect(m_toggleAction, &QAction::triggered, this, [this]() {
        toggleWindow(m_sni->providedToken());
    });
    connect(m_pauseAllAction, &QAction::triggered, Aria2Manager::instance(), &Aria2Manager::pauseAll);
    connect(m_resumeAllAction, &QAction::triggered, Aria2Manager::instance(), &Aria2Manager::resumeAll);
    connect(m_quitAction, &QAction::triggered, this, &TrayIcon::requestQuit);

    m_sni->setContextMenu(m_menu);

    connect(m_sni, &KStatusNotifierItem::activateRequested, this, [this](bool, const QPoint &) {
        toggleWindow(m_sni->providedToken());
    });

    connect(DownloadModel::instance(), &DownloadModel::countsChanged, this, &TrayIcon::updateTrayState);
    updateTrayState();
}

void TrayIcon::showWindow(const QString &xdgActivationToken)
{
    if (!m_window) {
        return;
    }
    if (!xdgActivationToken.isEmpty()) {
        KWindowSystem::setCurrentXdgActivationToken(xdgActivationToken);
    }
    if (m_window->visibility() == QWindow::Minimized) {
        m_window->showNormal();
    } else {
        m_window->show();
    }
    m_window->raise();
    m_window->requestActivate();
    KWindowSystem::activateWindow(m_window);
}

void TrayIcon::hideWindow()
{
    if (!m_window) {
        return;
    }
    m_window->hide();
}

void TrayIcon::toggleWindow(const QString &xdgActivationToken)
{
    if (!m_window) {
        return;
    }
    const bool isShown = m_window->isVisible()
        && m_window->visibility() != QWindow::Minimized
        && m_window->visibility() != QWindow::Hidden;
    if (isShown) {
        hideWindow();
    } else {
        showWindow(xdgActivationToken);
    }
}

void TrayIcon::requestQuit()
{
    if (DownloadModel::instance()->activeCount() > 0) {
        showWindow(m_sni ? m_sni->providedToken() : QString());
        Q_EMIT quitConfirmationRequested();
        return;
    }
    QCoreApplication::quit();
}

void TrayIcon::updateTrayState()
{
    if (!m_sni) {
        return;
    }

    const DownloadModel *model = DownloadModel::instance();
    const int activeCount = model->activeCount();
    const QString speedText = Formatter::instance()->formatSpeed(model->totalSpeed());
    const QString tooltip = i18n("KDownloadManager — %1 descargas activas, %2", activeCount, speedText);

    m_sni->setToolTip(QStringLiteral("io.github.kdownloadmanager.KDownloadManager"), tooltip, QString());

    if (m_pauseAllAction) {
        m_pauseAllAction->setEnabled(activeCount > 0);
    }
    if (m_resumeAllAction) {
        m_resumeAllAction->setEnabled(model->pausedCount() > 0);
    }
}

} // namespace KDownloadManager
