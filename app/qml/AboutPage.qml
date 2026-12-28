// SPDX-FileCopyrightText: 2026 TheMrAleX
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.coreaddons as Core
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.components as KirigamiComponents
import org.kde.kirigamiaddons.formcard as FormCard

FormCard.FormCardPage {
    id: page

    property var aboutData: Core.AboutData

    title: KI18n.i18n("Acerca de %1", page.aboutData.displayName)

    FormCard.FormCard {
        Layout.topMargin: Kirigami.Units.largeSpacing * 2

        FormCard.AbstractFormDelegate {
            Layout.fillWidth: true
            background: null

            contentItem: RowLayout {
                spacing: Kirigami.Units.largeSpacing

                Kirigami.Icon {
                    Layout.preferredHeight: Kirigami.Units.iconSizes.huge
                    Layout.preferredWidth: height
                    source: "io.github.kdownloadmanager.KDownloadManager"
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: Kirigami.Units.smallSpacing

                    Kirigami.Heading {
                        Layout.fillWidth: true
                        text: page.aboutData.displayName + " " + page.aboutData.version
                        wrapMode: Text.WordWrap
                    }

                    Kirigami.Heading {
                        Layout.fillWidth: true
                        level: 3
                        type: Kirigami.Heading.Type.Secondary
                        wrapMode: Text.WordWrap
                        text: page.aboutData.shortDescription
                    }
                }
            }
        }

        FormCard.FormDelegateSeparator {}

        FormCard.FormTextDelegate {
            visible: page.aboutData.copyrightStatement.length > 0
            text: KI18n.i18n("Copyright")
            descriptionItem.textFormat: Text.PlainText
            description: page.aboutData.copyrightStatement
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Desarrollador")
    }

    FormCard.FormCard {
        FormCard.AbstractFormDelegate {
            Layout.fillWidth: true
            background: null

            contentItem: RowLayout {
                spacing: Kirigami.Units.largeSpacing

                Image {
                    Layout.preferredWidth: Kirigami.Units.iconSizes.large
                    Layout.preferredHeight: Kirigami.Units.iconSizes.large
                    source: "qrc:/kdownloadmanager/author-avatar.png"
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                    mipmap: true
                    asynchronous: false
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: "TheMrAleX"
                        font.bold: true
                        elide: Text.ElideRight
                    }

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: KI18n.i18n("Desarrollador principal")
                        color: Kirigami.Theme.disabledTextColor
                        font: Kirigami.Theme.smallFont
                        elide: Text.ElideRight
                    }
                }

                QQC2.Button {
                    text: KI18n.i18n("Ver en GitHub")
                    icon.name: "code-context-symbolic"
                    onClicked: Qt.openUrlExternally("https://github.com/TheMrAleX")
                }
            }
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Agradecimientos")
    }

    FormCard.FormCard {
        // No existe en kirigami-addons 1.11 (Ubuntu 26.04).
        id: aboutCard1
        Component.onCompleted: if ("autoSeparators" in aboutCard1) aboutCard1.autoSeparators = true

        FormCard.AbstractFormDelegate {
            Layout.fillWidth: true
            background: null

            contentItem: RowLayout {
                spacing: Kirigami.Units.largeSpacing

                Kirigami.Icon {
                    Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                    Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                    source: "download"
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: "aria2 (aria2c)"
                        font.bold: true
                        elide: Text.ElideRight
                    }

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: KI18n.i18n("Motor de descargas multiprotocolo y multiconexión de código abierto")
                        color: Kirigami.Theme.disabledTextColor
                        font: Kirigami.Theme.smallFont
                        wrapMode: Text.WordWrap
                    }
                }

                QQC2.ToolButton {
                    icon.name: "globe-symbolic"
                    QQC2.ToolTip.delay: Kirigami.Units.toolTipDelay
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: "https://aria2.github.io/"
                    onClicked: Qt.openUrlExternally("https://aria2.github.io/")
                }
            }
        }

        FormCard.FormTextDelegate {
            text: "Qt 6, KDE Frameworks 6 & Kirigami"
            description: KI18n.i18n("Plataforma e interfaz nativa adaptativa para KDE Plasma")
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Licencia")
        visible: page.aboutData.licenses.length > 0
    }

    FormCard.FormCard {
        visible: page.aboutData.licenses.length > 0

        Repeater {
            model: page.aboutData.licenses
            delegate: FormCard.FormButtonDelegate {
                required property var modelData
                text: modelData.name
                Layout.fillWidth: true
                onClicked: {
                    licenseSheet.text = modelData.text
                    licenseSheet.title = modelData.name
                    licenseSheet.open()
                }
            }
        }

        data: KirigamiComponents.MessageDialog {
            id: licenseSheet

            property alias text: bodyLabel.text

            parent: QQC2.Overlay.overlay
            implicitWidth: parent ? Math.min(parent.width - Kirigami.Units.gridUnit * 2, Kirigami.Units.gridUnit * 30) : Kirigami.Units.gridUnit * 30

            leftPadding: 0
            rightPadding: 0
            bottomPadding: 0
            topPadding: 0

            header: QQC2.Control {
                padding: licenseSheet.padding
                topPadding: Kirigami.Units.largeSpacing
                bottomPadding: Kirigami.Units.largeSpacing

                contentItem: RowLayout {
                    spacing: Kirigami.Units.largeSpacing

                    Kirigami.Heading {
                        text: licenseSheet.title
                        elide: QQC2.Label.ElideRight
                        padding: 0
                        leftPadding: Kirigami.Units.largeSpacing
                        Layout.fillWidth: true
                    }

                    QQC2.ToolButton {
                        icon.name: hovered ? "window-close" : "window-close-symbolic"
                        text: KI18n.i18n("Cerrar")
                        display: QQC2.ToolButton.IconOnly
                        onClicked: licenseSheet.close()
                    }
                }

                Kirigami.Separator {
                    anchors {
                        left: parent.left
                        right: parent.right
                        bottom: parent.bottom
                    }
                }
            }

            contentItem: QQC2.ScrollView {
                id: scrollView
                contentWidth: availableWidth
                QQC2.ScrollBar.horizontal.policy: QQC2.ScrollBar.AlwaysOff

                Kirigami.SelectableLabel {
                    id: bodyLabel
                    width: scrollView.availableWidth
                    text: licenseSheet.text
                    textMargin: Kirigami.Units.gridUnit
                    wrapMode: Text.WordWrap
                }
            }

            footer: null
        }
    }

    FormCard.FormGridContainer {
        Layout.topMargin: Kirigami.Units.gridUnit
        Layout.fillWidth: true

        FormCard.FormLinkDelegate {
            icon.name: "globe-symbolic"
            text: KI18n.i18n("Repositorio en GitHub")
            url: page.aboutData.homepage
            visible: page.aboutData.homepage.length > 0
        }

        FormCard.FormLinkDelegate {
            icon.name: "tools-report-bug-symbolic"
            text: KI18n.i18n("Informar de un error")
            url: page.aboutData.bugAddress
            visible: page.aboutData.bugAddress.length > 0
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Bibliotecas en uso")

        actions: QQC2.Action {
            text: KI18n.i18n("Copiar al portapapeles")
            icon.name: "edit-copy-symbolic"
            onTriggered: {
                FormCard.AboutComponent.copyToClipboard()
                page.QQC2.ApplicationWindow.window.showPassiveNotification(
                    KI18n.i18n("Información del sistema copiada al portapapeles."), "short"
                )
            }
        }
    }

    FormCard.FormCard {
        // No existe en kirigami-addons 1.11 (Ubuntu 26.04).
        id: aboutCard2
        Component.onCompleted: if ("autoSeparators" in aboutCard2) aboutCard2.autoSeparators = true
        Repeater {
            model: FormCard.AboutComponent.components
            delegate: FormCard.FormTextDelegate {
                required property var modelData
                text: modelData.name + " " + modelData.version
                description: modelData.description
            }
        }
    }
}
