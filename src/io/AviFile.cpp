#include "io/AviFile.h"

#include "io/FilePath.h"

#include <cstring>

namespace {

constexpr uint32 kRiff = AviFourCC('R', 'I', 'F', 'F');
constexpr uint32 kList = AviFourCC('L', 'I', 'S', 'T');
constexpr uint32 kAvi  = AviFourCC('A', 'V', 'I', ' ');
constexpr uint32 kHdrl = AviFourCC('h', 'd', 'r', 'l');
constexpr uint32 kStrl = AviFourCC('s', 't', 'r', 'l');
constexpr uint32 kMovi = AviFourCC('m', 'o', 'v', 'i');
constexpr uint32 kAvih = AviFourCC('a', 'v', 'i', 'h');
constexpr uint32 kStrh = AviFourCC('s', 't', 'r', 'h');
constexpr uint32 kStrf = AviFourCC('s', 't', 'r', 'f');
constexpr uint32 kIdx1 = AviFourCC('i', 'd', 'x', '1');

// Две последние буквы id чанка данных: "pc" - смена палитры
constexpr uint16 kTwoCCPaletteChange = static_cast<uint16>('p' | ('c' << 8));

constexpr uint32 kChunkHeaderSize = 8;
constexpr uint32 kIndexEntrySize  = 16;

uint32 ReadU32(const uint8* p) {
    return static_cast<uint32>(p[0]) | (static_cast<uint32>(p[1]) << 8) | (static_cast<uint32>(p[2]) << 16) | (static_cast<uint32>(p[3]) << 24);
}

uint16 ReadU16(const uint8* p) {
    return static_cast<uint16>(p[0] | (p[1] << 8));
}

int32 HexDigit(uint8 c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

// Номер потока из id чанка данных ("01wb" -> 1); -1, если id не такой
int32 StreamFromChunkId(uint32 id) {
    const int32 hi = HexDigit(static_cast<uint8>(id));
    const int32 lo = HexDigit(static_cast<uint8>(id >> 8));
    if (hi < 0 || lo < 0) {
        return -1;
    }
    return hi * 16 + lo;
}

uint64 PaddedSize(uint32 size) {
    return static_cast<uint64>(size) + (size & 1);
}

bool Seek(FILE* file, uint64 offset) {
#ifdef _WIN32
    return _fseeki64(file, static_cast<int64>(offset), SEEK_SET) == 0;
#else
    return fseeko(file, static_cast<off_t>(offset), SEEK_SET) == 0;
#endif
}

} // namespace

bool AviStream::GetVideoSize(int32* width, int32* height, uint32* compression) const {
    // BITMAPINFOHEADER: biSize, biWidth, biHeight, biPlanes, biBitCount, biCompression
    if (mFormat.size() < 40) {
        return false;
    }
    const uint8* p = mFormat.data();
    *width         = static_cast<int32>(ReadU32(p + 4));
    *height        = static_cast<int32>(ReadU32(p + 8));
    *compression   = ReadU32(p + 16);
    return true;
}

bool AviStream::GetAudioFormat(AviAudioFormat* format) const {
    if (mFormat.size() < 16) {
        return false;
    }
    const uint8* p          = mFormat.data();
    format->mFormatTag      = ReadU16(p);
    format->mChannels       = ReadU16(p + 2);
    format->mSamplesPerSec  = ReadU32(p + 4);
    format->mAvgBytesPerSec = ReadU32(p + 8);
    format->mBlockAlign     = ReadU16(p + 12);
    format->mBitsPerSample  = ReadU16(p + 14);
    return true;
}

AviFile::~AviFile() {
    Close();
}

void AviFile::Close() {
    std::lock_guard<std::mutex> lock(mReadMutex);
    if (mFile != nullptr) {
        fclose(mFile);
        mFile = nullptr;
    }
    mFileSize   = 0;
    mMainHeader = AviMainHeader();
    mStreams.clear();
    mMoviStart = 0;
    mMoviEnd   = 0;
}

bool AviFile::Open(const char* path) {
    Close();
    FILE* file = FilePath::OpenFile(path, "rb");
    if (file == nullptr) {
        return false;
    }
    int64 fileSize = 0;
#ifdef _WIN32
    if (_fseeki64(file, 0, SEEK_END) == 0) {
        fileSize = _ftelli64(file);
    }
#else
    if (fseeko(file, 0, SEEK_END) == 0) {
        fileSize = ftello(file);
    }
#endif
    mFile     = file;
    mFileSize = fileSize > 0 ? static_cast<uint64>(fileSize) : 0;

    uint8 riff[12];
    if (!ReadRaw(0, riff, sizeof(riff)) || ReadU32(riff) != kRiff || ReadU32(riff + 8) != kAvi) {
        Close();
        return false;
    }
    uint64 end = kChunkHeaderSize + static_cast<uint64>(ReadU32(riff + 4));
    if (end > mFileSize) {
        end = mFileSize;
    }

    bool haveHeaders = false;
    uint64 indexPos  = 0;
    uint32 indexSize = 0;
    for (uint64 pos = sizeof(riff); pos + kChunkHeaderSize <= end;) {
        uint8 header[12];
        if (!ReadRaw(pos, header, kChunkHeaderSize)) {
            break;
        }
        const uint32 id   = ReadU32(header);
        const uint32 size = ReadU32(header + 4);
        const uint64 data = pos + kChunkHeaderSize;
        if (id == kList && size >= 4 && ReadRaw(data, header + 8, 4)) {
            const uint32 type = ReadU32(header + 8);
            if (type == kHdrl) {
                haveHeaders = ParseHeaderList(data + 4, data + size);
            } else if (type == kMovi && mMoviStart == 0) {
                mMoviStart = data;
                mMoviEnd   = data + size;
            }
        } else if (id == kIdx1 && indexSize == 0) {
            indexPos  = data;
            indexSize = size;
        }
        pos = data + PaddedSize(size);
    }
    if (!haveHeaders || mMoviStart == 0) {
        Close();
        return false;
    }
    if (mMoviEnd > mFileSize) {
        mMoviEnd = mFileSize;
    }
    if (indexSize == 0 || !ParseIndex(indexPos, indexSize)) {
        ScanMovi(mMoviStart + 4, mMoviEnd);
    }
    return true;
}

bool AviFile::ParseHeaderList(uint64 begin, uint64 end) {
    bool haveMain = false;
    for (uint64 pos = begin; pos + kChunkHeaderSize <= end;) {
        uint8 header[12];
        if (!ReadRaw(pos, header, kChunkHeaderSize)) {
            break;
        }
        const uint32 id   = ReadU32(header);
        const uint32 size = ReadU32(header + 4);
        const uint64 data = pos + kChunkHeaderSize;
        if (id == kAvih) {
            uint8 raw[40] = {};
            if (ReadRaw(data, raw, size < sizeof(raw) ? size : sizeof(raw))) {
                mMainHeader.mMicroSecPerFrame    = ReadU32(raw);
                mMainHeader.mMaxBytesPerSec      = ReadU32(raw + 4);
                mMainHeader.mPaddingGranularity  = ReadU32(raw + 8);
                mMainHeader.mFlags               = ReadU32(raw + 12);
                mMainHeader.mTotalFrames         = ReadU32(raw + 16);
                mMainHeader.mInitialFrames       = ReadU32(raw + 20);
                mMainHeader.mStreams             = ReadU32(raw + 24);
                mMainHeader.mSuggestedBufferSize = ReadU32(raw + 28);
                mMainHeader.mWidth               = ReadU32(raw + 32);
                mMainHeader.mHeight              = ReadU32(raw + 36);
                haveMain                         = true;
            }
        } else if (id == kList && size >= 4 && ReadRaw(data, header + 8, 4) && ReadU32(header + 8) == kStrl) {
            AviStream stream;
            const uint64 listEnd = data + size;
            for (uint64 sub = data + 4; sub + kChunkHeaderSize <= listEnd;) {
                uint8 subHeader[8];
                if (!ReadRaw(sub, subHeader, sizeof(subHeader))) {
                    break;
                }
                const uint32 subId   = ReadU32(subHeader);
                const uint32 subSize = ReadU32(subHeader + 4);
                const uint64 subData = sub + kChunkHeaderSize;
                if (subId == kStrh) {
                    // Старые файлы пишут strh без rcFrame (48 байт)
                    uint8 raw[56] = {};
                    if (ReadRaw(subData, raw, subSize < sizeof(raw) ? subSize : sizeof(raw))) {
                        AviStreamHeader& h     = stream.mHeader;
                        h.mType                = ReadU32(raw);
                        h.mHandler             = ReadU32(raw + 4);
                        h.mFlags               = ReadU32(raw + 8);
                        h.mPriority            = ReadU16(raw + 12);
                        h.mLanguage            = ReadU16(raw + 14);
                        h.mInitialFrames       = ReadU32(raw + 16);
                        h.mScale               = ReadU32(raw + 20);
                        h.mRate                = ReadU32(raw + 24);
                        h.mStart               = ReadU32(raw + 28);
                        h.mLength              = ReadU32(raw + 32);
                        h.mSuggestedBufferSize = ReadU32(raw + 36);
                        h.mQuality             = ReadU32(raw + 40);
                        h.mSampleSize          = ReadU32(raw + 44);
                        h.mFrameLeft           = static_cast<int16>(ReadU16(raw + 48));
                        h.mFrameTop            = static_cast<int16>(ReadU16(raw + 50));
                        h.mFrameRight          = static_cast<int16>(ReadU16(raw + 52));
                        h.mFrameBottom         = static_cast<int16>(ReadU16(raw + 54));
                    }
                } else if (subId == kStrf && subData + subSize <= listEnd) {
                    stream.mFormat.resize(subSize);
                    if (subSize != 0 && !ReadRaw(subData, stream.mFormat.data(), subSize)) {
                        stream.mFormat.clear();
                    }
                }
                sub = subData + PaddedSize(subSize);
            }
            mStreams.push_back(std::move(stream));
        }
        pos = data + PaddedSize(size);
    }
    return haveMain;
}

bool AviFile::AddIndexEntry(uint32 id, uint64 dataOffset, uint32 size, uint32 flags) {
    const int32 number = StreamFromChunkId(id);
    if (number < 0 || number >= static_cast<int32>(mStreams.size())) {
        return false;
    }
    if (static_cast<uint16>(id >> 16) == kTwoCCPaletteChange) {
        return true;
    }
    AviChunk chunk;
    chunk.mOffset = dataOffset;
    chunk.mSize   = size;
    chunk.mFlags  = flags;
    mStreams[number].mChunks.push_back(chunk);
    return true;
}

bool AviFile::ParseIndex(uint64 begin, uint32 size) {
    const uint32 count = size / kIndexEntrySize;
    if (count == 0) {
        return false;
    }
    std::vector<uint8> raw(static_cast<size_t>(count) * kIndexEntrySize);
    if (!ReadRaw(begin, raw.data(), static_cast<uint32>(raw.size()))) {
        return false;
    }

    // Смещения idx1 обычно отсчитываются от fourcc 'movi', но встречаются и
    // абсолютные: решает заголовок чанка по первой записи потока
    uint64 base = mMoviStart;
    for (uint32 i = 0; i < count; ++i) {
        const uint8* e  = raw.data() + static_cast<size_t>(i) * kIndexEntrySize;
        const uint32 id = ReadU32(e);
        if (StreamFromChunkId(id) < 0) {
            continue;
        }
        const uint32 offset = ReadU32(e + 8);
        uint8 probe[4];
        if (ReadRaw(mMoviStart + offset, probe, sizeof(probe)) && ReadU32(probe) == id) {
            base = mMoviStart;
        } else if (ReadRaw(offset, probe, sizeof(probe)) && ReadU32(probe) == id) {
            base = 0;
        }
        break;
    }

    bool any = false;
    for (uint32 i = 0; i < count; ++i) {
        const uint8* e = raw.data() + static_cast<size_t>(i) * kIndexEntrySize;
        if (AddIndexEntry(ReadU32(e), base + ReadU32(e + 8) + kChunkHeaderSize, ReadU32(e + 12), ReadU32(e + 4))) {
            any = true;
        }
    }
    if (!any) {
        for (AviStream& stream : mStreams) {
            stream.mChunks.clear();
        }
    }
    return any;
}

void AviFile::ScanMovi(uint64 begin, uint64 end) {
    for (uint64 pos = begin; pos + kChunkHeaderSize <= end;) {
        uint8 header[12];
        if (!ReadRaw(pos, header, kChunkHeaderSize)) {
            break;
        }
        const uint32 id   = ReadU32(header);
        const uint32 size = ReadU32(header + 4);
        const uint64 data = pos + kChunkHeaderSize;
        if (id == kList) {
            // LIST rec: данные чанков вложены в список
            ScanMovi(data + 4, data + size < end ? data + size : end);
        } else {
            AddIndexEntry(id, data, size, 0);
        }
        pos = data + PaddedSize(size);
    }
}

uint32 AviFile::StreamCount(uint32 type) const {
    uint32 count = 0;
    for (const AviStream& stream : mStreams) {
        if (stream.mHeader.mType == type) {
            ++count;
        }
    }
    return count;
}

const AviStream* AviFile::FindStream(uint32 type, uint32 index) const {
    for (const AviStream& stream : mStreams) {
        if (stream.mHeader.mType != type) {
            continue;
        }
        if (index == 0) {
            return &stream;
        }
        --index;
    }
    return nullptr;
}

bool AviFile::ReadRaw(uint64 offset, void* dst, uint32 size) {
    if (!Seek(mFile, offset)) {
        return false;
    }
    return fread(dst, 1, size, mFile) == size;
}

bool AviFile::Read(uint64 offset, void* dst, uint32 size, uint32* bytesRead) {
    std::lock_guard<std::mutex> lock(mReadMutex);
    if (mFile == nullptr || !Seek(mFile, offset)) {
        return false;
    }
    const size_t read = fread(dst, 1, size, mFile);
    *bytesRead        = static_cast<uint32>(read);
    return read == size;
}

bool AviFile::ReadChunk(const AviChunk& chunk, void* dst) {
    uint32 read = 0;
    return Read(chunk.mOffset, dst, chunk.mSize, &read);
}
