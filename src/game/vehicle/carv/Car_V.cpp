#include "game/vehicle/carv/Car_V.h"

#include "audio/AudioSettings.h"
#include "audio/Doppler.h"
#include "audio/Sound.h"
#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h"
#include "game/world/SharpNodeQuery.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

// 0x4D2810. techId % 1000 берёт и вызывающий, операция идемпотентна. Порядок
// обязателен у записи cab-флага, вызова SetInputFlags и затем KingRand: он двигает
// общий поток случайных чисел
Car_V::Car_V(int32 techId, BlockBase* room, Matrix pose)
    : CarVBase(room, pose, techId % 1000) {
    // Снимок настройки "аркадная машина" (arcar_ini), затем принудительные флаги
    // "ввод не с клавиатуры" обоих каналов
    mCabState.mIsRealisticHandling = (gMenuControls->GetArcarIni() == 0);
    mCabState.SetInputFlags(1, 1);

    // Знаковый % 4; KingRand всегда >= 0
    mShadowSegIndex = KingRand() % 4;

    mAiLaneSlot = 2 * mShadowSegIndex;
}

// 0x4D4420 - индекс тени по чётности: для a < 4 берётся чётность (a + 1) со
// знаковым % 2, иначе бит a & 1; нечётная -> 0, чётная -> -1
int ShadowIndexFromParity(int a) {
    int parity = (a >= 4) ? (a & 1) : (a + 1) % 2;
    return (parity != 0) - 1;
}

// 0x4D46A0 - индекс сегмента тени вдоль дороги и шаг mShadowStep
int Car_V::CalcShadowStep(double t) {
    const PlayerId pid = mOwnerVehicle->mPlayerId;
    if (GetPlayerFlags(pid) & AI_Player::kFlagRacing) {
        return ShadowIndexFromParity(pid->mGridIndex);
    }
    int count = (int)(int64)((t + 1.75) * (2.0 / 7.0));
    int idx   = count;
    if (count) {
        idx         = count - 1;
        mShadowStep = t / (double)count;
    } else {
        mShadowStep = t;
    }
    if (GetPlayerFlags(pid) & AI_Player::kFlagInAmbush) {
        return idx + 1;
    }
    if (GetPlayerFlags(pid) & AI_Player::kFlagTimedStop) {
        return idx + 1;
    }
    if (mShadowSegIndex > idx) {
        return idx;
    }
    return mShadowSegIndex;
}

// 0x4D5FD0 - руление к точке пути
void Car_V::SteerTowardPoint(double errGain, double lateral, double roadAngle) {
    // Вектор колёсной базы: элементы [0] и [2] массива копий mWheelBasePos, который
    // заполняет Car_V::SetMassAndBody
    double lenTerm = (mWheelBasePosSnapshot[0] - mWheelBasePosSnapshot[2]).Length() * errGain;

    double latTerm = lateral * ((lateral > 0.0) ? 1.3 : 0.9); // !(>0) вкл. NaN
    latTerm /= mShadowStep;
    if (!(latTerm >= -0.5)) {                                 // < -0.5 или NaN
        latTerm = -0.5;
    } else if (latTerm > 0.5) {
        latTerm = 0.5;
    } else if (!(std::fabs(latTerm) >= 0.05)) { // мёртвая зона
        latTerm = 0.0;
    }
    double k = 1.0 - roadAngle * roadAngle;
    if ((mAiLaneFlags & kAiLaneChangeCommitted) == 0) {
        if (!(k >= 0.0)) { // k < 0 или NaN
            k = 0.0;
        }
        latTerm = latTerm * k * 0.5;
    }
    double halfBase = (double)mCurrentPlanarSpeed * (double)0.1f;
    if (!(halfBase >= 0.5)) { // < 0.5 или NaN
        halfBase = 0.5;
    }
    double pTerm = latTerm / (halfBase + halfBase);
    double dTerm = roadAngle;
    if (!(std::fabs(roadAngle) >= 0.1)) { // мёртвая зона угла
        dTerm = 0.0;
    }
    SetAiSteerCommand(lenTerm - pTerm - dTerm);
}

// Газ и тормоз AI. Две константы отличаются от наивной десятичной формы на 1 ULP:
// -0.015707963000000002 и 63.661978322714404 (~200/pi)

