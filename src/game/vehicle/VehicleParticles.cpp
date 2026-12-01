#include "game/vehicle/Vehicle.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/particles/ExhaustSmokeParticle.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/effects/particles/VaporParticle.h"
#include "game/effects/particles/WheelDustParticle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"

#include <cmath>

namespace {

// Дым шин идёт, пока машина отрисована или была отрисована не раньше этого, с: вдали, за кадром
// и за дальностью прорисовки клубы остались бы на дороге без машины
constexpr double kDrawnGrace = 0.5;

// Машина без флага "ближний режим" едет по позе без расчёта колёс: контакты и флаги скольжения
// остались от последнего кадра расчёта и дымили бы на месте, пока машина уезжает
bool WheelsAreSimulated(const Vehicle& veh) {
    return veh.mPlayerId == gPlayersPool.end() || (GetPlayerFlags(veh.mPlayerId) & AI_Player::kFlagVrDriven) != 0;
}

double RandomCentered() {
    return VisualRand() * static_cast<double>(kKingRandScale) - 0.5;
}

// Пыль из-под колёс: у Car_V из точек контакта колёс, без него - из опорных
// точек NetVehIn по битам касания field_BD.
void EmitVehicleWheelDust(Vehicle* veh, const Matrix& body) {
    const TechData& td = gTechData[veh->mTechId];
    NetVehIn& net      = veh->mNetVehIn;
    if (CarVBase* const car = veh->mCarData) {
        for (int32 i = 0; i < veh->mNumWheels; ++i) {
            // NaN - левая сторона
            const float side   = td.mRs[i].x > 0.0f ? 1.0f : -1.0f;
            Vector3 dir        = body.TransformDir(gWorldRight * side);
            const float amount = net.mWheelShake[i];
            if (amount > 0.1) {
                EmitWheelDust(&car->mCurrentWheels[i].mStoredHit.mHitPoint, &dir, amount, 1);
            }
        }
        return;
    }
    for (int32 i = 0; i < 4; ++i) {
        const int32 wheel = veh->mWheelIndexMap[i];
        const float side  = td.mRs[wheel].x > 0.0f ? 1.0f : -1.0f;
        Vector3 dir       = body.TransformDir(gWorldRight * side);
        // Порог берётся по колесу wheel, а сила - по точке i.
        if ((net.mContactMask & (1 << i)) && net.mWheelShake[wheel] > 0.1) {
            Vector3 pos = body.TransformPoint(net.mContactPoints[i]);
            EmitWheelDust(&pos, &dir, net.mWheelShake[i], 1);
        }
    }
}

// Дым пожара из flame_place. У пламени выше точки наблюдателя разброс зажат
// габаритом кузова, у низкого - вшестеро шире и выталкивается за борт.
void EmitFireSmoke(Vehicle* veh) {
    MovingBox* const box = veh->GetTask();
    VehicleFire& fire    = veh->mFire;
    const TechData& td   = gTechData[veh->mTechId];
    float lift           = td.mBodyExtentZ;
    float spread;
    float heat;
    const double rate = fire.GetSmokeParams(&spread, &heat);
    int32 count       = static_cast<int32>(rate * td.mBodyHalfWidth * 3.0f);
    if (count <= 0) {
        return;
    }
    const bool clampToBody = td.mFlamePlace.y - td.mObserverOffset.y > 0.0f;
    spread                 = clampToBody ? spread * td.mBodyHalfWidth : spread * td.mBodyHalfWidth * 6.0f;
    const float density    = static_cast<float>(heat * 0.6 + 0.4);
    const int32 state      = fire.GetFireState();
    if ((state == NetVehIn::kFireSmoulder || state == NetVehIn::kFireFlame) && density > 0.7) {
        fire.FlameBurst(1);
    }
    const Vector3 bodyMax = td.mBoundMax;
    const Vector3 bodyMin = td.mBoundMin;
    lift += 1.0f;
    do {
        const float across = static_cast<float>(RandomCentered() * spread);
        const float along  = static_cast<float>(RandomCentered() * spread);
        const float up     = static_cast<float>(RandomCentered() * 0.3);
        Vector3 pos        = td.mFlamePlace + gWorldUp * up + gWorldRight * across + gWorldFront * along;
        Vector3 velocity   = gWorldUp * lift + box->mVelocity;
        const float below  = td.mObserverOffset.y - pos.y;
        if (!(below >= 1.0f) && below > -1.0f) {
            pos += gWorldFront + gWorldFront;
            velocity += box->mPosMatrixA.TransformDir(gWorldFront) * (below + 1.0f);
        }
        if (clampToBody) {
            if (pos.x > bodyMax.x) {
                pos.x = bodyMax.x;
            }
            if (!(pos.x >= bodyMin.x)) {
                pos.x = bodyMin.x;
            }
            if (pos.y > bodyMax.y) {
                pos.y = bodyMax.y;
            }
            if (!(pos.y >= bodyMin.y)) {
                pos.y = bodyMin.y;
            }
        } else {
            const double top = bodyMax.y + 0.5;
            if (pos.y > top) {
                pos.y = static_cast<float>(top);
                pos.x = static_cast<float>(RandomCentered() * bodyMax.x);
            } else if (!(pos.y >= bodyMin.y)) {
                pos.y = bodyMin.y;
                pos.x = static_cast<float>(RandomCentered() * bodyMax.x);
            } else {
                if (pos.x > 0.0f) {
                    pos.x = static_cast<float>(bodyMax.x + 0.1);
                }
                if (!(pos.x >= 0.0f)) {
                    pos.x = static_cast<float>(bodyMin.x - 0.1);
                }
            }
        }
        if (pos.z > bodyMax.z) {
            pos.z = bodyMax.z;
        }
        if (!(pos.z >= bodyMin.z)) {
            pos.z = bodyMin.z;
        }
        pos = box->mPosMatrixA.TransformPoint(box->mBodyMatrixInv.TransformPoint(pos));
        if (FireEmitChance()) {
            EmitDamageSmoke(&pos, &velocity, density, 1);
        }
    } while (--count);
}

} // namespace

