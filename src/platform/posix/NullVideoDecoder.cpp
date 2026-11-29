#ifndef _WIN32

#include "platform/VideoDecoderBackends.h"

namespace platform {

// Системного распаковщика нет: ролики идут только через libavcodec, без неё пропускаются
std::unique_ptr<VideoDecoder> OpenSystemVideoDecoder(const VideoStreamFormat&, VideoDecoder::OpenResult* result) {
    *result = VideoDecoder::OpenResult::kNoCodec;
    return nullptr;
}

} // namespace platform

#endif
