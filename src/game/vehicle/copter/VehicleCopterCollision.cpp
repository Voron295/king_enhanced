// Автопилот вертолёта VehicleCopterData::CollisionProtection и его блоки.
// Сравнения подобраны под NaN: "больше" - упорядоченное, "меньше" ловит и NaN.
#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/items/MovingBox.h"
#include "game/items/MovingItem.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/world/CollisionQuery.h"
#include "math/EngineAxes.h"
#include "math/dVector3.h"

#include <cmath>

struct VehicleCopterData::AvoidContext {
    float dt {};
    float along {}; // продольная скорость в локали
    float sign {};  // +1 вперёд, -1 назад или NaN
    Vector3 flat;

    // Границы пробы вперёд: near - тормозной путь + 5, far = 1.5 near.
    float nearDist {};
    float farDist {};
    float midDist {};   // 50% между near и far
    float innerDist {}; // 70%
    float midSpan {};   // mid - near
    float innerSpan {}; // inner - near
    Vector3 ahead;

    int32 hitF {};
    Vector3 pointF;
    Vector3 normalF;
    float distF {};
    float q1Init {}; // доля дистанции вперёд, до клампа
    float q2Init {};

    float speedScale {}; // [-1, 0], газ против хода
    float turnScale {};  // [-1, 0]
    int32 speedSet {};
    int32 liftSet {};

    int32 hitL {};
    int32 hitR {};
    Vector3 pointL;
    Vector3 normalL;
    Vector3 pointR;
    Vector3 normalR;
    float rayDistL {};
    float rayDistR {};

    Vector3 obstPoint;
    Vector3 obstNormal;
    float obstArc {};
};

namespace {

constexpr float kWanderGain = 0.2f;
constexpr float kQuarterPi  = 0.78539819f;
// Отношение предела скорости рыскания к pi/2
constexpr float kYawRateRatio = 1.3333333730697632f;
constexpr float kDiagonal     = 1.4144271612167358f;

// Кламп доли в [-1, 0]: NaN к -1; > 0 - только упорядоченное.
double ClampToUnitNeg(double q) {
    if (!(q >= -1.0)) {
        return -1.0;
    }
    if (q > 0.0) {
        return 0.0;
    }
    return q;
}

// 0x4E7301 - ProbeSegmentOrSweep со своим ColPoint; при промахе
// приёмники не трогаются.
int32 ProbeSegmentOrSweepHit(BlockBase* root, MovingItem* owner, float radius, const Vector3* from, const Vector3* to, Vector3* outPoint, Vector3* outNormal) {
    ColPoint q;
    const int32 r = ProbeSegmentOrSweep(root, owner, radius, from, to, &q);
    if ((r & kColHit) != 0) {
        *outPoint  = q.mHitPoint;
        *outNormal = q.mHitNormal;
    }
    return r;
}

} // namespace

void VehicleCopterData::CollisionProtection() {
    const double frameDt  = GetClampedFrameDt();
    const double decayExp = frameDt * 10.0;
    mDecayLateral         = static_cast<float>(std::pow(0.9, decayExp));
    mDecayForward         = static_cast<float>(std::pow(0.99, decayExp));
    mDecayVertical        = mDecayLateral;
    mDecayAngular         = static_cast<float>(std::pow(0.92, decayExp));
    mDecayPitch           = mDecayLateral;

    AvoidContext ctx {};
    ctx.dt    = static_cast<float>(frameDt);
    ctx.flat  = FlatForward();
    ctx.along = mPoseInv.TransformDir(mVelocity).y;
    ctx.sign  = ctx.along > 0.0f ? 1.0f : -1.0f;

    ProbeGround(ctx);
    if (mPilot.mTurnDir == 0 && mPilot.mHasGoal != 0) {
        SteerToGoal(ctx);
    }
    ProbeAhead(ctx);
    if (mBehaviourState == kCopterStartup) {
        HoldCruiseHeight(ctx.dt);
        return;
    }

    const int32 haveObstacle = ProbeSides(ctx);

    // z векторного произведения курса и нормали препятствия
    const Vector3& normal = ctx.obstNormal;
    const double crossZ   = static_cast<double>(ctx.flat.x) * normal.y - static_cast<double>(ctx.flat.y) * normal.x;
    // На неокруглённом значении
    const double turnSide = !(crossZ >= 0.0) ? 1.0 : -1.0;
    bool avoid            = false;
    // Аргумент acos не клампится: NaN уводит в удержание.
    if (haveObstacle != 0 && !(std::fabs(normal.z) >= 0.800000011920929) && !(ctx.turnScale >= 0.0f)) {
        const double facing = (static_cast<double>(normal.y) * ctx.flat.y + static_cast<double>(ctx.flat.x) * normal.x) +
                              static_cast<double>(ctx.flat.z) * normal.z;
        avoid = std::fabs(std::acos(facing) * turnSide) > 1.5707963267948966;
    }
    if (avoid) {
        AvoidObstacle(ctx, static_cast<float>(crossZ));
    } else {
        HoldAvoidTurn(ctx);
    }
    HoldCruiseHeight(ctx.dt);
}

