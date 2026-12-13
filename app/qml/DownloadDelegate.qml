// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

QQC2.ItemDelegate {
    id: delegateRoot

    required property int index
    required property var model

    readonly property double itemId: model.id
    readonly property string itemStatus: model.status
    readonly property bool isLinkExpired: model.linkExpired === true
    readonly property bool isCurrent: ListView.isCurrentItem

    width: ListView.view ? ListView.view.width : implicitWidth
    highlighted: isCurrent

    signal selectRequested(int rowIndex)
    signal deleteFileRequested(double id, string filename)
    signal updateLinkRequested(double id, string initialUrl)

    function statusDetailsText() {
        const total = model.totalBytes
        const done = model.completedBytes
        const speed = model.speed
        const eta = model.etaSeconds

        if (itemStatus === "completed") {
            if (total > 0) {
                return KI18n.i18n("Completada — %1", Formatter.formatBytes(total))
            }
            return KI18n.i18n("Completada")
        }

        if (itemStatus === "error") {
            if (isLinkExpired) {
                return KI18n.i18n("El enlace caducó")
            }
            if (model.errorMessage && model.errorMessage.length > 0) {
                return KI18n.i18n("Error: %1", model.errorMessage)
            }
            return KI18n.i18n("Error en la descarga")
        }

        if (itemStatus === "paused") {
            if (total > 0) {
                return KI18n.i18n("Pausada — %1 de %2", Formatter.formatBytes(done), Formatter.formatBytes(total))
            }
            return KI18n.i18n("Pausada — %1", Formatter.formatBytes(done))
        }

        if (itemStatus === "queued") {
            return KI18n.i18n("En cola")
        }

        const sizePart = total > 0
            ? KI18n.i18n("%1 de %2", Formatter.formatBytes(done), Formatter.formatBytes(total))
            : Formatter.formatBytes(done)
        const speedPart = Formatter.formatSpeed(speed)
        const etaText = Formatter.formatDuration(eta)

        if (etaText.length > 0) {
            return KI18n.i18n("%1 — %2 — %3 restantes", sizePart, speedPart, etaText)
        }
        return KI18n.i18n("%1 — %2", sizePart, speedPart)
    }

    function detailsColor() {
        if (itemStatus === "error") {
            return Kirigami.Theme.negativeTextColor
        }
        if (itemStatus === "completed") {
            return Kirigami.Theme.positiveTextColor
        }
        return Kirigami.Theme.disabledTextColor
    }

    onClicked: selectRequested(index)

    DropArea {
        anchors.fill: parent
        keys: ["text/uri-list", "text/plain"]
        enabled: delegateRoot.itemStatus === "paused" || delegateRoot.itemStatus === "error"
        onDropped: function(drop) {
            let candidate = ""
            if (drop.hasUrls && drop.urls.length > 0) {
                const u = drop.urls[0].toString()
                if (/^https?:\/\//i.test(u)) {
                    candidate = u
                }
            }
            if (candidate.length === 0 && drop.hasText) {
                const line = drop.text.split(/\r?\n/)[0].trim()
                if (/^https?:\/\//i.test(line)) {
                    candidate = line
                }
            }
            if (candidate.length > 0) {
                drop.acceptProposedAction()
                delegateRoot.updateLinkRequested(delegateRoot.itemId, candidate)
            }
        }
    }

    TapHandler {
        acceptedButtons: Qt.RightButton
        onTapped: {
            delegateRoot.selectRequested(delegateRoot.index)
            contextMenu.popup()
        }
    }

    QQC2.Menu {
        id: contextMenu

        QQC2.MenuItem {
            text: KI18n.i18n("Pausar")
            icon.name: "media-playback-pause"
            visible: delegateRoot.itemStatus === "active" || delegateRoot.itemStatus === "queued"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.pauseDownload(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Reanudar")
            icon.name: "media-playback-start"
            visible: delegateRoot.itemStatus === "paused"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.resumeDownload(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Cancelar")
            icon.name: "dialog-cancel"
            visible: delegateRoot.itemStatus === "active"
                || delegateRoot.itemStatus === "paused"
                || delegateRoot.itemStatus === "queued"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.cancelDownload(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Reintentar")
            icon.name: "view-refresh"
            visible: delegateRoot.itemStatus === "error" && !delegateRoot.isLinkExpired
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.retryDownload(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Actualizar enlace…")
            icon.name: "view-refresh"
            visible: delegateRoot.itemStatus === "paused" || delegateRoot.itemStatus === "error"
            height: visible ? implicitHeight : 0
            onTriggered: delegateRoot.updateLinkRequested(delegateRoot.itemId, "")
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Abrir archivo")
            icon.name: "document-open"
            visible: delegateRoot.itemStatus === "completed"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.openFile(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Mostrar en carpeta")
            icon.name: "folder-open"
            visible: delegateRoot.itemStatus === "completed"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.showInFolder(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Quitar de la lista")
            icon.name: "list-remove"
            visible: delegateRoot.itemStatus === "completed" || delegateRoot.itemStatus === "error"
            height: visible ? implicitHeight : 0
            onTriggered: Aria2Manager.removeFromList(delegateRoot.itemId)
        }

        QQC2.MenuSeparator {}

        QQC2.MenuItem {
            text: KI18n.i18n("Copiar URL")
            icon.name: "edit-copy"
            onTriggered: Aria2Manager.copyUrl(delegateRoot.itemId)
        }

        QQC2.MenuItem {
            text: KI18n.i18n("Eliminar archivo del disco")
            icon.name: "edit-delete"
            onTriggered: delegateRoot.deleteFileRequested(delegateRoot.itemId, delegateRoot.model.filename)
        }
    }

    contentItem: RowLayout {
        spacing: Kirigami.Units.largeSpacing

        Kirigami.Icon {
            source: delegateRoot.model.iconName
            Layout.preferredWidth: Kirigami.Units.iconSizes.medium
            Layout.preferredHeight: Kirigami.Units.iconSizes.medium
            Layout.alignment: Qt.AlignVCenter
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.Label {
                Layout.fillWidth: true
                text: delegateRoot.model.filename
                elide: Text.ElideMiddle
                font.weight: Font.Medium
            }

            QQC2.Label {
                Layout.fillWidth: true
                text: delegateRoot.statusDetailsText()
                color: delegateRoot.detailsColor()
                elide: Text.ElideRight
                font: Kirigami.Theme.smallFont
            }

            QQC2.Label {
                Layout.fillWidth: true
                visible: delegateRoot.itemStatus === "error"
                    && delegateRoot.isLinkExpired
                    && delegateRoot.model.errorMessage.length > 0
                text: delegateRoot.model.errorMessage
                color: Kirigami.Theme.disabledTextColor
                elide: Text.ElideRight
                font: Kirigami.Theme.smallFont
            }

            QQC2.ProgressBar {
                Layout.fillWidth: true
                visible: delegateRoot.itemStatus === "active"
                    || delegateRoot.itemStatus === "paused"
                    || delegateRoot.itemStatus === "queued"
                from: 0
                to: 1
                value: delegateRoot.model.progress
                indeterminate: delegateRoot.itemStatus === "active" && delegateRoot.model.totalBytes <= 0
            }
        }

        RowLayout {
            Layout.alignment: Qt.AlignVCenter
            spacing: Kirigami.Units.smallSpacing

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "active" || delegateRoot.itemStatus === "queued"
                icon.name: "media-playback-pause"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Pausar")
                onClicked: Aria2Manager.pauseDownload(delegateRoot.itemId)
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "paused"
                icon.name: "media-playback-start"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Reanudar")
                onClicked: Aria2Manager.resumeDownload(delegateRoot.itemId)
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "active"
                    || delegateRoot.itemStatus === "paused"
                    || delegateRoot.itemStatus === "queued"
                icon.name: "dialog-cancel"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Cancelar")
                onClicked: Aria2Manager.cancelDownload(delegateRoot.itemId)
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "error" && !delegateRoot.isLinkExpired
                icon.name: "view-refresh"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Reintentar")
                onClicked: Aria2Manager.retryDownload(delegateRoot.itemId)
            }

            QQC2.Button {
                visible: delegateRoot.itemStatus === "error" && delegateRoot.isLinkExpired
                text: KI18n.i18n("Actualizar enlace")
                icon.name: "view-refresh"
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Actualizar enlace para reanudar la descarga")
                onClicked: delegateRoot.updateLinkRequested(delegateRoot.itemId, "")
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "completed"
                icon.name: "document-open"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Abrir archivo")
                onClicked: Aria2Manager.openFile(delegateRoot.itemId)
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "completed"
                icon.name: "folder-open"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Mostrar en carpeta")
                onClicked: Aria2Manager.showInFolder(delegateRoot.itemId)
            }

            QQC2.ToolButton {
                visible: delegateRoot.itemStatus === "completed" || delegateRoot.itemStatus === "error"
                icon.name: "list-remove"
                display: QQC2.AbstractButton.IconOnly
                flat: true
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Quitar de la lista")
                onClicked: Aria2Manager.removeFromList(delegateRoot.itemId)
            }
        }
    }
}
