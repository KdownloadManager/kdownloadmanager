// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Aria2Manager.h"
#include "Database.h"
#include "DownloadFilterModel.h"
#include "DownloadItem.h"
#include "DownloadModel.h"
#include "Formatter.h"

#include <QDir>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

using namespace KDownloadManager;

class KDownloadManagerTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_tempHome;

private Q_SLOTS:
    void initTestCase()
    {
        QVERIFY(m_tempHome.isValid());
        qputenv("HOME", m_tempHome.path().toUtf8());
        qputenv("XDG_DATA_HOME", (m_tempHome.path() + QStringLiteral("/.local/share")).toUtf8());
        QStandardPaths::setTestModeEnabled(true);
        const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
            + QStringLiteral("/kdownloadmanager");
        QDir(dataDir).removeRecursively();
    }

    void testSanitizeFilename()
    {
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral("  archivo.iso  ")),
                 QStringLiteral("archivo.iso"));
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral("dir/sub\\evil.bin")),
                 QStringLiteral("dir_sub_evil.bin"));
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral("...hidden..tar.gz")),
                 QStringLiteral("hidden.tar.gz"));
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral(".")), QString());
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral("..")), QString());
        QCOMPARE(Aria2Manager::sanitizeFilename(QStringLiteral("a\x01\x1f" "b.txt")),
                 QStringLiteral("ab.txt"));
    }

    void testDownloadItemCalculations()
    {
        DownloadItem item;
        item.dir = QStringLiteral("/tmp/downloads");
        item.filename = QStringLiteral("fedora.iso");
        item.totalBytes = 1000;
        item.completedBytes = 250;
        item.speed = 50;
        item.status = QStringLiteral("active");

        QCOMPARE(item.progress(), 0.25);
        QCOMPARE(item.etaSeconds(), 15);
        QCOMPARE(item.filePath(), QStringLiteral("/tmp/downloads/fedora.iso"));
        QVERIFY(!item.iconName().isEmpty());

        item.totalBytes = 0;
        item.status = QStringLiteral("completed");
        QCOMPARE(item.progress(), 1.0);
        QCOMPARE(item.etaSeconds(), -1);
    }

    void testDownloadModelAndFilter()
    {
        DownloadModel *model = DownloadModel::instance();
        DownloadFilterModel *filter = DownloadFilterModel::instance();

        DownloadItem a;
        a.id = 10;
        a.gid = QStringLiteral("gid-a");
        a.url = QStringLiteral("https://example.org/ubuntu.iso");
        a.filename = QStringLiteral("ubuntu.iso");
        a.status = QStringLiteral("active");
        a.speed = 1024;
        a.totalBytes = 4096;
        a.completedBytes = 2048;

        DownloadItem b;
        b.id = 11;
        b.gid = QStringLiteral("gid-b");
        b.url = QStringLiteral("https://mirror.test/archive.tar.gz");
        b.filename = QStringLiteral("archive.tar.gz");
        b.status = QStringLiteral("completed");
        b.totalBytes = 2048;
        b.completedBytes = 2048;

        DownloadItem c;
        c.id = 12;
        c.gid = QStringLiteral("gid-c");
        c.url = QStringLiteral("https://example.org/broken.zip");
        c.filename = QStringLiteral("broken.zip");
        c.status = QStringLiteral("error");
        c.errorMessage = QStringLiteral("404");

        model->setInitialItems({a, b, c});
        QCOMPARE(model->totalCount(), 3);
        QCOMPARE(model->activeCount(), 1);
        QCOMPARE(model->completedCount(), 1);
        QCOMPARE(model->errorCount(), 1);
        QCOMPARE(model->totalSpeed(), 1024);

        filter->setStatusFilter(QStringLiteral("all"));
        filter->setSearchQuery(QString());
        QCOMPARE(filter->rowCount(), 3);

        filter->setStatusFilter(QStringLiteral("active"));
        QCOMPARE(filter->rowCount(), 1);
        QCOMPARE(filter->get(0).value(QStringLiteral("filename")).toString(), QStringLiteral("ubuntu.iso"));

        filter->setStatusFilter(QStringLiteral("all"));
        filter->setSearchQuery(QStringLiteral("mirror.test"));
        QCOMPARE(filter->rowCount(), 1);
        QCOMPARE(filter->get(0).value(QStringLiteral("filename")).toString(), QStringLiteral("archive.tar.gz"));

        filter->setSearchQuery(QString());
        model->clearByStatus(QStringLiteral("completed"));
        QCOMPARE(model->totalCount(), 2);
        QCOMPARE(model->completedCount(), 0);

        QVERIFY(model->removeById(10));
        QCOMPARE(model->totalCount(), 1);
    }

    void testDatabaseRoundTrip()
    {
        Database *db = Database::instance();
        QVERIFY(db->open());
        QVERIFY(db->isOpen());

        DownloadItem item;
        item.gid = QStringLiteral("db-gid-1");
        item.url = QStringLiteral("https://example.org/file.bin");
        item.finalUrl = QStringLiteral("https://cdn.example.org/file.bin");
        item.referrer = QStringLiteral("https://example.org/");
        item.filename = QStringLiteral("file.bin");
        item.dir = QStringLiteral("/tmp/kdm");
        item.mime = QStringLiteral("application/octet-stream");
        item.totalBytes = 5000;
        item.completedBytes = 1000;
        item.status = QStringLiteral("paused");
        item.addedAt = 1700000000;

        const qint64 insertedId = db->insertDownload(item);
        QVERIFY(insertedId > 0);
        item.id = insertedId;

        item.completedBytes = 5000;
        item.status = QStringLiteral("completed");
        item.finishedAt = 1700000100;
        QVERIFY(db->updateDownload(item));

        const QVector<DownloadItem> loaded = db->loadDownloads();
        QCOMPARE(loaded.size(), 1);
        QCOMPARE(loaded.first().id, insertedId);
        QCOMPARE(loaded.first().finalUrl, item.finalUrl);
        QCOMPARE(loaded.first().status, QStringLiteral("completed"));

        QVERIFY(db->markCompletedRemoved());
        QVERIFY(db->loadDownloads().isEmpty());
        db->close();
    }

    void testFormatter()
    {
        Formatter *fmt = Formatter::instance();
        QCOMPARE(fmt->formatBytes(-1), QStringLiteral("Desconocido"));
        QVERIFY(!fmt->formatBytes(1024).isEmpty());
        QCOMPARE(fmt->formatSpeed(0), QStringLiteral("0 B/s"));
        QVERIFY(fmt->formatSpeed(2048).contains(QStringLiteral("/s")));
        QCOMPARE(fmt->formatDuration(-1), QString());
        QCOMPARE(fmt->formatDuration(0), QStringLiteral("0 s"));
        QVERIFY(!fmt->formatDuration(125).isEmpty());
    }
};

QTEST_MAIN(KDownloadManagerTest)
#include "tst_kdownloadmanager.moc"
