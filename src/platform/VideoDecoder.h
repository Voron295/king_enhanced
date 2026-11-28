#pragma once
#include "core/common.h"

#include <memory>

namespace platform {

// Формат сжатого видеопотока
struct VideoStreamFormat {
    uint32 mCodec = 0; // FOURCC (biCompression)
    int32 mWidth  = 0;
    int32 mHeight = 0;
    // strf потока как в файле (BITMAPINFOHEADER и хвост кодека)
    const uint8* mFormat = nullptr;
    uint32 mFormatSize   = 0;
};

// Распаковщик кадров видеопотока. Кадр на выходе - BGR 24 бит, строки снизу
// вверх, каждая выровнена на 4 байта (раскладка DIB): VideoFrameStride(mWidth)
// x mHeight байт.
class VideoDecoder {
public:
    enum class OpenResult : uint8 {
        kOk,
        kNoCodec,           // нет распаковщика для mCodec
        kUnsupportedFormat, // распаковщик не выдаёт BGR 24
        kFailed,
    };

    virtual ~VideoDecoder() = default;

    // nullptr при отказе, причина - в *result
    static std::unique_ptr<VideoDecoder> Open(const VideoStreamFormat& format, OpenResult* result);

    // Межкадровые кодеки опираются на предыдущий распакованный кадр: после
    // пропуска кадров картинка неверна до ближайшего ключевого
    virtual bool Decode(const void* data, uint32 size, uint8* dst) = 0;
};

inline uint32 VideoFrameStride(int32 width) {
    return (static_cast<uint32>(width) * 3 + 3) & ~3u;
}

} // namespace platform
