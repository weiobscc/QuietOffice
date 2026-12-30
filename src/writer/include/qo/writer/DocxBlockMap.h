#pragma once

#include <QByteArray>
#include <QList>
#include <QString>

#include "qo/core/Error.h"

namespace qo::writer {

enum class BlockKind {
    Paragraph,
    Table,
    Unsupported,
};

enum class BlockAccess {
    Editable,
    ReadOnly,
    Placeholder,
};

struct DocxBlock {
    BlockKind kind = BlockKind::Unsupported;
    BlockAccess access = BlockAccess::Placeholder;
    QString elementName;
    qsizetype start = 0;
    qsizetype end = 0;
    bool selfClosing = false;
    QByteArray originalXml;
    bool modified = false;
    QByteArray patchedXml;
    QString readOnlyReason;
};

class DocxBlockMap {
public:
    static bool buildFromDocumentXml(const QByteArray& documentXml, DocxBlockMap& out,
                                     core::Error& error);

    [[nodiscard]] const QList<DocxBlock>& blocks() const { return m_blocks; }
    [[nodiscard]] int editableParagraphCount() const;

    // POC-only edit: rewrites a simple paragraph as one run while preserving
    // its first w:pPr and first w:rPr. Not a general text editor.
    bool replaceParagraphText(int blockIndex, const QString& text, core::Error& error);

    bool renderDocumentXml(const QByteArray& originalDocumentXml, QByteArray& out,
                           core::Error& error) const;

private:
    QList<DocxBlock> m_blocks;
};

} // namespace qo::writer
