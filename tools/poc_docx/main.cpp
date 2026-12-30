#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFileInfo>
#include <QStringConverter>
#include <QTextStream>

#include "qo/core/Error.h"
#include "qo/ooxml/Package.h"
#include "qo/writer/DocxDocument.h"

using namespace qo;

namespace {

constexpr auto kDocumentPart = "word/document.xml";

QString accessName(writer::BlockAccess access)
{
    switch (access) {
    case writer::BlockAccess::Editable:
        return QStringLiteral("editable");
    case writer::BlockAccess::ReadOnly:
        return QStringLiteral("readonly");
    case writer::BlockAccess::Placeholder:
        return QStringLiteral("placeholder");
    }
    return QStringLiteral("unknown");
}

QString kindName(writer::BlockKind kind)
{
    switch (kind) {
    case writer::BlockKind::Paragraph:
        return QStringLiteral("paragraph");
    case writer::BlockKind::Table:
        return QStringLiteral("table");
    case writer::BlockKind::Unsupported:
        return QStringLiteral("unsupported");
    }
    return QStringLiteral("unknown");
}

QString sha256Hex(const QByteArray& data)
{
    return QString::fromLatin1(QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex());
}

QString preview(const QByteArray& data)
{
    QString text = QString::fromUtf8(data.left(72)).simplified();
    if (data.size() > 72) {
        text += QStringLiteral(" ...");
    }
    return text;
}

void printUsage(QTextStream& out)
{
    out << "QuietOffice POC - DOCX block preservation probe\n\n"
        << "Usage:\n"
        << "  qo_poc_docx inspect <file.docx>\n"
        << "  qo_poc_docx replace <input.docx> <output.docx> <block-index> <new-text>\n\n"
        << "The replace command only accepts editable paragraphs reported by inspect.\n"
        << "It rewrites that block as one run, preserves other blocks byte-for-byte,\n"
        << "and verifies unchanged blocks and non-document package parts after saving.\n";
}

int doInspect(const QString& path, QTextStream& out, QTextStream& err)
{
    core::Error error;
    writer::DocxDocument document;
    if (!document.load(path, error)) {
        err << "ERROR: " << error.message << '\n';
        return 1;
    }

    const auto& blocks = document.blockMap().blocks();
    out << "File: " << QFileInfo(path).absoluteFilePath() << '\n';
    out << "Blocks: " << blocks.size()
        << " | editable paragraphs: " << document.blockMap().editableParagraphCount() << "\n\n";
    out << "idx  access       kind         element  bytes  range          detail\n";
    for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
        const auto& block = blocks.at(i);
        const QString detail = block.access == writer::BlockAccess::Editable
                                   ? preview(block.originalXml)
                                   : block.readOnlyReason;
        out << qSetFieldWidth(3) << Qt::left << i << qSetFieldWidth(0) << "  "
            << qSetFieldWidth(11) << accessName(block.access) << qSetFieldWidth(0) << "  "
            << qSetFieldWidth(11) << kindName(block.kind) << qSetFieldWidth(0) << "  "
            << qSetFieldWidth(7) << block.elementName << qSetFieldWidth(0) << "  "
            << qSetFieldWidth(5) << (block.end - block.start) << qSetFieldWidth(0) << "  "
            << QStringLiteral("[%1,%2)").arg(block.start).arg(block.end) << "  "
            << detail << '\n';
    }
    return 0;
}

