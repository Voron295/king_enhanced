#pragma once
#include "core/IntTypes.h"

#include <vector>

namespace platform {

// Отражения стен вокруг слушателя для звуков снаружи машины: тоннель и полуоткрытое место
// (улица, выемка, проезд под мостом). Стерео на входе, на выходе - вход плюс отражения
// обоих мест, каждое со своей долей
class SpaceReverb {
public:
    enum Space {
        kTunnel,
        kOpen,
        kSpaceCount
    };

    // Параметры места; уровни - линейные доли входа
    struct Preset {
        float gain;             // уровень всех отражений
        float gainHf;           // их уровень на kHfReference
        float decay;            // время спада на 60 дБ на средних частотах, с
        float decayHfRatio;     // время спада на kHfReference / decay
        float reflectionsGain;  // ранние отражения
        float reflectionsDelay; // задержка ранних отражений, с
        float lateGain;         // поздний хвост
        float lateDelay;        // задержка хвоста после ранних отражений, с
    };

    static const Preset kPresets[kSpaceCount];
    static constexpr float kHfReference = 5000.0f;

    explicit SpaceReverb(uint32 sampleRate);

    // frames кадров стерео; out может совпадать с in. Доли мест (0..1) за вызов плавно
    // доходят до levels; при нулевых долях вход проходит как есть
    void Process(const float* in, float* out, uint32 frames, const float levels[kSpaceCount]);

private:
    // Фильтр-гребёнка с затуханием высоких в петле
    struct Comb {
        std::vector<float> line;
        uint32 pos      = 0;
        float feedback  = 0.0f;
        float damp      = 0.0f;
        float inScale   = 0.0f;
        float lowpassed = 0.0f;
    };
    struct Allpass {
        std::vector<float> line;
        uint32 pos = 0;
    };
    struct Tap {
        uint32 offset;
        float gain;
    };

    static const int32 kCombCount    = 8;
    static const int32 kAllpassCount = 4;
    static const int32 kTapCount     = 5;

    struct Room {
        float inputPole = 0.0f;  // фильтр входа: уровень gainHf на kHfReference
        float inputLow  = 0.0f;
        std::vector<float> line; // моно вход после фильтра
        uint32 pos = 0;
        Tap taps[2][kTapCount] {};
        uint32 lateOffset = 0;
        float earlyLevel  = 0.0f;
        float lateLevel   = 0.0f;
        Comb combs[2][kCombCount];
        Allpass allpasses[2][kAllpassCount];
    };

    void InitRoom(Room& room, const Preset& preset);
    // Тишина во всех линиях задержки
    void Clear();
    static void RunRoom(Room& room, float input, float* left, float* right);

    uint32 mSampleRate;
    Room mRooms[kSpaceCount];
    float mLevels[kSpaceCount] {};
    bool mCleared = true;
};

} // namespace platform