// 0x4D4780 - целевая скорость AI
double DesiredSpeed(PlayerId player, int reduceFlag, double speedLimit, double roadAngle, double upAlignment, double lateralOffset, int invert, double refSpeed, double brakeDist) {
    if ((GetPlayerFlags(player) & AI_Player::kFlagRacing) == 0 && reduceFlag && speedLimit > 20.0) {
        speedLimit = 20.0;
    }
    if (GetPlayerFlags(player) & AI_Player::kFlagCompetitor) { // буст догона лидера
        PlayerId leader = GetCurrentPlayerId();
        double d        = (leader->mAdvancement - player->mAdvancement) * 0.002;
        d               = d * std::fabs(d);
        if (!(d >= -0.5)) { // < -0.5 или NaN
            d = -0.25;      // кламп -0.5, затем общий *0.5
        } else if (d > 0.5) {
            d = 0.5;
        } else if (!(d >= 0.0)) { // отрицательные хальвятся
            d = d * 0.5;
        }
        double mul = d + 1.0; // множитель [0.75, 1.5]
        speedLimit = mul * speedLimit;
        refSpeed   = mul * refSpeed;
    }
    int hardMask = 0;
    if (std::fabs(roadAngle) > 0.1) {
        hardMask = 2;
    }
    if (std::fabs(lateralOffset) > 2.1) {
        hardMask |= 4;
    }
    double outCurv      = 0.0;
    double outPitchRate = 0.0;
    double outConsumed  = 50.0;
    PositionId pos      = GetPlayerPositionId(player);
    int mask            = LookaheadPathCurvature(pos, player, &outCurv, &outPitchRate, &outConsumed, speedLimit * 5.0, invert); // окно = speedLimit * 5
    if (mask == 0 && upAlignment >= 0.8 && hardMask == 0) {                                                                     // чисто (NaN upAlignment -> adjust-ветка)
        if (!reduceFlag) {
            speedLimit = refSpeed;                                                                                              // ехать на максимум машины
        }
    } else {
        double v = speedLimit;
        if (speedLimit > 5.0) {
            if (mask & kLookaheadSharpCurve) { // крутая кривизна; кап sqrt(|5/curv|)
                double cap = std::sqrt(std::fabs(5.0 / outCurv));
                if (!(cap >= 8.0)) {           // < 8 или NaN
                    cap = 8.0;
                }
                if (v > cap) {
                    v = cap;
                }
            }
            if ((mask & kLookaheadDescent) && !(outPitchRate >= -0.015707963000000002)) { // спуск
                v = v / (std::fabs(outPitchRate) * 63.661978322714404);
            }
            if ((mask & kLookaheadPathEnds) && !(outConsumed >= 50.0)) { // путь кончается
                v = v * outConsumed * 0.02 + 1.0;
            }
            if (!(upAlignment >= 0.8)) { // крен/NaN -> пол 5
                v          = 5.0;
                speedLimit = 5.0;
            } else {
                double t   = (upAlignment - 0.8) * 5.0; // квадратичный спад к полу 5
                v          = (v - 5.0) * t * t + 5.0;
                speedLimit = v;
                if (!(v >= 5.0)) {
                    v          = 5.0;
                    speedLimit = 5.0;
                }
            }
        }
        if (hardMask != 0 && v > 10.0) {
            speedLimit = v * 0.6;
        }
    }
    if ((GetPlayerFlags(player) & AI_Player::kFlagBribedToSlow) != 0 && speedLimit > 20.0) {
        speedLimit = 20.0;
    }
    if (!(brakeDist > 0.0)) { // !(>0) вкл. NaN
        return speedLimit;
    }
    if (!(brakeDist >= 10.0)) { // < 10 -> стоп
        return 0.0;
    }
    double r = std::sqrt((brakeDist - 10.0) * 10.0); // тормозной sqrt-профиль
    if (!(r >= 5.0)) {
        r = 5.0;
    }
    return (speedLimit > r) ? r : speedLimit;
}

// 0x4D6140 - регулятор газа и тормоза AI; PositionId-аргумент телом не читается
void Car_V::ThrottleBrakeGovernor(PositionId /*pos*/, double speedLimit, double roadAngle, double roadPitch) {
    double traction          = TractionRatio();
    double clutchCap         = ClutchCapRatio();
    mCabState.mBrakeInput    = 0.0f;
    mCabState.mThrottleInput = 0.0f;
    // Вертикальное выравнивание кузова
    double upAlign  = mMatrix.TransformDir(gWorldUp).Dot(gWorldUp);
    double refSpeed = RefSpeed();
    double desired  = DesiredSpeed(mOwnerVehicle->mPlayerId, mAiObeysTraffic, speedLimit, roadAngle, upAlign, mAiLateralOffset, mAiAgainstRoad, refSpeed, mAiStopDistance);
    if (!(desired >= 0.1)) {          // < 0.1 или NaN
        mCabState.mBrakeInput = 1.0f; // стоп; полный тормоз
        return;
    }
    if (mCurrentPlanarSpeed > desired) {
        double v = ((double)mCurrentPlanarSpeed - desired) * 0.2;
        if (v > 1.0) {
            v = 1.0;
        }
        mCabState.mBrakeInput = (float)(v * traction);
        return;
    }
    if (!(desired * 0.9 > (double)mCurrentPlanarSpeed)) { // мёртвая зона [0.9d, d]
        return;
    }
    float accel              = (float)((desired - (double)mCurrentPlanarSpeed) * 0.2 * clutchCap);
    mCabState.mThrottleInput = accel;
    if (!(mCurrentPlanarSpeed >= 10.0f)) { // < 10 или NaN
        if (roadPitch > 0.15707963) {
            mCabState.mThrottleInput = 1.0f;
            return;
        }
    }
    if ((mCurrentWheelContactFlag[0] != 0 || mCurrentWheelContactFlag[1] != 0 ||
            mCurrentWheelContactFlag[2] != 0 || mCurrentWheelContactFlag[3] != 0) &&
        std::fabs((double)mCabState.mSteerCenterSmoothed) > 0.1 && (double)accel > 0.1) {
        mCabState.mThrottleInput = 0.1f; // антибукс в повороте
    }
}

// Полосы и трафик для AI-вождения

