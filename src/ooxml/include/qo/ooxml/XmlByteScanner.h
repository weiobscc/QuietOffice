#pragma once

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>

#include "qo/core/Error.h"

namespace qo::ooxml {

struct XmlBlockRange {
    QString name;
    qsizetype start = 0;
    qsizetype end = 0;
    bool selfClosing = false;
};

// Locates direct child elements of the first container element (e.g. "w:body")
// and records their exact byte ranges in the original UTF-8 XML.
class XmlByteScanner {
public:
    static bool scanChildren(const QByteArray& xml, const QString& containerElement,
                             QList<XmlBlockRange>& blocks, core::Error& error);

    // Validates a complete XML fragment and returns every element name in document order.
    static bool collectElementNames(const QByteArray& xml, QStringList& names, core::Error& error);
};

} // namespace qo::ooxml
