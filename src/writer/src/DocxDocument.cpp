#include "qo/writer/DocxDocument.h"

namespace qo::writer {
namespace {

constexpr auto kDocumentPart = "word/document.xml";

} // namespace

bool DocxDocument::load(const QString& path, core::Error& error)
{
    m_loaded = false;
    m_package = {};
    m_documentXml.clear();
    m_blocks = {};

    qo::ooxml::Package package;
    if (!package.load(path, error)) {
        return false;
    }
    if (!package.contains(QString::fromLatin1(kDocumentPart))) {
        error.message = QStringLiteral("Missing %1 in package").arg(QString::fromLatin1(kDocumentPart));
        return false;
    }

    const QByteArray documentXml = package.part(QString::fromLatin1(kDocumentPart));
    DocxBlockMap blocks;
    if (!DocxBlockMap::buildFromDocumentXml(documentXml, blocks, error)) {
        return false;
    }

    m_package = std::move(package);
    m_documentXml = documentXml;
    m_blocks = std::move(blocks);
    m_loaded = true;
    return true;
}

bool DocxDocument::save(const QString& path, core::Error& error, bool keepBackup) const
{
    if (!m_loaded) {
        error.message = QStringLiteral("No document is loaded");
        return false;
    }

    QByteArray rendered;
    if (!m_blocks.renderDocumentXml(m_documentXml, rendered, error)) {
        return false;
    }

    qo::ooxml::Package outputPackage = m_package;
    outputPackage.setPart(QString::fromLatin1(kDocumentPart), rendered);
    return outputPackage.save(path, error, keepBackup);
}

} // namespace qo::writer
