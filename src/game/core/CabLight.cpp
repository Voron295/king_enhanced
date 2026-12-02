#include "game/core/CabLight.h"

#include "core/UserSettings.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/CabLightSettings.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskTvCamera.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/TaskThunders.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ShadowSettings.h"
#include "graphics/frame/ShadowUserSettings.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <cmath>

CabLight gCabLight;

namespace {

// Самый длинный шаг сглаживания, с: после паузы или загрузки свет не прыгает дальше
constexpr float kMaxStep = 0.25f;
// Отрезок, укороченный больше чем на столько, м, упёрся в мир
constexpr float kShadeHitTolerance = 0.01f;
// Высота точки у глаза над точкой машины, м: отрезки к солнцу идут от неё
constexpr float kShadeEyeHeight = 1.5f;
// Начала отрезков к солнцу от глаза в осях машины, м: глаз, по бокам, вперёд и назад -
// кабину целиком накрывает тень, а не край тени у одной точки
constexpr float kShadeOffsets[5][2] = {{0.0f, 0.0f}, {-0.8f, 0.0f}, {0.8f, 0.0f}, {0.0f, 1.0f}, {0.0f, -0.8f}};

float Luma(float r, float g, float b) {
    return 0.299f * r + 0.587f * g + 0.114f * b;
}

// Сглаживание к цели за постоянную времени tau
float Approach(float value, float target, float dt, float tau) {
    if (tau <= 0.0f) {
        return target;
    }
    return value + (target - value) * (1.0f - std::exp(-dt / tau));
}

} // namespace

// Ночь и день определяет свет, которым погода освещает мир: в тоннеле он один в любой
// час, а на рассвете растёт вместе с фоновым светом и солнцем. Солнце входит долей
// sunWorldShare. Луна не входит: она гаснет на
// рассвете ровно тогда, когда растёт фоновый свет. Вспышка молнии белит фоновый свет
// пять раз в секунду - на время вспышки свет мира держится прежним, кабина не мигает
float CabLight::GetWorldLight(float held) {
    const TaskWeatherAndTime* const weather = gTaskWeather;
    if (!weather) {
        return held;
    }
    if (weather->mThunders && (weather->mThunders->mFlags & TaskThunders::kFlagFlashActive) && held >= 0.0f) {
        return held;
    }
    float light                = Luma(weather->mBaseLightR, weather->mBaseLightG, weather->mBaseLightB);
    const BlockLamp* const sun = weather->mSunLampKey;
    if (sun && sun->mEmitsLight) {
        const LightData& l = sun->mLight;
        light += gCabLightSettings.sunWorldShare * l.mIntensity * Luma(l.mColorR, l.mColorG, l.mColorB);
    }
    return light;
}

float CabLight::GetSunLamp() {
    const TaskWeatherAndTime* const weather = gTaskWeather;
    const BlockLamp* const sun              = weather ? weather->mSunLampKey : nullptr;
    if (!sun || !sun->mEmitsLight) {
        return 0.0f;
    }
    const LightData& l = sun->mLight;
    return l.mIntensity * std::max({l.mColorR, l.mColorG, l.mColorB});
}

// Тень на кабине - то, что закрывает солнце от неё в мире: отрезок от точки над машиной на
// высоте глаза к солнцу по коллизии (своя машина не мешает). Отрезки идут по одному за кадр
// по кругу
float CabLight::TraceSun(const Viewer& viewer) {
    const TaskWeatherAndTime* const weather = gTaskWeather;
    Vehicle* const vehicle                  = viewer.mAttachedVehicle;
    if (!weather || !vehicle || weather->mSunDirZ <= 0.0f) {
        return 1.0f;
    }
    const Matrix pose   = vehicle->GetTaskPosMatrix();
    const Vector3 toSun = Vector3 {weather->mSunDirX, weather->mSunDirY, weather->mSunDirZ};
    const float* offset = kShadeOffsets[mNextRay];
    const Vector3 from  = pose.pos + pose.up * kShadeEyeHeight + pose.right * offset[0] + pose.front * offset[1];
    Vector3 to          = from + toSun * gCabLightSettings.shadeReach;
    const Vector3 end   = to;
    // Корень задачи машины - комната; у машины без комнаты тень не ищется
    BlockBase* const root = vehicle->GetTask() ? vehicle->GetTask()->GetRoot() : nullptr;
    if (!root || root->mType != BlockType::Room) {
        return 1.0f;
    }
    BlockRoom* const room = static_cast<BlockRoom*>(root);
    ClipCameraSegment(kColQueryGeometry, vehicle->GetTask(), room, from, &to);
    mRayOpen[mNextRay] = (to - end).Length() < kShadeHitTolerance;
    mNextRay           = (mNextRay + 1) % kShadeRays;
    float open         = 0.0f;
    for (const bool ray : mRayOpen) {
        open += ray ? 1.0f : 0.0f;
    }
    return open / kShadeRays;
}