void VehicleCopterData::ProbeGround(const AvoidContext& ctx) {
    const float lead     = static_cast<float>(ctx.dt / (1.0 - mDecayVertical) * 2.0 * ctx.along);
    const float height   = static_cast<float>(mPilot.mCruiseHeight * 0.1);
    const Vector3 down   = -gWorldUp * height;
    const Vector3 rise   = -down;
    const Vector3 down2x = down + down;

    Vector3 hitPoint {};
    Vector3 hitNormal {};
    float scale = 1.0f;
    int32 step  = 0;
    for (; step < 4; ++step) {
        const Vector3 from = rise * (scale - 1.0f) + mPose.pos;
        const Vector3 to   = (down2x * scale + ctx.flat * lead) + mPose.pos;
        if ((ProbeSegmentOrSweepHit(mRoom, mPilot.mVehicleTask, 1.0f, &from, &to, &hitPoint, &hitNormal) & kColHit) != 0) {
            mGroundPoint = hitPoint;
            break;
        }
        scale *= 4.0f;
    }
    if (step == 4) {
        mGroundPoint = mPose.pos - gWorldUp * static_cast<float>(mPilot.mCruiseHeight) * 0.1f;
    }
}

void VehicleCopterData::SteerToGoal(const AvoidContext& ctx) {
    CopterPilot& pilot  = mPilot;
    const Vector3 local = mPoseInv.TransformPoint(pilot.mGoal);
    double angle        = -std::atan2(static_cast<double>(local.x), static_cast<double>(local.y));
    pilot.mTurnDir      = 0;
    // Мёртвая зона - доворот за кадр плюс его затухающий хвост.
    const float deadZone =
        static_cast<float>(std::fabs(static_cast<double>(ctx.dt) * mAngularVelocity.z) * (1.0 / (1.0 - mDecayAngular)) + 0.01);
    // Цель по ту же сторону, куда уже крутимся
    if (angle * mAngularVelocity.z > 0.0f) {
        const double absAngle = std::fabs(angle);
        if (!(absAngle >= deadZone)) {
            bool steer = true;
            if (!(absAngle >= static_cast<double>(deadZone) * 0.4f)) {
                if (mBehaviourState != kCopterAttack) {
                    angle = 0.0;
                    steer = false;
                } else {
                    // В атаке почти доведённый курс перекладывается обратно.
                    angle *= -10.0f;
                }
            } else {
                // Литералы - double от float-выражений.
                angle = (absAngle / deadZone - 0.4000000059604645) * angle * 1.6666666832235126;
            }
            if (steer) {
                // Ноль и NaN - вправо
                pilot.mTurnDir = angle > 0.0 ? 1 : -1;
            }
        }
    }
    pilot.mTurn = static_cast<float>(angle);

    // В атаке блуждание только медленнее 2 м/с (NaN - тоже)
    if (mBehaviourState == kCopterHover || mBehaviourState == kCopterReturn || (mBehaviourState == kCopterAttack && !(ctx.along >= 2.0f))) {
        WanderAxis(mYawWanderPhase, mYawWanderRate, pilot.mTurn);
    }
}