int doReplace(const QString& inputPath, const QString& outputPath, const QString& blockIndexText,
              const QString& newText, QTextStream& out, QTextStream& err)
{
    bool ok = false;
    const int blockIndex = blockIndexText.toInt(&ok);
    if (!ok) {
        err << "ERROR: block-index must be an integer\n";
        return 1;
    }

    core::Error error;
    writer::DocxDocument input;
    if (!input.load(inputPath, error)) {
        err << "ERROR: " << error.message << '\n';
        return 1;
    }

    const QList<writer::DocxBlock> originalBlocks = input.blockMap().blocks();
    if (blockIndex < 0 || blockIndex >= static_cast<int>(originalBlocks.size())) {
        err << "ERROR: block index out of range (0.." << originalBlocks.size() - 1 << ")\n";
        return 1;
    }
    if (!input.blockMap().replaceParagraphText(blockIndex, newText, error)) {
        err << "ERROR: " << error.message << '\n';
        return 1;
    }
    if (!input.save(outputPath, error, false)) {
        err << "ERROR: " << error.message << '\n';
        return 1;
    }

    writer::DocxDocument output;
    if (!output.load(outputPath, error)) {
        err << "ERROR: cannot reopen saved output: " << error.message << '\n';
        return 1;
    }

    const auto& outputBlocks = output.blockMap().blocks();
    if (outputBlocks.size() != originalBlocks.size()) {
        err << "ERROR: block count changed after save (" << originalBlocks.size() << " -> "
            << outputBlocks.size() << ")\n";
        return 1;
    }

    bool preserved = true;
    out << "Block preservation check (SHA-256 of original block XML):\n";
    for (int i = 0; i < static_cast<int>(originalBlocks.size()); ++i) {
        const QString before = sha256Hex(originalBlocks.at(i).originalXml);
        const QString after = sha256Hex(outputBlocks.at(i).originalXml);
        const bool same = before == after;
        if (i != blockIndex && !same) {
            preserved = false;
        }
        if (i == blockIndex) {
            out << "  [CHANGED] block " << i << "  before=" << before.left(12)
                << " after=" << after.left(12) << "\n";
        } else {
            out << (same ? "  [ OK   ] " : "  [ FAIL ] ") << "block " << i << "  sha256="
                << before.left(12) << (same ? " (unchanged)" : " (modified unexpectedly)") << "\n";
        }
    }

    core::Error packageError;
    ooxml::Package originalPackage;
    ooxml::Package outputPackage;
    bool partsPreserved = originalPackage.load(inputPath, packageError)
                          && outputPackage.load(outputPath, packageError);
    int preservedPartCount = 0;
    if (partsPreserved) {
        for (const QString& name : originalPackage.partNames()) {
            if (name == QString::fromLatin1(kDocumentPart)) {
                continue;
            }
            if (!outputPackage.contains(name)
                || outputPackage.part(name) != originalPackage.part(name)) {
                partsPreserved = false;
                err << "ERROR: non-document part changed: " << name << '\n';
                break;
            }
            ++preservedPartCount;
        }
    } else {
        err << "ERROR: package verification failed: " << packageError.message << '\n';
    }

    if (!packageError.isOk()) {
        err << "ERROR: " << packageError.message << '\n';
    }

    out << "\nResult: blocks " << (preserved ? "PASS" : "FAIL") << " | other parts "
        << (partsPreserved ? "PASS" : "FAIL") << " (" << preservedPartCount
        << " parts byte-identical) | changed block " << blockIndex << "\n";
    out << "Output: " << QFileInfo(outputPath).absoluteFilePath() << '\n';
    out << "Next: open the output in Microsoft Word and WPS to confirm it loads.\n";

    return preserved && partsPreserved ? 0 : 2;
}

} // namespace

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    QTextStream out(stdout);
    QTextStream err(stderr);
    out.setEncoding(QStringConverter::Utf8);
    err.setEncoding(QStringConverter::Utf8);

    const QStringList args = QCoreApplication::arguments();
    if (args.size() < 2) {
        printUsage(out);
        return 1;
    }

    const QString command = args.at(1);
    if (command == QStringLiteral("inspect") && args.size() == 3) {
        return doInspect(args.at(2), out, err);
    }
    if (command == QStringLiteral("replace") && args.size() >= 5) {
        const QString newText = args.mid(4).join(QLatin1Char(' '));
        return doReplace(args.at(2), args.at(3), args.at(4), newText, out, err);
    }

    printUsage(out);
    return 1;
}
