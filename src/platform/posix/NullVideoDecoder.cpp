#ifndef _WIN32

#include "platform/VideoDecoder.h"

namespace platform {

// Кодеки роликов (Indeo) есть только в Video for Windows: ролики пропускаются
std::unique_ptr<VideoDecoder> VideoDecoder::Open(const VideoStreamFormat&, OpenResult* result) {
    *result = OpenResult::kNoCodec;
    return nullptr;
}

} // namespace platform

#endif
