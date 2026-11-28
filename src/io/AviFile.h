#pragma once
#include "core/common.h"

#include <cstdio>
#include <mutex>
#include <vector>

// Разбор контейнера RIFF AVI 1.0: заголовки avih/strh/strf, индекс idx1 (а без
// него - обход списка movi, включая LIST rec) и чтение данных чанков. Чтение
// потокобезопасно: звук ролика читается из своего потока одновременно с видео.
// Расширения OpenDML (AVI 2.0, индексы indx/ix##, файлы больше 4 ГБ) не
// поддерживаются.

constexpr uint32 AviFourCC(char a, char b, char c, char d) {
    return static_cast<uint32>(static_cast<uint8>(a)) | (static_cast<uint32>(static_cast<uint8>(b)) << 8) | (static_cast<uint32>(static_cast<uint8>(c)) << 16) |
           (static_cast<uint32>(static_cast<uint8>(d)) << 24);
}

// Поля MainAVIHeader
struct AviMainHeader {
    uint32 mMicroSecPerFrame    = 0;
    uint32 mMaxBytesPerSec      = 0;
    uint32 mPaddingGranularity  = 0;
    uint32 mFlags               = 0;
    uint32 mTotalFrames         = 0;
    uint32 mInitialFrames       = 0;
    uint32 mStreams             = 0;
    uint32 mSuggestedBufferSize = 0;
    uint32 mWidth               = 0;
    uint32 mHeight              = 0;
};

// Поля AVIStreamHeader
struct AviStreamHeader {
    uint32 mType                = 0; // kAviStreamVideo / kAviStreamAudio / ...
    uint32 mHandler             = 0;
    uint32 mFlags               = 0;
    uint16 mPriority            = 0;
    uint16 mLanguage            = 0;
    uint32 mInitialFrames       = 0;
    uint32 mScale               = 0;
    uint32 mRate                = 0;
    uint32 mStart               = 0;
    uint32 mLength              = 0;
    uint32 mSuggestedBufferSize = 0;
    uint32 mQuality             = 0;
    uint32 mSampleSize          = 0;
    int16 mFrameLeft            = 0;
    int16 mFrameTop             = 0;
    int16 mFrameRight           = 0;
    int16 mFrameBottom          = 0;
};

constexpr uint32 kAviStreamVideo = AviFourCC('v', 'i', 'd', 's');
constexpr uint32 kAviStreamAudio = AviFourCC('a', 'u', 'd', 's');

// AVISF_VIDEO_PALCHANGES
constexpr uint32 kAviStreamPaletteChanges = 0x00010000;

// Поля WAVEFORMATEX
struct AviAudioFormat {
    uint16 mFormatTag      = 0;
    uint16 mChannels       = 0;
    uint32 mSamplesPerSec  = 0;
    uint32 mAvgBytesPerSec = 0;
    uint16 mBlockAlign     = 0;
    uint16 mBitsPerSample  = 0;
};

// Чанк данных потока: mOffset - начало данных в файле (за заголовком чанка)
struct AviChunk {
    uint64 mOffset = 0;
    uint32 mSize   = 0;
    uint32 mFlags  = 0; // AVIIF_* из idx1; без индекса - 0
};

struct AviStream {
    AviStreamHeader mHeader;
    std::vector<uint8> mFormat;    // strf как в файле
    std::vector<AviChunk> mChunks; // в порядке индекса; чанки смены палитры (##pc) не входят

    // Поля BITMAPINFOHEADER у видеопотока; false, если strf короче заголовка
    bool GetVideoSize(int32* width, int32* height, uint32* compression) const;
    // false, если strf короче 16 байт
    bool GetAudioFormat(AviAudioFormat* format) const;
};

class AviFile {
public:
    AviFile() = default;
    ~AviFile();
    AviFile(const AviFile&)            = delete;
    AviFile& operator=(const AviFile&) = delete;

    // Путь - в соглашениях игры (FilePath)
    bool Open(const char* path);
    void Close();
    bool IsOpen() const { return mFile != nullptr; }

    const AviMainHeader& MainHeader() const { return mMainHeader; }
    uint32 StreamCount(uint32 type) const;
    // index - номер среди потоков типа type; nullptr, если такого нет
    const AviStream* FindStream(uint32 type, uint32 index) const;

    // Чтение size байт с offset. bytesRead обновляется, только если дело
    // дошло до чтения (позиционирование удалось).
    bool Read(uint64 offset, void* dst, uint32 size, uint32* bytesRead);
    bool ReadChunk(const AviChunk& chunk, void* dst);

private:
    bool ParseHeaderList(uint64 begin, uint64 end);
    bool ParseIndex(uint64 begin, uint32 size);
    void ScanMovi(uint64 begin, uint64 end);
    bool AddIndexEntry(uint32 id, uint64 dataOffset, uint32 size, uint32 flags);

    bool ReadRaw(uint64 offset, void* dst, uint32 size);

    FILE* mFile      = nullptr;
    uint64 mFileSize = 0;
    std::mutex mReadMutex;
    AviMainHeader mMainHeader;
    std::vector<AviStream> mStreams;
    uint64 mMoviStart = 0; // позиция fourcc 'movi': от неё отсчитываются смещения idx1
    uint64 mMoviEnd   = 0;
};