void VehicleCopterData::WanderAxis(float& phase, float& rate, float& axis) {
    const double jitter   = 0.5 - KingRand() * static_cast<double>(kKingRandScale);
    const double nextRate = GetClampedFrameDt() * 2.0 * jitter + rate;
    rate                  = static_cast<float>(nextRate);
    // На неокруглённом, затем на округлённом
    if (nextRate > 1.0) {
        rate = 0.0f;
    }
    if (!(rate >= -1.0)) {
        rate = 0.0f;
    }
    phase                = static_cast<float>(GetClampedFrameDt() * rate + phase);
    const double wrapped = WrapAnglePi(phase);
    phase                = static_cast<float>(wrapped);
    axis                 = static_cast<float>(std::sin(wrapped) * kWanderGain + axis);
}

void VehicleCopterData::ProbeAhead(AvoidContext& ctx) {
    const double stopDist = StopDistance(&ctx.flat) + 5.0f;
    ctx.nearDist          = static_cast<float>(stopDist);
    ctx.farDist           = static_cast<float>(stopDist * 1.5);
    // Назад или NaN
    const double reach = (!(ctx.along >= 0.0f) ? -1.0 : 1.0) * ctx.farDist;
    ctx.ahead          = (dVector3(ctx.flat) * reach).ToVector3();

    const Vector3 end = ctx.ahead + mPose.pos;
    Vector3 point {};
    Vector3 normal {};
    ctx.distF = 100000.0f;
    ctx.hitF  = ProbeSweptSegmentHit(mRoom, mPilot.mVehicleTask, 1.5f, &mPose.pos, &end, &point, &normal) & kColHit;
    if (ctx.hitF != 0) {
        ctx.distF   = static_cast<float>((mPose.pos - point).Length());
        ctx.pointF  = point;
        ctx.normalF = normal;
    }

    const double span = ctx.farDist - static_cast<double>(ctx.nearDist);
    ctx.midDist       = static_cast<float>(span * 0.5 + ctx.nearDist);
    ctx.innerDist     = static_cast<float>(span * 0.7 + ctx.nearDist);
    ctx.midSpan       = ctx.midDist - ctx.nearDist;
    const double q1   = (static_cast<double>(ctx.distF) - ctx.midDist) / ctx.midSpan;
    ctx.q1Init        = static_cast<float>(q1);
    ctx.innerSpan     = ctx.innerDist - ctx.nearDist;
    ctx.q2Init        = static_cast<float>((static_cast<double>(ctx.distF) - ctx.innerDist) / ctx.innerSpan);
    ctx.speedScale    = static_cast<float>(ClampToUnitNeg(q1));
    ctx.turnScale     = static_cast<float>(ClampToUnitNeg(ctx.q2Init));

    // Уклон препятствия впереди
    if (ctx.hitF == 0) {
        return;
    }
    CopterPilot& pilot  = mPilot;
    const Vector3 slope = ctx.normalF.Cross(ctx.flat).Cross(ctx.normalF).Normalized();
    // NaN-скорость как ноль
    if (!(ctx.normalF.z > 0.0f) || !(ctx.along < 0.0f || ctx.along > 0.0f)) {
        return;
    }
    const double grade =
        slope.z / std::sqrt(static_cast<double>(slope.y) * slope.y + static_cast<double>(slope.x) * slope.x);
    const double climb = mVelocity.z / std::fabs(static_cast<double>(ctx.along));
    if (!(grade >= 0.5)) {
        pilot.mLiftDir = 1;
        pilot.mLift    = 1.0f;
        ctx.liftSet    = 1;
    }
    if (grade > climb && !(ctx.speedScale >= 0.0f)) {
        pilot.mSpeedDir = static_cast<int32>(ctx.sign);
        pilot.mSpeed    = ctx.speedScale * ctx.sign;
        ctx.speedSet    = 1;
    }
}

int32 VehicleCopterData::CrossObstacleCircle(const AvoidContext& ctx, const Vector3& point, const Vector3& normal, Vector3* outPoint, float* outArc, Vector3* outDir) const {
    double depth      = (dVector3(mPose.pos) - dVector3(point)).Dot(dVector3(normal));
    const float limit = static_cast<float>(std::fabs(ctx.along) * 0.2 + 2.25);
    if (depth > limit) {
        depth = limit;
    }
    const Vector3 planePoint = (dVector3(normal) * depth).ToVector3() * 0.9f + point;
    return CrossPlaneCircle(&planePoint, &normal, &mPose.pos, &ctx.flat, ctx.along, &gWorldUp, mAngularVelocity.z, outPoint, outArc, outDir);
}

