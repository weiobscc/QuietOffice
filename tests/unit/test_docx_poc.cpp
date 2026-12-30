#include <QtTest>

#include <QFile>
#include <QTemporaryDir>

#include "qo/ooxml/Package.h"
#include "qo/writer/DocxDocument.h"

using namespace qo;

namespace {

constexpr char kDocumentXml[] = R"(<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">
<w:body>
<w:p><w:pPr><w:jc w:val="center"/></w:pPr><w:r><w:rPr><w:b/></w:rPr><w:t>Hello</w:t></w:r></w:p>
<w:p><w:r><w:t>Before</w:t></w:r><w:bookmarkStart w:id="0" w:name="bm"/><w:r><w:t>Bookmark</w:t></w:r><w:bookmarkEnd w:id="0"/></w:p>
<w:tbl><w:tr><w:tc><w:p><w:r><w:t>Cell</w:t></w:r></w:p></w:tc></w:tr></w:tbl>
<w:p/>
<w:p><w:r><w:t>Last</w:t></w:r></w:p>
</w:body>
</w:document>)";

bool makeTestDocx(const QString& path)
{
    ooxml::Package package;
    package.setPart(QStringLiteral("[Content_Types].xml"),
                    QByteArrayLiteral("<?xml version=\"1.0\"?><Types/>"));
    package.setPart(QStringLiteral("_rels/.rels"),
                    QByteArrayLiteral("<?xml version=\"1.0\"?><Relationships/>"));
    package.setPart(QStringLiteral("word/document.xml"), QByteArray(kDocumentXml));
    package.setPart(QStringLiteral("customXml/item1.xml"),
                    QByteArrayLiteral("<customXml><keep>unknown part</keep></customXml>"));

    core::Error error;
    return package.save(path, error);
}

} // namespace

class TestDocxPoc : public QObject {
    Q_OBJECT

private slots:
    void classifiesBlocksAndPreservesUntouchedOnEdit();
};

void TestDocxPoc::classifiesBlocksAndPreservesUntouchedOnEdit()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString inputPath = dir.filePath(QStringLiteral("input.docx"));
    const QString outputPath = dir.filePath(QStringLiteral("output.docx"));
    QVERIFY(makeTestDocx(inputPath));

    core::Error error;
    writer::DocxDocument input;
    QVERIFY2(input.load(inputPath, error), qPrintable(error.message));

    const QList<writer::DocxBlock> originalBlocks = input.blockMap().blocks();
    QCOMPARE(originalBlocks.size(), 5);
    QCOMPARE(input.blockMap().editableParagraphCount(), 3);

    QCOMPARE(originalBlocks.at(0).kind, writer::BlockKind::Paragraph);
    QCOMPARE(originalBlocks.at(0).access, writer::BlockAccess::Editable);
    QCOMPARE(originalBlocks.at(1).kind, writer::BlockKind::Paragraph);
    QCOMPARE(originalBlocks.at(1).access, writer::BlockAccess::ReadOnly);
    QVERIFY(originalBlocks.at(1).readOnlyReason.contains(QStringLiteral("w:bookmarkStart")));
    QCOMPARE(originalBlocks.at(2).kind, writer::BlockKind::Table);
    QCOMPARE(originalBlocks.at(2).access, writer::BlockAccess::ReadOnly);
    QCOMPARE(originalBlocks.at(3).kind, writer::BlockKind::Paragraph);
    QCOMPARE(originalBlocks.at(3).access, writer::BlockAccess::Editable);
    QVERIFY(originalBlocks.at(3).selfClosing);
    QCOMPARE(originalBlocks.at(4).kind, writer::BlockKind::Paragraph);
    QCOMPARE(originalBlocks.at(4).access, writer::BlockAccess::Editable);

    error = {};
    QVERIFY(!input.blockMap().replaceParagraphText(1, QStringLiteral("blocked"), error));
    QVERIFY(!error.isOk());

    error = {};
    QVERIFY2(input.blockMap().replaceParagraphText(0, QStringLiteral("你好 & <QuietOffice>"), error),
             qPrintable(error.message));
    error = {};
    QVERIFY2(input.blockMap().replaceParagraphText(3, QStringLiteral("From self-closing"), error),
             qPrintable(error.message));
    QVERIFY2(input.save(outputPath, error, false), qPrintable(error.message));

    writer::DocxDocument output;
    error = {};
    QVERIFY2(output.load(outputPath, error), qPrintable(error.message));
    const auto& outputBlocks = output.blockMap().blocks();
    QCOMPARE(outputBlocks.size(), originalBlocks.size());

    // Unsupported blocks survive byte-for-byte.
    for (const int index : {1, 2, 4}) {
        QCOMPARE(outputBlocks.at(index).originalXml, originalBlocks.at(index).originalXml);
    }

    // Edited paragraph keeps its first paragraph/run properties and escapes text.
    const QByteArray edited = outputBlocks.at(0).originalXml;
    QVERIFY(edited.startsWith("<w:p>"));
    QVERIFY(edited.contains("<w:pPr><w:jc w:val=\"center\"/></w:pPr>"));
    QVERIFY(edited.contains("<w:rPr><w:b/></w:rPr>"));
    QVERIFY(edited.contains("你好 &amp; &lt;QuietOffice&gt;"));
    QVERIFY(edited.endsWith("</w:p>"));
    QVERIFY(edited != originalBlocks.at(0).originalXml);

    QVERIFY(outputBlocks.at(3).originalXml.contains("From self-closing"));
    QVERIFY(outputBlocks.at(3).originalXml.startsWith("<w:p>"));

    // Non-document package parts remain identical.
    ooxml::Package originalPackage;
    ooxml::Package outputPackage;
    error = {};
    QVERIFY2(originalPackage.load(inputPath, error), qPrintable(error.message));
    error = {};
    QVERIFY2(outputPackage.load(outputPath, error), qPrintable(error.message));
    for (const QString& name : originalPackage.partNames()) {
        if (name == QStringLiteral("word/document.xml")) {
            QVERIFY(outputPackage.part(name) != originalPackage.part(name));
        } else {
            QVERIFY2(outputPackage.contains(name), qPrintable(name));
            QCOMPARE(outputPackage.part(name), originalPackage.part(name));
        }
    }
}

QTEST_GUILESS_MAIN(TestDocxPoc)
#include "test_docx_poc.moc"
