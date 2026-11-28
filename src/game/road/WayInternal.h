#pragma once
#include "core/common.h"

#include <cstdio>

// 4-символьный код чанка в порядке файла = LE-dword.
inline uint32 FourCC(char a, char b, char c, char d) {
    return (uint32)(uint8)a | ((uint32)(uint8)b << 8) | ((uint32)(uint8)c << 16) | ((uint32)(uint8)d << 24);
}

// 0x490FA0 - прочитать заголовок чанка: 4 байта типа + 4 байта размера;
// curOffset = ftell после заголовка. -1 при отказе чтения типа, 1 - размера.
inline int WayReadTypeBlock(FILE* File, void* typeName, int* curOffset, int* blockSize) {
    if (fread(typeName, 4, 1, File) != 1) {
        return -1;
    }
    uint32 sz  = 0;
    uint32 ok  = static_cast<uint32>(fread(&sz, 4, 1, File));
    *blockSize = (int)sz; // пишется и при отказе чтения размера (тогда 0)
    if (ok != 1) {
        return 1;
    }
    *curOffset = ftell(File);
    return 0;
}

// Строковый чанк размером size из файла: в буфер идёт не больше capacity - 1 байт,
// строка завершается нулём всегда; хвост чанка пропускает WaySeekToNextBlock.
template <size_t N>
inline void WayReadStringChunk(FILE* File, int size, char (&buf)[N]) {
    size_t count = 0;
    if (size > 0) {
        count = fread(buf, 1, size < static_cast<int>(N) ? static_cast<size_t>(size) : N - 1, File);
    }
    buf[count < N ? count : N - 1] = '\0';
}

// 0x491000 - перейти к следующему чанку: seek на curOffset +
// выравнивание размера до dword.
inline int WaySeekToNextBlock(FILE* File, int curOffset, int size) {
    int target = curOffset + ((size + 3) & ~3);
    if (target != ftell(File)) {
        fseek(File, target, 0);
    }
    return 0;
}
