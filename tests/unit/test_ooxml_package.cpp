#include <QtTest>

#include <QFile>
#include <QTemporaryDir>

#include "qo/ooxml/Package.h"

using namespace qo;
using namespace qo::ooxml;

class TestPackage : public QObject {
    Q_OBJECT

private slots:
    void roundTripPreservesParts();
    void rejectsNonZipFile();
};

void TestPackage::roundTripPreservesParts()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("sample.docx"));

    const QByteArray contentTypes = QByteArrayLiteral(
        "<?xml version=\"1.0\"?><Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\"/>");
    const QByteArray rels = QByteArrayLiteral("<?xml version=\"1.0\"?><Relationships/>");
    const QByteArray document = QByteArrayLiteral("<w:document><w:body/></w:document>");
    const QByteArray unknown = QByteArrayLiteral(
        "<?xml version=\"1.0\"?><customXml><item id=\"7\">preserve me</item></customXml>");

    Package package;
    package.setPart(QStringLiteral("[Content_Types].xml"), contentTypes);
    package.setPart(QStringLiteral("_rels/.rels"), rels);
    package.setPart(QStringLiteral("word/document.xml"), document);
    package.setPart(QStringLiteral("customXml/item1.xml"), unknown);

    core::Error error;
    QVERIFY2(package.save(path, error), qPrintable(error.message));

    Package loaded;
    QVERIFY2(loaded.load(path, error), qPrintable(error.message));
    QCOMPARE(loaded.partCount(), 4);
    QCOMPARE(loaded.partNames(),
             QStringList({QStringLiteral("[Content_Types].xml"), QStringLiteral("_rels/.rels"),
                          QStringLiteral("word/document.xml"),
                          QStringLiteral("customXml/item1.xml")}));
    QCOMPARE(loaded.part(QStringLiteral("[Content_Types].xml")), contentTypes);
    QCOMPARE(loaded.part(QStringLiteral("_rels/.rels")), rels);
    QCOMPARE(loaded.part(QStringLiteral("word/document.xml")), document);
    QCOMPARE(loaded.part(QStringLiteral("customXml/item1.xml")), unknown);
    QVERIFY(!loaded.isDirty(QStringLiteral("word/document.xml")));

    const QByteArray patched = QByteArrayLiteral(
        "<w:document><w:body><w:p><w:r><w:t>changed</w:t></w:r></w:p></w:body></w:document>");
    loaded.setPart(QStringLiteral("word/document.xml"), patched);
    QVERIFY(loaded.isDirty(QStringLiteral("word/document.xml")));
    QVERIFY(!loaded.isDirty(QStringLiteral("customXml/item1.xml")));

    const QString savedPath = dir.filePath(QStringLiteral("patched.docx"));
    error = {};
    QVERIFY2(loaded.save(savedPath, error), qPrintable(error.message));

    Package reopened;
    QVERIFY2(reopened.load(savedPath, error), qPrintable(error.message));
    QCOMPARE(reopened.part(QStringLiteral("word/document.xml")), patched);
    QCOMPARE(reopened.part(QStringLiteral("customXml/item1.xml")), unknown);
    QCOMPARE(reopened.part(QStringLiteral("[Content_Types].xml")), contentTypes);
    QCOMPARE(reopened.part(QStringLiteral("_rels/.rels")), rels);
}

void TestPackage::rejectsNonZipFile()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("not-a-zip.docx"));

    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("this is not a zip archive");
    file.close();

    Package package;
    core::Error error;
    QVERIFY(!package.load(path, error));
    QVERIFY(!error.isOk());
}

QTEST_GUILESS_MAIN(TestPackage)
#include "test_ooxml_package.moc"