// 0x4D4B10 - скан трафика впереди по полосам
int ScanTrafficAheadLaneMask(Vehicle* veh, double speed, int invert, int reduceFlag, double halfLane, double spacing, double* outFollowDist, double* outNearestDist, float lateralOffset) {
    int mask              = 0;
    const PlayerId player = veh->mPlayerId;
    double myHalfLen      = gTechData[veh->mTechId].mBodyHalfLength;

    // Мировая опорная точка своей машины
    const Vector3 myFront = veh->mInPose.TransformPoint(veh->mSupportPoint);

    PositionId myPos = GetPlayerPositionId(player);
    Vector3 tanRaw   = GetRoadTangent(myPos);
    Vector3 tan      = tanRaw.Normalized();
    Vector3 myVel    = veh->mWorldVelocity;
    if (invert) {
        tan = -tan;
    }
    double nearestFollow = 1000.0;

    // Голова списка, в который вписан veh
    ListItem* head = *VehicleToLink(veh)->mHeadPtr;
    Vehicle* node  = head ? VehicleFromLink(head) : nullptr;
    if (!node) {
        return 0;
    }
    for (;;) {
        if (node != veh) {
            int otTech       = node->mTechId;
            double otHalfLen = gTechData[otTech].mBodyHalfLength;
            double otHalfWid = gTechData[otTech].mBodyHalfWidth;
            double avgHalf   = (otHalfLen + myHalfLen) * 0.5;

            const Matrix& om      = node->mInPose;
            const Vector3 otFront = om.TransformPoint(node->mSupportPoint);

            const Vector3 rel = otFront - myFront;
            double dist       = rel.Length();

            // Фильтр: почти в одном уровне и в радиусе 150 (NaN проходит)
            if (!(std::fabs((double)rel.z) / dist > 0.2) && !(dist > 150.0)) {
                Vector3 otVel      = node->mWorldVelocity;
                const Vector3 dvel = otVel - myVel;
                double relSpeed    = dvel.Length();
                // Знак по касательной
                if (!(dvel.Dot(tan) >= 0.0)) { // NaN -> негатив
                    relSpeed = -relSpeed;
                }

                PositionId proj;
                if (PlayerTrajectorySlotsDiffer(player)) {
                    // Sweep s = 30, 60, 90, 120: каждая итерация перетирает proj,
                    // выигрывает последняя; длины хвоста итерации не используются,
                    // вызовы остаются ради проверок внутри getCoordinatesByPosId
                    double s = 30.0;
                    do {
                        double off     = -s;
                        PositionId cur = GetPlayerPositionId(player);
                        PositionId posA =
                            AdvancePositionForPlayer(player, cur, &off, 0);
                        off             = s;
                        PositionId cur2 = GetPlayerPositionId(player);
                        PositionId posB =
                            AdvancePositionForPlayer(player, cur2, &off, 0);
                        proj       = FindPositionOnTrajectory2(player, &otFront, posA, posB);
                        Vector3 c1 = GetCoordinatesByPosId(proj);
                        Vector3 c2 = GetCoordinatesByPosId(posB);
                        if ((c2 - c1).Length() >= 1.0) { // NaN -> skip
                            GetCoordinatesByPosId(proj);
                            GetCoordinatesByPosId(posA);
                        }
                        s += 30.0;
                    } while (s < 150.0);
                } else {
                    proj = FindPositionOnTrajectory(player, &otFront);
                }

                Vector3 ptanRaw = GetRoadTangent(proj);
                Vector3 ptan    = ptanRaw.Normalized();
                if (!(ptan.Dot(tan) >= 0.0)) {
                    ptan = -ptan; // выравнивание к своей касательной
                }
                // Горизонтальное смещение от проекции
                Vector3 projPos = GetCoordinatesByPosId(proj);
                const Vector3 d {otFront.x - projPos.x, otFront.y - projPos.y, 0.0f};
                const float along = d.Dot(ptan);
                double side       = (d - ptan * along).Length(); // боковое смещение
                // Знак стороны по тройке с gWorldUp
                if (ptan.Cross(d).Dot(gWorldUp) > 0.0) {
                    side = -side;
                }
                double window   = relSpeed * relSpeed * 0.1 + avgHalf + 10.0;
                double alongRel = rel.Dot(tan);

                // Блок follow-скорости лидера (только reduceFlag)
                if (side > 0.0 && !(side >= halfLane)) {
                    if (reduceFlag) {
                        double otSpeed = otVel.Length();
                        if (otSpeed > 5.0 && !(dist >= nearestFollow) && dist > avgHalf && alongRel > 0.0) {
                            nearestFollow = dist;
                            if (dist >= window) { // NaN -> ветка "-10"
                                if (window + 20.0 > dist) {
                                    *outFollowDist = otSpeed;
                                }
                            } else {
                                *outFollowDist = otSpeed - 10.0;
                            }
                            if (!(*outFollowDist >= 0.0)) { // клип снизу
                                *outFollowDist = 5.0;
                            }
                        }
                    }
                }
                // Продольный гейт относительно относительной скорости
                double back = 0.0;
                if (!(relSpeed >= 0.0)) {
                    back = relSpeed + relSpeed;
                }
                double negAvg = -avgHalf;
                if (!(back >= negAvg)) {
                    back = negAvg;
                }
                if (alongRel >= back && (!(relSpeed > 1.0) || !(speed > 3.0))) {
                    if (lateralOffset > 0.0f || (!(speed >= 3.0) && otVel.Length() > 3.0f)) {
                        window = window + 50.0;
                    }
                    if (!(dist > window)) { // NaN входит
                        // |cos| угла курса чужой машины к касательной проекции:
                        // dot(M * gWorldFront, ptan), суммы в порядке z, y, x
                        double hz       = (double)gWorldFront.z * om.up.z + (double)gWorldFront.y * om.front.z + (double)gWorldFront.x * om.right.z;
                        double hy       = (double)gWorldFront.z * om.up.y + (double)gWorldFront.y * om.front.y + (double)gWorldFront.x * om.right.y;
                        double hx       = (double)gWorldFront.z * om.up.x + (double)gWorldFront.y * om.front.x + (double)gWorldFront.x * om.right.x;
                        double c        = std::fabs(hz * (double)ptan.z + hy * (double)ptan.y + hx * (double)ptan.x);
                        double laneHalf = spacing * 0.5;
                        // Центр слота усекается во float, полуширина - в double
                        float center = (float)(side / laneHalf + 4.0);
                        double half  = (std::sqrt(1.0 - c * c) * otHalfLen + c * otHalfWid) / laneHalf * 0.5;
                        int lo       = (int)((double)center - half);
                        int hi       = (int)(half + (double)center);
                        if (hi >= 0 && lo <= 8) {
                            if (*outNearestDist > dist) {
                                *outNearestDist = dist;
                            }
                            if (hi > 8) {
                                hi = 8;
                            }
                            if (lo < 0) {
                                lo = 0;
                            }
                            for (; lo <= hi; ++lo) {
                                mask |= (1 << lo);
                            }
                        }
                    }
                }
            }
        }
        ListItem* nx = VehicleToLink(node)->mNext;
        if (!nx || nx == reinterpret_cast<ListItem*>(4)) {
            break;
        }
        node = VehicleFromLink(nx);
    }
    return mask;
}

