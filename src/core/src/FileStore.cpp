#include "qo/core/FileStore.h"

#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

namespace qo::core {

bool FileStore::readFile(const QString& path, QByteArray& data, Error& error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        error.message = QStringLiteral("Cannot open file for reading: %1 (%2)")
                            .arg(path, file.errorString());
        return false;
    }

    data = file.readAll();
    if (file.error() != QFileDevice::NoError) {
        error.message = QStringLiteral("Failed to read file: %1 (%2)")
                            .arg(path, file.errorString());
        return false;
    }
    return true;
}

bool FileStore::writeFileAtomic(const QString& path, const QByteArray& data, Error& error,
                                bool keepBackup)
{
    if (path.isEmpty()) {
        error.message = QStringLiteral("Destination path is empty");
        return false;
    }

    const QFileInfo targetInfo(path);
    if (keepBackup && targetInfo.exists()) {
        const QString backupPath = path + QStringLiteral(".bak");
        if (QFileInfo::exists(backupPath) && !QFile::remove(backupPath)) {
            error.message = QStringLiteral("Cannot replace old backup: %1").arg(backupPath);
            return false;
        }
        if (!QFile::copy(path, backupPath)) {
            error.message = QStringLiteral("Cannot create backup: %1").arg(backupPath);
            return false;
        }
    }

    QSaveFile file(path);
    file.setDirectWriteFallback(false);
    if (!file.open(QIODevice::WriteOnly)) {
        error.message = QStringLiteral("Cannot open file for atomic write: %1 (%2)")
                            .arg(path, file.errorString());
        return false;
    }

    if (file.write(data) != data.size()) {
        error.message = QStringLiteral("Failed to write file: %1 (%2)")
                            .arg(path, file.errorString());
        file.cancelWriting();
        return false;
    }

    if (!file.commit()) {
        error.message = QStringLiteral("Failed to commit file: %1 (%2)")
                            .arg(path, file.errorString());
        return false;
    }
    return true;
}

} // namespace qo::core
