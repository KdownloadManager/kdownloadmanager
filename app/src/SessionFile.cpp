// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SessionFile.h"

#include <QFile>
#include <QSaveFile>

namespace KDownloadManager
{
bool pruneSessionFile(const QString &path, const QSet<QString> &finishedGids)
{
    QFile source(path);
    if (!source.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray data = source.readAll();
    if (source.error() != QFileDevice::NoError) {
        return false;
    }
    source.close();

    // An entry is a URI line followed by option lines that start with a space.
    QByteArray kept;
    QByteArray entry;
    bool drop = false;
    bool changed = false;
    const auto flush = [&]() {
        if (drop) {
            changed = true;
        } else {
            kept += entry;
        }
        entry.clear();
        drop = false;
    };

    qsizetype start = 0;
    while (start < data.size()) {
        const qsizetype newline = data.indexOf('\n', start);
        const qsizetype end = newline < 0 ? data.size() : newline + 1;
        const QByteArray line = data.mid(start, end - start);
        start = end;

        if (!line.startsWith(' ')) {
            flush();
        } else if (line.startsWith(" gid=")) {
            drop = finishedGids.contains(QString::fromLatin1(line.mid(5).trimmed()));
        }
        entry += line;
    }
    flush();

    if (!changed) {
        return true;
    }

    QSaveFile target(path);
    if (!target.open(QIODevice::WriteOnly)) {
        return false;
    }
    target.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    return target.write(kept) == kept.size() && target.commit();
}
}
