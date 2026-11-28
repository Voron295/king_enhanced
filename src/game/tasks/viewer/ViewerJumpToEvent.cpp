#include "game/tasks/viewer/Viewer.h"

#include "core/Log.h"
#include "core/SelfListItem.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/OrbitCamera.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/world/CollisionQuery.h"
#include "math/EngineAxes.h"

#include <cmath>
#include <cstdio>

// Состояние перебора точек телепорта.
struct Viewer::JumpContext {
    Matrix mBasePose;          // поза в исходной точке машины
    Matrix mPose;              // поза текущей пробы
    Vector3 mPos;              // точка на дороге / в комнате
    Vector3 mDir;              // направление движения в точке
    PositionId mRoadPos;
    BlockBase* mSearchRoom {}; // комната, от которой ищется дорога
    BlockBase* mRoom {};
    BlockBase* mResolvedRoom {};
    int32 mCode {};  // источник точки
    int32 mBonus {}; // 10 при посадке на "obj"
    float mRoadWidth {};
};

namespace {

// Пересадить камеру в комнату и позу.
void PublishCameraRoom(TheGame* game, BlockBase* room, Matrix* pose) {
    game->PlaceViewInRoom(static_cast<BlockRoom*>(room), pose);
}

} // namespace

// 0x533540
int32 Viewer::JumpToEvent(int32 mode) {
    if (mAttachedVehicle == nullptr) {
        PublishCameraRoom(mGameInstance, mRoomBlock, &mCameraMatrix);
        gOrbitCamera.Reset();
        return 0;
    }

    PrepareVehicleForJump();

    JumpContext ctx;
    ctx.mPos        = gZeroVector;
    ctx.mDir        = gZeroVector;
    ctx.mBasePose   = MakeJumpHeadingPose();
    ctx.mPose       = ctx.mBasePose;
    ctx.mSearchRoom = mAttachedVehicle->GetTaskBlock();

    int32 attempt = 0;
    for (; attempt < 15; ++attempt) {
        ctx.mRoom = nullptr;
        if (attempt != 0) {
            ShiftJumpProbe(ctx, attempt);
        }
        FindJumpRoad(ctx, mode);
        if (ctx.mRoom != nullptr) {
            PlaceJumpOnRoad(ctx);
        } else {
            PlaceJumpFallback(ctx, attempt);
        }

        const float yaw = (float)-std::atan2((double)ctx.mDir.x, (double)ctx.mDir.y);
        ctx.mPose       = Matrix::FromPosAndAngles(ctx.mPos, yaw, 0.0f, 0.0f);

        if (!DropJumpPose(ctx)) {
            DropVehicleInPlace(mAttachedVehicle, mGameInstance);
            return ctx.mCode + 20;
        }
        if (TryJumpLanes(ctx)) {
            break;
        }
    }

    if (attempt != 15) {
        gOrbitCamera.Reset();
        return ctx.mBonus + ctx.mCode;
    }
    if (DropVehicleInPlace(mAttachedVehicle, mGameInstance)) {
        return ctx.mBonus + ctx.mCode + 100;
    }
    return -100 - ctx.mBonus - ctx.mCode;
}

void Viewer::PrepareVehicleForJump() {
    if (mAttachedVehicle->mFire.GetFireState() == NetVehIn::kFireSmoulder || mAttachedVehicle->mFire.GetFireState() == NetVehIn::kFireFlame) {
        mAttachedVehicle->ExtinguishFire(1);
    }
    if (CarVBase* const car = mAttachedVehicle->mCarData) {
        car->mCabState.mControlsResetPending = 1;
    }
    mAttachedVehicle->SetVelocity(&gZeroVector);
    mAttachedVehicle->SetAngularVelocity(&gZeroVector);
}

// Курс машины, спроецированный на горизонталь.
Matrix Viewer::MakeJumpHeadingPose() {
    const Matrix pose   = mAttachedVehicle->GetTaskPosMatrix();
    const Vector3 front = pose.TransformDir(gWorldFront);
    const Vector3 level = gWorldUp.Cross(front).Cross(gWorldUp).Normalized();
    const float yaw     = (float)-std::atan2((double)level.x, (double)level.y);
    return Matrix::FromPosAndAngles(pose.pos, yaw, 0.0f, 0.0f);
}