int32 VehicleCopterData::ProbeSides(AvoidContext& ctx) {
    const Vector3 endL = Matrix::RotationZ(kQuarterPi).TransformDir(ctx.ahead) + mPose.pos;
    const Vector3 endR = Matrix::RotationZ(-kQuarterPi).TransformDir(ctx.ahead) + mPose.pos;
    ctx.normalL        = Vector3 {};
    ctx.normalR        = Vector3 {};
    ctx.pointL         = gZeroVector;
    ctx.pointR         = gZeroVector;
    ctx.hitL           = ProbeSweptSegmentHit(mRoom, mPilot.mVehicleTask, 0.0f, &mPose.pos, &endL, &ctx.pointL, &ctx.normalL) & kColHit;
    ctx.hitR           = ProbeSweptSegmentHit(mRoom, mPilot.mVehicleTask, 0.0f, &mPose.pos, &endR, &ctx.pointR, &ctx.normalR) & kColHit;
    ctx.rayDistL       = ctx.hitL != 0 ? static_cast<float>((ctx.pointL - mPose.pos).Length()) : 100000.0f;
    ctx.rayDistR       = ctx.hitR != 0 ? static_cast<float>((ctx.pointR - mPose.pos).Length()) : 100000.0f;

    ctx.obstPoint  = ctx.pointF;
    ctx.obstNormal = ctx.normalF;
    ctx.obstArc    = 100000.0f;

    int32 circleF = 0;
    int32 circleL = 0;
    int32 circleR = 0;
    float arcF    = 100000.0f;
    float arcL    = 100000.0f;
    float arcR    = 100000.0f;
    Vector3 crossF {};
    Vector3 crossL {};
    Vector3 crossR {};
    Vector3 tangentF {};
    Vector3 tangentL {};
    Vector3 tangentR {};

    // Боковое пересечение засчитывается, только если лежит не ближе 1.5 м в
    // свою сторону.
    if (ctx.hitL != 0) {
        circleL = CrossObstacleCircle(ctx, ctx.pointL, ctx.normalL, &crossL, &arcL, &tangentL);
        if (circleL != 0) {
            const double side = dVector3(gWorldUp.Cross(ctx.flat)).Dot(dVector3(crossL) - dVector3(mPose.pos));
            if (!(side >= 1.5f)) {
                circleL = 0;
                arcL    = 100000.0f;
            }
        }
    }
    if (ctx.hitF != 0) {
        circleF = CrossObstacleCircle(ctx, ctx.pointF, ctx.normalF, &crossF, &arcF, &tangentF);
    }
    if (ctx.hitR != 0) {
        circleR = CrossObstacleCircle(ctx, ctx.pointR, ctx.normalR, &crossR, &arcR, &tangentR);
        if (circleR != 0) {
            const double side = dVector3(ctx.flat.Cross(gWorldUp)).Dot(dVector3(crossR) - dVector3(mPose.pos));
            if (!(side >= 1.5f)) {
                circleR = 0;
                arcR    = 100000.0f;
            }
        }
    }

    // Ближайшая дуга; при равенстве и NaN побеждает левая
    if (circleL == 0 && circleR == 0 && circleF == 0) {
        return 0;
    }
    if (circleL != 0 && !(arcL > arcR) && !(arcL > arcF)) {
        ctx.obstPoint  = crossL;
        ctx.obstArc    = arcL;
        ctx.obstNormal = ctx.normalL;
        if (ctx.hitL == 0) {
            WriteLogError("_Helicopter::collision_protection() !resl && distToCollisionL<=(1,R)");
        }
    } else if (circleR != 0 && !(arcR > arcF)) {
        ctx.obstPoint  = crossR;
        ctx.obstArc    = arcR;
        ctx.obstNormal = ctx.normalR;
        if (ctx.hitR == 0) {
            WriteLogError("_Helicopter::collision_protection() !resr && distToCollisionR<=1,<L");
        }
    } else if (circleF != 0) {
        ctx.obstArc    = arcF;
        ctx.obstPoint  = crossF;
        ctx.obstNormal = ctx.normalF;
        if (ctx.hitF == 0) {
            WriteLogError("_Helicopter::collision_protection() !res1");
        }
    }

    if (!(ctx.obstArc >= ctx.farDist)) {
        ctx.speedScale = static_cast<float>(ClampToUnitNeg((static_cast<double>(ctx.obstArc) - ctx.midDist) / ctx.midSpan));
        ctx.turnScale  = static_cast<float>(ClampToUnitNeg((static_cast<double>(ctx.obstArc) - ctx.innerDist) / ctx.innerSpan));
        return 1;
    }
    return 0;
}

