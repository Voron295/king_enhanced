#include "platform/AudioDevice.h"
#include "platform/miniaudio/MaAudioStream.h"
#include "platform/miniaudio/MaAudioVoice.h"
#include "platform/miniaudio/MaEngine.h"

#include <algorithm>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace platform {

namespace {

std::shared_ptr<MaEngine> gEngine;
bool gProbed = false;

#ifdef KING_TEST_HARNESS
const uint32 kCaptureSampleRate = 48000;
#endif

} // namespace

bool AudioDevice::Probe() {
#ifdef KING_TEST_HARNESS
    if (harness::CapturesSound()) {
        gProbed = true;
        return true;
    }
#endif
    ma_context context;
    const ma_context_config config = MaEngine::ContextConfig();
    if (ma_context_init(nullptr, 0, &config, &context) != MA_SUCCESS) {
        return false;
    }
    ma_device_info* playback = nullptr;
    ma_uint32 playbackCount  = 0;
    const bool found         = ma_context_get_devices(&context, &playback, &playbackCount, nullptr, nullptr) == MA_SUCCESS && playbackCount > 0;
    ma_context_uninit(&context);
    gProbed = found;
    return found;
}

bool AudioDevice::Open() {
    if (!gProbed) {
        return false;
    }
    if (!gEngine) {
#ifdef KING_TEST_HARNESS
        gEngine = MaEngine::Create(harness::CapturesSound() ? kCaptureSampleRate : 0);
#else
        gEngine = MaEngine::Create();
#endif
    }
    return gEngine != nullptr;
}

// Живые голоса и потоки держат движок до своего разрушения.
void AudioDevice::Close() {
    gEngine.reset();
}

void AudioDevice::Unload() {
    Close();
    gProbed = false;
}

bool AudioDevice::IsOpen() {
    return gEngine != nullptr;
}

bool AudioDevice::GetMasterVolume(double* amplitude) {
    if (!gEngine) {
        return false;
    }
    const int32 cb = gEngine->GetMasterCentibels();
    *amplitude     = (cb < kCentibelsMin) ? 0.0 : std::pow(10.0, static_cast<double>(cb) * 0.0005);
    return true;
}

// Громкость только этого движка: микшер Windows не трогается.
void AudioDevice::SetMasterVolume(float amplitude) {
    if (gEngine) {
        gEngine->SetMasterCentibels(AmplitudeToCentibels(amplitude));
    }
}

void AudioDevice::SetFocusMuted(bool muted) {
    MaEngine::SetFocusMuted(muted);
}

void AudioDevice::SetSuspended(bool suspended) {
    MaEngine::SetSuspended(suspended);
}

std::unique_ptr<AudioVoice> AudioDevice::CreateVoice(const PcmFormat& format, const void* pcm, uint32 bytes, bool reflected) {
    if (!gEngine) {
        return nullptr;
    }
    return MaAudioVoice::Create(gEngine, format, pcm, bytes, reflected);
}

void AudioDevice::SetSpaceMix(float tunnel, float open) {
    if (gEngine) {
        gEngine->SetSpaceMix(tunnel, open);
    }
}

std::unique_ptr<AudioStream> AudioDevice::CreateStream(const PcmFormat& format, uint32 queueBytes) {
    std::shared_ptr<MaEngine> engine = gEngine;
    if (!engine) {
        engine = MaEngine::Create();
        if (!engine) {
            return nullptr;
        }
    }
    return MaAudioStream::Create(std::move(engine), format, queueBytes);
}

#ifdef KING_TEST_HARNESS
uint32 AudioDevice::CaptureSampleRate() {
    return (gEngine && harness::CapturesSound()) ? kCaptureSampleRate : 0;
}

void AudioDevice::ReadCapture(float* frames, uint32 count) {
    ma_uint64 read = 0;
    if (gEngine) {
        ma_engine_read_pcm_frames(gEngine->Get(), frames, count, &read);
    }
    std::fill(frames + static_cast<size_t>(read) * 2, frames + static_cast<size_t>(count) * 2, 0.0f);
}
#endif

} // namespace platform
