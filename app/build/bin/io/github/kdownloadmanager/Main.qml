// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import org.kde.ki18n
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard

Kirigami.ApplicationWindow {
    id: root

    width: 1000
    height: 640
    minimumWidth: Kirigami.Units.gridUnit * 24
    minimumHeight: Kirigami.Units.gridUnit * 20

    title: KI18n.i18n("KDownloadManager")

    property string currentFilter: "all"
    property string currentFilterTitle: KI18n.i18n("Todas")

    function selectFilter(filterId, filterTitle) {
        currentFilter = filterId
        currentFilterTitle = filterTitle
        while (pageStack.layers.depth > 1) {
            pageStack.layers.pop()
        }
    }

    function openPageLayer(component) {
        if (pageStack.layers.depth > 1) {
            pageStack.layers.pop()
        }
        pageStack.layers.push(component)
    }

    globalDrawer: Kirigami.GlobalDrawer {
        id: drawer
        title: KI18n.i18n("KDownloadManager")
        titleIcon: "folder-download"
        isMenu: false
        modal: !root.wideScreen
        collapsible: true
        collapsed: false

        actions: [
            Kirigami.Action {
                text: KI18n.i18n("Todas (%1)", 0)
                icon.name: "folder-download"
                checkable: true
                checked: root.currentFilter === "all" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("all", KI18n.i18n("Todas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Activas (%1)", 0)
                icon.name: "download"
                checkable: true
                checked: root.currentFilter === "active" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("active", KI18n.i18n("Activas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("En cola (%1)", 0)
                icon.name: "chronometer"
                checkable: true
                checked: root.currentFilter === "queued" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("queued", KI18n.i18n("En cola"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Pausadas (%1)", 0)
                icon.name: "media-playback-pause"
                checkable: true
                checked: root.currentFilter === "paused" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("paused", KI18n.i18n("Pausadas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Completadas (%1)", 0)
                icon.name: "checkmark"
                checkable: true
                checked: root.currentFilter === "completed" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("completed", KI18n.i18n("Completadas"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Con error (%1)", 0)
                icon.name: "dialog-error"
                checkable: true
                checked: root.currentFilter === "error" && root.pageStack.layers.depth === 1
                onTriggered: root.selectFilter("error", KI18n.i18n("Con error"))
            },
            Kirigami.Action {
                separator: true
            },
            Kirigami.Action {
                text: KI18n.i18n("Configuración")
                icon.name: "configure"
                onTriggered: root.showPassiveNotification(KI18n.i18n("La página de configuración se implementará en una fase posterior"))
            },
            Kirigami.Action {
                text: KI18n.i18n("Acerca de")
                icon.name: "help-about"
                onTriggered: root.openPageLayer(aboutPageComponent)
            }
        ]
    }

    pageStack.initialPage: DownloadsPage {
        title: root.currentFilterTitle
        onAddUrlRequested: root.showPassiveNotification(KI18n.i18n("El diálogo para añadir descargas se implementará en la siguiente fase"))
    }

    Component {
        id: aboutPageComponent
        FormCard.AboutPage {}
    }
}