// Влево (рыскание растёт) / вправо. Поворот разгоняется
// предельным темпом от текущей скорости рыскания; позиция интегрируется
// повёрнутой скоростью, пока не пересечёт плоскость препятствия. Не пересекла -
// дуга с набранной скоростью рыскания против той же плоскости.
int32 VehicleCopterData::SimulateAvoidTurn(const AvoidContext& ctx, int32 dir, float rateCap, int32 maxSteps, float* dist) const {
    const float dt   = ctx.dt;
    Vector3 velocity = mVelocity;
    Vector3 pos      = mPose.pos;
    float rate       = mAngularVelocity.z;
    float time       = 0.0f;
    float yaw        = 0.0f;
    float arc        = 0.0f;
    Vector3 point {};
    Vector3 tangent {};

    // Влево NaN крутит дальше; вправо - упорядоченное сравнение с -rateCap.
    auto turning = [&]() {
        return dir > 0 ? !(rate >= rateCap) : rate > -rateCap;
    };
    bool crossed = false;
    int32 step   = 0;
    while (turning()) {
        time                 = time + dt;
        const double yawStep = static_cast<double>(kHalfPi) * dt;
        const double next    = dir > 0 ? yawStep + rate : rate - yawStep;
        rate                 = static_cast<float>(next);
        const double turn    = next * dt;
        yaw                  = static_cast<float>(turn + yaw);
        velocity             = Matrix::RotationZ(static_cast<float>(turn)).TransformDir(velocity);
        pos += velocity * dt;
        // За плоскостью или NaN
        if (!((dVector3(pos) - dVector3(ctx.obstPoint)).Dot(dVector3(ctx.obstNormal)) >= 0.0)) {
            crossed = true;
            break;
        }
        if (step > maxSteps) {
            WriteLogError(dir > 0 ? "Copter: check time to turn on LEFT is over" : "Copter: check time to turn on RIGHT is over");
        }
        ++step;
    }

    int32 result = 1;
    if (!crossed) {
        const Vector3 heading = Matrix::RotationZ(yaw).TransformPoint(ctx.flat);
        result                = CrossPlaneCircle(&ctx.obstPoint, &ctx.obstNormal, &pos, &heading, ctx.along, &gWorldUp, rate, &point, &arc, &tangent);
    }
    if (result != 0) {
        *dist = static_cast<float>(static_cast<double>(ctx.along) * time + arc);
    }
    return result;
}