// 0x4D5840 - выбор полосы по маске Scan. Первый up-кандидат сравнивается нестрого
// (!(>)), остальные строго (!(>=)); followRef-гейты пропускают NaN
double LaneDecision(Vehicle* veh, int lane, double halfLane, double sideMarginScaled, double spacing, uint8 roadFlags, double followRef, double speed, int invert, int reduceFlag, double* outFollowDist, int* ioFlags, int* outMask, int* outLane, float lateralOffset) {
    *ioFlags &= ~Car_V::kAiBlocked;
    double nearest = 1000.0;
    *outFollowDist = -1.0;
    int mask       = ScanTrafficAheadLaneMask(veh, speed, invert, reduceFlag, halfLane, spacing, outFollowDist, &nearest, lateralOffset);
    *outMask       = mask;
    if ((*ioFlags & Car_V::kAiLaneChangeCommitted) == 0 && (mask & (3 << (lane + 4))) != 0) {
        *ioFlags |= Car_V::kAiLaneChangeCommitted; // занята своя пара слотов -> commit
    }
    int flags = *ioFlags;                          // снимок
    if ((flags & Car_V::kAiLaneChangeCommitted) == 0) {
        *outLane = lane;
        return nearest;
    }
    if ((mask & (3 << (lane + 4))) == 0) { // впереди освободилось -> снять commit
        *ioFlags = flags & ~Car_V::kAiLaneChangeCommitted;
        *outLane = lane;
        return nearest;
    }
    if ((reduceFlag && *outFollowDist > 5.0) || (flags & Car_V::kAiLaneLocked) != 0) {
        *ioFlags = flags | Car_V::kAiBlocked;
        return nearest;
    }
    // Каскад вниз: свободна пара слотов ниже
    if (lane > 0 && (mask & (3 << (lane + 3))) == 0) {
        *outLane = lane - 1;
        return nearest;
    }
    if (lane > 1 && (mask & (3 << (lane + 2))) == 0) {
        *outLane = lane - 2;
        return nearest;
    }
    if (lane > 2 && (mask & (3 << (lane + 1))) == 0) {
        *outLane = lane - 3;
        return nearest;
    }
    if (lane > 3 && (mask & (3 << lane)) == 0) {
        *outLane = lane - 4;
        return nearest;
    }
    // Каскад вверх: гейт (lane + 3 + k) * spacing * 0.5 против halfLane
    double up1 = (double)(lane + 3) * spacing * 0.5;
    if (!(up1 > halfLane) && (mask & (3 << (lane + 5))) == 0) {
        *outLane = lane + 1;
        return nearest;
    }
    double up2 = (double)(lane + 4) * spacing * 0.5;
    if (!(up2 >= halfLane) && (mask & (3 << (lane + 6))) == 0) {
        *outLane = lane + 2;
        return nearest;
    }
    double up3 = (double)(lane + 5) * spacing * 0.5;
    if (!(up3 >= halfLane) && (mask & (3 << (lane + 7))) == 0) {
        *outLane = lane + 3;
        return nearest;
    }
    double up4 = (double)(lane + 6) * spacing * 0.5;
    if (!(up4 >= halfLane) && (mask & (3 << (lane + 8))) == 0) {
        *outLane = lane + 4;
        return nearest;
    }
    // Возвраты вниз: только без (roadFlags & 0xC) и при followRef < 0 (NaN тоже)
    if ((roadFlags & 0xC) == 0) {
        if ((mask & (3 << (lane + 3))) == 0 && !(followRef >= 0.0)) {
            *outLane = lane - 1;
            return nearest;
        }
        if ((mask & (3 << (lane + 2))) == 0 && !(followRef >= 0.0)) {
            *outLane = lane - 2;
            return nearest;
        }
        if ((mask & (3 << (lane + 1))) == 0 && !(followRef >= 0.0)) {
            *outLane = lane - 3;
            return nearest;
        }
        if ((mask & (3 << lane)) == 0 && !(followRef >= 0.0)) {
            *outLane = lane - 4;
            return nearest;
        }
    }
    // Дальний диапазон: те же up-кандидаты против halfLane + sideMarginScaled, все строгие
    double far1 = halfLane + sideMarginScaled;
    if (!(up1 >= far1) && (mask & (3 << (lane + 5))) == 0 && !(followRef >= 0.0)) {
        *outLane = lane + 1;
        return nearest;
    }
    if (!(up2 >= far1) && (mask & (3 << (lane + 6))) == 0 && !(followRef >= 0.0)) {
        *outLane = lane + 2;
        return nearest;
    }
    if (!(up3 >= far1) && (mask & (3 << (lane + 7))) == 0 && !(followRef >= 0.0)) {
        *outLane = lane + 3;
        return nearest;
    }
    if (!(up4 >= far1) && (mask & (3 << (lane + 8))) == 0 && !(followRef >= 0.0)) {
        *outLane = lane + 4;
        return nearest;
    }
    *ioFlags = flags | Car_V::kAiBlocked; // все кандидаты заняты
    return nearest;
}

// Гудок общий на класс машин: хвост одной машины не перебивает гудок другой, которая упирается сейчас
namespace {
struct HornClaim {
    const Car_V* mCar;
    double mTime;
};
std::unordered_map<const Sound*, HornClaim> sHornClaims;
// Столько секунд заявка на гудок считается живой
const double kHornClaimWindow = 0.25;
// Последние секунды хвоста гудок затихает до нуля
const double kHornFadeTime = 0.2;
// Дальность гудка и канал микширования оригинала
const double kHornRange = 20.0;
const int kHornMix      = 2;
} // namespace

void Car_V::ResetHornClaims() {
    sHornClaims.clear();
}

