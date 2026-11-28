#include "platform/AudioDevice.h"
#include "platform/miniaudio/MaAudioStream.h"
#include "platform/miniaudio/MaAudioVoice.h"
#include "platform/miniaudio/MaEngine.h"

namespace platform {

namespace {

std::shared_ptr<MaEngine> gEngine;
bool gProbed = false;

} // namespace

bool AudioDevice::Probe() {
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
        gEngine = MaEngine::Create();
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

std::unique_ptr<AudioVoice> AudioDevice::CreateVoice(const PcmFormat& format, const void* pcm, uint32 bytes) {
    if (!gEngine) {
        return nullptr;
    }
    return MaAudioVoice::Create(gEngine, format, pcm, bytes);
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

} // namespace platform
