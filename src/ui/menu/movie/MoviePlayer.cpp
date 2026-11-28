#include "ui/menu/movie/MoviePlayer.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "graphics/GfxSurface.h" // GetDepthMode
#include "graphics/GraphicsDevice.h"
#include "graphics/SurfaceStore.h"

#include <algorithm>
#include <chrono>
#include <cstring>

namespace {

const int32 kFail = static_cast<int32>(0x80004005); // E_FAIL

// Пиксель распакованного кадра (0x00RRGGBB) -> 565. Старшие биты красного
// отсекает 16-битная запись.
uint16 PackPixel565(uint32 p) {
    return static_cast<uint16>(((((p >> 19) << 6) | ((p >> 10) & 0x3F)) << 5) | ((p >> 3) & 0x1F));
}

// Пиксель распакованного кадра (0x00RRGGBB) -> 555.
uint16 PackPixel555(uint32 p) {
    return static_cast<uint16>((((((p >> 19) & 0x1F) << 5) | ((p >> 11) & 0x1F)) << 5) | ((p >> 3) & 0x1F));
}

// Пиксель BGR 24 читается целым dword'ом: четвёртый байт отбрасывает упаковка
uint32 LoadPixel(const uint8* p) {
    uint32 value;
    memcpy(&value, p, sizeof(value));
    return value;
}

const uint16 kWaveFormatPcm = 1;

} // namespace

// 0x5C2420
int32 MoviePlayer::Stop() {
    if (mState == kStateClosed) {
        return 2;
    }
    if (mState != kStateStopped) {
        StopAudio();
        mState = kStateStopped;
        ResetPositions();
    }
    return 0;
}

void MoviePlayer::ResetPositions() {
    mVideoFrame    = 0;
    mAudioChunkPos = 0;
    mAudioChunk    = 0;
}

// 0x5C1270
void MoviePlayer::Close() {
    Stop();
    mState = kStateClosed;
    mVideo = nullptr;
    mAudio = nullptr;
    mDecoder.reset();
    mFile.Close();
    mSrcFrame     = std::vector<uint8>();
    mFrame        = std::vector<uint8>();
    mAudioScratch = std::vector<uint8>();
    mFrameWidth   = 0;
    mFrameHeight  = 0;
    mFrameStride  = 0;
}

// 0x5C1370
int32 MoviePlayer::Open(const char* path, int32 playFlags) {
    Close();
    mPlayFlags = playFlags;

    if (!mFile.Open(path) || mFile.StreamCount(kAviStreamVideo) != 1) {
        mFile.Close();
        return 1;
    }
    const AviStream* video = mFile.FindStream(kAviStreamVideo, 0);
    if (video->mHeader.mFlags & kAviStreamPaletteChanges) {
        WriteDebugWarning("avi has palette", 0);
    }

    platform::VideoStreamFormat format;
    if (!video->GetVideoSize(&format.mWidth, &format.mHeight, &format.mCodec) || format.mWidth <= 0 || format.mHeight == 0) {
        mFile.Close();
        return 1;
    }
    format.mFormat     = video->mFormat.data();
    format.mFormatSize = static_cast<uint32>(video->mFormat.size());
    platform::VideoDecoder::OpenResult result;
    mDecoder = platform::VideoDecoder::Open(format, &result);
    if (!mDecoder) {
        if (result == platform::VideoDecoder::OpenResult::kUnsupportedFormat) {
            WriteDebugWarning("unsupported format", 0);
        }
        mFile.Close();
        return 1;
    }

    uint32 maxChunk = 0;
    for (const AviChunk& chunk : video->mChunks) {
        if (chunk.mSize > maxChunk) {
            maxChunk = chunk.mSize;
        }
    }
    mVideo       = video;
    mFrameWidth  = static_cast<uint32>(format.mWidth);
    mFrameHeight = static_cast<uint32>(format.mHeight < 0 ? -format.mHeight : format.mHeight);
    mFrameStride = platform::VideoFrameStride(format.mWidth);
    mSrcFrame.resize(maxChunk);
    // Лишние байты в конце: последний пиксель читается dword'ом. Первый вызов
    // DecodeFrame выводит буфер ещё до распаковки первого кадра - он чёрный.
    mFrame.assign(static_cast<size_t>(mFrameStride) * mFrameHeight + sizeof(uint32), 0);

    // Беззнаковый dwRate делится на знаковый dwScale
    mFrameRate = static_cast<double>(video->mHeader.mRate) / static_cast<int32>(video->mHeader.mScale);
    mState     = kStateStopped;
    ResetPositions();

    const AviStream* audio = mFile.FindStream(kAviStreamAudio, 0);
    if (audio == nullptr) {
        return 0;
    }
    AviAudioFormat audioFormat;
    audio->GetAudioFormat(&audioFormat);
    // Сжатый звук устройство не принимает: ролик идёт без звука
    if (audioFormat.mFormatTag != kWaveFormatPcm || audioFormat.mBlockAlign == 0 || audioFormat.mAvgBytesPerSec < audioFormat.mBlockAlign) {
        WriteDebugWarning("msavi: Couldn't create sound buffer.", 0);
        return 0;
    }
    mAudio                       = audio;
    mAudioFormat.mSampleRate     = audioFormat.mSamplesPerSec;
    mAudioFormat.mBytesPerSecond = audioFormat.mAvgBytesPerSec;
    mAudioFormat.mChannels       = audioFormat.mChannels;
    mAudioFormat.mBlockAlign     = audioFormat.mBlockAlign;
    mAudioFormat.mBitsPerSample  = audioFormat.mBitsPerSample;
    mAudioLeadBytes              = audioFormat.mAvgBytesPerSec - audioFormat.mAvgBytesPerSec % audioFormat.mBlockAlign;
    mAudioScratch.resize(mAudioLeadBytes + audioFormat.mBlockAlign);
    return 0;
}

