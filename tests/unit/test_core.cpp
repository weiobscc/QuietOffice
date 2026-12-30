#include <QtTest>

#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>

#include "qo/core/FileStore.h"

using namespace qo::core;

class TestCore : public QObject {
    Q_OBJECT

private slots:
    void atomicWriteBackupAndRead();
    void readMissingFileFails();
};

void TestCore::atomicWriteBackupAndRead()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("sample.bin"));

    Error error;
    QVERIFY2(FileStore::writeFileAtomic(path, QByteArrayLiteral("first"), error),
             qPrintable(error.message));
    QVERIFY(error.isOk());
    QVERIFY(!QFileInfo::exists(path + QStringLiteral(".bak")));

    QByteArray data;
    QVERIFY2(FileStore::readFile(path, data, error), qPrintable(error.message));
    QCOMPARE(data, QByteArrayLiteral("first"));

    error = {};
    QVERIFY2(FileStore::writeFileAtomic(path, QByteArrayLiteral("second"), error),
             qPrintable(error.message));
    QVERIFY(QFileInfo::exists(path + QStringLiteral(".bak")));

    QVERIFY2(FileStore::readFile(path, data, error), qPrintable(error.message));
    QCOMPARE(data, QByteArrayLiteral("second"));
    QVERIFY2(FileStore::readFile(path + QStringLiteral(".bak"), data, error),
             qPrintable(error.message));
    QCOMPARE(data, QByteArrayLiteral("first"));

    error = {};
    QVERIFY2(FileStore::writeFileAtomic(path, QByteArrayLiteral("third"), error, false),
             qPrintable(error.message));
    QVERIFY2(FileStore::readFile(path, data, error), qPrintable(error.message));
    QCOMPARE(data, QByteArrayLiteral("third"));
    QVERIFY2(FileStore::readFile(path + QStringLiteral(".bak"), data, error),
             qPrintable(error.message));
    QCOMPARE(data, QByteArrayLiteral("first"));
}

void TestCore::readMissingFileFails()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    Error error;
    QByteArray data;
    QVERIFY(!FileStore::readFile(dir.filePath(QStringLiteral("missing.bin")), data, error));
    QVERIFY(!error.isOk());
}

QTEST_GUILESS_MAIN(TestCore)
#include "test_core.moc"
