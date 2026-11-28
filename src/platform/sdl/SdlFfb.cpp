#include "core/Log.h"
#include "platform/ForceFeedback.h"
#include "platform/sdl/SdlJoystickInternal.h"

#include <algorithm>
#include <cstdio>

namespace platform {

struct FfbEffectObject {
    SDL_HapticEffectID mId;
    uint32 mGeneration;
    FfbEffectDesc mDesc;
};

namespace {

// Отчёт в единицах DirectInput: флаги DIEFF_OBJECTOFFSETS | DIEFF_CARTESIAN,
// ось DIJOFS_X
constexpr uint32 kReportFlags = 0x02 | 0x10;
constexpr uint32 kReportAxis  = 0;

void LogSdlError(const char* what) {
    char text[300];
    std::snprintf(text, sizeof(text), "\nJOYSTICK(SDL): %s failed - %s", what, SDL_GetError());
    WriteLogLine(text);
}

// Эффект создан на текущем haptic и тот с тех пор не закрывался
SDL_Haptic* LiveHaptic(FfbEffectId effect) {
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!effect || !haptic || effect->mGeneration != SdlJoystickHapticGeneration()) {
        return nullptr;
    }
    return haptic;
}

int64 ApplyGain(int64 value, uint32 gain) {
    return value * std::min<uint32>(gain, kFfbNominalMax) / kFfbNominalMax;
}

// Обратные к пересчёту SDL в DirectInput (x * 10000 / 0x7FFF с отсечением):
// округление вверх возвращает в устройство ровно исходное значение
int16 ToSdlLevel(int64 value) {
    const int64 magnitude = value < 0 ? -value : value;
    const int64 level     = std::min<int64>((magnitude * 0x7FFF + kFfbNominalMax - 1) / kFfbNominalMax, 0x7FFF);
    return static_cast<int16>(value < 0 ? -level : level);
}

// Насыщение и deadband SDL делит пополам перед тем же пересчётом
uint16 ToSdlHalfScale(int64 value) {
    if (value <= 0) {
        return 0;
    }
    if (value >= kFfbNominalMax) {
        return 0xFFFF;
    }
    return static_cast<uint16>(2 * ((value * 0x7FFF + kFfbNominalMax - 1) / kFfbNominalMax));
}

uint32 ToSdlLength(uint32 durationUs) {
    if (durationUs == kFfbInfinite) {
        return SDL_HAPTIC_INFINITY;
    }
    return durationUs / 1000;
}

uint16 ToSdlPeriod(uint32 periodUs) {
    return static_cast<uint16>(std::clamp<uint32>((periodUs + 500) / 1000, 1, 0xFFFF));
}

SDL_HapticDirection SteeringDirection() {
    SDL_HapticDirection direction {};
    direction.type = SDL_HAPTIC_STEERING_AXIS;
    return direction;
}

// Гейн эффекта SDL не поддерживает (есть только общий на устройство):
// он умножается на силы, коэффициенты и насыщения
SDL_HapticEffect ToSdlEffect(const FfbEffectDesc& desc) {
    SDL_HapticEffect effect;
    SDL_zero(effect);
    const uint32 gain = desc.mGain;
    switch (desc.mType) {
        case FfbEffectType::Spring:
        case FfbEffectType::Damper: {
            SDL_HapticCondition& condition = effect.condition;
            const FfbCondition& source     = desc.mCondition;
            condition.type                 = desc.mType == FfbEffectType::Spring ? SDL_HAPTIC_SPRING : SDL_HAPTIC_DAMPER;
            condition.direction            = SteeringDirection();
            condition.length               = ToSdlLength(desc.mDurationUs);
            condition.right_sat[0]         = ToSdlHalfScale(ApplyGain(source.mPositiveSaturation, gain));
            condition.left_sat[0]          = ToSdlHalfScale(ApplyGain(source.mNegativeSaturation, gain));
            condition.right_coeff[0]       = ToSdlLevel(ApplyGain(source.mPositiveCoefficient, gain));
            condition.left_coeff[0]        = ToSdlLevel(ApplyGain(source.mNegativeCoefficient, gain));
            condition.deadband[0]          = ToSdlHalfScale(source.mDeadBand);
            condition.center[0]            = ToSdlLevel(source.mOffset);
            break;
        }
        case FfbEffectType::ConstantForce: {
            SDL_HapticConstant& constant = effect.constant;
            constant.type                = SDL_HAPTIC_CONSTANT;
            constant.direction           = SteeringDirection();
            constant.length              = ToSdlLength(desc.mDurationUs);
            constant.level               = ToSdlLevel(ApplyGain(desc.mConstantMagnitude, gain));
            break;
        }
        case FfbEffectType::Sine:
        case FfbEffectType::Square: {
            SDL_HapticPeriodic& periodic = effect.periodic;
            const FfbPeriodic& source    = desc.mPeriodic;
            periodic.type                = desc.mType == FfbEffectType::Sine ? SDL_HAPTIC_SINE : SDL_HAPTIC_SQUARE;
            periodic.direction           = SteeringDirection();
            periodic.length              = ToSdlLength(desc.mDurationUs);
            periodic.period              = ToSdlPeriod(source.mPeriodUs);
            // Отрицательная сила в mMagnitude - дополнительный код; SDL
            // принимает её со знаком как сдвиг фазы на полпериода
            periodic.magnitude = ToSdlLevel(ApplyGain(static_cast<int32>(source.mMagnitude), gain));
            periodic.offset    = ToSdlLevel(ApplyGain(source.mOffset, gain));
            periodic.phase     = static_cast<uint16>(source.mPhase % 36000);
            break;
        }
    }
    return effect;
}

int32 UpdateEffect(FfbEffectId effect, const FfbEffectDesc& desc) {
    SDL_Haptic* const haptic = LiveHaptic(effect);
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    const SDL_HapticEffect data = ToSdlEffect(desc);
    if (!SDL_UpdateHapticEffect(haptic, effect->mId, &data)) {
        LogSdlError("SDL_UpdateHapticEffect");
        return kJoyResultFail;
    }
    effect->mDesc = desc;
    return kJoyResultOk;
}

} // namespace

