// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import org.kde.ki18n
import org.kde.kirigamiaddons.formcard as FormCard
import io.github.kdownloadmanager

FormCard.FormCardPage {
    id: settingsPage

    title: KI18n.i18n("Configuración")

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
            value: Settings.maxConcurrent
            onValueModified: Settings.maxConcurrent = value
        }

        FormCard.FormDelegateSeparator {
            above: maxConcurrentDelegate
            below: connectionsPerServerDelegate
        }

        FormCard.FormSpinBoxDelegate {
            id: connectionsPerServerDelegate
            label: KI18n.i18n("Conexiones por servidor")
            description: KI18n.i18n("Solo afecta a descargas nuevas")
            from: 1
            to: 16
            value: Settings.connectionsPerServer
            onValueModified: Settings.connectionsPerServer = value
        }

        FormCard.FormDelegateSeparator {
            above: connectionsPerServerDelegate
            below: speedLimitDelegate
        }

        FormCard.FormSpinBoxDelegate {
            id: speedLimitDelegate
            label: KI18n.i18n("Límite de velocidad (KiB/s)")
            description: KI18n.i18n("0 significa sin límite de velocidad")
            from: 0
            to: 1048576
            stepSize: 128
            value: Settings.speedLimitKiBps
            onValueModified: Settings.speedLimitKiBps = value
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
