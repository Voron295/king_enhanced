#include "platform/VideoDecoder.h"

#include "platform/VideoDecoderBackends.h"

namespace platform {

// libavcodec первым: он один и тот же на всех системах и не зависит от кодеков, установленных в Windows
std::unique_ptr<VideoDecoder> VideoDecoder::Open(const VideoStreamFormat& format, OpenResult* result) {
#ifdef KING_HAVE_LIBAVCODEC
    std::unique_ptr<VideoDecoder> decoder = OpenLibavcodecVideoDecoder(format, result);
    if (decoder) {
        return decoder;
    }
#endif
    return OpenSystemVideoDecoder(format, result);
}

} // namespace platform