void Car_V::UpdateHorn(bool held) {
    const double now  = gTheGame->mTimePassed;
    const double tail = gAudioSettings.hornTail;
    if (held) {
        mHornHeldAt   = now;
        mHornSounding = true;
    } else if (mHornSounding && (tail <= 0.0 || now < mHornHeldAt || now - mHornHeldAt >= tail)) {
        mHornSounding = false;
    }
    if (!mHornSounding) {
        return;
    }
    Sound* const horn = mOwnerVehicle->GetHornSound();
    HornClaim& claim  = sHornClaims[horn];
    if (!held && claim.mCar != this && now >= claim.mTime && now - claim.mTime < kHornClaimWindow) {
        return;
    }
    double level = 1.0;
    if (!held) {
        level = std::min(1.0, (tail - (now - mHornHeldAt)) / std::min(kHornFadeTime, tail));
    }
    // Наша позиция в пространстве машины камеры
    Vehicle* const player = gViewerInstance->mAttachedVehicle;
    const Matrix camInv   = player->GetTaskPosMatrix().GetInverse();
    const Vector3 local   = camInv.TransformPoint(mMatrix.pos);
    // Заявку держит только слышимая машина: далёкая, молчащая, не глушит хвост близкой
    if (!horn->PlayPositionalHorn(local, kHornRange, level, kHornMix)) {
        return;
    }
    claim = {this, now};
    // Высота гудка по скорости удаления от машины камеры; новый голос стартует на частоте файла
    if (gAudioSettings.doppler) {
        const Vector3 velocity = camInv.TransformDir(mOwnerVehicle->mVelocity - player->mVelocity);
        horn->SetFrequencyScale(static_cast<float>(DopplerPitch(DopplerAway(local, velocity))));
    }
}

// 0x4D63C0 - лимитер дистанции до трафика и гудок
double Car_V::TrafficAheadLimiter(int lane, double halfLane, double sideMarginScaled, uint8 roadFlags, float lateralOffset) {
    mAiStepCount      = (int)((halfLane + sideMarginScaled) / (mShadowStep * 0.5));
    double followDist = -1.0;
    // Возврат LaneDecision не нужен
    LaneDecision(mOwnerVehicle, lane, halfLane, sideMarginScaled, mShadowStep, roadFlags, mAiStopDistance, mCurrentPlanarSpeed, mAiAgainstRoad, mAiObeysTraffic, &followDist, &mAiLaneFlags, &mAiTrafficMask, &mAiLaneSlot, lateralOffset);
    if ((mAiLaneFlags & kAiBlocked) != 0 && !(mAiStopDistance >= 0.0)) { // "упёрся" и нет follow-опоры -> гудок
        UpdateHorn(true);
    } else {
        UpdateHorn(false);
    }
    return followDist;
}

// Препятствия для AI-вождения; sharp-узлы ищет QuerySharpNodesNear

// 0x4D3900
int32 ProbeObstacles(Car_V* car, int32 probeRear) {
    ColPoint cp; // ctor (identity + нули)
    int32 flags       = 0;
    const float speed = car->mCurrentPlanarSpeed;
    // Дальность взгляда: в double до единственного усечения во float
    const float lookahead = (float)((double)speed * speed * 0.1f + 3.0f);

    Vehicle* veh      = car->mOwnerVehicle;
    const Matrix pose = veh->GetTaskPosMatrix();
    Matrix inv        = pose.GetInverse();
    BlockRoom* room   = (BlockRoom*)veh->GetTaskBlock();

    // Конус стартов лучей: row0 = угол c0 * 1.2 (лево), row1 = середина, row2 = угол
    // c1 * 1.2 (право). Углы - mObstacleRayCorners[0..1] (зад - [2..3])
    const MovingBox* task = veh->GetTask();
    const Vector3& c0     = task->mObstacleRayCorners[probeRear ? 2 : 0];
    const Vector3& c1     = task->mObstacleRayCorners[probeRear ? 3 : 1];
    Vector3 rows[3];
    rows[0]          = c0 * 1.2f;
    rows[2]          = c1 * 1.2f;
    rows[1]          = (rows[0] + rows[2]) * 0.5f;
    const float sign = probeRear ? -1.0f : 1.0f;

    // Фаза 2: три луча (0 лево / 1 центр / 2 право)
    for (int32 ray = 0; ray < 3; ++ray) {
        cp.mMatrix          = gIdentityMatrix;
        const Vector3 start = pose.TransformPoint(rows[ray]);
        cp.mSegStart        = start;
        // Направление: вперёд с боковым отклонением (ray - 1) * 0.5
        const float t     = (float)(ray - 1);
        const Vector3 dir = (gWorldRight * (t * 0.5f) + gWorldFront) * lookahead;
        cp.mSegEnd        = start + pose.TransformDir(dir) * sign;
        cp.mHitOwner      = nullptr;
        cp.mRadius        = 0.0f;
        cp.mRoomBlock     = room;
        cp.mQueryObject   = veh != nullptr ? veh->GetTask() : nullptr;

        if ((room->ProcessColPoint(kColQueryGeometry, cp) & kColHit) == 0) {
            continue;
        }
        if (cp.mHitOwner != nullptr) {
            // Чужая машина: mHitOwner - её MovingBox
            MovingBox* other = static_cast<MovingBox*>(cp.mHitOwner);
            const Matrix om  = other->GetPosMatrix();
            // Скорость чужой машины относительно своей, в своих осях
            Vector3 rel = inv.TransformDir(om.TransformDir(other->mVelocity));
            rel -= gWorldFront * speed;
            if (!(rel.y >= 1.0f)) { // NaN -> ветка
                // Своя дальность по скорости сближения
                const float target = (float)((double)rel.y * rel.y * 0.1f + 3.0f);
                const Matrix om2   = other->GetPosMatrix();
                const Vector3 hitW = om2.TransformPoint(cp.mHitPoint);
                const double len   = (cp.mSegStart - hitW).Length();
                if (!(len >= 2.0)) { // NaN -> вплотную
                    flags |= kObstacleTouching;
                }
                if (!(len >= (double)target)) { // NaN -> близко
                    flags |= kObstacleNear;
                    if (ray == 0) {
                        flags |= kObstacleLeft;
                    } else if (ray == 1) {
                        flags |= kObstacleCenter;
                    } else if (ray == 2) {
                        flags |= kObstacleRight;
                    }
                }
            }
        } else if (!(cp.mHitNormal.z >= 0.5)) { // статика: стена (NaN -> ветка)
            const double len = (cp.mHitPoint - cp.mSegStart).Length();
            if (!(len >= 2.0)) {
                flags |= kObstacleTouching;
            }
            if (!(len >= (double)lookahead)) {
                flags |= kObstacleNear;
                if (ray == 0) {
                    flags |= kObstacleLeft;
                } else if (ray == 1) {
                    flags |= kObstacleCenter;
                } else if (ray == 2) {
                    flags |= kObstacleRight;
                }
            }
        }
    }

    // Фаза 3: sharp-узлы вокруг середины передних углов (и при probeRear)
    Vector3 mid = (task->mObstacleRayCorners[0] + task->mObstacleRayCorners[1]) * 0.5f;
    pose.OffsetPoint(mid);
    int32 count = 0;
    QuerySharpNodesNear(room, mid.x, mid.y, mid.z, lookahead, &count);
    for (int32 i = 0; i < count; ++i) {
        Vector3* pts;
        int32 nodeFlags; // распакованы, но телом не читаются
        double nodeRadius;
        int32* valuesTail;
        int32 valueCount;
        BlockSpace* space;
        if (DecodeSharpNode(i, &pts, &nodeFlags, &nodeRadius, &valuesTail, &valueCount, &space) < 1) {
            continue;
        }
        Vector3 p = pts[0]; // первая вершина полилинии
        if (space != nullptr) {
            Matrix m;
            space->GetMatrix(m);
            p = m.TransformPoint(p);
        }
        inv.OffsetPoint(p); // в свои локальные оси
        // Коридор: |x| <= 2 (NaN входит), y >= 0 (NaN не проходит), y <= lookahead
        if (!(fabs((double)p.x) > 2.0) && p.y >= 0.0f && !(p.y > lookahead)) {
            if (!(p.y >= 2.0f)) { // NaN -> вплотную
                flags |= kObstacleTouching;
            }
            if (!(p.y >= lookahead)) {
                flags |= kObstacleNear;
                if (!(p.x > 0.0f)) { // x <= 0 или NaN -> лево
                    flags |= kObstacleLeft;
                } else {
                    flags |= kObstacleRight;
                }
            }
        }
    }

    // Центр-луч без явного лево/право: снять центр, выставить "справа" (маска 0xEF)
    if ((flags & kObstacleCenter) != 0 && (flags & kObstacleSides) == 0) {
        flags = (flags & 0xEF) | kObstacleRight;
    }
    return flags;
}