void VehicleCopterData::AvoidObstacle(AvoidContext& ctx, float crossZ) {
    CopterPilot& pilot = mPilot;

    // Усечение
    const int32 maxSteps = static_cast<int32>(static_cast<double>(kYawRateRatio + kYawRateRatio) / ctx.dt * 2.0 + 10.0f);
    // Скорость рыскания, на которой разгон уравновешивается затуханием.
    const double settledRate = static_cast<double>(kHalfPi) * mDecayAngular * ctx.dt / (1.0 - mDecayAngular);
    const double rateLimit   = !(settledRate >= kMaxYawRate) ? settledRate : static_cast<double>(kMaxYawRate);
    const float rateCap      = static_cast<float>(rateLimit * 0.9);

    float distL          = 0.0f;
    const int32 blockedL = SimulateAvoidTurn(ctx, 1, rateCap, maxSteps, &distL);
    float distR          = 0.0f;
    const int32 blockedR = SimulateAvoidTurn(ctx, -1, rateCap, maxSteps, &distR);

    // mTurnDir > 0 - влево. Руль только усиливается в свою сторону.
    if (blockedR == 0 && blockedL != 0) {
        // distR при blockedR == 0 остаётся 0 - руль вправо всегда полный.
        if (!(distR >= ctx.innerDist)) {
            pilot.mTurnDir = -1;
            const double q = ClampToUnitNeg((static_cast<double>(distR) - ctx.innerDist) / ctx.innerSpan);
            if (!(q >= pilot.mTurn)) {
                pilot.mTurn = static_cast<float>(q);
            }
        }
    } else if (blockedR != 0 && blockedL == 0) {
        // distL при blockedL == 0 остаётся 0 - руль влево всегда полный.
        if (!(distL >= ctx.innerDist)) {
            pilot.mTurnDir = 1;
            const double q = -ClampToUnitNeg((static_cast<double>(distL) - ctx.innerDist) / ctx.innerSpan);
            if (q > pilot.mTurn) {
                pilot.mTurn = static_cast<float>(q);
            }
        }
    } else {
        // Обе стороны упираются или ни одна
        double speedQ = 0.0;
        if (blockedL != 0 && blockedR != 0) {
            // Влево, если там препятствие дальше; ничья и NaN - вправо
            if (distL > distR) {
                speedQ         = (static_cast<double>(distL) - ctx.midDist) / ctx.midSpan;
                pilot.mTurnDir = 1;
                const double q = -ClampToUnitNeg((static_cast<double>(distL) - ctx.innerDist) / ctx.innerSpan);
                if (q > pilot.mTurn) {
                    pilot.mTurn = static_cast<float>(q);
                }
            } else {
                speedQ         = (static_cast<double>(distR) - ctx.midDist) / ctx.midSpan;
                pilot.mTurnDir = -1;
                const double q = ClampToUnitNeg((static_cast<double>(distR) - ctx.innerDist) / ctx.innerSpan);
                if (!(q >= pilot.mTurn)) {
                    pilot.mTurn = static_cast<float>(q);
                }
            }
        } else if (ctx.hitF != 0 && !(ctx.distF >= ctx.innerDist)) {
            // Масштабы - от луча вперёд, сторона - по crossZ.
            speedQ         = ctx.q1Init;
            const double q = ClampToUnitNeg(ctx.q2Init);
            if (crossZ > 0.0f) {
                pilot.mTurnDir = 1;
                if (-q > pilot.mTurn) {
                    pilot.mTurn = static_cast<float>(-q);
                }
            } else {
                pilot.mTurnDir = -1;
                if (!(q >= pilot.mTurn)) {
                    pilot.mTurn = static_cast<float>(q);
                }
            }
        }
        const double speedScale = ClampToUnitNeg(speedQ);
        ctx.speedScale          = static_cast<float>(speedScale);
        if (!(speedScale >= 0.0)) {
            pilot.mSpeedDir = static_cast<int32>(ctx.sign);
            pilot.mSpeed    = ctx.speedScale * ctx.sign;
            ctx.speedSet    = 1;
        }
    }

    // Запомнить объезд, если стены по обе стороны дальше лобовой
    if (ctx.hitL != 0 && ctx.hitR != 0 && !(ctx.rayDistL >= ctx.distF) && !(ctx.rayDistR >= ctx.distF) &&
        !(std::fabs(ctx.normalL.z) >= 0.800000011920929) && !(std::fabs(ctx.normalR.z) >= 0.800000011920929)) {
        // Чуть меньше pi/2
        const double s = std::sin(1.5707962830835065);
        if ((s * ctx.rayDistL * kDiagonal > ctx.distF && s * ctx.rayDistR * kDiagonal > ctx.distF) ||
            !(ctx.distF >= ctx.nearDist)) {
            pilot.mRememberedTurn     = pilot.mTurnDir;
            pilot.mRememberedObstacle = ctx.pointF;
        }
    }

    mObstaclePoint  = ctx.obstPoint;
    mAvoidTurnSign  = pilot.mTurnDir;
    mObstacleNormal = ctx.obstNormal;
    if (pilot.mTurnDir == 0 && ctx.speedSet == 0 && ctx.liftSet == 0) {
        pilot.mSpeed    = ctx.speedScale * ctx.sign;
        pilot.mSpeedDir = static_cast<int32>(ctx.sign);
    }
}

