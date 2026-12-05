// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

Kirigami.ScrollablePage {
    id: page

    signal addUrlRequested()

    property double pendingDeleteId: -1
    property string pendingDeleteFilename: ""

    function toggleSelectedPauseResume() {
        if (downloadsView.currentIndex < 0) {
            return
        }
        const item = DownloadModel.get(downloadsView.currentIndex)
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
        const item = DownloadModel.get(downloadsView.currentIndex)
        if (!item || !item.id) {
            return
        }
        if (item.status === "completed" || item.status === "error") {
            Aria2Manager.removeFromList(item.id)
        } else {
            Aria2Manager.cancelDownload(item.id)
        }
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

    header: Kirigami.InlineMessage {
        width: page.width
        type: Kirigami.MessageType.Error
        text: Aria2Manager.aria2Error
        visible: Aria2Manager.aria2Error.length > 0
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
        model: DownloadModel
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
        }

        Kirigami.PlaceholderMessage {
            anchors.centerIn: parent
            width: parent.width - (Kirigami.Units.largeSpacing * 4)
            visible: downloadsView.count === 0
            icon.name: "folder-download"
            text: KI18n.i18n("No hay descargas")
            explanation: KI18n.i18n("Añade una URL o descarga algo desde el navegador")
            helpfulAction: Kirigami.Action {
                icon.name: "list-add"
                text: KI18n.i18n("Añadir URL")
                onTriggered: page.addUrlRequested()
            }
        }
    }
}
