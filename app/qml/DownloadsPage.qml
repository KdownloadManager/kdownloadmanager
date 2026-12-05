// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import org.kde.ki18n
import org.kde.kirigami as Kirigami

Kirigami.ScrollablePage {
    id: page

    signal addUrlRequested()

    Kirigami.PlaceholderMessage {
        anchors.centerIn: parent
        width: parent.width - (Kirigami.Units.largeSpacing * 4)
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