bool FfbQueryEffects(FfbEffectFamily family) {
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!haptic) {
        return false;
    }
    const uint32 features = SDL_GetHapticFeatures(haptic);
    switch (family) {
        case FfbEffectFamily::Condition:
            return (features & (SDL_HAPTIC_SPRING | SDL_HAPTIC_DAMPER)) != 0;
        case FfbEffectFamily::ConstantForce:
            return (features & SDL_HAPTIC_CONSTANT) != 0;
        case FfbEffectFamily::Periodic:
        default:
            return (features & (SDL_HAPTIC_SINE | SDL_HAPTIC_SQUARE)) != 0;
    }
}

int32 FfbCreateEffect(const FfbEffectDesc& desc, FfbEffectId* effect) {
    *effect                  = nullptr;
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    const SDL_HapticEffect data = ToSdlEffect(desc);
    if (!SDL_HapticEffectSupported(haptic, &data)) {
        return kSdlResultUnsupported;
    }
    const SDL_HapticEffectID id = SDL_CreateHapticEffect(haptic, &data);
    if (id < 0) {
        LogSdlError("SDL_CreateHapticEffect");
        return kJoyResultFail;
    }
    *effect = new FfbEffectObject {id, SdlJoystickHapticGeneration(), desc};
    return kJoyResultOk;
}

void FfbReleaseEffect(FfbEffectId effect) {
    if (!effect) {
        return;
    }
    if (SDL_Haptic* const haptic = LiveHaptic(effect)) {
        SDL_DestroyHapticEffect(haptic, effect->mId);
    }
    delete effect;
}

int32 FfbStart(FfbEffectId effect, uint32 iterations) {
    SDL_Haptic* const haptic = LiveHaptic(effect);
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    const uint32 count = iterations == kFfbInfinite ? SDL_HAPTIC_INFINITY : iterations;
    if (!SDL_RunHapticEffect(haptic, effect->mId, count)) {
        LogSdlError("SDL_RunHapticEffect");
        return kJoyResultFail;
    }
    return kJoyResultOk;
}

