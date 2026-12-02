#pragma once
#include "core/common.h"

#include <cstdio> // FILE

// SoundFile - держатель PCM-данных одного звукового файла (ресурс модуля).

class SoundFile {
public:
    char* mName {};               // имя файла (для отложенной загрузки по имени)
    uint32 mSize {};              // размер PCM в байтах
    void* mData {};               // PCM-данные
    int32 mId {-1};               // fileid (индекс канала)
    FILE* mFileHandle {};         // открытый файл (отложенная загрузка по хэндлу)
    int32 mFileOffset {};         // смещение данных в файле
    enum : int32 {
        kSoundLoaded       = 0x1, // PCM в mData
        kSoundExternalData = 0x2, // mData привязан InitAtMemory и не освобождается
        kSoundWholeFile    = 0x4, // mSize - весь файл вместе с 44-байтным заголовком WAV
    };
    int32 mFlags {};
    bool mReflected {}; // звук снаружи машины: его отражают стены вокруг слушателя

    SoundFile() = default;
    explicit SoundFile(const char* name); // 0x5FD190
    ~SoundFile();                         // 0x5FD210

    bool Load();                          // 0x5FD2A0 - догрузить PCM (для отложенных)
    void Unload();                        // 0x5FD310 - снять бит загрузки у отложенного
    // 0x5FD240 - привязать PCM из памяти и распарсить в канал. Ненулевой возврат - успех.
    int32 InitAtMemory(void* ptr);

    int GetSize() { return mSize; }

    // Загрузчики-фабрики; зовутся GameModule::LoadRES.
    static SoundFile* LoadExt(const char* name, int id, bool noload);      // 0x5FCF40
    static SoundFile* LoadBin(FILE* f, int fileid, int size, bool noload); // 0x5FD020

    // 0x5FCE60 - аллок массива gSoundFiles[count] + таблицы каналов.
    static void InitArray(int count);

    // Звук с таким файлом (имя из SOUNDFILES, с каталогом и расширением) идёт с эхом:
    // двигатели (и из кабины), шины, гудки, сирены, удары. Голоса раций, сигналы меню и
    // заданий, приборы кабины, гроза, дождь, ветер и море - без эха
    static bool IsReflectedFile(const char* path);
};
