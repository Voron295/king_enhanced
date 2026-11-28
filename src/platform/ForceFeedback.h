#pragma once

#include "core/IntTypes.h"

// Force feedback текущего устройства (platform/Joystick.h). Все эффекты - по
// одной оси X с направлением +1, без кнопки-триггера. Силы, коэффициенты и
// гейны - в долях kFfbNominalMax, времена - в микросекундах. Коды результата -
// как у джойстика (>= 0 - успех).
namespace platform {

constexpr int32 kFfbNominalMax = 10000;
constexpr uint32 kFfbInfinite  = 0xFFFFFFFF;
// Бит "эффект играет" в статусе FfbGetStatus
constexpr uint32 kFfbStatusPlaying = 1;

enum class FfbEffectType {
    Spring,
    Damper,
    ConstantForce,
    Sine,
    Square,
};

// Семейства эффектов для запроса поддержки
enum class FfbEffectFamily {
    Condition,
    ConstantForce,
    Periodic,
};

struct FfbCondition {
    int32 mOffset;
    int32 mPositiveCoefficient;
    int32 mNegativeCoefficient;
    uint32 mPositiveSaturation;
    uint32 mNegativeSaturation;
    int32 mDeadBand;
};

struct FfbPeriodic {
    uint32 mMagnitude; // отрицательная сила приходит дополнительным кодом
    int32 mOffset;
    uint32 mPhase;
    uint32 mPeriodUs;
};

struct FfbEffectDesc {
    FfbEffectType mType;
    uint32 mDurationUs;
    uint32 mGain;
    FfbCondition mCondition;  // Spring, Damper
    int32 mConstantMagnitude; // ConstantForce
    FfbPeriodic mPeriodic;    // Sine, Square
};

// Параметры эффекта для отладочного лога: значения бэкенда как есть
struct FfbEffectReport {
    uint32 mFlags;
    int32 mDurationUs;
    int32 mSamplePeriodUs;
    int32 mGain;
    bool mHasEnvelope;
    int32 mAttackLevel;
    int32 mAttackTimeUs;
    int32 mFadeLevel;
    int32 mFadeTimeUs;
    uint32 mStartDelayUs;
    uint32 mNumAxes;
    uint32 mAxis0;
    int32 mDirection0;
    bool mHasPeriodic;
    int32 mMagnitude;
    int32 mPeriodUs;
    int32 mPhase;
    int32 mOffset;
};

struct FfbEffectObject;
using FfbEffectId = FfbEffectObject*;

// Запросить у устройства эффекты семейства; false - сам запрос не прошёл
bool FfbQueryEffects(FfbEffectFamily family);
// Создать эффект на текущем устройстве; при ошибке *effect = nullptr
int32 FfbCreateEffect(const FfbEffectDesc& desc, FfbEffectId* effect);
void FfbReleaseEffect(FfbEffectId effect);

int32 FfbStart(FfbEffectId effect, uint32 iterations);
int32 FfbStop(FfbEffectId effect);
int32 FfbSetGain(FfbEffectId effect, uint32 gain);
int32 FfbSetConstantForce(FfbEffectId effect, int32 magnitude);
int32 FfbSetPeriodic(FfbEffectId effect, const FfbPeriodic& periodic);
int32 FfbGetStatus(FfbEffectId effect, uint32* status);
// Заполняет report и для пустого effect (значения по умолчанию бэкенда)
int32 FfbGetReport(FfbEffectId effect, FfbEffectReport* report);

// Приостановить и продолжить все эффекты устройства
int32 FfbPause();
int32 FfbContinue();
// Встроенная автоцентровка устройства
int32 FfbSetAutoCenter(bool enable);

} // namespace platform
