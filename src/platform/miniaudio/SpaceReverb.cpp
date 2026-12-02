#include "platform/miniaudio/SpaceReverb.h"

#include "audio/AudioDevSettings.h"

#include <algorithm>
#include <cmath>

namespace platform {

namespace {

// Задержки гребёнок и фазовращателей Freeverb в отсчётах при 44100 Гц; правый канал
// длиннее на kStereoSpread, чтобы каналы хвоста не совпадали
const double kTuningRate       = 44100.0;
const uint32 kCombTuning[8]    = {1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617};
const uint32 kAllpassTuning[4] = {556, 441, 341, 225};
const uint32 kStereoSpread     = 23;
const float kAllpassGain       = 0.5f;
const float kDecayDb           = 60.0f;
const float kSilence           = 1e-25f;
// Ранние отражения: отводы после задержки пресета, мс, и их доли
const float kTapMs[2][5]  = {{0.0f, 4.3f, 9.1f, 14.7f, 21.3f}, {1.9f, 6.2f, 11.8f, 17.5f, 24.0f}};
const float kTapWeight[5] = {1.0f, 0.85f, 0.7f, 0.55f, 0.4f};

uint32 Samples(double seconds, uint32 sampleRate) {
    return static_cast<uint32>(std::lround(seconds * sampleRate));
}

// Коэффициент однополюсного ФНЧ y += (1 - a) (x - y) с усилением magnitude на omega
float LowpassPole(float magnitude, double omega) {
    if (magnitude >= 1.0f) {
        return 0.0f;
    }
    const double m2 = static_cast<double>(magnitude) * magnitude;
    const double b  = 1.0 - m2 * std::cos(omega);
    const double c  = 1.0 - m2;
    return static_cast<float>((b - std::sqrt(b * b - c * c)) / c);
}

// Усиление петли задержки delay, при котором звук спадает на 60 дБ за decay секунд
float DecayGain(uint32 delay, double decay, uint32 sampleRate) {
    return static_cast<float>(std::pow(10.0, -kDecayDb / 20.0 * delay / (decay * sampleRate)));
}

float Flush(float v) {
    return std::fabs(v) < kSilence ? 0.0f : v;
}

} // namespace

SpaceReverb::SpaceReverb(uint32 sampleRate)
    : mSampleRate(sampleRate) {
    // Тоннель - EAX-пресет "driving tunnel", полуоткрытое место - "city streets" со спадом
    // короче родного, иначе каждая выемка у дороги звучит как тоннель
    const SpacePresetSettings* const places[kSpaceCount] = {&gAudioDevSettings.tunnel, &gAudioDevSettings.open};
    for (int32 i = 0; i < kSpaceCount; ++i) {
        const SpacePresetSettings& p = *places[i];
        InitRoom(mRooms[i], {p.gain, p.gainHf, p.decay, p.decayHfRatio, p.reflectionsGain, p.reflectionsDelay, p.lateGain, p.lateDelay});
    }
}

void SpaceReverb::InitRoom(Room& room, const Preset& preset) {
    const double omega = 2.0 * 3.14159265358979323846 * kHfReference / mSampleRate;
    const double scale = mSampleRate / kTuningRate;
    room.inputPole     = LowpassPole(preset.gainHf, omega);

    float tapEnergy = 0.0f;
    for (float w : kTapWeight) {
        tapEnergy += w * w;
    }
    // Пять отводов реже ранних отражений EAX-ревербератора, поэтому их общая энергия задана
    // выше энергии входа: с меньшей тоннель звучит глухо сразу после звука
    const float tapNorm = std::sqrt(gAudioDevSettings.tapEnergy / tapEnergy);
    uint32 longest      = 0;
    for (int32 ch = 0; ch < 2; ++ch) {
        for (int32 i = 0; i < kTapCount; ++i) {
            room.taps[ch][i] = {Samples(preset.reflectionsDelay + kTapMs[ch][i] / 1000.0, mSampleRate), kTapWeight[i] * tapNorm};
            longest          = (std::max)(longest, room.taps[ch][i].offset);
        }
    }
    room.lateOffset = Samples(preset.reflectionsDelay + preset.lateDelay, mSampleRate);
    longest         = (std::max)(longest, room.lateOffset);
    room.line.assign(longest + 1, 0.0f);
    room.pos        = 0;
    room.earlyLevel = preset.gain * preset.reflectionsGain;
    room.lateLevel  = preset.gain * preset.lateGain;

    for (int32 ch = 0; ch < 2; ++ch) {
        for (int32 i = 0; i < kCombCount; ++i) {
            Comb& comb         = room.combs[ch][i];
            const uint32 delay = static_cast<uint32>(std::lround((kCombTuning[i] + ch * kStereoSpread) * scale));
            comb.line.assign(delay, 0.0f);
            comb.pos           = 0;
            comb.lowpassed     = 0.0f;
            comb.feedback      = DecayGain(delay, preset.decay, mSampleRate);
            const float hfGain = DecayGain(delay, preset.decay * preset.decayHfRatio, mSampleRate);
            comb.damp          = LowpassPole(hfGain / comb.feedback, omega);
            // Энергия отклика петли - 1 / (1 - g^2): хвост любой длины несёт энергию входа
            comb.inScale = std::sqrt((1.0f - comb.feedback * comb.feedback) / kCombCount);
        }
        for (int32 i = 0; i < kAllpassCount; ++i) {
            Allpass& allpass = room.allpasses[ch][i];
            allpass.line.assign(static_cast<size_t>(std::lround((kAllpassTuning[i] + ch * kStereoSpread) * scale)), 0.0f);
            allpass.pos = 0;
        }
    }
}

void SpaceReverb::Clear() {
    for (Room& room : mRooms) {
        std::fill(room.line.begin(), room.line.end(), 0.0f);
        room.inputLow = 0.0f;
        for (int32 ch = 0; ch < 2; ++ch) {
            for (Comb& comb : room.combs[ch]) {
                std::fill(comb.line.begin(), comb.line.end(), 0.0f);
                comb.lowpassed = 0.0f;
            }
            for (Allpass& allpass : room.allpasses[ch]) {
                std::fill(allpass.line.begin(), allpass.line.end(), 0.0f);
            }
        }
    }
}

void SpaceReverb::RunRoom(Room& room, float input, float* left, float* right) {
    room.inputLow += (1.0f - room.inputPole) * (input - room.inputLow);
    room.inputLow         = Flush(room.inputLow);
    const uint32 length   = static_cast<uint32>(room.line.size());
    room.line[room.pos]   = room.inputLow;
    const auto delayed    = [&](uint32 offset) { return room.line[(room.pos + length - offset) % length]; };
    const float lateInput = delayed(room.lateOffset);
    float out[2]          = {};
    for (int32 ch = 0; ch < 2; ++ch) {
        float early = 0.0f;
        for (const Tap& tap : room.taps[ch]) {
            early += tap.gain * delayed(tap.offset);
        }
        float late = 0.0f;
        for (Comb& comb : room.combs[ch]) {
            const float y       = comb.line[comb.pos];
            comb.lowpassed      = Flush(y + comb.damp * (comb.lowpassed - y));
            comb.line[comb.pos] = lateInput * comb.inScale + comb.lowpassed * comb.feedback;
            comb.pos            = (comb.pos + 1) % static_cast<uint32>(comb.line.size());
            late += y;
        }
        for (Allpass& allpass : room.allpasses[ch]) {
            const float v             = allpass.line[allpass.pos];
            const float w             = Flush(late + kAllpassGain * v);
            allpass.line[allpass.pos] = w;
            allpass.pos               = (allpass.pos + 1) % static_cast<uint32>(allpass.line.size());
            late                      = v - kAllpassGain * w;
        }
        out[ch] = room.earlyLevel * early + room.lateLevel * late;
    }
    room.pos = (room.pos + 1) % length;
    *left    = out[0];
    *right   = out[1];
}

void SpaceReverb::Process(const float* in, float* out, uint32 frames, const float levels[kSpaceCount]) {
    bool silent = true;
    for (int32 i = 0; i < kSpaceCount; ++i) {
        silent = silent && mLevels[i] == 0.0f && levels[i] == 0.0f;
    }
    // Без отражений вход идёт как есть; хвост прошлого места при возврате не звучит
    if (silent) {
        if (!mCleared) {
            Clear();
            mCleared = true;
        }
        if (out != in) {
            std::copy(in, in + frames * 2, out);
        }
        return;
    }
    mCleared = false;
    float step[kSpaceCount];
    for (int32 i = 0; i < kSpaceCount; ++i) {
        step[i] = frames ? (levels[i] - mLevels[i]) / static_cast<float>(frames) : 0.0f;
    }
    for (uint32 f = 0; f < frames; ++f) {
        const float l = in[f * 2];
        const float r = in[f * 2 + 1];
        float wetL    = 0.0f;
        float wetR    = 0.0f;
        for (int32 i = 0; i < kSpaceCount; ++i) {
            float roomL;
            float roomR;
            RunRoom(mRooms[i], 0.5f * (l + r), &roomL, &roomR);
            mLevels[i] += step[i];
            wetL += mLevels[i] * roomL;
            wetR += mLevels[i] * roomR;
        }
        out[f * 2]     = l + wetL;
        out[f * 2 + 1] = r + wetR;
    }
    for (int32 i = 0; i < kSpaceCount; ++i) {
        mLevels[i] = levels[i];
    }
}

} // namespace platform
