// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QSet>
#include <QString>

namespace KDownloadManager
{
// Drops the entries of an aria2 session file whose gid is in finishedGids.
// The file is left untouched if it cannot be read or nothing has to be removed.
// Returns false only on a read or write failure.
bool pruneSessionFile(const QString &path, const QSet<QString> &finishedGids);
}
