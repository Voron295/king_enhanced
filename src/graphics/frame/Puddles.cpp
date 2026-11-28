#include "graphics/frame/Puddles.h"

#include "core/GameClock.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/frame/ReflectionSettings.h"

#include <algorithm>

Puddles gPuddles;

namespace {

// Лужи набираются от сухого до полной мокрости за столько секунд игрового времени
constexpr double kFillSeconds = 30.0;
// Шаг времени больше этого или назад - скачок (загрузка, рестарт): мокрость сразу
// становится целевой, с
constexpr double kMaxStepSeconds = 5.0;
// Облачность, с которой идёт дождь (TaskRain), и её запас до полного дождя
constexpr double kRainCloudiness      = 0.7;
constexpr double kRainCloudinessRange = 0.3;

} // namespace

void Puddles::Update() {
    const ReflectionSettings& s = gReflectionSettings;
    float target                = 0.0f;
    float rain                  = 0.0f;
    if (gWeatherTask) {
        target = std::clamp(gWeatherTask->mRainIntensity, 0.0f, 1.0f);
        rain   = static_cast<float>(std::clamp((gWeatherTask->mCloudiness - kRainCloudiness) / kRainCloudinessRange, 0.0, 1.0));
    }
    const double now  = gTheGameInstance ? GetGameTickCount() : mLastTime;
    const double step = mHasTime ? now - mLastTime : -1.0;
    mLastTime         = now;
    mHasTime          = true;
    if (step < 0.0 || step > kMaxStepSeconds) {
        mWetness = target;
    } else if (target > mWetness) {
        mWetness = std::min(target, mWetness + static_cast<float>(step / kFillSeconds));
    } else {
        mWetness = std::max(target, mWetness - static_cast<float>(step / s.puddleDry));
    }
    mRain = rain;
    if (s.puddleForce) {
        mWetness = s.puddleForceWetness;
        mRain    = s.puddleForceWetness;
    }
}
