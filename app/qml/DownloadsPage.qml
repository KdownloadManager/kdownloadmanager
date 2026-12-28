// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

Kirigami.ScrollablePage {
    id: page

    signal addUrlRequested()
    signal updateLinkRequested(double id, string initialUrl)

    property double pendingDeleteId: -1
    property string pendingDeleteFilename: ""

    readonly property bool searchHasFocus: searchField.activeFocus

    function focusSearchField() {
        searchField.forceActiveFocus()
        searchField.selectAll()
    }

    function resetSelection() {
        downloadsView.currentIndex = -1
    }

    function toggleSelectedPauseResume() {
        if (downloadsView.currentIndex < 0) {
            return
        }
        const item = DownloadFilterModel.get(downloadsView.currentIndex)
        if (!item || !item.id) {
            return
        }
        if (item.status === "active" || item.status === "queued") {
            Aria2Manager.pauseDownload(item.id)
        } else if (item.status === "paused") {
            Aria2Manager.resumeDownload(item.id)
        }
    }

    function removeOrCancelSelected() {
        if (downloadsView.currentIndex < 0) {
            return
        }
        const item = DownloadFilterModel.get(downloadsView.currentIndex)
        if (!item || !item.id) {
            return
        }
        if (item.status === "completed" || item.status === "error") {
            Aria2Manager.removeFromList(item.id)
        } else {
            Aria2Manager.cancelDownload(item.id)
        }
    }

    Shortcut {
        sequences: [StandardKey.Find]
        onActivated: page.focusSearchField()
    }

    actions: [
        Kirigami.Action {
            text: KI18n.i18n("Añadir")
            icon.name: "list-add"
            shortcut: "Ctrl+N"
            displayHint: Kirigami.DisplayHint.KeepVisible
            onTriggered: page.addUrlRequested()
        },
        Kirigami.Action {
            text: KI18n.i18n("Pausar todo")
            icon.name: "media-playback-pause"
            enabled: DownloadModel.activeCount > 0
            onTriggered: Aria2Manager.pauseAll()
        },
        Kirigami.Action {
            text: KI18n.i18n("Reanudar todo")
            icon.name: "media-playback-start"
            enabled: DownloadModel.pausedCount > 0
            onTriggered: Aria2Manager.resumeAll()
        },
        Kirigami.Action {
            text: KI18n.i18n("Limpiar completadas")
            icon.name: "edit-clear-all"
            enabled: DownloadModel.completedCount > 0
            onTriggered: Aria2Manager.clearCompleted()
        }
    ]

    header: ColumnLayout {
        width: page.width
        spacing: 0

        Kirigami.InlineMessage {
            Layout.fillWidth: true
            type: Kirigami.MessageType.Error
            text: Aria2Manager.aria2Error
            visible: Aria2Manager.aria2Error.length > 0
        }

        Kirigami.InlineMessage {
            Layout.fillWidth: true
            type: Kirigami.MessageType.Warning
            text: BrowserIntegration.problems.join("\n")
            visible: BrowserIntegration.problems.length > 0
            actions: [
                Kirigami.Action {
                    text: KI18n.i18n("Reparar conexión")
                    icon.name: "tools-wizard"
                    onTriggered: BrowserIntegration.repair()
                }
            ]
        }

        QQC2.ToolBar {
            Layout.fillWidth: true

            contentItem: Kirigami.SearchField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: KI18n.i18n("Buscar por nombre o URL… (Ctrl+F)")
                text: DownloadFilterModel.searchQuery
                onTextChanged: DownloadFilterModel.searchQuery = text
            }
        }
    }

    Kirigami.PromptDialog {
        id: deleteConfirmDialog
        title: KI18n.i18n("Eliminar archivo del disco")
        subtitle: KI18n.i18n("¿Quieres eliminar \"%1\" del disco de forma permanente?", page.pendingDeleteFilename)
        dialogType: Kirigami.PromptDialog.Warning
        standardButtons: QQC2.Dialog.Yes | QQC2.Dialog.Cancel
        onAccepted: {
            if (page.pendingDeleteId >= 0) {
                Aria2Manager.deleteFileFromDisk(page.pendingDeleteId)
            }
            page.pendingDeleteId = -1
            page.pendingDeleteFilename = ""
        }
    }

    ListView {
        id: downloadsView
        model: DownloadFilterModel
        currentIndex: -1
        clip: true
        reuseItems: false

        delegate: DownloadDelegate {
            onSelectRequested: function(rowIndex) {
                downloadsView.currentIndex = rowIndex
            }
            onDeleteFileRequested: function(id, filename) {
                page.pendingDeleteId = id
                page.pendingDeleteFilename = filename
                deleteConfirmDialog.open()
            }
            onUpdateLinkRequested: function(id, initialUrl) {
                page.updateLinkRequested(id, initialUrl)
            }
        }

        Kirigami.PlaceholderMessage {
            anchors.centerIn: parent
            width: parent.width - (Kirigami.Units.largeSpacing * 4)
            visible: downloadsView.count === 0
            icon.name: DownloadModel.totalCount === 0 ? "folder-download" : "edit-find"
            text: DownloadModel.totalCount === 0
                ? KI18n.i18n("No hay descargas")
                : KI18n.i18n("No hay descargas que coincidan")
            explanation: DownloadModel.totalCount === 0
                ? KI18n.i18n("Añade una URL o descarga algo desde el navegador")
                : KI18n.i18n("Prueba a cambiar el filtro o el texto de búsqueda")
            helpfulAction: DownloadModel.totalCount === 0 ? addAction : (DownloadFilterModel.searchQuery.length > 0 ? clearSearchAction : null)
        }
    }

    Kirigami.Action {
        id: addAction
        icon.name: "list-add"
        text: KI18n.i18n("Añadir URL")
        onTriggered: page.addUrlRequested()
    }

    Kirigami.Action {
        id: clearSearchAction
        icon.name: "edit-clear"
        text: KI18n.i18n("Limpiar búsqueda")
        onTriggered: searchField.text = ""
    }
}
