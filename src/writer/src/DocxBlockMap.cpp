#include "qo/writer/DocxBlockMap.h"

#include "qo/ooxml/XmlByteScanner.h"

namespace qo::writer {
namespace {

QByteArray escapeXmlText(const QString& text)
{
    const QByteArray utf8 = text.toUtf8();
    QByteArray escaped;
    escaped.reserve(utf8.size() + 16);
    for (const char c : utf8) {
        switch (c) {
        case '&':
            escaped.append("&amp;");
            break;
        case '<':
            escaped.append("&lt;");
            break;
        case '>':
            escaped.append("&gt;");
            break;
        case '"':
            escaped.append("&quot;");
            break;
        default:
            escaped.append(c);
            break;
        }
    }
    return escaped;
}

QByteArray sliceOf(const QByteArray& data, const qo::ooxml::XmlBlockRange& range)
{
    return data.mid(range.start, range.end - range.start);
}

bool isSimpleEditableParagraph(const QByteArray& paragraphXml, QString& reason,
                               core::Error& error)
{
    QList<qo::ooxml::XmlBlockRange> children;
    if (!qo::ooxml::XmlByteScanner::scanChildren(paragraphXml, QStringLiteral("w:p"), children,
                                                 error)) {
        return false;
    }

    for (const auto& child : children) {
        if (child.name == QStringLiteral("w:pPr")) {
            continue;
        }
        if (child.name != QStringLiteral("w:r")) {
            reason = QStringLiteral("unsupported paragraph content <%1>").arg(child.name);
            return false;
        }

        const QByteArray runXml = sliceOf(paragraphXml, child);
        QList<qo::ooxml::XmlBlockRange> runChildren;
        if (!qo::ooxml::XmlByteScanner::scanChildren(runXml, QStringLiteral("w:r"), runChildren,
                                                     error)) {
            return false;
        }
        for (const auto& runChild : runChildren) {
            if (runChild.name != QStringLiteral("w:rPr")
                && runChild.name != QStringLiteral("w:t")) {
                reason = QStringLiteral("unsupported run content <%1>").arg(runChild.name);
                return false;
            }
        }
    }
    return true;
}

QByteArray rebuildSimpleParagraph(const DocxBlock& block, const QString& text,
                                  core::Error& error)
{
    QList<qo::ooxml::XmlBlockRange> children;
    if (!block.selfClosing
        && !qo::ooxml::XmlByteScanner::scanChildren(block.originalXml, QStringLiteral("w:p"),
                                                    children, error)) {
        return {};
    }

    QByteArray pPr;
    QByteArray rPr;
    bool seenFirstRun = false;
    for (const auto& child : children) {
        if (child.name == QStringLiteral("w:pPr") && pPr.isEmpty()) {
            pPr = sliceOf(block.originalXml, child);
            continue;
        }
        if (child.name == QStringLiteral("w:r") && !seenFirstRun) {
            seenFirstRun = true;
            const QByteArray runXml = sliceOf(block.originalXml, child);
            QList<qo::ooxml::XmlBlockRange> runChildren;
            if (!qo::ooxml::XmlByteScanner::scanChildren(runXml, QStringLiteral("w:r"),
                                                         runChildren, error)) {
                return {};
            }
            for (const auto& runChild : runChildren) {
                if (runChild.name == QStringLiteral("w:rPr")) {
                    rPr = sliceOf(runXml, runChild);
                    break;
                }
            }
        }
    }

    QByteArray out;
    out.reserve(block.originalXml.size() + text.toUtf8().size() + 64);
    out.append("<w:p>");
    out.append(pPr);
    out.append("<w:r>");
    out.append(rPr);
    out.append("<w:t xml:space=\"preserve\">");
    out.append(escapeXmlText(text));
    out.append("</w:t></w:r></w:p>");
    return out;
}

} // namespace

bool DocxBlockMap::buildFromDocumentXml(const QByteArray& documentXml, DocxBlockMap& out,
                                        core::Error& error)
{
    QList<qo::ooxml::XmlBlockRange> ranges;
    if (!qo::ooxml::XmlByteScanner::scanChildren(documentXml, QStringLiteral("w:body"), ranges,
                                                 error)) {
        return false;
    }

    DocxBlockMap result;
    result.m_blocks.reserve(ranges.size());

    for (const auto& range : ranges) {
        DocxBlock block;
        block.elementName = range.name;
        block.start = range.start;
        block.end = range.end;
        block.selfClosing = range.selfClosing;
        block.originalXml = documentXml.mid(range.start, range.end - range.start);

        if (range.name == QStringLiteral("w:p")) {
            block.kind = BlockKind::Paragraph;
            QString reason;
            if (range.selfClosing || isSimpleEditableParagraph(block.originalXml, reason, error)) {
                block.access = BlockAccess::Editable;
            } else {
                if (!error.isOk()) {
                    return false;
                }
                block.access = BlockAccess::ReadOnly;
                block.readOnlyReason = reason;
            }
        } else if (range.name == QStringLiteral("w:tbl")) {
            block.kind = BlockKind::Table;
            block.access = BlockAccess::ReadOnly;
            block.readOnlyReason = QStringLiteral("table display is read-only in POC");
        } else {
            block.kind = BlockKind::Unsupported;
            block.access = BlockAccess::Placeholder;
            block.readOnlyReason = QStringLiteral("unsupported body element <%1>").arg(range.name);
        }

        result.m_blocks.append(block);
    }

    out = std::move(result);
    return true;
}

int DocxBlockMap::editableParagraphCount() const
{
    int count = 0;
    for (const auto& block : m_blocks) {
        if (block.kind == BlockKind::Paragraph && block.access == BlockAccess::Editable) {
            ++count;
        }
    }
    return count;
}

bool DocxBlockMap::replaceParagraphText(int blockIndex, const QString& text, core::Error& error)
{
    if (blockIndex < 0 || blockIndex >= static_cast<int>(m_blocks.size())) {
        error.message = QStringLiteral("Block index out of range: %1").arg(blockIndex);
        return false;
    }

    DocxBlock& block = m_blocks[blockIndex];
    if (block.kind != BlockKind::Paragraph || block.access != BlockAccess::Editable) {
        error.message = QStringLiteral("Block %1 is not an editable paragraph (%2)")
                            .arg(blockIndex)
                            .arg(block.readOnlyReason);
        return false;
    }

    QByteArray patched = rebuildSimpleParagraph(block, text, error);
    if (!error.isOk() || patched.isEmpty()) {
        return false;
    }

    block.patchedXml = std::move(patched);
    block.modified = true;
    return true;
}

bool DocxBlockMap::renderDocumentXml(const QByteArray& originalDocumentXml, QByteArray& out,
                                     core::Error& error) const
{
    out.clear();
    out.reserve(originalDocumentXml.size() + 128);

    qsizetype cursor = 0;
    for (const auto& block : m_blocks) {
        if (block.start < cursor || block.end < block.start
            || block.end > originalDocumentXml.size()) {
            error.message = QStringLiteral("Invalid block range [%1, %2) at byte %3")
                                .arg(block.start)
                                .arg(block.end)
                                .arg(cursor);
            return false;
        }

        out.append(originalDocumentXml.mid(cursor, block.start - cursor));
        if (block.modified) {
            out.append(block.patchedXml);
        } else {
            out.append(originalDocumentXml.mid(block.start, block.end - block.start));
        }
        cursor = block.end;
    }
    out.append(originalDocumentXml.mid(cursor));
    return true;
}

} // namespace qo::writer
