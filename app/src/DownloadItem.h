// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDir>
#include <QMimeDatabase>
#include <QString>
#include <QUrl>

namespace KDownloadManager
{

struct DownloadItem {
    qint64 id = 0;
    QString gid;
    QString url;
    QString finalUrl;
    QString referrer;
    QString userAgent;
    QString filename;
    QString dir;
    QString mime;
    qint64 totalBytes = 0;
    qint64 completedBytes = 0;
    qint64 speed = 0;
    QString status = QStringLiteral("queued");
    QString errorCode;
    QString errorMessage;
    qint64 addedAt = 0;
    qint64 finishedAt = 0;

    [[nodiscard]] bool isLinkExpired() const
    {
        return errorCode == QStringLiteral("LINK_EXPIRED");
    }

    [[nodiscard]] double progress() const
    {
        if (totalBytes <= 0) {
            return status == QStringLiteral("completed") ? 1.0 : 0.0;
        }
        return qBound(0.0, static_cast<double>(completedBytes) / static_cast<double>(totalBytes), 1.0);
    }

    [[nodiscard]] qint64 etaSeconds() const
    {
        if (speed <= 0 || totalBytes <= 0 || completedBytes >= totalBytes) {
            return -1;
        }
        return (totalBytes - completedBytes) / speed;
    }

    [[nodiscard]] QString filePath() const
    {
        if (dir.isEmpty() || filename.isEmpty()) {
            return {};
        }
        return QDir(dir).filePath(filename);
    }

    [[nodiscard]] QString iconName() const
    {
        static const QMimeDatabase mimeDb;
        if (!mime.isEmpty()) {
            const QMimeType mimeType = mimeDb.mimeTypeForName(mime);
            if (mimeType.isValid()) {
                return mimeType.iconName();
            }
        }
        if (!filename.isEmpty()) {
            const QMimeType mimeType = mimeDb.mimeTypeForFile(filename, QMimeDatabase::MatchExtension);
            if (mimeType.isValid() && mimeType.name() != QStringLiteral("application/octet-stream")) {
                return mimeType.iconName();
            }
        }
        const QString pathName = QUrl(url).fileName();
        if (!pathName.isEmpty()) {
            const QMimeType mimeType = mimeDb.mimeTypeForFile(pathName, QMimeDatabase::MatchExtension);
            if (mimeType.isValid()) {
                return mimeType.iconName();
            }
        }
        return QStringLiteral("application-octet-stream");
    }
};

} // namespace KDownloadManager
