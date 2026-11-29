#include "platform/VideoDecoderBackends.h"

#include <Windows.h>
#include <cstring>
#include <vfw.h>

namespace platform {

namespace {

// BITMAPINFOHEADER с местом под палитру
struct BitmapFormat {
    BITMAPINFOHEADER mHeader;
    RGBQUAD mPalette[256];
};

// Распаковка установленным в системе кодеком Video for Windows (ICM)
class Win32VideoDecoder : public VideoDecoder {
public:
    ~Win32VideoDecoder() override {
        if (mCodec != nullptr) {
            ICSendMessage(mCodec, ICM_DECOMPRESS_END, 0, 0);
            ICClose(mCodec);
        }
    }

    OpenResult Init(const VideoStreamFormat& format) {
        memset(&mSrc, 0, sizeof(mSrc));
        const uint32 size = format.mFormatSize < sizeof(mSrc) ? format.mFormatSize : static_cast<uint32>(sizeof(mSrc));
        if (format.mFormat == nullptr || size < sizeof(BITMAPINFOHEADER)) {
            return OpenResult::kFailed;
        }
        memcpy(&mSrc, format.mFormat, size);

        mDst   = mSrc;
        mCodec = ICOpen(ICTYPE_VIDEO, mSrc.mHeader.biCompression, ICMODE_DECOMPRESS);
        if (mCodec == nullptr) {
            return OpenResult::kNoCodec;
        }
        mDst.mHeader.biBitCount    = 24;
        mDst.mHeader.biCompression = BI_RGB;
        if (ICSendMessage(mCodec, ICM_DECOMPRESS_QUERY, reinterpret_cast<DWORD_PTR>(&mSrc), reinterpret_cast<DWORD_PTR>(&mDst)) != ICERR_OK) {
            return OpenResult::kUnsupportedFormat;
        }
        if (ICSendMessage(mCodec, ICM_DECOMPRESS_BEGIN, reinterpret_cast<DWORD_PTR>(&mSrc), reinterpret_cast<DWORD_PTR>(&mDst)) != ICERR_OK) {
            return OpenResult::kFailed;
        }
        const int32 height       = mDst.mHeader.biHeight < 0 ? -mDst.mHeader.biHeight : mDst.mHeader.biHeight;
        mDst.mHeader.biSizeImage = VideoFrameStride(mDst.mHeader.biWidth) * static_cast<uint32>(height);
        return OpenResult::kOk;
    }

    bool Decode(const void* data, uint32 size, uint8* dst) override {
        mSrc.mHeader.biSizeImage = size;
        return ICDecompress(mCodec, 0, &mSrc.mHeader, const_cast<void*>(data), &mDst.mHeader, dst) == ICERR_OK;
    }

private:
    HIC mCodec = nullptr;
    BitmapFormat mSrc {};
    BitmapFormat mDst {};
};

} // namespace

std::unique_ptr<VideoDecoder> OpenSystemVideoDecoder(const VideoStreamFormat& format, VideoDecoder::OpenResult* result) {
    std::unique_ptr<Win32VideoDecoder> decoder(new Win32VideoDecoder());
    *result = decoder->Init(format);
    if (*result != VideoDecoder::OpenResult::kOk) {
        return nullptr;
    }
    return decoder;
}

} // namespace platform
