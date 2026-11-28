#include "core/MappedFile.h"

#include "io/FilePath.h"

#include <cstring>

// 0x5D2070
void MappedFile::Open(const char* fileName, int32 size) {
    if (mMapping.IsOpen()) {
        return;
    }
    mSize = size;
    mPos  = 0;
    mMapping.CreateReadWrite(FilePath::ResolvePath(fileName).c_str(), static_cast<size_t>(size));
    FilePath::InvalidateCache();
    mMappedData = static_cast<char*>(mMapping.Data());
    if (mMappedData) {
        memset(mMappedData, 0, mSize);
    }
}
