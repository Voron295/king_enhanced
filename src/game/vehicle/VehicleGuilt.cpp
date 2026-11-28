#include "game/vehicle/VehicleGuilt.h"

#include "core/GameClock.h"
#include "core/GameHeap.h"
#include "game/ai/AiNameIndex.h" // GetRoomIdByName
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/economy/AiTown.h"
#include "game/economy/DeliveryOrder.h"
#include "game/effects/AEffects.h" // gEffectsFrozen
#include "game/items/MovingBox.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/road/RouteTrace.h" // NormalizeRouteHopDirections
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/carv/Car_V.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"

#include <cfloat>
#include <cmath>
#include <cstdio>

// Хвост тика машины игрока, две независимые половины:
//  1. Вина (только для машины, к которой привязана камера): по записи инцидента
//     машины начисляется штраф либо "мафиозный" счёт в PlayerGuilt записи игрока и
//     пересчитывается состояние преследования Vehicle::mWantedState.
//  2. Место (флаг 1): поза машины переводится в дорожную сеть и уходит в
//     setPlayerPosition_mat / setPlayerPositionByRoomAndMatrix

// 0x4CFE50 - есть ли рядом с точкой свидетель: обход соседей машины камеры,
// 1, если у соседа в радиусе 200 есть вертолёт (Vehicle::mCopter) либо владелец с
// PlayerData::mRole == 5. Сосед рассматривается при !(dist > 200), в том числе при
// NaN. Голова списка берётся у машины камеры: без привязанной машины - падение
int32 IsPoliceWitnessNear(float x, float y, float z) {
    ListItem* link = *VehicleToLink(gViewerInstance->mAttachedVehicle)->mHeadPtr;
    Vehicle* veh   = VehicleFromLink(link);
    while (veh != nullptr) {
        const Matrix pose = veh->GetTask()->GetPosMatrix();
        Vector3 d;
        d.x = x - pose.pos.x;
        d.y = y - pose.pos.y;
        d.z = z - pose.pos.z;
        if (!(d.Length() > 200.0f)) {
            if (veh->mCopter != nullptr) {
                return 1;
            }
            const PlayerId owner = veh->mPlayerId;
            if (owner != gPlayersPool.end()) {
                PlayerData pd;
                GetPlayerData(owner, &pd);
                if (pd.mRole == kRolePolice) {
                    return 1;
                }
            }
        }
        link = VehicleToLink(veh)->mNext;
        if (link == nullptr) {
            break;
        }
        veh = VehicleFromLink(link);
    }
    return 0;
}

void RetracePlayerToNode(PlayerId player, int32 nodeId) {
    AI_Player& ai = *player;
    {
        double cost                  = 0.0;
        const std::vector<Hop> route = TraceRouteBetweenPositions(kRouteModeRestricted, ai.mPosition, PositionId(nodeId), &cost);
        ai.SetHops(&route);
    }
    const dVector3 coords = GetCoordinatesByPosIdD(ai.mPosition);
    SetPlayerPositionFree(player, &coords);
}

// 0x54EF90 - снимок записи инцидента машины
MovingBox* Vehicle::GetIncident(int32* outKind, float* outScale) {
    if (mIncidentKind == 0) {
        *outKind  = 0;
        *outScale = 0.0f;
        return nullptr;
    }
    *outKind  = mIncidentKind;
    *outScale = mIncidentScale;
    // Подобъект MovingBox виновника
    return static_cast<MovingBox*>(mIncidentObject);
}

namespace {

// 0x4CFF60 - вид нарушения (1..6) -> его бит в маске PlayerGuilt
int32 ViolationKindToBit(int32 kind) {
    switch (kind) {
        case 1:
            return GuiltCharge::kViolationWrongSide;
        case 2:
            return GuiltCharge::kViolationChangingLane;
        case 3:
            return GuiltCharge::kViolationReverseGear;
        case 4:
            return GuiltCharge::kViolationIllegalParking;
        case 5:
            return GuiltCharge::kViolationCrossingFullLine;
        case 6:
            return GuiltCharge::kViolationNegligence;
        default:
            return 0;
    }
}

// 0x420AE0 - маршрут исчерпан (бит 4 mFlags) и пуст
int32 IsRouteDoneAndEmpty(AI_Player* ai) {
    return (ai->mFlags & AI_Player::kFlagHeld) != 0 && ai->mHops.empty();
}

// 0x43F400 - поза в AI_Player: четыре строки расширяются из float в double
void StoreVrMatrix(AI_Player* ai, const Matrix* m) {
    ai->mVrRight.x = m->right.x;
    ai->mVrRight.y = m->right.y;
    ai->mVrRight.z = m->right.z;
    ai->mVrTop.x   = m->front.x;
    ai->mVrTop.y   = m->front.y;
    ai->mVrTop.z   = m->front.z;
    ai->mVrAt.x    = m->up.x;
    ai->mVrAt.y    = m->up.y;
    ai->mVrAt.z    = m->up.z;
    ai->mCabPos.x  = m->pos.x;
    ai->mCabPos.y  = m->pos.y;
    ai->mCabPos.z  = m->pos.z;
}

// Фатальный ассерт "Invalid id (RoomId)" Ai_main.cpp
void AimsInvalidRoom(int32 line, int32 room) {
    std::sprintf(gAimsIntIdScratch, "(%d)", room);
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "RoomId", gAimsIntIdScratch);
}

