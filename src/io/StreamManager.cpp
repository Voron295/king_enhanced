#include "StreamManager.h"

#include "io/FilePath.h"

#include <cstring>

namespace {

// Размер блока потока
const int32 kBlockSize = 0x200;

// Сколько блоков нужно, чтобы покрыть count байт от blockOff внутри блока.
// Целые блоки плюс один при ненулевом остатке.
inline int32 BlocksNeeded(int32 blockOff, int32 count) {
    int32 total = blockOff + count;
    return total / kBlockSize + (total % kBlockSize != 0 ? 1 : 0);
}

void Seek(std::FILE* file, int32 offset) {
    if (file) {
        fseek(file, offset, SEEK_SET);
    }
}

// Хвост за концом файла не пишется - в буфере остаются прежние байты
void ReadNext(std::FILE* file, void* dest, int32 count) {
    if (file) {
        fread(dest, 1, static_cast<size_t>(count), file);
    }
}

} // namespace

// 0x5E6BF0. Без буфера stdio: чтения идут целыми блоками прямо в mBuf.
bool StreamManager::Open(const char* filename) {
    mFile = FilePath::OpenFile(filename, "rb");
    if (!mFile) {
        return false;
    }
    setvbuf(mFile, nullptr, _IONBF, 0);
    return true;
}

// 0x5E6B30
void StreamManager::Close() {
    if (mFile) {
        fclose(mFile);
        mFile = nullptr;
    }
}

// 0x5E6B50
void StreamManager::Reset() {
    mBufPtr = nullptr;
}

// 0x5E6B60. Подготовить окно чтения: seek на границу блока вниз, вычитать
// покрывающее число блоков, курсор поставить на запрошенное смещение.
void StreamManager::Skip(int32 startOffset, int32 size) {
    // Окно могли не дочитать: пиксели bump-текстуры генерируются, а не читаются
    Reset();
    int32 blockOff = startOffset % kBlockSize;
    int32 blocks   = BlocksNeeded(blockOff, size);
    if (blocks > 0x101) { // не влезает в mBuf - Read читает напрямую
        return;
    }
    mBytesLeft = size;
    Seek(mFile, startOffset - blockOff);
    ReadNext(mFile, mBuf, blocks * kBlockSize);
    mBufPtr = mBuf + blockOff;
}

// 0x5E6C10. Есть окно (после Skip) - выдать из него, игнорируя fileOffset;
// нет окна - читать напрямую порциями не длиннее самого mBuf.
int32 StreamManager::Read(int32 fileOffset, char* dest, int32 size) {
    if (mBufPtr) {
        memcpy(dest, mBufPtr, size);
        mBytesLeft -= size;
        mBufPtr += size;
        if (mBytesLeft <= 0) {
            mBufPtr = nullptr;
        }
        return 1;
    }

    int32 blockOff = fileOffset % kBlockSize;
    int32 blocks   = BlocksNeeded(blockOff, size);
    Seek(mFile, fileOffset - blockOff);

    int32 left = size;
    char* out  = dest;
    while (left > 0) {
        int32 chunkBlocks;
        int32 chunkBytes;
        if (blocks > 0x101) {
            chunkBlocks = 0x101; // полный mBuf
            chunkBytes  = 0x20200 - blockOff;
        } else {
            chunkBlocks = blocks;
            chunkBytes  = left;
        }
        ReadNext(mFile, mBuf, chunkBlocks * kBlockSize);
        memcpy(out, mBuf + blockOff, chunkBytes);
        out += chunkBytes;
        left -= chunkBytes;
        blocks -= chunkBlocks;
        blockOff = 0;
    }
    return 1;
}