// Устройство берётся общее с эффектами, если оно открыто, иначе бэкенд
// поднимает своё. Секунда звука заливается до старта, а часы видео
// запускаются уже после него.
void MoviePlayer::StartAudio() {
    if (mAudio == nullptr) {
        return;
    }
    mSound = platform::AudioDevice::CreateStream(mAudioFormat, mAudioLeadBytes * 2);
    if (!mSound) {
        WriteDebugWarning("msavi: Couldn't create sound buffer.", 0);
        return;
    }
    mAudioCarry = 0;
    FeedAudio();
    mSound->Play();
    mAudioQuit   = false;
    mAudioThread = std::thread(&MoviePlayer::AudioThread, this);
}

void MoviePlayer::StopAudio() {
    if (mAudioThread.joinable()) {
        mAudioQuit = true;
        mAudioThread.join();
    }
    mSound.reset();
}

// Подкачка идёт своим потоком: звук не ждёт кадров и продолжает идти, когда
// игра не рисует (окно не в фокусе), а видео потом догоняет его по часам.
void MoviePlayer::AudioThread() {
    while (!mAudioQuit) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        FeedAudio();
    }
}

void MoviePlayer::FeedAudio() {
    const uint32 queued = mSound->QueuedBytes();
    if (queued >= mAudioLeadBytes) {
        return;
    }
    uint32 size = mAudioLeadBytes - queued;
    size        = (std::min)(size, static_cast<uint32>(mAudioScratch.size()) - mAudioCarry);
    ReadAudio(mAudioScratch.data() + mAudioCarry, &size);
    const uint32 total = mAudioCarry + size;
    if (total == 0) {
        return;
    }
    // Очередь принимает только целые блоки; ёмкость вдвое больше запаса,
    // так что недобор - только неполный блок в конце
    const uint32 pushed = mSound->Push(mAudioScratch.data(), total);
    mAudioCarry         = total - pushed;
    memmove(mAudioScratch.data(), mAudioScratch.data() + pushed, mAudioCarry);
}

// 0x5C1AF0. Читает чанками индекса звука; у последнего чанка при
// kPlayLoopAudio позиция уходит в начало и чтение заканчивается.
int32 MoviePlayer::ReadAudio(uint8* dst, uint32* ioSize) {
    if (mState == kStateClosed || mState == kStateStopped) {
        *ioSize = 0;
        return kFail;
    }
    const int32 chunkCount = mAudio != nullptr ? static_cast<int32>(mAudio->mChunks.size()) : 0;
    if (mAudioChunk >= chunkCount) {
        *ioSize = 0;
        return 0;
    }

    uint32 total = 0;
    // Ветка ошибки позиционирования читает счётчик до первого чтения
    uint32 bytesRead = 0;
    int32 branch;
    while (*ioSize != 0) {
        const AviChunk& chunk  = mAudio->mChunks[mAudioChunk];
        const uint64 start     = chunk.mOffset + mAudioChunkPos;
        const uint32 remaining = chunk.mSize - mAudioChunkPos;
        if (remaining > *ioSize) {
            branch = 0;
            if (!mFile.Read(start, dst, *ioSize, &bytesRead)) {
                goto readError;
            }
            total += bytesRead;
            mAudioChunkPos += bytesRead;
            *ioSize = 0;
        } else {
            branch = 1;
            if (!mFile.Read(start, dst, remaining, &bytesRead)) {
                goto readError;
            }
            *ioSize -= bytesRead;
            total += bytesRead;
            dst += bytesRead;
            mAudioChunkPos = 0;
            mAudioChunk    = mAudioChunk + 1;
            if (mAudioChunk >= chunkCount) {
                if (mPlayFlags & kPlayLoopAudio) {
                    mAudioChunk = 0;
                }
                break;
            }
        }
    }
    *ioSize = total;
    return 0;

readError:
    *ioSize = bytesRead + total;
    WriteDebugWarning("error in read avi", branch);
    return kFail;
}

