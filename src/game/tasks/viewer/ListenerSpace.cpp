#include "game/tasks/viewer/ListenerSpace.h"

#include "audio/AudioSettings.h"
#include "audio/Sound.h"
#include "game/vehicle/Vehicle.h"
#include "platform/AudioDevice.h"

#include <cmath>

#ifdef KING_TEST_HARNESS
#include "test/harness/SoundJournal.h"
#endif

namespace {

// 22-26 лучей через коллизию - 10 раз в секунду; допуск - на сумму шагов кадра
const double kSampleInterval = 0.1;
const double kTimeTolerance  = 1e-6;
// Сглаживание долей: въезд в тоннель нарастает примерно за 0.4 с
const double kSmoothing = 0.15;

} // namespace

void ListenerSpace::Update(Vehicle* vehicle, double frameDt) {
    // Без звука доли некуда отдать, пробы по коллизии не нужны
    if (!gAudioSettings.reverb || !vehicle || !IsAudioActive()) {
        Reset();
        return;
    }
    const Matrix pose = vehicle->GetTaskPosMatrix();
    const bool sample = !mSampled || mSinceSample + frameDt >= kSampleInterval - kTimeTolerance;
    mSinceSample      = sample ? 0.0 : mSinceSample + frameDt;
    if (sample) {
        ProbeEnclosure(vehicle->GetTaskBlock(), pose.pos, pose.front, &mRaw);
    }
    // Первая проба ставит доли сразу: камера могла появиться уже в тоннеле
    const float blend = mSampled ? static_cast<float>(1.0 - std::exp(-frameDt / kSmoothing)) : 1.0f;
    mSampled          = true;
    mTunnel += (mRaw.tunnel - mTunnel) * blend;
    mOpen += (mRaw.open - mOpen) * blend;
    platform::AudioDevice::SetSpaceMix(mTunnel, mOpen);
#ifdef KING_TEST_HARNESS
    harness::LogSoundSpace(sample, pose.pos, mRaw, mTunnel, mOpen);
#endif
}

void ListenerSpace::Reset() {
    if (mSampled || mTunnel != 0.0f || mOpen != 0.0f) {
        platform::AudioDevice::SetSpaceMix(0.0f, 0.0f);
    }
    mRaw         = {};
    mTunnel      = 0.0f;
    mOpen        = 0.0f;
    mSinceSample = 0.0;
    mSampled     = false;
}
