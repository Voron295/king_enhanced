#pragma once

#include "core/IntTypes.h"

#include <cstddef>

namespace platform {

// Файл, целиком отображённый в память. Закрывается деструктором.
class FileMapping {
public:
    FileMapping() = default;
    ~FileMapping();
    FileMapping(const FileMapping&)            = delete;
    FileMapping& operator=(const FileMapping&) = delete;

    // Существующий файл только для чтения. Пустой файл отобразить нельзя - false
    bool OpenReadOnly(const char* path);

    // Создать (усечь) файл ровно size байт и отобразить на чтение и запись.
    // Изменения уходят в файл в фоне, явного сброса нет
    bool CreateReadWrite(const char* path, size_t size);

    void Close();

    bool IsOpen() const {
        return mData != nullptr;
    }
    void* Data() const {
        return mData;
    }
    size_t Size() const {
        return mSize;
    }

private:
    // Win32: HANDLE файла; POSIX: дескриптор. -1 - не открыт
    intptr mFile {-1};
#ifdef _WIN32
    // HANDLE объекта отображения
    void* mMapping {};
#endif
    void* mData {};
    size_t mSize {};
};

} // namespace platform