// Ассерт "позиция X-управляемого игрока" (code 0, severity 1), завершает игру.
void AimsXControlled(int32 line) {
    PrintAimsLog(0, 1, kAiMainFile, kAiMainId, line, "An attempt was made to set position for a player that is X-controlled", gPoolFreeListsText, gPoolFreeListsText);
}

// Позиция игрока на дорожной сети (Ai_main.cpp)

constexpr double kPi        = 3.141592653589793;
constexpr double kTwoPi     = 6.283185307179586;
constexpr double kPiOver8   = 0.39269908169872414;
constexpr double k3PiOver4  = 2.356194490192345;
constexpr double kPiOver128 = 0.02454369260617026;

// 0x43B050 - продвинуть позицию вдоль произвольного вектора hops (без записи
// игрока и без onNodePass)
PositionId AdvancePositionHop(std::vector<Hop>* hops, PositionId pos, double* offset) {
    static const char* const kName =
        "advancePosition(vector<Hop> & hops, PositionId pos, double & offset)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(15594, pos);
    }

    // Выход и на 0.0, и на NaN
    if (!(*offset < 0.0) && !(*offset > 0.0)) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return pos;
    }

    if (hops->size() == 1) {
        PositionId r;
        r.mNodeId.mId = hops->back().mNodeId;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return r;
    }

    GetCoordinatesByPosIdD(pos);

    const double savedOffset = *offset;
    pos                      = AdvancePositionOnRoad(pos, offset, 0);

    while (pos.mNodeId != -1) {
        const int32 node = pos.mNodeId;
        Hop* const begin = hops->data();
        Hop* const end   = hops->data() + hops->size();
        Hop* found       = FindHopByNodeId(begin, end, node);
        pos.mHopIndex    = (int32)(found - begin);
        if (found == end) {
            break;
        }
        if (found == begin) {
            Hop* p = found + 1;
            while (p != end && p->mNodeId != node) {
                ++p;
            }
            if (p == end) {
                p = begin;
            }
            found = p;
        }
        pos.mHopIndex = (int32)(found - begin);

        // Вперёд строго при savedOffset > 0, NaN уходит назад
        if (savedOffset > 0.0) {
            dRoad* const road = found->mRoad;
            if (!road) {
                break;
            }
            if (pos.IsRoadIdValid() && road == gRoads[pos.mRoadId]) {
                DumpHops(hops, "ilhops.txt");
                *offset = 0.0;
                StateDumpMark("\r\nCOMPL:");
                gStateDumpFile.WriteString(kName);
                return pos;
            }
            if (node == road->mStartNode->mId) {
                pos = GetRoadPosition(road->mId);
            } else if (node == road->mEndNode->mId) {
                pos = GetRoadEndPosition(road->mId);
                pos.mDirFlags |= kPositionReversed;
            } else {
                DumpHops(hops, "ilhops.txt");
                AimsIncorrectHops(15658, "Incorrect hops sequence 1");
            }
        } else {
            if (found == begin) {
                break;
            }
            Hop* const prev   = found - 1;
            pos.mHopIndex     = (int32)(prev - begin);
            dRoad* const road = prev->mRoad;
            if (!road) {
                break;
            }
            if (pos.IsRoadIdValid() && road == gRoads[pos.mRoadId]) {
                DumpHops(hops, "ilhops.txt");
                *offset = 0.0;
                StateDumpMark("\r\nCOMPL:");
                gStateDumpFile.WriteString(kName);
                return pos;
            }
            if (node == road->mStartNode->mId) {
                pos = GetRoadPosition(road->mId);
                pos.mDirFlags |= kPositionReversed;
            } else if (node == road->mEndNode->mId) {
                pos = GetRoadEndPosition(road->mId);
            } else {
                DumpHops(hops, "ilhops.txt");
                AimsIncorrectHops(15701, "Incorrect hops sequence 4");
            }
        }

        pos = AdvancePositionOnRoad(pos, offset, 0);
    }

    if (!pos.IsValid()) {
        AimsInvalidId(15708, pos);
    }
    AssertPositionRanges(pos, 15708);
    if (pos.mHopIndex == -1) {
        pos.mHopIndex = FindPositionInHops(hops, pos);
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}