void Viewer::ShiftJumpProbe(JumpContext& ctx, int32 attempt) {
    const Vector3 back = gWorldFront * -5.0f;
    Matrix probe       = Matrix::Translation(back.x, back.y, back.z) * ctx.mPose;
    if (mAttachedVehicle->mPlayerId == gPlayersPool.end()) {
        // Попеременно назад и вперёд вдоль курса от исходной точки: -5, 5, 7, -12, -15, 15, ...
        const int32 steps   = (attempt & 2) != 0 ? (5 * attempt) / 2 : (5 * (-1 - attempt)) / 2;
        const Vector3 along = gWorldFront * (float)steps;
        probe               = Matrix::Translation(along.x, along.y, along.z) * ctx.mBasePose;
    }
    ctx.mSearchRoom = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(ctx.mSearchRoom), &ctx.mPose.pos, &probe.pos);
    ctx.mPose.pos   = probe.pos;
}

void Viewer::FindJumpRoad(JumpContext& ctx, int32 mode) {
    Vehicle* const veh     = mAttachedVehicle;
    const Vector3 probePos = ctx.mPose.pos;
    if (veh->mPlayerId == gPlayersPool.end()) {
        return;
    }
    if (mode != 0) {
        ctx.mCode = FindRoadRoomBlock(ctx.mSearchRoom->mName, &probePos, &ctx.mRoom, &ctx.mRoadPos, 1);
        return;
    }
    const int32 found = FindRoadRoomBlock(mRoomName, &mCameraPos, &ctx.mRoom, &ctx.mRoadPos, 1);
    if (found > 0) {
        ctx.mCode = found + 2;
        return;
    }
    const char* const roomName = veh->GetTaskBlock()->mName;
    const Matrix pose          = veh->GetTaskPosMatrix();
    ctx.mCode                  = FindRoadRoomBlock(roomName, &pose.pos, &ctx.mRoom, &ctx.mRoadPos, 1);
}

void Viewer::PlaceJumpOnRoad(JumpContext& ctx) {
    Vehicle* const veh = mAttachedVehicle;
    ctx.mRoadPos       = GetRightDirectionPlayer(veh->mPlayerId, ctx.mRoadPos);
    ctx.mPos           = GetCoordinatesByPosId(ctx.mRoadPos);
    ctx.mDir           = GetRoadTangent(ctx.mRoadPos).Normalized();

    LocalRoadParameters params;
    GetRoadParameters(ctx.mRoadPos, &params);
    const float sideOffset = (float)(params.mRoadWidth * 0.5 - 1.5);
    ctx.mRoadWidth         = (float)params.mRoadWidth;

    // Дорога найдена против движения машины - разворот; NaN тоже разворачивает.
    int32 reverse = 0;
    if (ctx.mCode == 3 || ctx.mCode == 4) {
        reverse = !(mVehicleFrontWorld.DotD(ctx.mDir) >= 0.0);
    }
    if (!reverse && (ctx.mCode == 1 || ctx.mCode == 2)) {
        const Matrix pose = veh->GetTaskPosMatrix();
        reverse           = !(pose.TransformDir(gWorldFront).DotD(ctx.mDir) >= 0.0);
    }

    const int32 oneWay = IsOneWayRoad(ctx.mRoadPos);
    if (!reverse) {
        // Обе ветки по oneWay дают одно и то же смещение.
        ctx.mPos += ctx.mDir.Cross(gWorldUp) * sideOffset;
    } else if (oneWay) {
        ctx.mPos += ctx.mDir.Cross(gWorldUp) * sideOffset;
        ctx.mDir = -ctx.mDir;
    } else {
        ctx.mDir = -ctx.mDir;
        ctx.mPos += ctx.mDir.Cross(gWorldUp) * sideOffset;
    }
}

void Viewer::PlaceJumpFallback(JumpContext& ctx, int32 attempt) {
    ctx.mRoom = BlockContainer::FindBlockByName(nullptr, gJumpEventRoom);
    if (ctx.mRoom != nullptr) {
        ctx.mPos       = gJumpEventPos;
        ctx.mDir       = gJumpEventDir;
        ctx.mCode      = 5;
        ctx.mRoadWidth = 30.0f;
        return;
    }

    Vehicle* const veh = mAttachedVehicle;
    if (attempt == 0) {
        ctx.mRoom = BlockContainer::FindBlockByName(nullptr, veh->mLastGoodRoomName);
        if (ctx.mRoom == nullptr) {
            ctx.mRoom = veh->GetTaskBlock();
            char msg[200];
            std::sprintf(msg, "%s\"%s\" not found \n  Current room \"%s\" is used instead", "_Viewer::jump_to_event() #1: lastGoodRoom ", veh->mLastGoodRoomName, ctx.mRoom->mName);
            WriteDebugWarning(msg, 0);
        }
        ctx.mPos = veh->mLastGoodPose.pos;
        ctx.mDir = veh->mLastGoodPose.TransformDir(gWorldFront);
    } else {
        // Направление остаётся от прошлой пробы.
        BlockBase* const lastGood = BlockContainer::FindBlockByName(nullptr, veh->mLastGoodRoomName);
        ctx.mPos                  = ctx.mPose.pos;
        ctx.mRoom                 = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(lastGood), &veh->mLastGoodPose.pos, &ctx.mPos);
    }
    ctx.mCode      = 6;
    ctx.mRoadWidth = 30.0f;
}

