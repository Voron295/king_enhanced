#pragma once
#include "core/common.h"
#include "platform/AudioDevice.h"

// Дескриптор канала + RIFF/WAV-парсер + таблица каналов gChannelTable.

// Дескриптор канала (таблица gChannelTable, индекс = fileId).
struct SoundChannel {
    void* mWaveData {};          // PCM ("data"-chunk)
    uint32 mDataSize {};         // размер PCM в байтах
    void* mFileBase {};          // база RIFF-файла
    void* mCursor {};            // курсор разбора
    uint32 mFileSize {};         // размер файла
    platform::PcmFormat mFormat; // формат ("fmt "-chunk / дефолт 11025/8бит)

    // 0x604500 - выгрузить канал (обнулить дескриптор).
    void Unload();
    // 0x604380 - разобрать WAV из памяти (RIFF/WAVE->fmt(PCM)->data; нет RIFF ->
    // дефолт 11025/1ch/8bit, весь буфер как PCM). Возврат true при успехе.
    bool LoadFromMemory(void* data, int size);

    // Операции над глобальной таблицей gChannelTable
    static int TableAlloc(int count);                       // 0x604CE0
    static int TableFree();                                 // 0x604D80
    static int ParseInto(int fileId, void* data, int size); // 0x604E00

private:
    // 0x604570 - найти chunk с тегом tag[0] от mCursor (шаг 2 байта). tag:
    // [0]=FOURCC искомый, [1]=OUT размер, [2]=форм-тип (для RIFF), [3]=OUT смещение.
    bool FindChunk(uint32* tag, uint32* parent);
    // 0x604540 - продвинуть mCursor за chunk (выравнивание до чётного).
    bool AdvanceChunk(uint32* chunk);
};
