// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "BrowserIntegration.h"
#include <QTemporaryDir>
#include "Aria2Manager.h"
#include "Database.h"
#include "DbusAdaptor.h"
#include "DownloadFilterModel.h"
#include "DownloadItem.h"
#include "DownloadModel.h"
#include "Formatter.h"
#include "NativeHost.h"
#include "SessionFile.h"

#include <QDir>
#include <QSqlDatabase>
#include <QSqlQuery>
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
    void repairsBrowserRegistration()
    {
        QTemporaryDir tmp;
        const QString home = tmp.filePath(QStringLiteral("home"));
        const QString bin = tmp.filePath(QStringLiteral("bin con espacios"));
        QDir().mkpath(home + QStringLiteral("/.mozilla"));
        QDir().mkpath(home + QStringLiteral("/.config/chromium"));
        QDir().mkpath(bin);

        KDownloadManager::BrowserIntegration integration(home, bin, tmp.path());
        QVERIFY(!integration.repair()); // falta el wrapper

        QFile wrapper(bin + QStringLiteral("/kdownloadmanager-native-host"));
        QVERIFY(wrapper.open(QIODevice::WriteOnly));
        wrapper.close();
        wrapper.setPermissions(QFileDevice::ReadOwner | QFileDevice::ExeOwner);
        QVERIFY(integration.repair());
        QVERIFY(integration.problems().filter(QStringLiteral("Firefox")).isEmpty());
        QVERIFY(integration.problems().filter(QStringLiteral("Chromium")).isEmpty());

        QVERIFY(wrapper.remove());
        integration.check();
        QCOMPARE(integration.problems().filter(QStringLiteral("Firefox")).size(), 1);
    }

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

    void testSessionPruning()
    {
        QTemporaryDir tmp;
        const QString path = tmp.filePath(QStringLiteral("aria2.session"));
        QVERIFY(!pruneSessionFile(path, {QStringLiteral("aaaa")}));
        QVERIFY(!QFile::exists(path));

        const auto write = [&path](const QByteArray &data) {
            QFile file(path);
            return file.open(QIODevice::WriteOnly) && file.write(data) == data.size();
        };
        const auto read = [&path]() {
            QFile file(path);
            return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray("unreadable");
        };

        QVERIFY(write(""));
        QVERIFY(pruneSessionFile(path, {QStringLiteral("aaaa")}));
        QCOMPARE(read(), QByteArray());

        const QByteArray completed = "http://h/done\n gid=aaaa\n dir=/tmp\n";
        const QByteArray active = "http://h/active\thttp://m/active\n gid=bbbb\n header=Cookie: a=1\n";
        const QByteArray cancelled = "http://h/cancelled\n dir=/tmp\n gid=cccc\n";
        const QByteArray paused = "http://h/paused\n gid=dddd\n pause=true\n";
        const QByteArray unknown = "http://h/unknown\n gid=eeee\n";
        QVERIFY(write(completed + active + cancelled + paused + unknown));
        QVERIFY(pruneSessionFile(path, {QStringLiteral("aaaa"), QStringLiteral("cccc")}));
        QCOMPARE(read(), active + paused + unknown);
        QCOMPARE(QFile::permissions(path) & (QFileDevice::ReadGroup | QFileDevice::ReadOther), QFileDevice::Permissions());
    }

    void testDatabaseMigration()
    {
        const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
            + QStringLiteral("/kdownloadmanager");
        const QString dbPath = dataDir + QStringLiteral("/kdownloadmanager.db");
        Database *db = Database::instance();
        db->close();
        QDir().mkpath(dataDir);
        QFile::remove(dbPath);
        QFile::remove(dbPath + QStringLiteral("-wal"));
        QFile::remove(dbPath + QStringLiteral("-shm"));
        {
            // Schema as shipped in 0.1.2, without user_agent.
            QSqlDatabase old = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("old"));
            old.setDatabaseName(dbPath);
            QVERIFY(old.open());
            QSqlQuery q(old);
            QVERIFY(q.exec(QStringLiteral(
                "CREATE TABLE downloads (id INTEGER PRIMARY KEY AUTOINCREMENT, gid TEXT, url TEXT, "
                "final_url TEXT, referrer TEXT, filename TEXT, dir TEXT, mime TEXT, total_bytes INTEGER, "
                "completed_bytes INTEGER, status TEXT, error_code TEXT, error_message TEXT, "
                "added_at INTEGER, finished_at INTEGER)")));
            QVERIFY(q.exec(QStringLiteral(
                "INSERT INTO downloads (gid, url, filename, status) VALUES "
                "('g1', 'http://h/a', 'a', 'paused'), ('g2', 'http://h/b', 'b', 'completed'), "
                "('g3', 'http://h/c', 'c', 'removed'), ('g4', 'http://h/d', 'd', 'removed'), "
                "('g4', 'http://h/d', 'd', 'active')")));
            old.close();
        }
        QSqlDatabase::removeDatabase(QStringLiteral("old"));

        QVERIFY(db->open());
        auto items = db->loadDownloads();
        QCOMPARE(items.size(), 3);
        DownloadItem item = items.last();
        QCOMPARE(item.url, QStringLiteral("http://h/a"));
        QVERIFY(item.userAgent.isEmpty());

        const auto finished = db->finishedGids();
        QVERIFY(finished.has_value());
        QCOMPARE(*finished, (QSet<QString>{QStringLiteral("g2"), QStringLiteral("g3")}));

        item.url = QStringLiteral("http://h/new");
        item.referrer = QStringLiteral("http://h/page");
        item.userAgent = QStringLiteral("TestAgent/1.0");
        QVERIFY(db->updateDownload(item));
        db->close();
        QVERIFY(!db->finishedGids().has_value());
        QVERIFY(db->open()); // a second run must not try to add the column again
        items = db->loadDownloads();
        QCOMPARE(items.last().url, item.url);
        QCOMPARE(items.last().referrer, item.referrer);
        QCOMPARE(items.last().userAgent, item.userAgent);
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

    void testExpiredLinkClassification()
    {
        // HTTP 401 (aria2 errorCode 24)
        QVERIFY(Aria2Manager::isExpiredLinkError(QStringLiteral("24"), QStringLiteral("Authorization failed.")));
        // HTTP 403 (aria2 errorCode 22)
        QVERIFY(Aria2Manager::isExpiredLinkError(QStringLiteral("22"), QStringLiteral("El estado de la respuesta no es satisfactorio. estado=403")));
        // HTTP 404 (aria2 errorCode 3)
        QVERIFY(Aria2Manager::isExpiredLinkError(QStringLiteral("3"), QStringLiteral("Resource not found")));
        // HTTP 410 (aria2 errorCode 22)
        QVERIFY(Aria2Manager::isExpiredLinkError(QStringLiteral("22"), QStringLiteral("The response status is not successful. status=410")));

        // Network / timeout / DNS / 5xx errors must NOT be classified as expired
        QVERIFY(!Aria2Manager::isExpiredLinkError(QStringLiteral("2"), QStringLiteral("Timeout")));
        QVERIFY(!Aria2Manager::isExpiredLinkError(QStringLiteral("19"), QStringLiteral("Name resolution failed")));
        QVERIFY(!Aria2Manager::isExpiredLinkError(QStringLiteral("22"), QStringLiteral("The response status is not successful. status=503")));

        DownloadItem expiredItem;
        expiredItem.errorCode = QStringLiteral("LINK_EXPIRED");
        QVERIFY(expiredItem.isLinkExpired());

        DownloadItem normalError;
        normalError.errorCode = QStringLiteral("2");
        QVERIFY(!normalError.isLinkExpired());
    }

    void testRefreshLinkValidation()
    {
        DownloadItem item;
        item.filename = QStringLiteral("ubuntu.iso");
        item.totalBytes = 1024 * 1024;

        const QString urlMatch = QStringLiteral("https://cdn.example.org/ubuntu.iso?token=new");
        const QVariantMap ok = Aria2Manager::evaluateRefreshLink(item, urlMatch, QStringLiteral("ubuntu.iso"), 1024 * 1024, true);
        QVERIFY(ok.value(QStringLiteral("matches")).toBool());
        QVERIFY(!ok.value(QStringLiteral("nameMismatch")).toBool());
        QVERIFY(!ok.value(QStringLiteral("sizeMismatch")).toBool());
        QVERIFY(!ok.value(QStringLiteral("noRange")).toBool());

        const QVariantMap diffName = Aria2Manager::evaluateRefreshLink(item, urlMatch, QStringLiteral("fedora.iso"), 1024 * 1024, true);
        QVERIFY(!diffName.value(QStringLiteral("matches")).toBool());
        QVERIFY(diffName.value(QStringLiteral("nameMismatch")).toBool());

        const QVariantMap diffSize = Aria2Manager::evaluateRefreshLink(item, urlMatch, QStringLiteral("ubuntu.iso"), 2048, true);
        QVERIFY(!diffSize.value(QStringLiteral("matches")).toBool());
        QVERIFY(diffSize.value(QStringLiteral("sizeMismatch")).toBool());

        const QVariantMap unknownSize = Aria2Manager::evaluateRefreshLink(item, urlMatch, QStringLiteral("ubuntu.iso"), -1, true);
        QVERIFY(unknownSize.value(QStringLiteral("matches")).toBool());
        QVERIFY(!unknownSize.value(QStringLiteral("sizeMismatch")).toBool());

        const QVariantMap noRange = Aria2Manager::evaluateRefreshLink(item, urlMatch, QStringLiteral("ubuntu.iso"), 1024 * 1024, false);
        QVERIFY(!noRange.value(QStringLiteral("matches")).toBool());
        QVERIFY(noRange.value(QStringLiteral("noRange")).toBool());
    }

    void testRefreshProtocolAndDbus()
    {
        const QJsonObject pongNull = NativeHost::buildPongMessage(QStringLiteral("0.1.0"), true);
        QCOMPARE(pongNull.value(QStringLiteral("type")).toString(), QStringLiteral("pong"));
        QVERIFY(pongNull.value(QStringLiteral("appRunning")).toBool());
        QVERIFY(pongNull.value(QStringLiteral("pendingRefresh")).isNull());

        const QJsonObject pongPending = NativeHost::buildPongMessage(
            QStringLiteral("0.1.0"), true, 42, QStringLiteral("distro.iso"));
        QVERIFY(pongPending.value(QStringLiteral("pendingRefresh")).isObject());
        QCOMPARE(pongPending.value(QStringLiteral("pendingRefresh")).toObject().value(QStringLiteral("downloadId")).toInteger(), 42);
        QCOMPARE(pongPending.value(QStringLiteral("pendingRefresh")).toObject().value(QStringLiteral("filename")).toString(),
                 QStringLiteral("distro.iso"));

        QObject host;
        DbusAdaptor adaptor(&host);

        DownloadItem errItem;
        errItem.id = 99;
        errItem.filename = QStringLiteral("expired.bin");
        errItem.dir = QStringLiteral("/tmp/kdm");
        errItem.url = QStringLiteral("https://example.org/old.bin");
        errItem.status = QStringLiteral("error");
        errItem.errorCode = QStringLiteral("LINK_EXPIRED");
        DownloadModel::instance()->addOrUpdateItem(errItem);

        QVERIFY(adaptor.ArmRefresh(99));
        const QVariantMap pending = adaptor.PendingRefresh();
        QCOMPARE(pending.value(QStringLiteral("downloadId")).toLongLong(), 99);
        QCOMPARE(pending.value(QStringLiteral("filename")).toString(), QStringLiteral("expired.bin"));

        QString result;
        QVERIFY(!adaptor.RefreshDownload({
            {QStringLiteral("url"), QStringLiteral("https://example.org/new.bin")},
            {QStringLiteral("refreshFor"), 9999},
        }, result));
        QVERIFY(result.startsWith(QStringLiteral("NO_PENDING_REFRESH:")));

        QVERIFY(adaptor.RefreshDownload({
            {QStringLiteral("url"), QStringLiteral("https://example.org/new.bin")},
            {QStringLiteral("refreshFor"), 99},
        }, result));
        QCOMPARE(result, QStringLiteral("99"));
        QCOMPARE(Aria2Manager::instance()->pendingRefreshId(), -1);
    }
};

QTEST_MAIN(KDownloadManagerTest)
#include "tst_kdownloadmanager.moc"
