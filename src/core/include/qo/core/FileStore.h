#pragma once

#include <QByteArray>
#include <QString>

#include "qo/core/Error.h"

namespace qo::core {

class FileStore {
public:
    static bool readFile(const QString& path, QByteArray& data, Error& error);
    static bool writeFileAtomic(const QString& path, const QByteArray& data, Error& error,
                                bool keepBackup = true);
};

} // namespace qo::core
