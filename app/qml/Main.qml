// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import QtQuick.Window
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

Kirigami.ApplicationWindow {
    id: root

    width: 1000
    height: 640
    minimumWidth: Kirigami.Units.gridUnit * 24
    minimumHeight: Kirigami.Units.gridUnit * 20
    visible: !Settings.startMinimized && !TrayIcon.startHidden

    title: KI18n.i18n("KDownloadManager")

    pageStack.columnView.columnResizeMode: Kirigami.ColumnView.SingleColumn

    property string currentFilter: "all"
    property string currentFilterTitle: KI18n.i18n("Todas")
    property string activeLayerName: ""
    property var activeSubPage: null

    header: Kirigami.InlineMessage {
        visible: Updater.available || Updater.installed
        position: Kirigami.InlineMessage.Position.Header
        text: Updater.installed ? KI18n.i18n("Actualización instalada.")
            : Updater.busy ? KI18n.i18n("Actualizando…")
            : Updater.error.length > 0 ? Updater.error
            : KI18n.i18n("Versión %1 disponible", Updater.latestVersion)
        actions: [
            Kirigami.Action {
                text: KI18n.i18n("Actualizar")
                icon.name: "system-software-update"
                visible: !Updater.installed
                enabled: !Updater.busy
                onTriggered: Updater.install()
            },
            Kirigami.Action {
                text: KI18n.i18n("Reiniciar")
                icon.name: "view-refresh"
                visible: Updater.installed
                onTriggered: Updater.restart()
            }
        ]
    }

    Component.onCompleted: Updater.check()

    function updateAria2PollingRate() {
        const isVisible = root.visible
            && root.visibility !== Window.Minimized
            && root.visibility !== Window.Hidden
        Aria2Manager.setWindowVisible(isVisible)
    }

    onVisibleChanged: updateAria2PollingRate()
    onVisibilityChanged: updateAria2PollingRate()

    onClosing: function(close) {
        if (Settings.closeToTray) {
            close.accepted = false
            root.hide()
            return
        }
        if (DownloadModel.activeCount > 0) {
            close.accepted = false
            TrayIcon.requestQuit()
        }
    }

    function selectFilter(filterId, filterTitle) {
        currentFilter = filterId
        currentFilterTitle = filterTitle
        activeLayerName = ""
        DownloadFilterModel.statusFilter = filterId
        downloadsPage.resetSelection()
        while (pageStack.depth > 1) {
            pageStack.pop()
        }
    }

    function openPageLayer(layerName, component) {
        if (pageStack.depth > 1) {
            if (activeLayerName === layerName) {
                return
            }
            pageStack.pop(downloadsPage)
        }
        activeLayerName = layerName
        activeSubPage = component.createObject(pageStack)
        pageStack.push(activeSubPage)
    }

    function openSettings() {
        openPageLayer("settings", settingsPageComponent)
    }

    function openUpdateLinkForId(downloadId, initialUrl) {
        for (let i = 0; i < DownloadModel.rowCount(); ++i) {
            const item = DownloadModel.get(i)
            if (item && item.id === downloadId) {
                updateLinkDialog.openForDownload(
                    item.id,
                    item.filename,
                    item.completedBytes,
                    item.totalBytes,
                    item.dir,
                    initialUrl || "")
                return
            }
        }
    }

    Connections {
        target: Aria2Manager
        function onOpenUpdateLinkRequested(downloadId) {
            root.openUpdateLinkForId(downloadId, "")
        }
    }

    Connections {
        target: root.pageStack
        function onDepthChanged() {
            if (root.pageStack.depth <= 1) {
                root.activeLayerName = ""
                if (root.activeSubPage) {
                    root.activeSubPage.destroy()
                    root.activeSubPage = null
                }
            }
        }
    }

    Connections {
        target: TrayIcon
        function onQuitConfirmationRequested() {
            quitConfirmDialog.open()
        }
    }

    Shortcut {
        sequences: [StandardKey.Quit]
        onActivated: TrayIcon.requestQuit()
    }

    Shortcut {
        sequences: [StandardKey.Preferences, "Ctrl+,"]
        onActivated: root.openSettings()
    }

    Shortcut {
        sequence: "Space"
        enabled: !addDownloadDialog.opened && !quitConfirmDialog.opened && !downloadsPage.searchHasFocus && root.pageStack.depth === 1
        onActivated: downloadsPage.toggleSelectedPauseResume()
    }

    Shortcut {
        sequences: [StandardKey.Delete]
        enabled: !addDownloadDialog.opened && !quitConfirmDialog.opened && !downloadsPage.searchHasFocus && root.pageStack.depth === 1
        onActivated: downloadsPage.removeOrCancelSelected()
    }

    DropArea {
        anchors.fill: parent
        keys: ["text/uri-list", "text/plain"]
        onDropped: function(drop) {
            let collected = []
            if (drop.hasUrls) {
                for (let i = 0; i < drop.urls.length; ++i) {
                    const urlStr = drop.urls[i].toString()
                    if (/^https?:\/\//i.test(urlStr)) {
                        collected.push(urlStr)
                    }
                }
            }
            if (collected.length === 0 && drop.hasText) {
                const lines = drop.text.split(/\r?\n/)
                for (let i = 0; i < lines.length; ++i) {
                    const line = lines[i].trim()
                    if (/^https?:\/\//i.test(line)) {
                        collected.push(line)
                    }
                }
            }
            if (collected.length > 0) {
                drop.acceptProposedAction()
                addDownloadDialog.openWithUrls(collected.join("\n"))
            }
        }
    }

    globalDrawer: Kirigami.GlobalDrawer {
        id: drawer
        isMenu: false
        modal: !root.wideScreen
        collapsible: true
        collapsed: false
        onModalChanged: {
            drawerOpen = !modal
            if (!modal) {
                collapsed = false
            }
        }

        actions: [
            Kirigami.Action {
                text: KI18n.i18n("Todas (%1)", DownloadModel.totalCount)
                icon.name: "folder-download"
                checkable: true
                checked: root.currentFilter === "all" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("all", KI18n.i18n("Todas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Activas (%1)", DownloadModel.activeCount)
                icon.name: "download"
                checkable: true
                checked: root.currentFilter === "active" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("active", KI18n.i18n("Activas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("En cola (%1)", DownloadModel.queuedCount)
                icon.name: "chronometer"
                checkable: true
                checked: root.currentFilter === "queued" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("queued", KI18n.i18n("En cola"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Pausadas (%1)", DownloadModel.pausedCount)
                icon.name: "media-playback-pause"
                checkable: true
                checked: root.currentFilter === "paused" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("paused", KI18n.i18n("Pausadas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Completadas (%1)", DownloadModel.completedCount)
                icon.name: "checkmark"
                checkable: true
                checked: root.currentFilter === "completed" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("completed", KI18n.i18n("Completadas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Con error (%1)", DownloadModel.errorCount)
                icon.name: "dialog-error"
                checkable: true
                checked: root.currentFilter === "error" && root.pageStack.depth === 1
                onTriggered: root.selectFilter("error", KI18n.i18n("Con error"))
            },
            Kirigami.Action {
                separator: true
            },
            Kirigami.Action {
                text: KI18n.i18n("Configuración")
                icon.name: "configure"
                checkable: true
                checked: root.pageStack.depth > 1 && root.activeLayerName === "settings"
                onTriggered: root.openSettings()
            },
            Kirigami.Action {
                text: KI18n.i18n("Acerca de")
                icon.name: "help-about"
                checkable: true
                checked: root.pageStack.depth > 1 && root.activeLayerName === "about"
                onTriggered: root.openPageLayer("about", aboutPageComponent)
            }
        ]
    }

    pageStack.initialPage: DownloadsPage {
        id: downloadsPage
        title: root.currentFilterTitle
        onAddUrlRequested: addDownloadDialog.openWithUrls("")
        onUpdateLinkRequested: function(id, initialUrl) {
            root.openUpdateLinkForId(id, initialUrl)
        }
    }

    footer: QQC2.ToolBar {
        position: QQC2.ToolBar.Footer

        contentItem: RowLayout {
            spacing: Kirigami.Units.smallSpacing

            QQC2.Label {
                Layout.fillWidth: true
                Layout.leftMargin: Kirigami.Units.smallSpacing
                Layout.rightMargin: Kirigami.Units.smallSpacing
                text: KI18n.i18n("↓ %1 · %2 activas · %3 en cola",
                                 Formatter.formatSpeed(DownloadModel.totalSpeed),
                                 DownloadModel.activeCount,
                                 DownloadModel.queuedCount)
                font: Kirigami.Theme.smallFont
                color: Kirigami.Theme.disabledTextColor
                elide: Text.ElideRight
            }
        }
    }

    AddDownloadDialog {
        id: addDownloadDialog
    }

    UpdateLinkDialog {
        id: updateLinkDialog
    }

    Kirigami.PromptDialog {
        id: quitConfirmDialog
        title: KI18n.i18n("Salir de KDownloadManager")
        subtitle: KI18n.i18n("Hay descargas activas en este momento. ¿Quieres pausarlas y salir?")
        dialogType: Kirigami.PromptDialog.Warning
        customFooterActions: [
            Kirigami.Action {
                text: KI18n.i18n("Pausar y salir")
                icon.name: "application-exit"
                onTriggered: {
                    quitConfirmDialog.close()
                    Aria2Manager.pauseAllAndQuit()
                }
            },
            Kirigami.Action {
                text: KI18n.i18n("Cancelar")
                icon.name: "dialog-cancel"
                onTriggered: quitConfirmDialog.close()
            }
        ]
    }

    Component {
        id: settingsPageComponent
        SettingsPage {}
    }

    Component {
        id: aboutPageComponent
        AboutPage {}
    }
}