void Vehicle::EmitParticles() {
    if (!(mFeatureFlags & kFeatureFire)) {
        return;
    }
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        const double rate = gViewProvider->mReplaySpeed;
        // NaN-скорость частиц не даёт
        if (!(rate < 0.0 || rate > 0.0)) {
            return;
        }
        int32 period = static_cast<int32>(1.0 / std::fabs(rate));
        if (period < 1) {
            period = 1;
        }
        if (gViewProvider->mTaskManager.mTickCount % period != 0) {
            return;
        }
    }
    MovingBox* const box = GetTask();
    const Matrix body    = box->mBodyMatrixInv * box->mPosMatrixA;
    ResolveRoomForBoxSegment(static_cast<BlockContainer*>(box->mBlockA), &box->mPosMatrixA.pos, &body.pos);
    const TechData& td = gTechData[mTechId];
    if ((mFeatureFlags & kFeatureExhaustSmoke) && (mNetVehIn.mFlags & NetVehIn::kFlagEngineUnderLoad)) {
        // |z| >= 10 - точки выхлопа нет; NaN дымит
        if (!(std::fabs(td.mSmokePos.z) >= 10.0)) {
            Vector3 pos = body.TransformPoint(td.mSmokePos);
            Vector3 dir = body.TransformDir(td.mSmokeDir);
            EmitExhaustSmoke(&pos, &dir, 0, 1);
        }
        if (!(std::fabs(td.mSmokePos2.z) >= 10.0)) {
            Vector3 pos = body.TransformPoint(td.mSmokePos2);
            Vector3 dir = body.TransformDir(td.mSmokeDir2);
            EmitExhaustSmoke(&pos, &dir, 0, 1);
        }
    }
    EmitVehicleWheelDust(this, body);
    const int32 fireState = mFire.GetFireState();
    if (fireState == NetVehIn::kFireSmoulder || fireState == NetVehIn::kFireFlame || fireState == NetVehIn::kFireBurntOut || fireState == NetVehIn::kFireExtinguished) {
        EmitFireSmoke(this);
    }
    const int32 flags = mNetVehIn.mFlags;
    if (mCarData && TyreSmoke::IsOn()) {
        mTyreSmoke.Emit(*mCarData, WheelsAreSimulated(*this) && GetGameTickCount() - mDrawnTime <= kDrawnGrace);
    } else if (flags & (NetVehIn::kFlagWheelVapor | NetVehIn::kFlagWheelVaporStrong)) {
        const float scale       = (flags & NetVehIn::kFlagWheelVaporStrong) ? 2.0f : 0.5f;
        const Vector3 wheelDrop = gWorldUp * td.mWheelRadius;
        Vector3 left            = body.TransformPoint(td.mRs[0] - wheelDrop);
        Vector3 right           = body.TransformPoint(td.mRs[1] - wheelDrop);
        EmitVapor(&left, scale, 1);
        EmitVapor(&right, scale, 1);
    }
}
