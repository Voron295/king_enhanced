#pragma once
#include "core/common.h"

#include <cstdio>

// StreamManager - блочное чтение упакованного ресурса (.res/.rmp) небуферизованным
// потоком. Создаёт GameModule::LoadRes, указатель раздаётся текстурам
// (Texture::mStreamManager).
// Файл читается блоками по 0x200 байт; в mBuf лежит окно данных, mBufPtr - курсор
// внутри окна (nullptr = окна нет), mBytesLeft - сколько байт окна ещё не отдано.
// Skip заполняет окно, Read отдаёт из него либо, если окна нет, читает напрямую
// порциями по 0x101 блоков (= размер mBuf).
// Файл не открылся - чтения ничего не пишут в mBuf и dest, ошибок наружу нет. Read
// на буферизованном пути игнорирует fileOffset: данные идут последовательно от
// точки, подготовленной Skip.

class StreamManager {
public:
    std::FILE* mFile {};
    uint8 mBuf[0x20200] {}; // окно данных (0x101 блок по 0x200)
    uint8* mBufPtr {};      // курсор в mBuf; nullptr = окна нет
    int32 mBytesLeft {};    // остаток неотданных байт окна

    // 0x5E6BF0. Результат вызывающие не проверяют.
    bool Open(const char* filename);

    // 0x5E6B30
    void Close();

    // 0x5E6B50 - сбросить окно. Единственный вызыватель - Texture::CreateSurface.
    void Reset();

    // 0x5E6B60 - подготовить окно: выровнять startOffset вниз по 0x200, вычитать нужное
    // число блоков, поставить курсор на startOffset. Если блоков больше 0x101 (не
    // влезают в mBuf) - ничего не делает.
    void Skip(int32 startOffset, int32 size);

    // 0x5E6C10 - выдать size байт в dest. Всегда 1.
    int32 Read(int32 fileOffset, char* dest, int32 size);
};