// 0x5C2310. Видео идёт по игровым часам: отставание больше 10 кадров не
// догоняется - позиция прыгает на +10 и распаковывается один кадр.
// (GameTimeMs() - mStartTime) * mFrameRate * 0.001 целиком в double с усечением.
int32 MoviePlayer::DecodeFrame(int32 x, int32 y, uint32 width, uint32 height) {
    if (mState == kStateClosed) {
        return 2;
    }
    if (mState == kStateStopped) {
        mState = kStatePlaying;
        StartAudio();
        mStartTime = GameTimeMs();
    }

    const int32 frameCount = static_cast<int32>(mVideo->mChunks.size());
    const int32 target     = static_cast<int32>((GameTimeMs() - mStartTime) * mFrameRate * 0.001);
    const int32 skip       = mVideoFrame + 10;
    if (target > skip) {
        mVideoFrame = skip;
        if (skip < frameCount) {
            mVideoFrame = skip + 1;
            ReadVideoFrame(skip);
        }
    } else {
        while (mVideoFrame < target) {
            const int32 frame = mVideoFrame;
            mVideoFrame       = frame + 1;
            ReadVideoFrame(frame);
            if (mVideoFrame >= frameCount) {
                break;
            }
        }
    }

    if (mVideoFrame >= frameCount) {
        StopAudio();
        mState = kStateStopped;
        ResetPositions();
        return 1;
    }

    BlitFrame(x, y, width, height);
    return 0;
}

// 0x5C19C0
int32 MoviePlayer::ReadVideoFrame(int32 index) {
    const AviChunk& chunk = mVideo->mChunks[index];
    if (!mFile.ReadChunk(chunk, mSrcFrame.data())) {
        return 1;
    }
    if (!mDecoder->Decode(mSrcFrame.data(), chunk.mSize, mFrame.data())) {
        return 1;
    }
    return 0;
}

// 0x5C1D10. Кадр лежит снизу вверх (DIB), строки источника идут от
// последней. Отсечение слева/сверху сдвигает только приёмник: источник
// читается с нулевого столбца и последней строки.
void MoviePlayer::BlitFrame(int32 x, int32 y, uint32 width, uint32 height) {
    SurfaceLock desc;
    if (!gGraphicsDevice.LockFrame(&desc, FrameAccess::Write)) {
        WriteDebugWarning("Mmedia can't lock BackBuffer", 0);
        return;
    }

    uint8* data        = static_cast<uint8*>(desc.mData);
    const uint32 srcW  = mFrameWidth;
    const uint32 srcH  = mFrameHeight;
    const uint32 surfW = desc.mWidth;
    const uint32 surfH = desc.mHeight;
    const int32 pitch  = desc.mPitch;

    if (x >= static_cast<int32>(surfW) || y >= static_cast<int32>(surfH) || x + width == 0 || y + height == 0) {
        gGraphicsDevice.UnlockFrame();
        return;
    }
    if (x < 0) {
        width = x + width;
        x     = 0;
    }
    if (y < 0) {
        height = y + height;
        y      = 0;
    }
    if (x + width > surfW) {
        width = surfW - x;
    }
    if (y + height > surfH) {
        height = surfH - y;
    }

    const uint32 bpp    = 3;
    const uint32 stride = mFrameStride;
    const uint8* src    = mFrame.data();
    uint8* row          = data + pitch * y + x * 2;

    const int32 depth = GetDepthMode();
    if (depth != kPixel565 && depth != kPixel555) {
        gGraphicsDevice.UnlockFrame();
        return;
    }
    const bool is565 = (depth == kPixel565);
    if ((mPlayFlags & kPlayStretch) && (srcW != width || srcH != height)) {
        uint32 rowAcc = 0;
        for (uint32 i = 0; i < height; ++i) {
            const uint8* srcRow = src + (srcH - rowAcc / height - 1) * stride;
            uint16* out         = reinterpret_cast<uint16*>(row);
            uint32 colAcc       = 0;
            for (uint32 j = 0; j < width; ++j) {
                const uint32 p = LoadPixel(srcRow + (colAcc / width) * bpp);
                colAcc += srcW;
                *out++ = is565 ? PackPixel565(p) : PackPixel555(p);
            }
            rowAcc += srcH;
            row += pitch;
        }
    } else {
        const uint32 rows   = height < srcH ? height : srcH;
        const uint32 cols   = width < srcW ? width : srcW;
        const uint8* srcRow = src + (srcH - 1) * stride;
        for (uint32 i = 0; i < rows; ++i) {
            uint16* out = reinterpret_cast<uint16*>(row);
            for (uint32 j = 0; j < cols; ++j) {
                *out++ = is565 ? PackPixel565(LoadPixel(srcRow + j * bpp)) : PackPixel555(LoadPixel(srcRow + j * bpp));
            }
            srcRow -= stride;
            row += pitch;
        }
    }

    gGraphicsDevice.UnlockFrame();
}