// Отрезки +-2^k вдоль вертикали, k = 1..15.
int32 Viewer::DropJumpPose(JumpContext& ctx) {
    ctx.mResolvedRoom          = ctx.mRoom;
    BlockContainer* const room = static_cast<BlockContainer*>(ctx.mRoom);
    Vector3 hitPoint {};
    Vector3 hitNormal {};
    for (int32 step = 1; step <= 15; ++step) {
        const Vector3 reach  = gWorldUp * (float)std::pow(2.0, (double)step);
        const Vector3 top    = ctx.mPos + reach;
        const Vector3 bottom = ctx.mPos - reach;
        int32 onObj          = 0;
        if ((ProbeSceneSegmentHit(room, &top, &bottom, &hitPoint, &hitNormal) & kColHit) == 0) {
            if ((ProbeObjSegmentHit(room, &top, &bottom, &hitPoint, &hitNormal) & kColHit) == 0) {
                continue;
            }
            onObj = 1;
        }
        const Vector3 landed = hitPoint + hitNormal * 1.5f;
        ctx.mResolvedRoom    = ResolveRoomForBoxSegment(room, &ctx.mPose.pos, &landed);
        ctx.mPose.pos        = landed;
        if (onObj) {
            ctx.mBonus = 10;
        }
        return 1;
    }
    return 0;
}

int32 Viewer::TryJumpLanes(JumpContext& ctx) {
    ctx.mRoom = ctx.mResolvedRoom;
    // Усечение к нулю
    int32 lanes = (int32)(((double)ctx.mRoadWidth - 1.5) * 0.5 + 1.0);
    if (lanes < 1) {
        lanes = 1;
    }

    for (int32 lane = 0; lane < lanes; ++lane) {
        const Vector3 laneShift = -gWorldRight * (float)lane * 2.0f;
        Matrix truckPose        = Matrix::Translation(laneShift.x, laneShift.y, laneShift.z) * ctx.mPose;
        const Vector3 back      = -gWorldFront * 5.0f;
        Matrix trailerPose      = Matrix::Translation(back.x, back.y, back.z) * truckPose;

        Vehicle* trailer = nullptr;
        if (mAttachedVehicle->GetTowRole() == Vehicle::kTowTractor) {
            Vehicle* const veh = mAttachedVehicle;
            trailer            = static_cast<Tractor*>(veh)->mTrailer;
            if (trailer != nullptr) {
                // Прицеп ставится так, чтобы его верхнее седло легло на нижнее седло тягача.
                const TechData& tractorTech = gTechData[veh->mTechId];
                const Vector3 lowSaddle     = veh->mBodyMatrixInv.TransformPoint(tractorTech.mLowSaddle);
                const Vector3 topSaddle     = gWorldFront * tractorTech.mShiftSaddle + gTechData[trailer->mTechId].mTopSaddle;
                const Vector3 delta         = lowSaddle - trailer->mBodyMatrixInv.TransformPoint(topSaddle);
                trailerPose                 = Matrix::Translation(delta.x, delta.y, delta.z) * truckPose;
            }
        }

        if (IsJumpPoseBlocked(truckPose, trailerPose, trailer)) {
            continue;
        }
        ctx.mRoom = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(ctx.mResolvedRoom), &ctx.mPose.pos, &truckPose.pos);
        if (!IsJumpPoseGrounded(ctx, truckPose)) {
            continue;
        }
        mAttachedVehicle->PlaceAtPose(ctx.mRoom, &truckPose, 0);
        PublishCameraRoom(mGameInstance, ctx.mRoom, &truckPose);
        return 1;
    }
    return 0;
}

