#include "SoundChannel.h"

#include "SoundVoice.h"
#include "audio/SoundGlobals.h"

#include <cstring>

// FOURCC-теги WAV
static const uint32 kRIFF = 0x46464952; // 'RIFF'
static const uint32 kWAVE = 0x45564157; // 'WAVE'
static const uint32 kFMT  = 0x20746D66; // 'fmt '
static const uint32 kDATA = 0x61746164; // 'data'

// Начало chunk "fmt " в файле WAV (раскладка формата файла)
struct WavFormatChunk {
    uint16 mFormatTag;
    uint16 mChannels;
    uint32 mSampleRate;
    uint32 mBytesPerSecond;
    uint16 mBlockAlign;
    uint16 mBitsPerSample;
};
static_assert(sizeof(WavFormatChunk) == 16, "WAV fmt chunk layout");

static const uint16 kWavFormatPcm = 1;

// 0x604500
void SoundChannel::Unload() {
    mWaveData = nullptr;
    mDataSize = 0;
    mFileBase = nullptr;
    mCursor   = nullptr;
    mFileSize = 0;
    mFormat   = {};
}

// 0x604570 - найти chunk с тегом tag[0] от mCursor (шаг сканирования 2 байта).
bool SoundChannel::FindChunk(uint32* tag, uint32* parent) {
    char* base = (char*)mFileBase;
    uint32 avail;
    if (parent) {
        mCursor = base + parent[3];
        avail   = parent[1];
    } else {
        avail   = mFileSize;
        mCursor = base;
    }
    if (avail < 4) {
        return false;
    }
    while (*(uint32*)mCursor != tag[0]) {
        avail -= 2;
        mCursor = (char*)mCursor + 2;
        if (avail < 4) {
            return false;
        }
    }

    uint32 remaining = avail - 8;          // минус тег(4) + размер(4)
    char* p          = (char*)mCursor + 4; // поле размера
    uint32 chunkSize = *(uint32*)p;
    p += 4;                                // начало данных chunk
    mCursor = p;

    if (tag[0] == kRIFF) { // RIFF: проверить форм-тип
        if (*(uint32*)p != tag[2]) {
            return false;
        }
        remaining -= 4;
        mCursor = p + 4;
        chunkSize -= 4;
    }
    if (chunkSize > remaining || remaining < 4) {
        return false;
    }
    tag[1] = chunkSize;
    tag[3] = (uint32)((char*)mCursor - base);
    return true;
}

// 0x604540 - продвинуть mCursor за chunk (выравнивание до чётного).
bool SoundChannel::AdvanceChunk(uint32* chunk) {
    if (!chunk) {
        return false;
    }
    uint32 end = chunk[3] + chunk[1]; // offset + size
    if (end > mFileSize) {
        return false;
    }
    uint32 aligned = (end + 1) & ~1u;
    mCursor        = (char*)mFileBase + aligned;
    return true;
}

// 0x604380 - разобрать WAV из памяти в дескриптор. Нет RIFF -> дефолтный формат
// 11025/1ch/8bit (весь буфер = PCM). Возврат true при успехе.
bool SoundChannel::LoadFromMemory(void* data, int size) {
    Unload();
    if (!data || !size) {
        return false;
    }

    mCursor   = data;
    mFileBase = data;
    mWaveData = data;
    mFileSize = (uint32)size;
    mDataSize = (uint32)size;

    uint32 riff[5] = {kRIFF, 0, kWAVE, 0, 0};
    if (!FindChunk(riff, nullptr)) {
        // нет RIFF-заголовка -> дефолтный формат, весь буфер как PCM
        mFormat.mChannels       = 1;
        mFormat.mSampleRate     = 11025;
        mFormat.mBytesPerSecond = 11025;
        mFormat.mBlockAlign     = 1;
        mFormat.mBitsPerSample  = 8;
        return true;
    }

    uint32 fmtChunk[5] = {kFMT, 0, 0, 0, 0};
    if (FindChunk(fmtChunk, riff) && fmtChunk[1] >= sizeof(WavFormatChunk)) {
        WavFormatChunk chunk;
        memcpy(&chunk, mCursor, sizeof(chunk));
        mFormat.mChannels       = chunk.mChannels;
        mFormat.mSampleRate     = chunk.mSampleRate;
        mFormat.mBytesPerSecond = chunk.mBytesPerSecond;
        mFormat.mBlockAlign     = chunk.mBlockAlign;
        mFormat.mBitsPerSample  = chunk.mBitsPerSample;
        if (chunk.mFormatTag == kWavFormatPcm) {
            if (AdvanceChunk(fmtChunk)) {
                uint32 dataChunk[5] = {kDATA, 0, 0, 0, 0};
                if (FindChunk(dataChunk, riff)) {
                    mWaveData = mCursor;
                    mDataSize = dataChunk[1];
                    if (AdvanceChunk(dataChunk) && AdvanceChunk(riff)) {
                        return true;
                    }
                }
            }
        }
    }

    Unload();
    return false;
}

// 0x604CE0 - аллок таблицы каналов (count дескрипторов + ведущий счётчик).
int SoundChannel::TableAlloc(int count) {
    if (gChannelTable) {
        return 0;
    }
    // Читатели берут только младшее слово
    gChannelCount = static_cast<uint16>(count);

    gChannelTable = new SoundChannel[count] {};
    return 1;
}

// 0x604D80 - освободить таблицу каналов. Перед разрушением звук глушится целиком:
// иначе looping-голоса переживают снос, а освобождение устройства в DeinitSoundFiles
// убивает их буферы - висячий mBuffer и краш на первом тике следующей сессии.
int SoundChannel::TableFree() {
    if (!gChannelTable) {
        gChannelTable = nullptr;
        return 0;
    }
    gSoundState = kSoundIdle;
    SoundVoice_StopAllAndDrainStreams();
    if (!gChannelTable) { // голова перечитывается после дренажа
        return 0;
    }
    const int32 count = static_cast<uint16>(gChannelCount);
    for (int32 i = 0; i < count; ++i) {
        gChannelTable[i].Unload();
    }
    delete[] gChannelTable;
    gChannelTable = nullptr;
    return 0;
}

// 0x604E00 - разобрать данные файла в канал fileId.
int SoundChannel::ParseInto(int fileId, void* data, int size) {
    if (fileId < (int)(uint16)gChannelCount) {
        return gChannelTable[fileId].LoadFromMemory(data, size) ? 1 : 0;
    }
    return 0;
}