// Тело Car_V::run

// Отметки GameTimeMs (усечение до int32): начало run и перед RunPhysicsSubsteps
static int32 gRunTickMsBegin = 0;
static int32 gRunTickMsPhys  = 0;

// 0x4D6590
void Car_V::Run() {
    RunTrace("_SecondCar::run\n");
    PositionId pos; // {-1, -1, 0.0, 0, 0, 0, -1}
    Vehicle* veh        = mOwnerVehicle;
    const bool netMatch = gMenuControls->GetMultiplayerMode() != 0 && gMenuHost->GetRaceType() == MenuHost::kRaceTBall;
    if (!netMatch) {
        pos = GetPlayerPositionId(veh->mPlayerId);
    }

    // ---- Ветка локального игрока ----
    if (gViewerInstance->mAttachedVehicle == veh && gPlayerRunGate == 0) {
        gRunTickMsBegin = (int32)GameTimeMs();
        gRunTickMsPhys  = (int32)GameTimeMs();
        if (netMatch) {
            gPlayerLaneExcess = 10.0;
        } else {
            double halfLane = 0.0, sideMarginScaled = 0.0;
            int roadFlags = 0;
            // Поза передаётся временным прямо в аргумент
            const double off  = RoadLateralOffset(pos, GetPose(), veh->mPlayerId, mAiAgainstRoad, &halfLane, &sideMarginScaled, &roadFlags);
            gPlayerLaneExcess = fabs(off) - (halfLane + sideMarginScaled);
        }
        RunTrace("_Car_V::run\n");
        CarVBase::Run();
        RunTrace("_Car_V::run end\n");
        return;
    }

    // ---- Ветка ручного газа (флаг игрока 4) ----
    gRunTickMsBegin = (int32)GameTimeMs();
    if ((GetPlayerFlags(veh->mPlayerId) & AI_Player::kFlagHeld) != 0) {
        mCabState.mBrakeInput          = 1.0f;
        mCabState.mThrottleInput       = 0.0f;
        mCabState.mSteerCenterSmoothed = 0.0f;
        gRunTickMsPhys                 = (int32)GameTimeMs();
        RunTrace("_Car_V::run(1)\n");
        CarVBase::Run();
        RunTrace("_Car_V::run end\n");
        return;
    }

    // ---- AI-ветка ----
    // У машины без водителя (end()) записи игрока нет
    if (veh->mPlayerId != gPlayersPool.end() && veh->GetTask()->mVrIndex != veh->mPlayerId->mVrId) {
        char buf[264];
        sprintf(buf, "vr index not eqvivalent %d,%d", veh->GetTask()->mVrIndex, veh->mPlayerId->mVrId);
        LogError(buf, nullptr);
    }
    double speedLimit      = 30.0;
    const double traction  = TractionRatio();
    const double clutchCap = ClutchCapRatio();
    // Сдвиг замерной точки на полдлины кузова вперёд/назад (знак по mAiAgainstRoad)
    const Vector3 nose = veh->mSupportPoint;
    double advance     = (double)gTechData[veh->mTechId].mBodyHalfLength *
                     (mAiAgainstRoad != 0 ? -0.5 : 0.5);
    Matrix measurePose;
    {
        const Vector3 p = nose + gWorldFront * (float)advance;
        measurePose     = Matrix::Translation(p.x, p.y, p.z) * mMatrix;
    }
    pos             = AdvancePositionForPlayer(veh->mPlayerId, pos, &advance, 0);
    double halfLane = 0.0, sideMarginScaled = 0.0;
    int roadFlags        = 0;
    mAiLateralOffset     = RoadLateralOffset(pos, measurePose, veh->mPlayerId, mAiAgainstRoad, &halfLane, &sideMarginScaled, &roadFlags);
    double roadPitch     = 0.0;
    Vector3 roadDir      = RoadDirAndPitch(pos, mAiAgainstRoad, &roadPitch);
    const int shadowIdx  = CalcShadowStep(halfLane);
    const double limiter = TrafficAheadLimiter(2 * shadowIdx, halfLane, sideMarginScaled, (uint8)roadFlags, (float)mAiLateralOffset);
    if (limiter > 0.0 && limiter < 30.0 && mAiObeysTraffic != 0) {
        speedLimit = limiter;
    }
    SetPlayerLaneSlot(veh->mPlayerId, (int32)((double)mAiLaneSlot * 0.5));
    const double errGain         = RoadCurvatureAhead(pos, 15.0, veh->mPlayerId, mAiAgainstRoad);
    const double lateralSnapshot = mAiLateralOffset; // снят до добавки
    mAiLateralOffset             = (double)(mAiLaneSlot + 1) * mShadowStep * 0.5 + mAiLateralOffset;

    // Горизонтальный forward: mMatrix * gWorldFront покомпонентно во float, z
    // зануляется до нормализации
    {
        Vector3 t  = mMatrix.TransformDir(gWorldFront);
        t.z        = 0.0f;
        mAiForward = t.Normalized();
    }
    const Vector3& fwd  = mAiForward;
    const double dirDot = fwd.Dot(roadDir);
    const Vector3 cross = roadDir.Cross(fwd);
    Vector3 turnAxis    = cross.Normalized();
    // Выравнивание по мировому верху; NaN -> негация
    if (!(turnAxis.Dot(gWorldUp) >= 0.0)) {
        turnAxis = -turnAxis;
    }
    // Триггер разворота по знаку dot (NaN -> ветка "<= 0")
    if (!(dirDot > 0.0)) {
        if (mAiState == kAiStateDrive) {
            mAiTurnTarget = mAiLateralOffset;
            mAiState      = kAiStateTurn;
        }
    } else if (mAiState == kAiStateTurn) {
        mCabState.mShiftCommand = CarVCabState::kShiftDrive;
        mAiState                = kAiStateDrive;
    }
    // Знаковый угол к дороге через тройное произведение; >= 1 -> 0.9999,
    // !(> -1) (и NaN) -> -0.9999; asin
    double roadAngle;
    {
        double a = cross.Dot(turnAxis);
        if (a >= 1.0) {
            a = 0.9999;
        } else if (!(a > -1.0)) {
            a = -0.9999;
        }
        roadAngle = asin(a);
    }
    // Детект застревания; порядок гейтов и вызов ProbeObstacles значимы
    if (mCurrentPlanarSpeed >= 2.0f || mAiState == kAiStateReverse || (mAiLaneFlags & kAiBlocked) != 0 ||
        mAiStopDistance >= 0.0 || (ProbeObstacles(this, 1) & kObstacleTouching) != 0) {
        mAiStuckArmed = 0;
    } else if (mAiStuckArmed == 0) {
        mAiStuckTimer = 0.0;
        mAiStuckArmed = 1;
    } else if (!(mAiStuckTimer > 5.0)) {                     // NaN -> инкремент
        mAiStuckTimer += veh->GetTask()->mGame->mGlobalRate; // dt кадра
    } else {
        mAiStuckTimer           = 3.0;                       // обратный отсчёт реверса
        mAiStuckArmed           = 0;
        mCabState.mShiftCommand = CarVCabState::kShiftReverse;
        mAiState                = kAiStateReverse;
    }
    // Режим стоянки по флагу игрока 0x8000000
    if ((GetPlayerFlags(veh->mPlayerId) & AI_Player::kFlagTimedStop) != 0) {
        if (!(fabs(mAiLateralOffset) >= 0.5)) { // NaN -> взвод
            mAiStopFlags |= kAiStopTimed;
        } // >= 0.5 - без изменения
    } else {
        mAiStopFlags &= ~kAiStopTimed;
    }
    if (mAiStopFlags != 0) {
        mAiState = kAiStateStop;
    } else if (mAiState == kAiStateStop) {
        mAiState = kAiStateDrive;
    }

    // Стейт-машина манёвров
    switch (mAiState) {
        case kAiStateStop: // стоп; руль в ноль, полное моторное торможение
            SetAiSteerCommand(0.0);
            mCabState.mThrottleInput = 0.0f;
            mCabState.mBrakeInput    = (float)traction;
            break;
        case kAiStateDrive: {
            if ((mAiLaneFlags & kAiLaneChangeCommitted) != 0 && (mAiLaneFlags & kAiBlocked) != 0 &&
                (GetPlayerFlags(veh->mPlayerId) & AI_Player::kFlagRacing) == 0) {
                mAiStopDistance = 9.0;
            }
            // Обгон и объезд: вылет за полосу больше половины шага тени плюс
            // полуполосы (NaN уходит в обгонную ветку)
            if (!(mShadowStep * 0.5 + halfLane >= fabs(lateralSnapshot))) {
                const int probe = ProbeObstacles(this, 0);
                if (probe != 0) {
                    if ((probe & kObstacleTouching) != 0) { // руль в ноль, газ в пол
                        SetAiSteerCommand(0.0);
                        mCabState.mBrakeInput    = 1.0f;
                        mCabState.mThrottleInput = 0.0f;
                    } else { // объезд; руль от препятствия
                        mCabState.mBrakeInput = 0.0f;
                        SetAiSteerCommand((probe & kObstacleLeft) != 0 ? -0.3 : 0.3);
                        if (!(mCurrentPlanarSpeed > 5.0f)) { // <= 5 или NaN
                            mCabState.mThrottleInput = 0.0f;
                        } else {
                            mCabState.mThrottleInput = 0.3f;
                        }
                    }
                    break;
                }
            }
            // Штатное руление + регулятор скорости
            if ((mAiLaneFlags & kAiBlocked) != 0) {
                SteerTowardPoint(0.0, 0.0, 0.0);
            } else {
                SteerTowardPoint(errGain, mAiLateralOffset, roadAngle);
            }
            ThrottleBrakeGovernor(pos, speedLimit, roadAngle, roadPitch);
            break;
        }
        case kAiStateReverse: {
            SetAiSteerCommand(0.0);
            // stuckFactor = min(таймер, 1.0): >= 1 -> 1.0, иначе (и NaN) таймер
            const double stuckFactor = (mAiStuckTimer >= 1.0) ? 1.0 : mAiStuckTimer;
            if (!(stuckFactor * 8.0 >= (double)mCurrentPlanarSpeed)) {
                mCabState.mThrottleInput = 0.0f;
                mCabState.mBrakeInput    = (float)traction;
            }
            if (stuckFactor * 4.0 > (double)mCurrentPlanarSpeed) {
                mCabState.mBrakeInput    = 0.0f;
                mCabState.mThrottleInput = (float)clutchCap;
            }
            mAiStuckTimer -= veh->GetTask()->mGame->mGlobalRate;
            if (!(mAiStuckTimer >= 0.0) || // NaN -> выход
                (ProbeObstacles(this, 1) & kObstacleTouching) != 0) {
                mCabState.mShiftCommand = CarVCabState::kShiftDrive;
                mAiState                = kAiStateDrive;
            }
            break;
        }
        case kAiStateTurn: {
            const double window = sideMarginScaled * 0.5 + halfLane;
            // Знак руля: ось (передача <= 0) x ось (снимок turnTarget <= 0)
            int steerSign;
            if (mCurrentGearIndex <= kGearReverse) {
                steerSign = !(mAiTurnTarget > 0.0) ? 1 : -1; // tt<=0 (или NaN) -> +1
            } else {
                steerSign = !(mAiTurnTarget > 0.0) ? -1 : 1; // tt<=0 (или NaN) -> -1
            }
            SetAiSteerCommand((double)steerSign);
            // Команда КПП по окну +-window вокруг бокового смещения
            if (!(-window > mAiLateralOffset)) { // NaN сюда
                if (!(mAiLateralOffset > window)) {
                    // внутри окна - без смены передачи
                } else if (!(roadAngle >= 0.0)) { // угол < 0 (или NaN)
                    mCabState.mShiftCommand = CarVCabState::kShiftDrive;
                } else {
                    mCabState.mShiftCommand = CarVCabState::kShiftReverse;
                }
            } else if (!(roadAngle > 0.0)) { // угол <= 0 (или NaN)
                mCabState.mShiftCommand = CarVCabState::kShiftReverse;
            } else {
                mCabState.mShiftCommand = CarVCabState::kShiftDrive;
            }
            // Регулятор скорости разворота по порогам 5/7
            if (mCurrentPlanarSpeed >= 5.0f) {
                if (!(mCurrentPlanarSpeed > 7.0f)) {
                    mCabState.mBrakeInput    = 0.0f;
                    mCabState.mThrottleInput = 0.0f;
                } else {
                    mCabState.mThrottleInput = 0.0f;
                    mCabState.mBrakeInput    = (float)traction;
                }
            } else { // < 5 или NaN
                mCabState.mBrakeInput    = 0.0f;
                mCabState.mThrottleInput = (float)clutchCap;
            }
            break;
        }
        default:
            break;
    }

    gRunTickMsPhys = (int32)GameTimeMs();
    RunTrace("_Car_V::run(2)\n");
    CarVBase::Run();
    RunTrace("_Car_V::run end\n");
}

