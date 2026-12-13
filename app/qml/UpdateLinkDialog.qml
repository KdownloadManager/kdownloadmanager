// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

Kirigami.Dialog {
    id: dialog

    title: KI18n.i18n("Actualizar enlace")
    modal: true
    preferredWidth: Kirigami.Units.gridUnit * 30
    padding: Kirigami.Units.largeSpacing

    property double downloadId: -1
    property string filename: ""
    property double completedBytes: 0
    property double totalBytes: 0
    property string downloadDir: ""
    property bool probing: false
    property bool succeeded: false
    property var pendingCandidate: null

    readonly property bool waitingBrowser: Aria2Manager.pendingRefreshId === dialog.downloadId && dialog.downloadId > 0

    function isValidHttpUrl(text) {
        return /^https?:\/\/[^\s/$.?#].[^\s]*$/i.test(text.trim())
    }

    function formatCountdown(seconds) {
        const s = Math.max(0, Math.floor(seconds))
        const m = Math.floor(s / 60)
        const rem = s % 60
        return m + ":" + (rem < 10 ? "0" + rem : "" + rem)
    }

    function progressSummaryText() {
        const doneText = Formatter.formatBytes(dialog.completedBytes)
        if (dialog.totalBytes > 0) {
            return KI18n.i18n("Llevas %1 de %2. Se reanudará desde ahí.",
                              doneText,
                              Formatter.formatBytes(dialog.totalBytes))
        }
        return KI18n.i18n("Llevas %1. Se reanudará desde ahí.", doneText)
    }

    function openForDownload(id, filename, completedBytes, totalBytes, dir, initialUrl) {
        dialog.downloadId = id
        dialog.filename = filename
        dialog.completedBytes = completedBytes
        dialog.totalBytes = totalBytes
        dialog.downloadDir = dir
        dialog.probing = false
        dialog.succeeded = false
        dialog.pendingCandidate = null
        statusBanner.visible = false
        statusBanner.text = ""

        const candidate = (initialUrl && initialUrl.trim().length > 0)
            ? initialUrl.trim()
            : DownloadModel.clipboardHttpUrls().split(/\r?\n/)[0].trim()
        urlField.text = candidate
        open()
        urlField.forceActiveFocus()
        urlField.selectAll()
    }

    function submit() {
        if (dialog.probing || dialog.succeeded || dialog.waitingBrowser) {
            return
        }
        const trimmed = urlField.text.trim()
        if (!isValidHttpUrl(trimmed)) {
            statusBanner.type = Kirigami.MessageType.Error
            statusBanner.text = KI18n.i18n("Introduce una URL válida que empiece por http:// o https://.")
            statusBanner.visible = true
            return
        }
        statusBanner.visible = false
        dialog.probing = true
        Aria2Manager.probeRefreshLink(dialog.downloadId, trimmed)
    }

    function showSuccessAndClose() {
        dialog.succeeded = true
        dialog.probing = false
        statusBanner.type = Kirigami.MessageType.Positive
        statusBanner.text = KI18n.i18n("Enlace actualizado. Reanudando descarga…")
        statusBanner.visible = true
        autoCloseTimer.restart()
    }

    function openMismatchDialog(candidate) {
        dialog.pendingCandidate = candidate
        const reasons = []
        if (candidate.nameMismatch) {
            reasons.push(KI18n.i18n("El nombre del archivo (%1) no coincide con %2.",
                                    candidate.remoteFilename,
                                    candidate.expectedFilename))
        }
        if (candidate.sizeMismatch) {
            reasons.push(KI18n.i18n("El tamaño (%1) difiere del original (%2). Usar este enlace podría corromper el archivo.",
                                    Formatter.formatBytes(candidate.remoteSize),
                                    Formatter.formatBytes(candidate.expectedSize)))
        }
        if (candidate.noRange) {
            reasons.push(KI18n.i18n("El servidor no soporta Range: la descarga se reiniciará desde cero."))
        }
        mismatchDialog.subtitle = reasons.join("\n")
        mismatchDialog.open()
    }

    onClosed: {
        autoCloseTimer.stop()
        if (dialog.waitingBrowser) {
            Aria2Manager.cancelRefresh()
        }
    }

    Timer {
        id: autoCloseTimer
        interval: 2000
        repeat: false
        onTriggered: dialog.close()
    }

    Connections {
        target: Aria2Manager

        function onRefreshProbeFinished(id, result) {
            if (!dialog.opened || id !== dialog.downloadId) {
                return
            }
            dialog.probing = false
            if (result.probeError && result.probeError.length > 0) {
                statusBanner.type = Kirigami.MessageType.Error
                statusBanner.text = result.probeError
                statusBanner.visible = true
                return
            }
            if (result.matches) {
                if (Aria2Manager.applyRefreshLink(dialog.downloadId, result.url)) {
                    dialog.showSuccessAndClose()
                }
                return
            }
            dialog.openMismatchDialog(result)
        }

        function onRefreshFromBrowserCompleted(id) {
            if (!dialog.opened || id !== dialog.downloadId) {
                return
            }
            dialog.showSuccessAndClose()
        }

        function onRefreshBrowserMismatch(id, candidate) {
            if (!dialog.opened || id !== dialog.downloadId) {
                return
            }
            dialog.openMismatchDialog(candidate)
        }
    }

    customFooterActions: [
        Kirigami.Action {
            text: KI18n.i18n("Actualizar")
            icon.name: "view-refresh"
            enabled: !dialog.probing && !dialog.succeeded && !dialog.waitingBrowser && dialog.isValidHttpUrl(urlField.text)
            onTriggered: dialog.submit()
        },
        Kirigami.Action {
            text: KI18n.i18n("Cancelar")
            icon.name: "dialog-cancel"
            onTriggered: dialog.close()
        }
    ]

    ColumnLayout {
        spacing: Kirigami.Units.largeSpacing

        ColumnLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.Label {
                Layout.fillWidth: true
                text: dialog.filename
                font.weight: Font.DemiBold
                elide: Text.ElideMiddle
            }

            QQC2.Label {
                Layout.fillWidth: true
                text: dialog.progressSummaryText()
                color: Kirigami.Theme.disabledTextColor
                font: Kirigami.Theme.smallFont
                wrapMode: Text.WordWrap
            }
        }

        Kirigami.InlineMessage {
            id: statusBanner
            Layout.fillWidth: true
            visible: false
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing
            enabled: !dialog.waitingBrowser && !dialog.probing && !dialog.succeeded

            QQC2.TextField {
                id: urlField
                Layout.fillWidth: true
                placeholderText: KI18n.i18n("https://…")
                Keys.onReturnPressed: dialog.submit()
                Keys.onEnterPressed: dialog.submit()
                onTextChanged: {
                    if (text.trim().length > 0 && !dialog.isValidHttpUrl(text)) {
                        statusBanner.type = Kirigami.MessageType.Warning
                        statusBanner.text = KI18n.i18n("La URL debe empezar por http:// o https://")
                        statusBanner.visible = true
                    } else if (!dialog.succeeded) {
                        statusBanner.visible = false
                    }
                }
            }

            QQC2.Button {
                text: KI18n.i18n("Pegar")
                icon.name: "edit-paste"
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: KI18n.i18n("Pegar URL del portapapeles")
                onClicked: {
                    const clip = DownloadModel.clipboardHttpUrls()
                    if (clip.length > 0) {
                        urlField.text = clip.split(/\r?\n/)[0].trim()
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing
            visible: !dialog.waitingBrowser && !dialog.succeeded

            Kirigami.Separator {
                Layout.fillWidth: true
            }

            QQC2.Label {
                text: KI18n.i18n("o")
                color: Kirigami.Theme.disabledTextColor
                font: Kirigami.Theme.smallFont
            }

            Kirigami.Separator {
                Layout.fillWidth: true
            }
        }

        QQC2.Button {
            Layout.fillWidth: true
            visible: !dialog.waitingBrowser && !dialog.succeeded
            enabled: !dialog.probing
            text: KI18n.i18n("Esperar enlace del navegador")
            icon.name: "internet-web-browser"
            onClicked: {
                statusBanner.visible = false
                Aria2Manager.armRefresh(dialog.downloadId)
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            visible: dialog.waitingBrowser
            spacing: Kirigami.Units.smallSpacing

            RowLayout {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                QQC2.BusyIndicator {
                    running: dialog.waitingBrowser
                    Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                    Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium
                }

                QQC2.Label {
                    Layout.fillWidth: true
                    text: KI18n.i18n("Esperando enlace del navegador (%1)",
                                    dialog.formatCountdown(Aria2Manager.pendingRefreshSecondsLeft))
                    font.weight: Font.Medium
                }

                QQC2.Button {
                    text: KI18n.i18n("Cancelar espera")
                    icon.name: "dialog-cancel"
                    onClicked: Aria2Manager.cancelRefresh()
                }
            }

            QQC2.Label {
                Layout.fillWidth: true
                text: KI18n.i18n("Abre la página de descarga en tu navegador y empieza la descarga de nuevo")
                color: Kirigami.Theme.disabledTextColor
                font: Kirigami.Theme.smallFont
                wrapMode: Text.WordWrap
            }
        }
    }

    Kirigami.PromptDialog {
        id: mismatchDialog
        title: KI18n.i18n("El enlace no coincide")
        dialogType: Kirigami.PromptDialog.Warning
        customFooterActions: [
            Kirigami.Action {
                text: KI18n.i18n("Usar de todas formas")
                icon.name: "view-refresh"
                onTriggered: {
                    const c = dialog.pendingCandidate
                    mismatchDialog.close()
                    if (c && Aria2Manager.applyRefreshLink(
                        dialog.downloadId,
                        c.rawUrl ? c.rawUrl : c.url,
                        c.referrer ? c.referrer : "",
                        c.userAgent ? c.userAgent : "",
                        c.cookies ? c.cookies : "",
                        c.finalUrl ? c.finalUrl : "")) {
                        Aria2Manager.cancelRefresh()
                        dialog.showSuccessAndClose()
                    }
                }
            },
            Kirigami.Action {
                text: KI18n.i18n("Descargar como nueva")
                icon.name: "list-add"
                onTriggered: {
                    const c = dialog.pendingCandidate
                    mismatchDialog.close()
                    if (c) {
                        const targetUrl = c.rawUrl ? c.rawUrl : c.url
                        Aria2Manager.addDownloads([targetUrl], dialog.downloadDir, "")
                    }
                    dialog.close()
                }
            },
            Kirigami.Action {
                text: KI18n.i18n("Cancelar")
                icon.name: "dialog-cancel"
                onTriggered: mismatchDialog.close()
            }
        ]
    }
}
