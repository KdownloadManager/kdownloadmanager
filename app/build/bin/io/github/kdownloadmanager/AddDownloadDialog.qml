// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import io.github.kdownloadmanager

Kirigami.Dialog {
    id: dialog

    title: KI18n.i18n("Añadir descarga")
    modal: true
    preferredWidth: Kirigami.Units.gridUnit * 28
    padding: Kirigami.Units.largeSpacing

    property string initialUrlsText: ""

    function openWithUrls(urlsText) {
        if (urlsText && urlsText.trim().length > 0) {
            urlsArea.text = urlsText.trim()
        } else {
            urlsArea.text = DownloadModel.clipboardHttpUrls()
        }
        dirField.text = DownloadModel.defaultDownloadDir()
        filenameField.text = ""
        errorMessage.visible = false
        errorMessage.text = ""
        open()
        urlsArea.forceActiveFocus()
    }

    function parsedUrlLines() {
        const lines = urlsArea.text.split(/\r?\n/)
        const result = []
        for (let i = 0; i < lines.length; ++i) {
            const line = lines[i].trim()
            if (line.length > 0) {
                result.push(line)
            }
        }
        return result
    }

    function isValidHttpUrl(text) {
        return /^https?:\/\/[^\s/$.?#].[^\s]*$/i.test(text)
    }

    function submit() {
        const lines = parsedUrlLines()
        if (lines.length === 0) {
            errorMessage.text = KI18n.i18n("Introduce al menos una URL HTTP o HTTPS.")
            errorMessage.visible = true
            return
        }

        for (let i = 0; i < lines.length; ++i) {
            if (!isValidHttpUrl(lines[i])) {
                errorMessage.text = KI18n.i18n("URL no válida (solo se admite http:// o https://): %1", lines[i])
                errorMessage.visible = true
                return
            }
        }

        const targetDir = dirField.text.trim()
        if (targetDir.length === 0) {
            errorMessage.text = KI18n.i18n("Selecciona una carpeta de destino válida.")
            errorMessage.visible = true
            return
        }

        errorMessage.visible = false
        const customName = lines.length === 1 ? filenameField.text.trim() : ""
        Aria2Manager.addDownloads(lines, targetDir, customName)
        close()
    }

    customFooterActions: [
        Kirigami.Action {
            text: KI18n.i18n("Descargar")
            icon.name: "download"
            onTriggered: dialog.submit()
        },
        Kirigami.Action {
            text: KI18n.i18n("Cancelar")
            icon.name: "dialog-cancel"
            onTriggered: dialog.close()
        }
    ]

    FolderDialog {
        id: folderDialog
        title: KI18n.i18n("Seleccionar carpeta de destino")
        onAccepted: {
            const localPath = DownloadModel.localFileFromUrl(selectedFolder)
            if (localPath.length > 0) {
                dirField.text = localPath
            }
        }
    }

    ColumnLayout {
        spacing: Kirigami.Units.smallSpacing

        Kirigami.InlineMessage {
            id: errorMessage
            Layout.fillWidth: true
            type: Kirigami.MessageType.Error
            visible: false
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: KI18n.i18n("URLs (una por línea):")
        }

        QQC2.ScrollView {
            Layout.fillWidth: true
            Layout.preferredHeight: Kirigami.Units.gridUnit * 6

            QQC2.TextArea {
                id: urlsArea
                placeholderText: KI18n.i18n("https://ejemplo.org/archivo.iso")
                wrapMode: TextEdit.WrapAnywhere
                selectByMouse: true
                onTextChanged: {
                    if (errorMessage.visible) {
                        errorMessage.visible = false
                    }
                }
            }
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: KI18n.i18n("Carpeta de destino:")
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.TextField {
                id: dirField
                Layout.fillWidth: true
                text: DownloadModel.defaultDownloadDir()
            }

            QQC2.Button {
                text: KI18n.i18n("Examinar…")
                icon.name: "folder-open"
                onClicked: folderDialog.open()
            }
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: KI18n.i18n("Nombre de archivo (opcional, solo para una URL):")
        }

        QQC2.TextField {
            id: filenameField
            Layout.fillWidth: true
            enabled: dialog.parsedUrlLines().length <= 1
            placeholderText: KI18n.i18n("Detectar automáticamente desde el servidor")
            onAccepted: dialog.submit()
        }
    }
}
