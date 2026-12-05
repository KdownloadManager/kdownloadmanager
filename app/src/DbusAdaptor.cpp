// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "DbusAdaptor.h"
#include "Aria2Manager.h"
#include "DownloadModel.h"
#include "TrayIcon.h"

#include <KLocalizedString>

#include <QCoreApplication>
#include <QUrl>

namespace KDownloadManager
{

DbusAdaptor::DbusAdaptor(QObject *parent)
    : QDBusAbstractAdaptor(parent)
{
}

QString DbusAdaptor::Ping()
{
    return QCoreApplication::applicationVersion();
}

bool DbusAdaptor::AddDownload(const QVariantMap &params, QString &result)
{
    const QString rawUrl = params.value(QStringLiteral("url")).toString().trimmed();
    const QString finalUrl = params.value(QStringLiteral("finalUrl")).toString().trimmed();
    const QString effectiveUrl = !finalUrl.isEmpty() ? finalUrl : rawUrl;

    if (effectiveUrl.isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL de descarga está vacía");
        return false;
    }

    const QUrl parsed(effectiveUrl);
    if (!parsed.isValid() || parsed.scheme().isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL proporcionada no es válida");
        return false;
    }

    if (parsed.scheme() != QStringLiteral("http") && parsed.scheme() != QStringLiteral("https")) {
        result = QStringLiteral("UNSUPPORTED_SCHEME:")
            + i18n("Esquema no compatible: %1", parsed.scheme());
        return false;
    }

    if (parsed.host().isEmpty()) {
        result = QStringLiteral("INVALID_URL:") + i18n("La URL no contiene un nombre de host válido");
        return false;
    }

    Aria2Manager *aria2 = Aria2Manager::instance();
    if (!aria2->aria2Error().isEmpty()) {
        result = QStringLiteral("ARIA2_ERROR:") + aria2->aria2Error();
        return false;
    }

    const QString dir = params.value(QStringLiteral("dir")).toString().trimmed();
    const QString effectiveDir = dir.isEmpty() ? DownloadModel::instance()->defaultDownloadDir() : dir;
    const QString filename = params.value(QStringLiteral("filename")).toString();
    const QString referrer = params.value(QStringLiteral("referrer")).toString();
    const QString userAgent = params.value(QStringLiteral("userAgent")).toString();
    const QString cookies = params.value(QStringLiteral("cookies")).toString();
    const QString mime = params.value(QStringLiteral("mime")).toString();
    const qint64 fileSize = params.contains(QStringLiteral("fileSize"))
        ? params.value(QStringLiteral("fileSize")).toLongLong()
        : -1;

    const qint64 id = aria2->addDownload(rawUrl.isEmpty() ? effectiveUrl : rawUrl,
                                         effectiveDir,
                                         filename,
                                         referrer,
                                         userAgent,
                                         cookies,
                                         mime,
                                         fileSize,
                                         finalUrl);
    if (id <= 0) {
        result = QStringLiteral("ARIA2_ERROR:") + i18n("No se pudo añadir la descarga a aria2");
        return false;
    }

    result = QString::number(id);
    return true;
}

void DbusAdaptor::ShowWindow()
{
    TrayIcon::instance()->showWindow();
}

} // namespace KDownloadManager
