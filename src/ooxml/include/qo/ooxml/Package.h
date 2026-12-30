#pragma once

#include <QByteArray>
#include <QMap>
#include <QString>
#include <QStringList>

#include "qo/core/Error.h"

namespace qo::ooxml {

struct PartMeta {
    quint16 compressionMethod = 8;
    qint64 modifiedDate = 0;
    quint32 externalAttr = 0;
    quint16 internalAttr = 0;
    quint16 versionMadeBy = 0;
};

class Package {
public:
    bool load(const QString& path, core::Error& error);
    bool save(const QString& path, core::Error& error, bool keepBackup = true) const;

    [[nodiscard]] bool contains(const QString& name) const;
    [[nodiscard]] QByteArray part(const QString& name) const;
    [[nodiscard]] QStringList partNames() const;
    [[nodiscard]] bool isDirty(const QString& name) const;
    [[nodiscard]] int partCount() const { return m_parts.size(); }

    void setPart(const QString& name, const QByteArray& data);

private:
    struct Part {
        QByteArray data;
        PartMeta meta;
        bool dirty = false;
    };

    QMap<QString, Part> m_parts;
    QStringList m_order;
};

} // namespace qo::ooxml
