#include "game/vehicle/TyreSmoke.h"

#include "core/GameClock.h"
#include "game/blocks/collision/ShapeParams.h"
#include "game/effects/EffectsUserSettings.h"
#include "game/effects/TyreSmokeSettings.h"
#include "game/effects/particles/VaporParticle.h"
#include "game/vehicle/carv/CarVBase.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {

// Флаги скольжения мигают (в развороте на месте): перерыв короче этого, с, не сбрасывает выдержку
constexpr double kSlipGap = 0.25;
// Шаг кадра длиннее этого, с (загрузка, пауза), клубов не добавляет
constexpr double kMaxFrameStep = 0.1;
// Первый кадр после переноса машины даёт огромную скорость контакта, м/с
constexpr float kMaxContactSpeed = 80.0f;
// Доля клубов у порога проскальзывания
constexpr float kMinPuffShare = 0.2f;
// Размеры клуба пара оригинала: обычный и при изношенных шинах
constexpr float kPuffSize       = 0.5f;
constexpr float kPuffSizeStrong = 2.0f;

// Дымит только твёрдое покрытие, где оригинал не поднимает пыль (пыль - на видах 6/10/11, вид 10 -
// это и земля ландшафта, CollisionOfTerrainCB); у грани без описания или с другим видом описания - как раньше
bool IsPaved(const ShapeParams* params) {
    if (!params || params->mFlags != 1) {
        return true;
    }
    switch (params->mParam) {
        case 1:
        case 5:
        case 8:
            return true;
        default:
            return false;
    }
}

// Окружная скорость обода ведущего колеса, м/с: обороты двигателя (с клампом по красной зоне, как на
// тахометре: сырые обороты при буксовке всех ведущих колёс уходят до 3 redline) через передачу и радиус колеса
float RimSpeed(const CarVBase& car, int32 w) {
    const int32 gear = car.mGearIndex;
    if (gear < 0 || gear >= 14 || gear == CarVBase::kGearNeutral) {
        return 0.0f;
    }
    const float ratio = std::fabs(car.m_aGearsData[gear]);
    return ratio > 0.0f ? car.mCurrentEngineRpm * 2.0f * std::numbers::pi_v<float> * car.mSuspRefHeight[w] / ratio : 0.0f;
}

} // namespace

bool TyreSmoke::IsOn() {
    return gEffectsUserSettings.tyreSmoke;
}

void TyreSmoke::Emit(const CarVBase& car, bool allowed) {
    if (!allowed) {
        for (WheelState& st : mWheels) {
            st = WheelState {};
        }
        return;
    }
    const TyreSmokeSettings& s = gTyreSmokeSettings;
    const double now           = GetGameTickCount();
    const float size           = car.mWheelSpinCurve.Interp() > 0.0 ? kPuffSize : kPuffSizeStrong;
    const int32 count          = std::min(car.mWheelsCount, 8);
    for (int32 w = 0; w < count; ++w) {
        const WheelContact& contact = car.mCurrentWheels[w];
        if (!contact.mHasContact || car.mWheelAirborne[w] != 0) {
            continue;
        }
        WheelState& st    = mWheels[w];
        const bool skid   = car.IsWheelSkidding(w);
        const float speed = car.mWheelContactSpeed[w];
        // Поперёк - скорость контакта на синус увода; вдоль - у буксующего колеса превышение окружной
        // скорости над скоростью земли (колесо медленнее земли не буксует), у заблокированного вся скорость
        const float lateral = std::fabs(speed * car.mWheelLateralSlip[w]);
        float along         = 0.0f;
        if (car.mWheelForceArm[w] == CarVBase::kWheelSpinning && car.mWheelSlipFlag[w] != 0) {
            along = std::max(0.0f, RimSpeed(car, w) - speed);
        } else if (car.mWheelForceArm[w] == CarVBase::kWheelLocked) {
            along = std::fabs(speed * car.mWheelLongSlip[w]);
        }
        const float slip = std::sqrt(lateral * lateral + along * along);

        double dt = st.mLastTime < 0.0 ? 0.0 : now - st.mLastTime;
        if (dt < 0.0 || dt > kMaxFrameStep) {
            dt = 0.0;
        }
        st.mLastTime = now;

        if (!(skid && slip >= s.minSlip && speed < kMaxContactSpeed && IsPaved(contact.mStoredHit.mHitShapeParams))) {
            if (st.mSlipSeen < now - kSlipGap) {
                st.mSlipFrom = -1.0;
                st.mPending  = 0.0f;
            }
            continue;
        }
        if (st.mSlipFrom < 0.0 || st.mSlipSeen < now - kSlipGap) {
            st.mSlipFrom = now;
        }
        st.mSlipSeen = now;
        if (now - st.mSlipFrom < s.holdTime) {
            continue;
        }
        const float range = s.fullSlip - s.minSlip;
        const float share = range > 0.0f ? std::clamp((slip - s.minSlip) / range, kMinPuffShare, 1.0f) : 1.0f;
        st.mPending += s.puffsPerSecond * share * static_cast<float>(dt);
        if (st.mPending < 1.0f) {
            continue;
        }
        st.mPending = std::min(st.mPending - 1.0f, 1.0f);
        Vector3 pos = contact.mStoredHit.mHitPoint;
        EmitVapor(&pos, size, 1);
    }
}