void CabLight::Begin(const TheGame& game, const Viewer& viewer) {
    // Шаг - игровое время между кадрами кабины: на паузе свет стоит
    const double now = game.mTimePassed;
    const float dt   = mLastTime < 0.0 ? kMaxStep : std::clamp(static_cast<float>(now - mLastTime), 0.0f, kMaxStep);
    mLastTime        = now;

    mWorldLight     = GetWorldLight(mWorldLight);
    const float bad = gTaskWeather ? static_cast<float>(gTaskWeather->mBadWeather) : 0.0f;
    mBadWeather     = Approach(mBadWeather, std::clamp(bad, 0.0f, 1.0f), dt, gCabLightSettings.weatherTime);
    // Тень ищется там, где мир показывает тени солнца: в forward их нет
    const bool deferred       = gFrameRenderer.IsDeferredLighting();
    const bool shade          = (gGraphicsQuality.cabLight && gCabLightSettings.shadeDimming > 0.0f) || gGraphicsQuality.cabWorldLight;
    const bool shadows        = shade && deferred && gShadowUserSettings.enabled && gShadowSettings.Active().cascadeCount > 0;
    const float open          = shadows ? TraceSun(viewer) : 1.0f;
    mSunVisible               = Approach(mSunVisible, open, dt, gCabLightSettings.shadeTime);
    const float sun           = GetSunLamp();
    mSun                      = Approach(mSun, std::clamp(sun / gCabLightSettings.fullSun, 0.0f, 1.0f), dt, gCabLightSettings.shadeTime);
    mSunLight                 = Approach(mSunLight, sun * (1.0f - gCabLightSettings.sunCloudDimming * mBadWeather), dt, gCabLightSettings.weatherTime);
    const CabLightSettings& s = gCabLightSettings;
    const float span          = std::max(s.dayWorldLight - s.nightWorldLight, 0.001f);
    const float day           = std::clamp((mWorldLight - s.nightWorldLight) / span, 0.0f, 1.0f);
    const float night         = gGraphicsQuality.cabLight ? s.nightShare + (1.0f - s.nightShare) * day : 1.0f;
    // Без поиска тени лучи считаются открытыми: после включения теней старые результаты не всплывают
    if (!shadows) {
        mRayOpen.fill(true);
    }
    // Свет мира в кабине - список источников главного вида отложенного освещения. Солнце и
    // луна в тени не светят, ночью луна - доля кабины, как её собственный свет; свои фары
    // светят вперёд из-под капота, в кабину от них - слабый отсвет дороги
    const bool carried = gGraphicsQuality.cabWorldLight && deferred;
    if (carried) {
        rhi::LightConstants lights[rhi::kSceneMaxLights];
        // Лампы мира ночью - доля lampNightShare: кабина светлее мира за стеклом не бывает
        CabLightShares shares;
        shares.directional = mSunVisible * night;
        shares.ownBeam     = s.ownBeamShare * night;
        shares.lamp        = gGraphicsQuality.cabLight ? 1.0f - (1.0f - s.lampNightShare) * (1.0f - day) : 1.0f;
        shares.otherBeam   = s.otherBeamShare;
        const uint32 count = gDeferredRenderer.SelectCabLights(shares, lights, rhi::kSceneMaxLights);
        gScene3D.SetCarriedLights(lights, count);
    }
    if (!gGraphicsQuality.cabLight) {
        // Свет кабины оригинала; блик света мира держится потолка
        gScene3D.SetCabDimming(0.0f, 0.0f, carried);
        return;
    }
    // В непогоду мир за стеклом плоский и светлый (фоновый свет погоды выше), а кабина
    // оригинала светится как в ясный день. В тени солнце не светит на кабину - темнее на
    // долю силы солнца. Потолок - дневная доля: лампа мира может осветить кабину и ночью
    const float ceiling = s.dayShare * (1.0f - s.stormDimming * mBadWeather) * (1.0f - s.shadeDimming * mSun * (1.0f - mSunVisible));
    gScene3D.SetCabDimming(1.0f - ceiling * night, 1.0f - ceiling, true);
}

void CabLight::End() {
    gScene3D.SetCabDimming(0.0f, 0.0f, false);
    gScene3D.SetCarriedLights(nullptr, 0);
}