// 0x428C30 - навигатор главного игрока: маршрут от field_328 в field_280, угол
// на точку маршрута впереди и код дорожного знака HUD в field_28C (0 - нет,
// 1 - прямо, 2 - разворот, 3/4 - по знаку угла)
void UpdateNavigator(PlayerId player) {
    static const char* const kName = "updateNavigator(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* const ai = &*player;
    const bool noSign   = (GetAiPlayerVehData(ai) == nullptr && ai->mHops.empty()) || (ai->mFlags & AI_Player::kFlagInService) == 0 || ai->mActivity == AI_Player::kActivityRacing;
    if (noSign) {
        ai->mNavSign = AI_Player::kNavSignNone;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    PositionId pos = ai->mNavPosition;
    // Дальше идём при !(dist > 100.0), NaN тоже идёт дальше
    if (Distance(GetCoordinatesByPosIdD(ai->mNavPosition), ai->mCabPos) > 100.0) {
        ai->mNavSign = AI_Player::kNavSignNone;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    if (ai->mHops.empty()) {
        const DeliveryOrder* const order = GetAiPlayerVehData(ai);
        if (static_cast<size_t>(order->mDestTownId) >= gTowns.size()) {
            ai->mNavSign = AI_Player::kNavSignNone;
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return;
        }
        const PositionId dest(gTowns[static_cast<size_t>(order->mDestTownId)]->mUnloadNodeId);
        double cost   = 0.0;
        ai->mNavRoute = TraceRouteBetweenPositions(kRouteModeRestricted, pos, dest, &cost);
        NormalizeRouteHopDirections(&ai->mNavRoute);
    } else {
        ai->mNavRoute = ai->mHops;
    }

    if (ai->mNavRoute.empty()) {
        ai->mNavSign = AI_Player::kNavSignNone;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    if ((ai->mNavRoute[0].mFlags & 1) != 0) {
        pos.mDirFlags |= kPositionReversed;
    } else {
        pos.mDirFlags &= ~kPositionReversed;
    }

    // Курс машины - строка front VR-матрицы, спроецированная на плоскость
    dVector3 heading        = ai->mVrTop;
    heading.z               = 0.0;
    const double invHeading = 1.0 / heading.Length();
    heading.x               = invHeading * heading.x;
    heading.y               = heading.y * invHeading;

    double angle;
    int32 step = 0;
    for (;;) {
        double dist           = (step != 0) ? 10.0 : 20.0;
        pos                   = AdvancePositionHop(&ai->mNavRoute, pos, &dist);
        const dVector3 target = GetCoordinatesByPosIdD(pos);
        dVector3 dir;
        dir.x                = target.x - ai->mCabPos.x;
        dir.y                = target.y - ai->mCabPos.y;
        dir.z                = 0.0;
        const double invDir  = 1.0 / dir.Length();
        dir.x                = invDir * dir.x;
        dir.y                = dir.y * invDir;
        const dVector3 cross = DVec3Cross(&dir, &heading);
        // Скалярное произведение единичных векторов может выйти за 1.0 на ULP:
        // acos даёт NaN, и второй цикл развёртки угла ниже не завершается
        angle = std::acos((dir.z * heading.z + dir.y * heading.y) + dir.x * heading.x);
        // Знак меняется при cross.z < 0 и при NaN
        if (!(cross.z >= 0.0)) {
            angle = -angle;
        }
        // Выход при |angle| > pi/8
        if (std::fabs(angle) > kPiOver8) {
            break;
        }
        ++step;
        if (step >= 14) {
            break;
        }
    }

    // Развёртка к прошлому углу: первый цикл на NaN не входит, второй на NaN не выходит
    while (angle - kPi > ai->mNavAngle) {
        angle -= kTwoPi;
    }
    while (!(angle + kPi >= ai->mNavAngle)) {
        angle += kTwoPi;
    }
    ai->mNavAngle = angle;

    const double filtered = ai->mNavAngleFilter.Step(angle);
    // Ограничение скорости поворота стрелки: +-pi/128 от выхода фильтра
    if (filtered - kPiOver128 > ai->mNavAngleLimited) {
        ai->mNavAngleLimited = filtered - kPiOver128;
    }
    if (!(filtered + kPiOver128 >= ai->mNavAngleLimited)) {
        ai->mNavAngleLimited = filtered + kPiOver128;
    }

    double v = ai->mNavAngleLimited;
    while (v > kPi) {
        v -= kTwoPi;
    }
    while (!(v >= -kPi)) {
        v += kTwoPi;
    }

    const double absV = std::fabs(v);
    if (absV > k3PiOver4) {
        ai->mNavSign = AI_Player::kNavSignUTurn;
    } else if (!(absV > kPiOver8)) {
        ai->mNavSign = AI_Player::kNavSignStraight;
    } else if (!(v >= 0.0)) {
        ai->mNavSign = AI_Player::kNavSignTurnNeg;
    } else {
        ai->mNavSign = AI_Player::kNavSignTurnPos;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x43EE00 - если кабина ушла от позиции на сети (далеко либо заметно выше
// дороги), а проекция в комнату подтверждает уход - перетрассировать маршрут до
// его последнего узла
void SeeIfMustBeRetraced(RoomId room, PlayerId player) {
    static const char* const kName = "seeIfMustBeRetraced(RoomId room, PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* const ai = &*player;
    if (ai->mRole != kRoleHuman && !ai->mHops.empty() && (ai->mFlags & AI_Player::kFlagVrDriven) != 0) {
        const dVector3 cab = ai->mCabPos;
        uint8 retrace      = 0;

        const dVector3 onRoad = GetCoordinatesByPosIdD(ai->mPosition);
        dVector3 d;
        d.x               = onRoad.x - cab.x;
        d.y               = onRoad.y - cab.y;
        d.z               = onRoad.z - cab.z;
        const double dx2  = d.x * d.x;
        const double dist = d.Length();
        if (dist > 50.0) {
            retrace = 1;
        }

        bool check = true;
        // При !(dist > 3.0) (и NaN) высота не проверяется; NaN высоты - уход
        if (dist > 3.0 && !(std::sqrt(d.y * d.y + dx2) >= d.z)) {
            retrace = 1;
        } else if (retrace == 0) {
            check = false;
        }

        if (check) {
            const PositionId inRoom = GetPositionIdInRoom(room, &cab);
            // NaN в mT считается равным 0.0
            const bool empty = inRoom.mRoadId == -1 && inRoom.mNodeId == -1 && !(inRoom.mT < 0.0 || inRoom.mT > 0.0) && inRoom.mVectorId == 0 && inRoom.mSegmentId == 0 && inRoom.mDirFlags == 0;
            if (!empty) {
                const dVector3 roomPoint = GetCoordinatesByPosIdD(inRoom);
                dVector3 e;
                e.x                   = roomPoint.x - cab.x;
                e.y                   = roomPoint.y - cab.y;
                e.z                   = roomPoint.z - cab.z;
                const double roomDist = e.Length();
                // NaN считается "меньше"
                if (roomDist >= 3.0 && (roomDist >= 50.0 || e.z >= 4.0) && retrace != 0) {
                    RetracePlayerToNode(player, ai->mHops.back().mNodeId);
                }
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x437160 - проекция точки на сегменты комнаты; сегменты с флагом 0x20 пропускаются
PositionId GetPositionIdInRoomV(RoomId room, const dVector3* v) {
    static const char* const kName = "getPositionIdV(RoomId room, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (room < 0 || (uint32)room >= (uint32)RoomCount()) {
        AimsInvalidRoom(14831, room);
    }

    double ioMinDist = DBL_MAX;
    double outT      = 0.0;
    int outVectorId  = 0;
    uint32 bestSeg   = 0;

    dRoom* const r = GetRoom(room);
    if (r->mSegments.empty()) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return PositionId();
    }

    for (uint32 s = 0; s < (uint32)r->mSegments.size(); ++s) {
        dRoadSegmentBase* const seg = r->mSegments[s];
        if ((seg->mFlags & dRoadSegmentBase::kFlagHidden) == 0 && seg->FindNearest(v, &ioMinDist, &outT, &outVectorId)) {
            bestSeg = s;
        }
    }

    dRoadSegmentBase* const seg = GetRoom(room)->mSegments[bestSeg];
    PositionId p;
    p.mT          = outT;
    p.mNodeId.mId = -1;
    p.mHopIndex   = -1;
    p.mRoadId     = seg->mRoadIdx;
    p.mVectorId   = outVectorId;
    p.mSegmentId  = seg->mSegIdx;
    p.mDirFlags   = 0;
    if (!p.IsValid()) {
        AimsInvalidId(14844, p);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return p;
}

// 0x43E740 - вторая позиция игрока field_328 (опора навигатора): при пустом
// маршруте и непустой комнате - проекция точки в комнату, иначе копия mPosition
void SetPlayerPositionV(RoomId room, PlayerId player, const dVector3* v) {
    static const char* const kName =
        "setPlayerPositionV(RoomId room, PlayerId player, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* const ai = &*player;
    if (!ai->mHops.empty() || room == RoomId() || GetRoom(room)->mSegments.empty()) {
        ai->mNavPosition = ai->mPosition;
    } else {
        ai->mNavPosition = GetPositionIdInRoomV(room, v);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x43F0E0
void SetPlayerPositionByMatrix(PlayerId player, const Matrix* pose) {
    static const char* const kName = "setPlayerPosition(PlayerId player, vrMatrix const & m)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(16496);
    }
    AI_Player* const ai = &*player;
    if ((ai->mFlags & AI_Player::kFlagVrDriven) == 0) {
        AimsXControlled(16524);
    } else if (IsRouteDoneAndEmpty(ai)) {
        StoreVrMatrix(ai, pose);
    } else {
        dVector3 pos;
        pos.x = pose->pos.x;
        pos.y = pose->pos.y;
        pos.z = pose->pos.z;
        SetPlayerPosition(player, &pos, 1);
        StoreVrMatrix(ai, pose);
        if (ai->mRole == kRoleHuman) {
            UpdateNavigator(player);
        } else if (ai->mRole == kRoleDealer) {
            putDealerOnParkingPoint(ai);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x43F4B0
void SetPlayerPositionByRoomAndMatrix(RoomId roomId, PlayerId player, const Matrix* pose) {
    static const char* const kName =
        "setPlayerPosition(RoomId room, PlayerId player, vrMatrix const & m)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(16531);
    }
    AI_Player* const ai = &*player;
    if ((ai->mFlags & AI_Player::kFlagVrDriven) == 0) {
        AimsXControlled(16558);
    } else if (IsRouteDoneAndEmpty(ai)) {
        StoreVrMatrix(ai, pose);
    } else {
        dVector3 pos;
        pos.x = pose->pos.x;
        pos.y = pose->pos.y;
        pos.z = pose->pos.z;
        SetPlayerPositionByRoom(roomId, player, &pos, 1);
        StoreVrMatrix(ai, pose);
        SeeIfMustBeRetraced(roomId, player);
        if (ai->mRole == kRoleHuman) {
            // pos позы через полный TransformPoint с округлением во float
            const Vector3 origin = pose->TransformPoint(Vector3());
            dVector3 at;
            at.x = origin.x;
            at.y = origin.y;
            at.z = origin.z;
            SetPlayerPositionV(roomId, player, &at);
            UpdateNavigator(player);
        } else if (ai->mRole == kRoleDealer) {
            putDealerOnParkingPoint(ai);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Половина 1: начисление вины. Ветка с !(a > X) пишется именно так: NaN идёт по
// ней, и записать её как a <= X нельзя. return - переход к разбору состояний
void AccrueGuilt(Vehicle* veh, Car_V* car, PlayerId player) {
    int32 kind                = 0;
    float scale               = 0.0f;
    MovingBox* const incident = veh->GetIncident(&kind, &scale);

    // mBoxKind == 2 - виновник машина
    Vehicle* other = nullptr;
    if (incident != nullptr && incident->mBoxKind == MovingBox::kBoxKindVehicle) {
        other = static_cast<Vehicle*>(incident);
    }

    // Вида нарушения нет - сразу к разбору состояний
    if (kind == 0) {
        return;
    }

    if (other != nullptr) {
        // Виновник - машина
        const double amount = other->GetTotalWear() * 5000.0 + 1000.0;

        const PlayerId otherPlayer = other->mPlayerId;
        bool handled               = false;
        if (otherPlayer != gPlayersPool.end()) {
            // Снимок не зануляется: читается только mRole, его GetPlayerData пишет всегда
            PlayerData pd;
            GetPlayerData(otherPlayer, &pd);
            if (pd.mRole == kRoleMafia) {
                if (amount > 1.0) {
                    // Удвоение до сложения с полем
                    player->mGuilt.mMafiaDebt.mAmount = (amount + amount) + player->mGuilt.mMafiaDebt.mAmount;
                    player->mGuilt.mMafiaDebt.mViolationMask |= ViolationKindToBit(kind);
                    car->mGuiltTimestamp = GameTimeMs();
                }
                handled = true;
            } else if (pd.mRole == kRolePolice) {
                if (amount > 1.0) {
                    player->mGuilt.mPoliceCharge.mAmount = (amount + amount) + player->mGuilt.mPoliceCharge.mAmount;
                    player->mGuilt.mPoliceCharge.mViolationMask |= ViolationKindToBit(kind);
                    car->mGuiltTimestamp = GameTimeMs();
                }
                handled = true;
            }
        }

        if (!handled) {
            // Свидетеля нет в самой машине - ищем его рядом
            const Matrix pose = veh->GetTask()->GetPosMatrix();
            if (IsPoliceWitnessNear(pose.pos.x, pose.pos.y, pose.pos.z) != 0 && amount > 1.0) {
                player->mGuilt.mPoliceCharge.mAmount = amount + player->mGuilt.mPoliceCharge.mAmount;
                player->mGuilt.mPoliceCharge.mViolationMask |= ViolationKindToBit(kind);
                car->mGuiltTimestamp = GameTimeMs();
            }
        }
    } else if (incident != nullptr) {
        // Виновник - предмет
        const Matrix pose = veh->GetTask()->GetPosMatrix();
        if (IsPoliceWitnessNear(pose.pos.x, pose.pos.y, pose.pos.z) == 0) {
            return;
        }

        // mVrIndex предмета: 231xxx - контейнер презента, 201xxx/202xxx - прочая
        // собственность с фиксированной ценой. Деление знаковое
        const int32 vrIndex = incident->mVrIndex;
        const int32 vrClass = vrIndex / 1000;

        double amount;
        if (vrClass == 231) {
            PresentId it = gPresents.begin();
            if (it == gPresents.end()) {
                return;
            }
            for (;;) {
                const int32 presentFlags = PresentIdGetFlags(it);
                if ((presentFlags & Present::kCargo) != 0 && (presentFlags & Present::kSemitrailer) == 0 && (*it)->mVrId == vrIndex) {
                    break;
                }
                if (it != gPresents.end()) {
                    ++it;
                }
                if (it == gPresents.end()) {
                    return;
                }
            }
            // Недостижимо: цикл выходит только на не-end
            if (it == gPresents.end()) {
                return;
            }

            PresentData data;
            PlayerId currentPlayer = GetCurrentPlayerId();
            GetPresentData(currentPlayer, it, &data);
            // Без округлений во float
            amount = (double)scale * data.mOrder.mMoney * 0.1;
        } else if (vrClass == 201 || vrClass == 202) {
            amount = (double)scale * 300.0;
        } else {
            return;
        }

        // Значение складывается с полем без промежуточного округления
        if (amount > 1.0) {
            player->mGuilt.mPoliceCharge.mAmount = amount + player->mGuilt.mPoliceCharge.mAmount;
            player->mGuilt.mPoliceCharge.mViolationMask |= ViolationKindToBit(kind);
        }
        // В этой ветке Car_V::mGuiltTimestamp не обновляется, в отличие от веток
        // "виновник - машина"
    }
}

// Половина 1 целиком: гейты, начисление и разбор состояний
void UpdateGuilt(Vehicle* veh, uint32* flags) {
    gEffectsFrozen = 0;

    // mCarData не проверяется на null
    Car_V* const car      = static_cast<Car_V*>(veh->mCarData);
    const PlayerId player = veh->mPlayerId;
    if (player == gPlayersPool.end()) {
        return;
    }
    if ((*flags & AI_Player::kFlagRacing) != 0) {
        return;
    }

    AccrueGuilt(veh, car, player);

    // Остывание счётчиков вины через три минуты
    if (GameTimeMs() > car->mGuiltTimestamp + 180000.0) {
        player->mGuilt.mPoliceCharge.mAmount        = 0.0;
        player->mGuilt.mPoliceCharge.mViolationMask = 0;
        player->mGuilt.mMafiaDebt.mAmount           = 0.0;
        player->mGuilt.mMafiaDebt.mViolationMask    = 0;
    }

    // Автомат состояния преследования (Vehicle::mWantedState). Диапазоны: 0 - тихо,
    // 1..19 - полицейская ветка (счёт mPoliceCharge), 21..29 - мафиозная (mMafiaDebt)
    const int32 state = veh->mWantedState;
    if (state < 30) {
        if (player->mGuilt.mPoliceCharge.mAmount > 100.0) {
            if (state == Vehicle::kWantedNone || state >= 20) {
                veh->mWantedState = Vehicle::kWantedPoliceAlert;
            } else if (state > 10) {
                if (player->mGuilt.mPoliceCharge.mAmount > 1000.0) {
                    veh->mWantedState = state - 10;
                }
            }
        } else if (state < 20) {
            if (!(player->mGuilt.mPoliceCharge.mAmount > 0.0) && player->mGuilt.mHasContraband == 0 && !(player->mGuilt.mSpeedingFine > 0.0) && !(player->mGuilt.mRedLightFine > 0.0) && !(player->mGuilt.mBriberyFine > 0.0) && player->mGuilt.mIsTractorStolen == 0) {
                veh->mWantedState = Vehicle::kWantedNone;
            }
        }
    }

    if (player->mGuilt.mPoliceCharge.mAmount > 0.0 || player->mGuilt.mHasContraband != 0 || player->mGuilt.mSpeedingFine > 0.0 || player->mGuilt.mRedLightFine > 0.0 || player->mGuilt.mBriberyFine > 0.0 || player->mGuilt.mIsTractorStolen != 0) {
        const int32 s2 = veh->mWantedState;
        if (s2 < 30) {
            if (s2 == Vehicle::kWantedNone || s2 >= 20) {
                veh->mWantedState = 1;
            } else if (s2 > 10) {
                veh->mWantedState = s2 - 10;
            }
        }
    }

    const int32 s3 = veh->mWantedState;
    if (player->mGuilt.mMafiaDebt.mAmount > 100.0) {
        if (s3 == Vehicle::kWantedNone) {
            veh->mWantedState = Vehicle::kWantedMafia;
        }
    } else if (s3 >= 20 && s3 < 30) {
        if (!(player->mGuilt.mMafiaDebt.mAmount > 0.0) && player->mGuilt.mHasMafiaCargo == 0) {
            veh->mWantedState = Vehicle::kWantedNone;
        }
    }

    if ((player->mGuilt.mMafiaDebt.mAmount > 0.0 || player->mGuilt.mHasMafiaCargo != 0) && veh->mWantedState == Vehicle::kWantedNone) {
        veh->mWantedState = Vehicle::kWantedMafia;
    }
}

} // namespace

void VehicleUpdateGuiltAndPosition(Vehicle* veh, uint32* flags) {
    // Вина считается только у машины, к которой привязана камера; gViewerInstance
    // не проверяется на null
    if (veh == gViewerInstance->mAttachedVehicle) {
        UpdateGuilt(veh, flags);
    }

    // Перенос позы машины в дорожную сеть
    if ((*flags & AI_Player::kFlagVrDriven) == 0) {
        return;
    }
    const PlayerId player = veh->mPlayerId;
    if (player == gPlayersPool.end()) {
        return;
    }

    const Matrix pose = veh->GetTask()->GetPosMatrix();
    // out = Translation(mSupportPoint) * pose
    const Matrix out = Matrix::Translation(veh->mSupportPoint.x, veh->mSupportPoint.y, veh->mSupportPoint.z) * pose;

    // Имя блока своей задачи ищется в дереве мира заново
    BlockBase* const named =
        BlockContainer::FindBlockByName(nullptr, veh->GetTask()->GetBlock()->mName);

    const Matrix poseB    = veh->GetTask()->GetPosMatrix();
    BlockRoom* const room = ResolveRoomForBoxSegment(
        static_cast<BlockContainer*>(named), &poseB.pos, &out.pos);

    const RoomId roomId = GetRoomIdByName(room->mName);
    if (roomId == RoomId()) {
        // Глобал перечитывается
        if (gViewerInstance->mAttachedVehicle != veh) {
            SetPlayerPositionByMatrix(player, &out);
        }
        return;
    }
    SetPlayerPositionByRoomAndMatrix(roomId, player, &out);
}

namespace {

// Впереди в пределах полосы стоит сосед, который движется от нас.
bool HasNeighbourAhead(Vehicle* veh) {
    MovingBox* const box = veh->GetTask();
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const item = box->mNeighbours[i];
        if (!item) {
            return false;
        }
        Vehicle* const neighbour = VehicleFromContactItem(item);
        const Vector3 pos        = item->GetPosMatrix().pos;
        const Vector3 toSelf     = box->mPosMatrixA.pos - pos;
        // NaN-дистанция проходит
        if (neighbour == veh || box->mNeighbourDistSq[i] >= 1000.0f) {
            continue;
        }
        const Vector3 local = box->mPrevPosMatrixInv.TransformPoint(pos);
        if (!(std::fabs(local.x) >= local.y) && toSelf.Dot(item->mPrevVelocity) > 0.0f) {
            return true;
        }
    }
    return false;
}

// Вид нарушения по положению на дороге: 1 - встречная полоса, 2 - поперёк
// полосы, 3 - задним ходом, 4 - медленно и не по полосе либо никого впереди,
// 5 - выезд за край, 0 - без нарушения.
int32 ClassifyCollisionOnRoad(Vehicle* veh, Vehicle* otherVeh, const Matrix& otherPrevPose, const Vector3& heading) {
    MovingBox* const box = veh->GetTask();
    BlockBase* room      = nullptr;
    PositionId pos;
    PositionId otherPos;
    FindRoadRoomBlock(box->mPrevBlock->mName, &box->mPrevPosMatrix.pos, &room, &pos, 0);
    if (!room) {
        return 0;
    }
    FindRoadRoomBlock(otherVeh->GetTask()->mPrevBlock->mName, &otherPrevPose.pos, &room, &otherPos, 0);
    if (!room) {
        return 0;
    }
    pos      = GetRightDirection(pos);
    otherPos = GetRightDirection(otherPos);
    LocalRoadParameters rp;
    LocalRoadParameters otherRp;
    GetRoadParameters(pos, &rp);
    GetRoadParameters(otherPos, &otherRp);
    const float halfWidth   = static_cast<float>(rp.mRoadWidth * 0.5);
    const bool multiLane    = rp.mTrafficClass > 1;
    const Vector3 roadPoint = GetCoordinatesByPosId(pos);
    const Vector3 roadDir   = GetRoadTangent(pos).Normalized();
    Vector3 side            = roadDir.Cross(gWorldUp).Normalized();
    const Vector3 toRoad    = roadPoint - box->mPrevPosMatrix.pos;
    // Результаты по второй машине не читаются, вызовы пишут state-dump.
    GetCoordinatesByPosId(otherPos);
    GetRoadTangent(otherPos);
    // NaN разворачивает
    if (!(roadDir.Dot(heading) >= 0.0f)) {
        side = -side;
    }
    const int32 oneWay = IsOneWayRoad(pos);
    Vector3 laneDir    = roadDir;
    if (!(toRoad.Cross(gWorldUp).Dot(roadDir) >= 0.0f)) {
        laneDir = -roadDir;
    }

    // Проекции точек бокса на нормаль полосы. После раннего выхода курсор обхода
    // остаётся посередине
    const float limit = halfWidth + gTrafficLaneMargin;
    float minOffset   = limit + 1.0f;
    float maxOffset   = -minOffset;
    Vector3 corner    = gZeroVector;
    bool inLane       = false;
    int32 more;
    do {
        more = box->NextBoxPointRayCorner_(&corner);
        if (inLane) {
            break;
        }
        if (!more) {
            corner = gZeroVector;
        }
        const Vector3 p    = box->mPrevPosMatrix.TransformPoint(corner);
        const float offset = (roadPoint.y - p.y) * side.y + (roadPoint.x - p.x) * side.x;
        if (!(offset >= minOffset)) {
            minOffset = offset;
        }
        if (offset > maxOffset) {
            maxOffset = offset;
        }
        // NaN с верхней стороны проходит
        const float upper = oneWay ? gTrafficLaneMargin : limit;
        if (offset > -limit && !(offset >= upper)) {
            inLane = true;
        }
    } while (more);

    const dRoad* const road      = gRoads[pos.mRoadId];
    const dRoad* const otherRoad = gRoads[otherPos.mRoadId];
    // Сравниваются только младшие 16 бит id узлов
    const int16 start      = static_cast<int16>(road->mStartNode->mId);
    const int16 end        = static_cast<int16>(road->mEndNode->mId);
    const int16 otherStart = static_cast<int16>(otherRoad->mStartNode->mId);
    const int16 otherEnd   = static_cast<int16>(otherRoad->mEndNode->mId);
    bool sameRoad          = (start == otherStart && end == otherEnd) || (start == otherEnd && end == otherStart);
    if ((rp.mFlags & (dRoadSegmentBase::kFlagHighway | dRoadSegmentBase::kFlagHidden)) || (otherRp.mFlags & (dRoadSegmentBase::kFlagHighway | dRoadSegmentBase::kFlagHidden))) {
        sameRoad = false;
    }
    if (!inLane || !sameRoad) {
        return 0;
    }

    const float speed      = static_cast<float>(box->mPrevVelocity.Length());
    const float toRoadDist = static_cast<float>(toRoad.Length());
    Vector3 moveDir        = heading;
    if (speed > 0.0f) {
        moveDir = box->mPrevVelocity / speed;
    }
    const float along = laneDir.Dot(heading);
    // NaN - разворот
    const bool forward       = along > 0.0f;
    const bool aligned       = along > 0.8;
    const bool movingAligned = moveDir.Dot(laneDir) > 0.8;
    const bool reversing     = !(moveDir.Dot(heading) >= -0.8);
    if (speed > 1.0f) {
        if (!forward && toRoadDist > 1.5 && !multiLane) {
            return 1;
        }
        if (reversing) {
            return 3;
        }
        if (!aligned || !movingAligned) {
            return 2;
        }
        if (!multiLane && maxOffset > 0.3 && !(minOffset >= 0.0f)) {
            return 5;
        }
        return 0;
    }
    if (!forward || !aligned) {
        return 4;
    }
    if (static_cast<int32>((halfWidth - toRoadDist) / gTrafficLaneWidth) + 1 <= 1) {
        return 0;
    }
    return HasNeighbourAhead(veh) ? 0 : 4;
}

} // namespace

MovingBox* Vehicle::ClassifyCollision() {
    MovingBox* const box = GetTask();
    const double now     = gViewProvider->mTimePassed;
    mIncidentKind        = 0;
    // NaN сбрасывает
    if (mIncidentSuppressed || !(mIncidentCooldown >= now - mIncidentTime)) {
        mLastIncidentKind = 0;
        mIncidentScale    = 0.0f;
        mIncidentObject   = nullptr;
    }
    if (!box->mIsViewerAttached || !box->mHadContact || gMenuControls->GetRecordPlayState() > kRecordOn || box->mIsGuest) {
        return nullptr;
    }
    MovingItem* const other = MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(box->mLastContact.mHitOwner));
    if (!other) {
        return nullptr;
    }
    // NaN пропускает
    if (mIncidentSuppressed && mIncidentCooldown > now - mIncidentTime) {
        return nullptr;
    }
    mIncidentSuppressed = 0;
    mIncidentCooldown   = 10.0f;

    const Vector3 heading           = box->mPrevPosMatrix.TransformDir(gWorldFront);
    const Vector3 otherPrevVelocity = other->mPrevVelocity;
    const float otherSpeed          = static_cast<float>(otherPrevVelocity.Length());
    const Matrix otherPrevPose      = other->GetPrevPosMatrix();
    const double impact             = (other->mVelocity - otherPrevVelocity).Length();
    // NaN выходит
    if (impact > 100.0f || !(impact >= 2.0f)) {
        return nullptr;
    }
    const Vector3& prevVelocity = box->mPrevVelocity;
    // Своя скорость была больше, чем у второго
    const bool faster = (otherPrevVelocity + prevVelocity).Dot(prevVelocity - otherPrevVelocity) > 0.0f;

    Vehicle* const otherVeh = FindVehicleByTask(static_cast<MovingBox*>(box->mLastContact.mHitOwner));
    int32 kind              = otherVeh ? ClassifyCollisionOnRoad(this, otherVeh, otherPrevPose, heading) : 0;
    // NaN-скорость и NaN-проекция дают 6
    if (kind == 0 && faster && (!(otherSpeed > 5.0f) || otherPrevVelocity.Dot(heading) >= 0.0f)) {
        kind = 6;
    }

    const double hit = (other->mVelocity - otherPrevVelocity).Length();
    // NaN - без записи
    if (!(hit >= 3.0f)) {
        return otherVeh ? otherVeh->GetTask() : nullptr;
    }
    const float scale = static_cast<float>(std::sqrt((hit - 3.0f) * other->mBoxMass * 2.5e-05));
    if (kind != 0) {
        mIncidentSuppressed = 0;
    } else {
        mIncidentSuppressed = 1;
        mIncidentCooldown   = static_cast<float>(box->mVelocity.Length() * 0.33333334f + 10.0f);
    }
    mLastIncidentKind = kind;
    mIncidentKind     = kind;
    mIncidentScale    = scale;
    mIncidentTime     = static_cast<float>(gViewProvider->mTimePassed);
    if (!otherVeh) {
        mIncidentObject = nullptr;
        return nullptr;
    }
    mIncidentObject = MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(box->mLastContact.mHitOwner));
    return otherVeh->GetTask();
}