// 0x4D5CD0 - внешний запрос скорости; в объекты ничего не пишет. Возврат double;
// единственное усечение во float - последний аргумент LaneDecision
double SpawnedVehicleDesiredSpeed(int32 vrId) {
    VrStateObj* rec = gTheGame->mModuleRegistry.GetById(vrId);
    if (!rec) {
        return -1.0;
    }
    Vehicle* veh = static_cast<Vehicle*>(rec->mSpawned);
    if (!veh) {
        return -1.0;
    }
    if (!veh->mCarData) {
        return -1.0;
    }
    PlayerId player = veh->mPlayerId;
    if (player == gPlayersPool.end()) { // машина без водителя
        return -1.0;
    }

    int ioFlags        = 0;    // in/out LaneDecision
    int trafficMask    = 0;    // out LaneDecision (в поля не идёт)
    double followDist  = -1.0; // out LaneDecision
    const double speed = veh->mWorldVelocity.Length();
    Car_V* carData     = static_cast<Car_V*>(veh->mCarData);
    double brakeDist   = carData->mAiStopDistance;

    PositionId pos    = GetPlayerPositionId(player);
    const Matrix pose = veh->GetPosMatrix();
    double halfLane = 0.0, sideMarginScaled = 0.0;
    int roadFlags        = 0;
    double lateralOffset = RoadLateralOffset(pos, pose, player, 0, &halfLane, &sideMarginScaled, &roadFlags);
    double speedLimit    = 30.0;
    if ((GetPlayerFlags(player) & AI_Player::kFlagTimedStop) != 0) { // стоп-флаг игрока
        return 0.0;
    }

    int lane             = 2 * carData->CalcShadowStep(halfLane); // попутно пишет mShadowStep
    const double spacing = carData->mShadowStep;                  // читается после CalcShadowStep
    const float lateralF = (float)lateralOffset;
    // Возврат LaneDecision не нужен
    LaneDecision(veh, lane, halfLane, sideMarginScaled, spacing, (uint8)roadFlags, brakeDist, speed, carData->mAiAgainstRoad, carData->mAiObeysTraffic, &followDist, &ioFlags, &trafficMask, &lane, lateralF);
    if ((GetPlayerFlags(player) & AI_Player::kFlagRacing) == 0) {
        if (followDist > 0.0 && !(followDist >= 30.0) && carData->mAiObeysTraffic != 0) {
            speedLimit = followDist;
        }
        if ((ioFlags & 8) != 0) { // "упёрся" -> короткий тормозной путь
            brakeDist = 9.0;
        }
    }
    lateralOffset = (double)(lane + 1) * spacing * 0.5 + lateralOffset;
    return DesiredSpeed(player, carData->mAiObeysTraffic, speedLimit, 0.0, 1.0, lateralOffset, 0, 30.0, brakeDist);
}
