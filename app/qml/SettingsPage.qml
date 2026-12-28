// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import org.kde.ki18n
import org.kde.kirigamiaddons.formcard as FormCard
import io.github.kdownloadmanager

FormCard.FormCardPage {
    id: settingsPage

    title: KI18n.i18n("Configuración")

    Component.onCompleted: BrowserIntegration.check()

    FormCard.FormHeader {
        title: KI18n.i18n("Conexión con el navegador")
    }

    FormCard.FormCard {
        FormCard.FormTextDelegate {
            text: BrowserIntegration.problems.length === 0
                ? KI18n.i18n("Todo en orden")
                : KI18n.i18n("Hay algo que arreglar")
            description: BrowserIntegration.repairError.length > 0
                ? BrowserIntegration.repairError
                : BrowserIntegration.problems.length === 0
                    ? KI18n.i18n("Si la extensión no conecta, pulsa «Reparar» y reinicia el navegador.")
                    : BrowserIntegration.problems.join("\n")
        }

        FormCard.FormButtonDelegate {
            text: KI18n.i18n("Reparar conexión")
            icon.name: "tools-wizard"
            onClicked: BrowserIntegration.repair()
        }

        FormCard.FormButtonDelegate {
            text: KI18n.i18n("Comprobar de nuevo")
            icon.name: "view-refresh"
            onClicked: BrowserIntegration.check()
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("General")
    }

    FormCard.FormCard {
        FormCard.FormFolderDelegate {
            id: downloadDirDelegate
            label: KI18n.i18n("Carpeta de descargas")
            currentFolder: "file://" + Settings.downloadDir
            onAccepted: {
                const path = DownloadModel.localFileFromUrl(selectedFolder)
                if (path.length > 0 && path !== Settings.downloadDir) {
                    Settings.downloadDir = path
                }
            }
        }

        FormCard.FormDelegateSeparator {
            above: downloadDirDelegate
            below: closeToTrayDelegate
        }

        FormCard.FormSwitchDelegate {
            id: closeToTrayDelegate
            text: KI18n.i18n("Cerrar a la bandeja")
            description: KI18n.i18n("Mantiene la aplicación en la bandeja del sistema al cerrar la ventana")
            checked: Settings.closeToTray
            onToggled: Settings.closeToTray = checked
        }

        FormCard.FormDelegateSeparator {
            above: closeToTrayDelegate
            below: startMinimizedDelegate
        }

        FormCard.FormSwitchDelegate {
            id: startMinimizedDelegate
            text: KI18n.i18n("Iniciar minimizado")
            description: KI18n.i18n("Arranca con la ventana oculta en la bandeja del sistema")
            checked: Settings.startMinimized
            onToggled: Settings.startMinimized = checked
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Descargas")
    }

    FormCard.FormCard {
        FormCard.FormSpinBoxDelegate {
            id: maxConcurrentDelegate
            label: KI18n.i18n("Descargas simultáneas")
            from: 1
            to: 10
            property bool ready: false
            onValueChanged: if (ready) Settings.maxConcurrent = value
            // Se asigna al final, cuando from/to ya limitan bien el valor.
            Component.onCompleted: {
                value = Settings.maxConcurrent
                ready = true
            }
        }

        FormCard.FormDelegateSeparator {
            above: maxConcurrentDelegate
            below: connectionsPerServerDelegate
        }

        FormCard.FormSpinBoxDelegate {
            id: connectionsPerServerDelegate
            label: KI18n.i18n("Conexiones por servidor (descargas nuevas)")
            from: 1
            to: 16
            property bool ready: false
            onValueChanged: if (ready) Settings.connectionsPerServer = value
            // Se asigna al final, cuando from/to ya limitan bien el valor.
            Component.onCompleted: {
                value = Settings.connectionsPerServer
                ready = true
            }
        }

        FormCard.FormDelegateSeparator {
            above: connectionsPerServerDelegate
            below: speedLimitDelegate
        }

        FormCard.FormSpinBoxDelegate {
            id: speedLimitDelegate
            label: KI18n.i18n("Límite en KiB/s (0 = sin límite)")
            from: 0
            to: 1048576
            stepSize: 128
            property bool ready: false
            onValueChanged: if (ready) Settings.speedLimitKiBps = value
            // Se asigna al final, cuando from/to ya limitan bien el valor.
            Component.onCompleted: {
                value = Settings.speedLimitKiBps
                ready = true
            }
        }
    }

    FormCard.FormHeader {
        title: KI18n.i18n("Notificaciones")
    }

    FormCard.FormCard {
        FormCard.FormSwitchDelegate {
            id: notifyFinishDelegate
            text: KI18n.i18n("Al completar una descarga")
            description: KI18n.i18n("Muestra una notificación cuando finaliza correctamente")
            checked: Settings.notifyOnFinish
            onToggled: Settings.notifyOnFinish = checked
        }

        FormCard.FormDelegateSeparator {
            above: notifyFinishDelegate
            below: notifyErrorDelegate
        }

        FormCard.FormSwitchDelegate {
            id: notifyErrorDelegate
            text: KI18n.i18n("Al fallar una descarga")
            description: KI18n.i18n("Muestra una notificación si se produce un error")
            checked: Settings.notifyOnError
            onToggled: Settings.notifyOnError = checked
        }
    }
}
