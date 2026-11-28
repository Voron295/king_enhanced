#include "platform/FileMapping.h"

#include <Windows.h>

namespace platform {

namespace {

HANDLE AsHandle(intptr file) {
    return reinterpret_cast<HANDLE>(file);
}

} // namespace

FileMapping::~FileMapping() {
    Close();
}

bool FileMapping::OpenReadOnly(const char* path) {
    Close();
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    mFile = reinterpret_cast<intptr>(file);
    LARGE_INTEGER size;
    if (!GetFileSizeEx(file, &size)) {
        Close();
        return false;
    }
    mMapping = CreateFileMappingA(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
    if (!mMapping) {
        Close();
        return false;
    }
    mData = MapViewOfFile(mMapping, FILE_MAP_READ, 0, 0, 0);
    if (!mData) {
        Close();
        return false;
    }
    mSize = static_cast<size_t>(size.QuadPart);
    return true;
}

bool FileMapping::CreateReadWrite(const char* path, size_t size) {
    Close();
    HANDLE file = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH | FILE_FLAG_RANDOM_ACCESS, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    mFile                    = reinterpret_cast<intptr>(file);
    const uint64 mappingSize = size;
    mMapping                 = CreateFileMappingA(file, nullptr, PAGE_READWRITE, static_cast<DWORD>(mappingSize >> 32), static_cast<DWORD>(mappingSize), nullptr);
    if (!mMapping) {
        Close();
        return false;
    }
    mData = MapViewOfFile(mMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (!mData) {
        Close();
        return false;
    }
    mSize = size;
    return true;
}

void FileMapping::Close() {
    if (mData) {
        UnmapViewOfFile(mData);
        mData = nullptr;
    }
    if (mMapping) {
        CloseHandle(mMapping);
        mMapping = nullptr;
    }
    if (mFile != -1) {
        CloseHandle(AsHandle(mFile));
        mFile = -1;
    }
    mSize = 0;
}

} // namespace platform
