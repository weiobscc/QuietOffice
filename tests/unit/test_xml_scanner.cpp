#include <QtTest>

#include "qo/ooxml/XmlByteScanner.h"

using namespace qo;
using namespace qo::ooxml;

class TestXmlScanner : public QObject {
    Q_OBJECT

private slots:
    void findsOnlyDirectBodyChildren();
    void collectsElementNames();
    void rejectsMalformedXml();
};

void TestXmlScanner::findsOnlyDirectBodyChildren()
{
    const QByteArray xml = QByteArrayLiteral(
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<w:document xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\">"
        "<w:body>\n"
        "  <w:p w:rsidR=\"00A1\" data-x=\"a>b\"><w:r><w:t>Hello &amp; world</w:t></w:r></w:p>\n"
        "  <!-- a comment with <w:p>fake</w:p> -->\n"
        "  <w:tbl><w:tr><w:tc><w:p><w:r><w:t>nested</w:t></w:r></w:p></w:tc></w:tr></w:tbl>\n"
        "  <w:p/>\n"
        "  <w:p><w:r><w:t><![CDATA[<w:p>not a tag</w:p>]]></w:t></w:r></w:p>\n"
        "  <w:sdt><w:sdtContent><w:p><w:r><w:t>inside sdt</w:t></w:r></w:p></w:sdtContent></w:sdt>\n"
        "  <w:sectPr/>\n"
        "</w:body></w:document>");

    QList<XmlBlockRange> blocks;
    core::Error error;
    QVERIFY2(XmlByteScanner::scanChildren(xml, QStringLiteral("w:body"), blocks, error),
             qPrintable(error.message));

    QCOMPARE(blocks.size(), 6);
    const QStringList expectedNames = {
        QStringLiteral("w:p"), QStringLiteral("w:tbl"), QStringLiteral("w:p"),
        QStringLiteral("w:p"), QStringLiteral("w:sdt"), QStringLiteral("w:sectPr"),
    };
    for (int i = 0; i < blocks.size(); ++i) {
        QCOMPARE(blocks.at(i).name, expectedNames.at(i));
        if (i > 0) {
            QVERIFY(blocks.at(i - 1).end <= blocks.at(i).start);
        }
        QVERIFY(blocks.at(i).start >= 0);
        QVERIFY(blocks.at(i).end > blocks.at(i).start);
    }

    const auto slice = [&](int index) {
        return xml.mid(blocks.at(index).start, blocks.at(index).end - blocks.at(index).start);
    };
    QVERIFY(slice(0).startsWith("<w:p w:rsidR="));
    QVERIFY(slice(0).endsWith("</w:p>"));
    QVERIFY(slice(0).contains("data-x=\"a>b\""));
    QVERIFY(slice(1).startsWith("<w:tbl>"));
    QVERIFY(slice(1).endsWith("</w:tbl>"));
    QCOMPARE(slice(2), QByteArrayLiteral("<w:p/>"));
    QVERIFY(blocks.at(2).selfClosing);
    QVERIFY(slice(3).contains("<![CDATA[<w:p>not a tag</w:p>]]>"));
    QVERIFY(slice(4).startsWith("<w:sdt>"));
    QVERIFY(!slice(4).contains("<w:body"));
    QCOMPARE(slice(5), QByteArrayLiteral("<w:sectPr/>"));
}

void TestXmlScanner::collectsElementNames()
{
    QStringList names;
    core::Error error;
    QVERIFY2(XmlByteScanner::collectElementNames(
                 QByteArrayLiteral("<w:p><w:r><w:rPr><w:b/></w:rPr><w:t>x</w:t></w:r></w:p>"),
                 names, error),
             qPrintable(error.message));
    QCOMPARE(names, QStringList({QStringLiteral("w:p"), QStringLiteral("w:r"),
                                 QStringLiteral("w:rPr"), QStringLiteral("w:b"),
                                 QStringLiteral("w:t")}));
}

void TestXmlScanner::rejectsMalformedXml()
{
    QList<XmlBlockRange> blocks;
    core::Error error;
    QVERIFY(!XmlByteScanner::scanChildren(
        QByteArrayLiteral("<w:document><w:body><w:p></w:r></w:body></w:document>"),
        QStringLiteral("w:body"), blocks, error));
    QVERIFY(!error.isOk());

    error = {};
    QVERIFY(!XmlByteScanner::scanChildren(
        QByteArrayLiteral("<w:document><w:p/></w:document>"), QStringLiteral("w:body"), blocks,
        error));
    QVERIFY(!error.isOk());

    error = {};
    QVERIFY(!XmlByteScanner::scanChildren(
        QByteArrayLiteral("<w:body><w:p attr=\"unterminated></w:p></w:body>"),
        QStringLiteral("w:body"), blocks, error));
    QVERIFY(!error.isOk());
}

QTEST_GUILESS_MAIN(TestXmlScanner)
#include "test_xml_scanner.moc"
