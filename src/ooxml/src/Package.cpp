#include "qo/ooxml/Package.h"

#include <QDir>
#include <QFile>
#include <QTemporaryFile>

#include <mz.h>
#include <mz_strm.h>
#include <mz_zip.h>
#include <mz_zip_rw.h>

#include "qo/core/FileStore.h"

namespace qo::ooxml {
namespace {

QString mzError(int32_t code)
{
    return QStringLiteral("minizip-ng error %1").arg(code);
}

struct TempFileGuard {
    QString path;
    ~TempFileGuard()
    {
        if (!path.isEmpty()) {
            QFile::remove(path);
        }
    }
};

} // namespace

bool Package::load(const QString& path, core::Error& error)
{
    m_parts.clear();
    m_order.clear();

    void* reader = mz_zip_reader_create();
    if (!reader) {
        error.message = QStringLiteral("Cannot create ZIP reader");
        return false;
    }

    const QByteArray nativePath = QDir::toNativeSeparators(path).toUtf8();
    int32_t err = mz_zip_reader_open_file(reader, nativePath.constData());
    if (err != MZ_OK) {
        mz_zip_reader_delete(&reader);
        error.message = QStringLiteral("Cannot open package: %1 (%2)").arg(path, mzError(err));
        return false;
    }

    err = mz_zip_reader_goto_first_entry(reader);
    while (err == MZ_OK) {
        mz_zip_file* info = nullptr;
        if (mz_zip_reader_entry_get_info(reader, &info) != MZ_OK || !info) {
            err = MZ_FORMAT_ERROR;
            break;
        }

        const QString name = QString::fromUtf8(info->filename);
        if (!name.endsWith(QLatin1Char('/'))) {
            const int32_t length = mz_zip_reader_entry_save_buffer_length(reader);
            if (length < 0) {
                err = length;
                break;
            }

            QByteArray data;
            data.resize(length);
            if (length > 0 && mz_zip_reader_entry_save_buffer(reader, data.data(), length) != MZ_OK) {
                err = MZ_FORMAT_ERROR;
                break;
            }

            Part part;
            part.data = data;
            part.meta.compressionMethod = info->compression_method;
            part.meta.modifiedDate = static_cast<qint64>(info->modified_date);
            part.meta.externalAttr = info->external_fa;
            part.meta.internalAttr = info->internal_fa;
            part.meta.versionMadeBy = info->version_madeby;

            if (!m_parts.contains(name)) {
                m_order.append(name);
            }
            m_parts.insert(name, part);
        }

        err = mz_zip_reader_goto_next_entry(reader);
    }

    const bool reachedEnd = (err == MZ_END_OF_LIST);
    mz_zip_reader_close(reader);
    mz_zip_reader_delete(&reader);

    if (!reachedEnd) {
        m_parts.clear();
        m_order.clear();
        error.message = QStringLiteral("Failed to enumerate package entries: %1").arg(mzError(err));
        return false;
    }
    return true;
}

bool Package::save(const QString& path, core::Error& error, bool keepBackup) const
{
    QTemporaryFile temp(QDir::tempPath() + QStringLiteral("/qo_package_XXXXXX.zip"));
    if (!temp.open()) {
        error.message = QStringLiteral("Cannot create temporary package file: %1").arg(temp.errorString());
        return false;
    }

    TempFileGuard cleanup;
    cleanup.path = temp.fileName();
    temp.close();
    temp.setAutoRemove(false);

    void* writer = mz_zip_writer_create();
    if (!writer) {
        error.message = QStringLiteral("Cannot create ZIP writer");
        return false;
    }

    const QByteArray nativeTempPath = QDir::toNativeSeparators(cleanup.path).toUtf8();
    int32_t err = mz_zip_writer_open_file(writer, nativeTempPath.constData(), 0, 0);
    if (err != MZ_OK) {
        mz_zip_writer_delete(&writer);
        error.message = QStringLiteral("Cannot open temporary package for writing: %1").arg(mzError(err));
        return false;
    }

    for (const QString& name : m_order) {
        const auto it = m_parts.constFind(name);
        if (it == m_parts.constEnd()) {
            continue;
        }

        QByteArray utf8Name = name.toUtf8();
        mz_zip_file info{};
        info.version_madeby = it->meta.versionMadeBy;
        info.compression_method = it->meta.compressionMethod == 0 ? 0 : 8;
        info.modified_date = static_cast<time_t>(it->meta.modifiedDate);
        info.external_fa = it->meta.externalAttr;
        info.internal_fa = it->meta.internalAttr;
        info.filename = utf8Name.constData();

        err = mz_zip_writer_add_buffer(writer, it->data.constData(),
                                       static_cast<int32_t>(it->data.size()), &info);
        if (err != MZ_OK) {
            mz_zip_writer_close(writer);
            mz_zip_writer_delete(&writer);
            error.message = QStringLiteral("Cannot add package part '%1': %2").arg(name, mzError(err));
            return false;
        }
    }

    err = mz_zip_writer_close(writer);
    mz_zip_writer_delete(&writer);
    if (err != MZ_OK) {
        error.message = QStringLiteral("Cannot finalize package: %1").arg(mzError(err));
        return false;
    }

    QByteArray archive;
    if (!core::FileStore::readFile(cleanup.path, archive, error)) {
        return false;
    }
    return core::FileStore::writeFileAtomic(path, archive, error, keepBackup);
}

bool Package::contains(const QString& name) const
{
    return m_parts.contains(name);
}

QByteArray Package::part(const QString& name) const
{
    const auto it = m_parts.constFind(name);
    return it == m_parts.constEnd() ? QByteArray() : it->data;
}

QStringList Package::partNames() const
{
    return m_order;
}

bool Package::isDirty(const QString& name) const
{
    const auto it = m_parts.constFind(name);
    return it != m_parts.constEnd() && it->dirty;
}

void Package::setPart(const QString& name, const QByteArray& data)
{
    auto it = m_parts.find(name);
    if (it == m_parts.end()) {
        m_order.append(name);
        Part part;
        part.data = data;
        part.dirty = true;
        m_parts.insert(name, part);
        return;
    }

    it->data = data;
    it->dirty = true;
}

} // namespace qo::ooxml
