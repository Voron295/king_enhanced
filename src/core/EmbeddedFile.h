#pragma once
#include "core/IntTypes.h"

#include <cstring>

// Файл, вшитый в exe при сборке. За данными идёт нулевой байт, в mSize он не входит
struct EmbeddedFile {
    const char* mName;
    const uint8* mData;
    uint32 mSize;
};

inline const EmbeddedFile* FindEmbeddedFile(const EmbeddedFile* files, uint32 count, const char* name) {
    for (uint32 i = 0; i < count; ++i) {
        if (strcmp(files[i].mName, name) == 0) {
            return &files[i];
        }
    }
    return nullptr;
}