void VehicleCopterData::HoldAvoidTurn(const AvoidContext& ctx) {
    CopterPilot& pilot = mPilot;
    if (pilot.mRememberedTurn != 0) {
        if (ctx.hitR == 0 || ctx.hitL == 0) {
            pilot.mRememberedTurn = 0;
        } else {
            const Vector3 local = mPoseInv.TransformPoint(pilot.mRememberedObstacle);
            // Забыть, когда препятствие ушло за спину
            if (std::fabs(local.x) * -0.1 > local.y) {
                pilot.mRememberedTurn = 0;
            }
        }
    } else if (mAvoidTurnSign == 0) {
        return;
    }
    if (pilot.mRememberedTurn != 0) {
        pilot.mTurnDir = pilot.mRememberedTurn;
        pilot.mTurn    = static_cast<float>(pilot.mRememberedTurn);
        mAvoidTurnSign = 0;
        return;
    }
    const int32 sign = mAvoidTurnSign;
    if (sign == 0) {
        mAvoidTurnSign = 0;
        return;
    }

    // Держать скорость рыскания в полосе 0.1..0.3 в сторону объезда,
    // пока курс не отвернул от нормали прошлого препятствия.
    const Vector3& normal = mObstacleNormal;
    const double facingD  = (static_cast<double>(normal.y) * ctx.flat.y + static_cast<double>(normal.z) * ctx.flat.z) +
                           static_cast<double>(ctx.flat.x) * normal.x;
    const float facing = static_cast<float>(facingD);
    if (!(facingD >= 0.38f)) {
        const float rate = mAngularVelocity.z;
        double q         = 0.0;
        if (sign > 0) {
            if (!(rate >= 0.1f)) {
                q = (0.1f - static_cast<double>(rate)) / kMaxYawRate + 0.1;
            } else if (rate > 0.3f) {
                q = (0.3f - static_cast<double>(rate)) / kMaxYawRate - 0.1;
            } else if (facing > 0.098f) {
                mAvoidTurnSign = 0;
            }
        } else {
            if (rate > -0.1f) {
                q = (-0.1f - static_cast<double>(rate)) / kMaxYawRate - 0.1;
            } else if (!(rate >= -0.3f)) {
                q = (-0.3f - static_cast<double>(rate)) / kMaxYawRate + 0.1;
            } else if (facing > 0.098f) {
                mAvoidTurnSign = 0;
            }
        }
        // Знак перечитывается; руль только усиливается в его сторону
        const int32 avoid = mAvoidTurnSign;
        bool apply        = false;
        if (avoid > 0) {
            apply = q > pilot.mTurn;
        } else if (avoid < 0) {
            apply = !(q >= pilot.mTurn);
        }
        if (apply) {
            pilot.mTurn = static_cast<float>(q);
            // Ноль и NaN - вправо
            pilot.mTurnDir = q > 0.0 ? 1 : -1;
        }
    } else {
        mAvoidTurnSign = 0;
    }
}

void VehicleCopterData::HoldCruiseHeight(float dt) {
    CopterPilot& pilot = mPilot;
    if (pilot.mLiftDir != 0) {
        return;
    }
    const int32 cruise = pilot.mCruiseHeight;
    if (cruise <= 0) {
        return;
    }
    const float above = static_cast<float>(mPose.pos.z - (mGroundPoint.z + cruise * 0.1));
    // Полоса - снос по вертикали за кадр плюс его затухающий хвост.
    const float band =
        static_cast<float>(std::fabs(static_cast<double>(dt) * mVelocity.z) * (1.0 / (1.0 - mDecayVertical)) + 0.1);
    double lift;
    if (above > band) {
        lift = -1.0;
    } else if (-band > above) {
        lift = 1.0;
    } else {
        lift = -(static_cast<double>(above) / band);
    }
    pilot.mLift = static_cast<float>(lift);

    // Уже движемся к нужной высоте (или NaN) - гасить подъём у полосы
    if (!(static_cast<double>(above) * mVelocity.z >= 0.0f)) {
        const double dist = std::fabs(above);
        if (!(dist >= band)) {
            if (!(dist >= static_cast<double>(band) * 0.6f)) {
                pilot.mLift = 0.0f;
            } else {
                // Литералы - double от float-выражений.
                pilot.mLift = static_cast<float>((dist / band - 0.6000000238418579) * -above * 2.500000149011621);
            }
        }
    }

    if (mBehaviourState == kCopterHover || mBehaviourState == kCopterReturn) {
        WanderAxis(mLiftWanderPhase, mLiftWanderRate, pilot.mLift);
    }
}