int32 FfbStop(FfbEffectId effect) {
    SDL_Haptic* const haptic = LiveHaptic(effect);
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    return SDL_StopHapticEffect(haptic, effect->mId) ? kJoyResultOk : kJoyResultFail;
}

int32 FfbSetGain(FfbEffectId effect, uint32 gain) {
    if (!effect) {
        return kJoyResultNotInitialized;
    }
    FfbEffectDesc desc = effect->mDesc;
    desc.mGain         = gain;
    return UpdateEffect(effect, desc);
}

int32 FfbSetConstantForce(FfbEffectId effect, int32 magnitude) {
    if (!effect) {
        return kJoyResultNotInitialized;
    }
    FfbEffectDesc desc      = effect->mDesc;
    desc.mConstantMagnitude = magnitude;
    return UpdateEffect(effect, desc);
}

int32 FfbSetPeriodic(FfbEffectId effect, const FfbPeriodic& periodic) {
    if (!effect) {
        return kJoyResultNotInitialized;
    }
    FfbEffectDesc desc = effect->mDesc;
    desc.mPeriodic     = periodic;
    return UpdateEffect(effect, desc);
}

int32 FfbGetStatus(FfbEffectId effect, uint32* status) {
    *status                  = 0;
    SDL_Haptic* const haptic = LiveHaptic(effect);
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    if (!(SDL_GetHapticFeatures(haptic) & SDL_HAPTIC_STATUS)) {
        return kSdlResultUnsupported;
    }
    if (SDL_GetHapticEffectStatus(haptic, effect->mId)) {
        *status = kFfbStatusPlaying;
    }
    return kJoyResultOk;
}

// Параметры из описания эффекта в единицах DirectInput: SDL их у устройства не
// перечитывает
int32 FfbGetReport(FfbEffectId effect, FfbEffectReport* report) {
    *report = FfbEffectReport {};
    if (!effect) {
        return kJoyResultNotInitialized;
    }
    const FfbEffectDesc& desc = effect->mDesc;
    report->mFlags            = kReportFlags;
    report->mDurationUs       = static_cast<int32>(desc.mDurationUs);
    report->mGain             = static_cast<int32>(desc.mGain);
    report->mHasEnvelope      = false;
    report->mNumAxes          = 1;
    report->mAxis0            = kReportAxis;
    report->mDirection0       = 1;
    report->mHasPeriodic      = desc.mType == FfbEffectType::Sine || desc.mType == FfbEffectType::Square;
    if (report->mHasPeriodic) {
        report->mMagnitude = static_cast<int32>(desc.mPeriodic.mMagnitude);
        report->mPeriodUs  = static_cast<int32>(desc.mPeriodic.mPeriodUs);
        report->mPhase     = static_cast<int32>(desc.mPeriodic.mPhase);
        report->mOffset    = desc.mPeriodic.mOffset;
    }
    return LiveHaptic(effect) ? kJoyResultOk : kJoyResultNotInitialized;
}

int32 FfbPause() {
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    if (!(SDL_GetHapticFeatures(haptic) & SDL_HAPTIC_PAUSE)) {
        return kSdlResultUnsupported;
    }
    return SDL_PauseHaptic(haptic) ? kJoyResultOk : kJoyResultFail;
}

int32 FfbContinue() {
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    if (!(SDL_GetHapticFeatures(haptic) & SDL_HAPTIC_PAUSE)) {
        return kSdlResultUnsupported;
    }
    return SDL_ResumeHaptic(haptic) ? kJoyResultOk : kJoyResultFail;
}

int32 FfbSetAutoCenter(bool enable) {
    SDL_Haptic* const haptic = SdlJoystickHaptic();
    if (!haptic) {
        return kJoyResultNotInitialized;
    }
    if (!(SDL_GetHapticFeatures(haptic) & SDL_HAPTIC_AUTOCENTER)) {
        return kSdlResultUnsupported;
    }
    if (!SDL_SetHapticAutocenter(haptic, enable ? 100 : 0)) {
        LogSdlError("SDL_SetHapticAutocenter");
        return kJoyResultFail;
    }
    return kJoyResultOk;
}

} // namespace platform
