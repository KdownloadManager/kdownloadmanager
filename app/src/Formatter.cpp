// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Formatter.h"

#include <KLocalizedString>

namespace KDownloadManager
{

Formatter::Formatter(QObject *parent)
    : QObject(parent)
{
}

Formatter *Formatter::create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    auto *inst = instance();
    ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
    return inst;
}

Formatter *Formatter::instance()
{
    static Formatter inst;
    return &inst;
}

QString Formatter::formatBytes(qint64 bytes) const
{
    if (bytes < 0) {
        return i18n("Desconocido");
    }
    return m_format.formatByteSize(static_cast<double>(bytes));
}

QString Formatter::formatSpeed(qint64 bytesPerSecond) const
{
    if (bytesPerSecond <= 0) {
        return i18n("0 B/s");
    }
    return i18n("%1/s", m_format.formatByteSize(static_cast<double>(bytesPerSecond)));
}

QString Formatter::formatDuration(qint64 seconds) const
{
    if (seconds < 0) {
        return QString();
    }
    if (seconds == 0) {
        return i18n("0 s");
    }
    return m_format.formatDuration(static_cast<quint64>(seconds) * 1000ULL, KFormat::AbbreviatedDuration);
}

} // namespace KDownloadManager