int32 Viewer::IsJumpPoseBlocked(const Matrix& truckPose, const Matrix& trailerPose, Vehicle* trailer) {
    ListItem* link = gMovingBoxRegistry;
    while (link != nullptr) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        MovingItem* const self = mAttachedVehicle;

        if (item != self) {
            MovingItem* const trailerItem = trailer;
            if (item != trailerItem) {
                const Vector3 toItem = item->mBoxPosMatrix.pos - truckPose.pos;
                if (((double)self->mBoxRadius + item->mBoxRadius) * 1.5 > toItem.Length()) {
                    float depth      = 0.0f;
                    const Matrix inv = truckPose.GetInverse();
                    if (MovingBox::OverlapWithItem(self, &truckPose, &inv, item, &depth)) {
                        return 1;
                    }
                }
                if (trailer != nullptr) {
                    const Vector3 toTrailer = item->mBoxPosMatrix.pos - trailerPose.pos;
                    if (((double)trailerItem->mBoxRadius + item->mBoxRadius) * 1.5 > toTrailer.Length()) {
                        float depth      = 0.0f;
                        const Matrix inv = trailerPose.GetInverse();
                        if (MovingBox::OverlapWithItem(trailerItem, &trailerPose, &inv, item, &depth)) {
                            return 1;
                        }
                    }
                }
            }
        }
        link = node->mNext;
    }
    return 0;
}

// Отрезки вниз от центра (+2/-3) и от каждой точки бокса (+-10).
int32 Viewer::IsJumpPoseGrounded(JumpContext& ctx, const Matrix& truckPose) {
    MovingItem* const self     = mAttachedVehicle;
    BlockContainer* const room = static_cast<BlockContainer*>(ctx.mRoom);

    ColPoint q;
    const Vector3 from          = gWorldUp * 2.0f + truckPose.pos;
    const Vector3 to            = truckPose.pos - gWorldUp * 3.0f;
    BlockRoom* const centerRoom = ResolveRoomForBoxSegment(room, &truckPose.pos, &from);
    if ((QueryOwnedSegmentOnBlock(self, centerRoom, &from, &to, &q) & kColHit) == 0 || MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(q.mHitOwner)) != nullptr) {
        return 0;
    }

    Vector3 boxPoints[20];
    Vector3 worldPoints[20];
    int32 idx = 0;
    if (!mAttachedVehicle->NextBoxPointColPoint_(&boxPoints[0])) {
        return 1;
    }
    Vector3* next = nullptr;
    do {
        if (idx != -1) {
            worldPoints[idx]     = truckPose.TransformPoint(boxPoints[idx]);
            const Vector3 lifted = gWorldUp * 10.0f + worldPoints[idx];
            BlockBase* block     = ResolveRoomForBoxSegment(room, &truckPose.pos, &lifted);
            if (block == nullptr) {
                block = room;
            }
            const Vector3 bottom = worldPoints[idx] - gWorldUp * 10.0f;
            const Vector3 top    = worldPoints[idx] + gWorldUp * 10.0f;
            if ((QueryOwnedSegmentOnBlock(self, block, &top, &bottom, &q) & kColHit) != 0 && MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(q.mHitOwner)) == nullptr) {
                ++idx;
            } else {
                idx = -1;
            }
        }
        // При idx == -1 точкой следующей пробы служит pos исходной позы.
        next = idx != -1 ? &boxPoints[idx] : &ctx.mBasePose.pos;
    } while (mAttachedVehicle->NextBoxPointColPoint_(next));
    return idx != -1 ? 1 : 0;
}

// 0x533050
int32 Viewer::DropVehicleInPlace(Vehicle* veh, TheGame* game) {
    float px, py, pz, rx, ry, rz;
    veh->GetTaskPosMatrix().GetPosAndRot(&px, &py, &pz, &rx, &ry, &rz);

    const Matrix pose = veh->GetTaskPosMatrix();
    Vector3 pos       = pose.pos;
    Vector3 hitPoint {};
    Vector3 hitNormal {};
    BlockContainer* const room = static_cast<BlockContainer*>(veh->GetTaskBlock());

    // Отрезки +-(10^k + 1) вдоль вертикали, k = 0..3.
    int32 step = 0;
    for (; step < 4; ++step) {
        const Vector3 reach  = gWorldUp * (float)(std::pow(10.0, (double)step) + 1.0);
        const Vector3 top    = pos + reach;
        const Vector3 bottom = pos - reach;
        if (ProbeSceneSegmentHit(room, &top, &bottom, &hitPoint, &hitNormal) & kColHit) {
            pos = hitPoint + gWorldUp * 1.5f;
            break;
        }
    }
    if (step == 4) {
        return 0;
    }

    Matrix placed           = Matrix::FromPosAndRot(pos.x, pos.y, pos.z, rx, 0.0, 0.0);
    BlockRoom* const target = ResolveRoomForBoxSegment(room, &pose.pos, &pos);
    veh->PlaceAtPose(target, &placed, 0);
    PublishCameraRoom(game, target, &placed);
    return 1;
}
