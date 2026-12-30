#pragma once

#include <QByteArray>
#include <QString>

#include "qo/core/Error.h"
#include "qo/ooxml/Package.h"
#include "qo/writer/DocxBlockMap.h"

namespace qo::writer {

class DocxDocument {
public:
    bool load(const QString& path, core::Error& error);
    bool save(const QString& path, core::Error& error, bool keepBackup = true) const;

    [[nodiscard]] const QByteArray& documentXml() const { return m_documentXml; }
    [[nodiscard]] const DocxBlockMap& blockMap() const { return m_blocks; }
    [[nodiscard]] DocxBlockMap& blockMap() { return m_blocks; }
    [[nodiscard]] bool isLoaded() const { return m_loaded; }

private:
    bool m_loaded = false;
    qo::ooxml::Package m_package;
    QByteArray m_documentXml;
    DocxBlockMap m_blocks;
};

} // namespace qo::writer
