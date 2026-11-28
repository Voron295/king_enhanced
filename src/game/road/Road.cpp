#include "game/road/Road.h"

#include "core/GameHeap.h"
#include "core/LoadTimer.h"
#include "core/StringHelpers.h"
#include "game/ai/AiNameIndex.h"
#include "game/ai/AiWorldStart.h" // OnNodePass
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"
#include "game/config/GameCnfLoad.h" // gAiActivityCenter (пишет game.cnf)
#include "game/economy/AiTown.h"
#include "game/economy/DeliveryOrder.h"
#include "game/road/RoadGlobals.h"
#include "game/road/RoadSegmentB.h"
#include "game/road/RouteTrace.h"
#include "game/road/WayRegistry.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>

// Чтение геометрии дорожной подсистемы. Модель данных (gRoads/gNodes и
// содержимое) строит загрузчик Way::LoadAllFiles - здесь только чтение.

static int RoadCount() {
    return (int)gRoads.size();
}
static int NodeCount() {
    return (int)gNodes.size();
}

// Фатальный ассерт "Invalid id" с дампом позиции (printAimsLog severity 100
// завершает игру - в норме недостижим), формат "(%d %g %d %d %x)".
void AimsInvalidId(int line, const PositionId& pos) {
    sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "PositionId", gAimsPositionIdScratch);
}

// Фатальный ассерт "Invalid Position Id" без дампа.
static void AimsInvalidPosition(int line) {
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
}

// Фатальный ассерт (severity 100) с одним текстовым сообщением и без дампа
// позиции: "No roads defined" / "Internal error 59812" в getPositionIdFromV.
static void AimsFatalMsg(int line, const char* msg) {
    PrintAimsLog(0, 100, kAiMainFile, kAiMainId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

// Вторичная проверка диапазонов позиции: для валидного mRoadId индексы
// сегмента/точки обязаны быть в границах, иначе фатальный ассерт. mRoadId вне
// диапазона пропускает проверку.
void AssertPositionRanges(const PositionId& pos, int line) {
    if (pos.mRoadId < 0 || pos.mRoadId >= RoadCount()) {
        return;
    }
    dRoad* road = gRoads[pos.mRoadId];
    if (pos.mSegmentId < road->SegmentCount()) {
        // Число точек - виртуал (сегмент может быть класса B).
        if (pos.mVectorId < road->mSegments[pos.mSegmentId]->VectorCount()) {
            return;
        }
    }
    AimsInvalidPosition(line);
}

// Валидаторы

int PositionId::IsRoadIdValid() {
    return mRoadId >= 0 && mRoadId < RoadCount();
}

int PositionId::IsValid() {
    if (!IsRoadIdValid() && !mNodeId.IsValid()) {
        return 0;
    }
    // Нижняя граница ловит и NaN.
    if (!(mT >= -2.0E-4)) {
        return 0;
    }
    if (mT > 1.0002) {
        return 0;
    }
    if (mVectorId < 0 || mSegmentId < 0) {
        return 0;
    }
    return 1;
}

// Касательная / параметры дороги

dVector3 GetRoadTangentD(PositionId pos) {
    static const char* const kName = "_getTangent(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(0x3BF9, pos);
    }
    AssertPositionRanges(pos, 0x3BF9);

    dVector3 tangent;
    if (pos.mRoadId != -1) {
        // Касательная - виртуал (сегмент может быть класса B).
        dRoadSegmentBase* seg = gRoads[pos.mRoadId]->mSegments[pos.mSegmentId];
        tangent               = seg->GetTangentAt(pos.mT, pos.mVectorId);
    } else {
        tangent.x = 0.0;
        tangent.y = 1.0;
        tangent.z = 0.0;
    }
    if (pos.mDirFlags & kPositionReversed) {
        tangent.x = -tangent.x;
        tangent.y = -tangent.y;
        tangent.z = -tangent.z;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return tangent;
}

Vector3 GetRoadTangent(PositionId pos) {
    static const char* const kName = "getTangent(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    // Валидация повторяет PositionId::IsValid, но узел проверяется отдельным
    // dNode-валидатором и линия ассерта своя.
    bool ok = false;
    if (pos.IsRoadIdValid() || pos.mNodeId.IsValid()) {
        ok = (pos.mT >= -2.0E-4) && !(pos.mT > 1.0002) &&
             pos.mVectorId >= 0 && pos.mSegmentId >= 0;
    }
    if (!ok) {
        AimsInvalidId(0x3C0B, pos);
    }
    AssertPositionRanges(pos, 0x3C0B);

    dVector3 d = GetRoadTangentD(pos);
    Vector3 out;
    out.x = (float)d.x;
    out.y = (float)d.y;
    out.z = (float)d.z;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

int GetRoadParameters(PositionId pos, LocalRoadParameters* rp) {
    static const char* const kName =
        "getRoadParameters(PositionId pos, LocalRoadParameters & rp)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (pos.mRoadId == -1) {
        if (pos.mNodeId != -1) {
            // Узловая позиция: имена/id из dRoom/WayModule узла (пустое имя -
            // null; start вектора указывает прямо на данные строки).
            dNode* node     = gNodes[pos.mNodeId];
            WayModule* mod  = node->mModule;
            dRoom* room     = node->mRoom;
            rp->mModuleName = mod->mName.empty() ? nullptr : mod->mName.data();
            rp->mRoomName   = room->mName.empty() ? nullptr : room->mName.data();
            rp->mRoomId     = room->mId;
            rp->mModuleId   = mod->mId;
        }
    } else {
        if (!pos.IsValid()) {
            AimsInvalidId(0x3BD8, pos);
        }
        dRoadSegmentBase* seg = gRoads[pos.mRoadId]->mSegments[pos.mSegmentId];
        rp->mFlags            = seg->mFlags;

        // Ширина дороги в точке: ширины начала и конца сегмента + доля
        // арк-длины до точки. Длины - виртуалы (у класса B свои тела).
        double widthStart = seg->mWidthRange[0];
        double widthEnd   = seg->mWidthRange[1];
        double partial    = seg->PartialLength(0.0, 0, pos.mT, pos.mVectorId);
        double total      = seg->TotalLength();
        rp->mRoadWidth    = partial * (widthEnd - widthStart) / total + widthStart;

        rp->mModuleName   = seg->mRoom->mModuleName.data();
        rp->mRoomName     = seg->mRoom->mName.empty() ? nullptr
                                                      : seg->mRoom->mName.data();
        rp->mRoomId       = seg->mRoom->mId;
        rp->mModuleId     = seg->mModule->mId;
        rp->mSideMargin   = seg->mSideMargin;
        rp->mTrafficClass = seg->mTrafficClass;

        if (gRoads[pos.mRoadId]->mFlags & dRoad::kFlagDiscovered) {
            // Дорога открыта игроком - снять kFlagHidden.
            rp->mFlags &= ~dRoadSegmentBase::kFlagHidden;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}

// Ни state-dump маркеров, ни чтения имён/длин: только room->mId и mod->mId.
// Валидация совпадает с PositionId::IsValid.
int GetRoomAndModuleByPosition(PositionId pos, LocalRoadParameters* rp) {
    if (pos.mRoadId == -1) {
        if (pos.mNodeId != -1) {
            dNode* node   = gNodes[pos.mNodeId];
            rp->mRoomId   = node->mRoom->mId;
            rp->mModuleId = node->mModule->mId;
        }
    } else {
        if (!pos.IsValid()) {
            AimsInvalidId(11534, pos);
        }
        dRoadSegmentBase* seg = gRoads[pos.mRoadId]->mSegments[pos.mSegmentId];
        rp->mRoomId           = seg->mRoom->mId;
        rp->mModuleId         = seg->mModule->mId;
    }
    return 0;
}

// Координаты и продвижение позиции

// Ассерт Ai_road.cpp "Invalid id" c одиночным id ("RoadId"/"NodeId").
static void AimsRoadInvalidScalar(int line, const char* label, int id) {
    sprintf(gAimsIntIdScratch, "(%d)", id);
    PrintAimsLog(33, 100, "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_road.cpp", "$Id: ai_road.cpp 2000/8/29 17:19:18", line, "Invalid id", label, gAimsIntIdScratch);
}

int32 FindRoadBetweenNodes(int32 nodeA, int32 nodeB) {
    if (nodeA < 0 || nodeA >= NodeCount()) {
        AimsRoadInvalidScalar(103, "NodeId", nodeA);
    }
    if (nodeB < 0 || nodeB >= NodeCount()) {
        AimsRoadInvalidScalar(104, "NodeId", nodeB);
    }
    for (size_t i = 0; i < gRoads.size(); ++i) {
        const dRoad* road = gRoads[i];
        if (road->mStartNode == gNodes[nodeA] && road->mEndNode == gNodes[nodeB]) {
            return static_cast<int32>(i);
        }
        if (road->mEndNode == gNodes[nodeA] && road->mStartNode == gNodes[nodeB]) {
            return static_cast<int32>(i);
        }
    }
    AimsFatal(0, 1, "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_road.cpp", "$Id: ai_road.cpp 2000/8/29 17:19:18", 113, "Can node find road connecting", GetNodeName(nodeA), GetNodeName(nodeB));
}

// Ассерт с дампом позиции (формат общий "(%d %g %d %d %x)").
static void AimsRoadInvalidDump(int line, int roadId, double t, int vec, int seg, int f18) {
    sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", roadId, t, vec, seg, f18);
    PrintAimsLog(33, 100, "C:\\Nek\\Vrappl\\Gi\\Htai\\Ai_road.cpp", "$Id: ai_road.cpp 2000/8/29 17:19:18", line, "Invalid id", "PositionId", gAimsPositionIdScratch);
}

// Та же валидация, что в GetRoadTangent: (roadId или nodeId валиден) и mT в
// границах и индексы неотрицательны. Нижняя граница mT через !(>=) ловит NaN.
static bool PositionLooksValid(PositionId pos) {
    if (!pos.IsRoadIdValid() && !pos.mNodeId.IsValid()) {
        return false;
    }
    return (pos.mT >= -2.0E-4) && !(pos.mT > 1.0002) &&
           pos.mVectorId >= 0 && pos.mSegmentId >= 0;
}

dVector3 GetCoordinatesByPosIdD(PositionId pos) {
    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3835, pos);
    }
    AssertPositionRanges(pos, 0x3835);

    if (pos.mNodeId != -1) {
        return gNodes[pos.mNodeId]->mPos;
    }
    // Точка геометрии - виртуал (сегмент может быть класса B).
    dRoadSegmentBase* seg = gRoads[pos.mRoadId]->mSegments[pos.mSegmentId];
    return seg->GetPointAt(pos.mT, pos.mVectorId);
}

Vector3 GetCoordinatesByPosId(PositionId pos) {
    static const char* const kName = "getCoordinates(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3C12, pos);
    }
    AssertPositionRanges(pos, 0x3C12);

    dVector3 d = GetCoordinatesByPosIdD(pos);
    Vector3 out;
    out.x = (float)d.x;
    out.y = (float)d.y;
    out.z = (float)d.z;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

PositionId AdvancePositionOnRoad(PositionId pos, double* offset, int /*flags*/) {
    static const char* const kName =
        "advancePosition(PositionId pos, double & offset, int __flags)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(0x3844, pos);
    }
    AssertPositionRanges(pos, 0x3844);

    // Результат не нужен: вызов ради валидации с ассертами.
    GetCoordinatesByPosIdD(pos);

    // Узловая позиция: идти не по чему, offset остаётся вызывателю
    if (!pos.IsRoadIdValid()) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return pos;
    }

    if (pos.mDirFlags & kPositionReversed) {
        *offset = -*offset;
    }
    double accuracy = 0.1;
    dRoad* road     = gRoads[pos.mRoadId];

    // Вперёд идём строго при offset > 0, назад - при !(offset >= 0) (NaN уходит "назад").
    if (*offset > 0.0) {
        while ((uint32)pos.mSegmentId < (uint32)road->SegmentCount()) {
            dRoadSegmentBase* seg = road->mSegments[pos.mSegmentId];
            if (!seg->GetNearestVector(&pos.mT, offset, &accuracy, &pos.mVectorId)) {
                break;
            }
            if ((uint32)pos.mSegmentId >= (uint32)(road->SegmentCount() - 1)) {
                break;
            }
            ++pos.mSegmentId;
            pos.mT        = 0.0;
            pos.mVectorId = 0;
        }
    } else if (!(*offset >= 0.0)) {
        while ((uint32)pos.mSegmentId < (uint32)road->SegmentCount()) {
            dRoadSegmentBase* seg = road->mSegments[pos.mSegmentId];
            if (!seg->GetNearestVector(&pos.mT, offset, &accuracy, &pos.mVectorId)) {
                break;
            }
            if (pos.mSegmentId == 0) {
                break;
            }
            --pos.mSegmentId;
            pos.mVectorId = road->mSegments[pos.mSegmentId]->VectorCount() - 1;
            pos.mT        = 1.0;
        }
    }

    // Не дожёванный offset упирается в узел; при mNodeId = -1 (offset == 0)
    // обратного негирования нет.
    if (*offset > 0.0) {
        pos.mNodeId.mId = road->mEndNode->mId;
        if (pos.mDirFlags & kPositionReversed) {
            *offset = -*offset;
        }
    } else if (!(*offset >= 0.0)) {
        pos.mNodeId.mId = road->mStartNode->mId;
        if (pos.mDirFlags & kPositionReversed) {
            *offset = -*offset;
        }
    } else {
        pos.mNodeId.mId = -1;
    }

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3860, pos);
    }
    AssertPositionRanges(pos, 0x3860);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}

PositionId GetRoadPosition(int roadId) {
    if (roadId < 0 || roadId >= RoadCount()) {
        AimsRoadInvalidScalar(54, "RoadId", roadId);
    }
    PositionId pos;
    pos.mRoadId     = roadId;
    pos.mT          = 0.0;
    pos.mVectorId   = 0;
    pos.mSegmentId  = 0;
    pos.mDirFlags   = 0;
    pos.mHopIndex   = -1;
    pos.mNodeId.mId = gRoads[roadId]->mStartNode->mId;
    if (pos.mNodeId < 0 || pos.mNodeId >= NodeCount()) {
        AimsRoadInvalidScalar(57, "NodeId", pos.mNodeId);
    }
    if ((roadId < 0 || roadId >= RoadCount()) &&
        (pos.mNodeId < 0 || pos.mNodeId >= NodeCount())) {
        AimsRoadInvalidDump(58, roadId, 0.0, 0, 0, 0);
    }
    return pos;
}

PositionId GetRoadEndPosition(int roadId) {
    if (roadId < 0 || roadId >= RoadCount()) {
        AimsRoadInvalidScalar(64, "RoadId", roadId);
    }
    dRoad* road = gRoads[roadId];
    int lastSeg = road->SegmentCount() - 1;
    int lastVec = road->mSegments[lastSeg]->VectorCount() - 1;

    PositionId pos;
    pos.mRoadId     = roadId;
    pos.mNodeId.mId = road->mEndNode->mId;
    pos.mT          = 1.0;
    pos.mVectorId   = lastVec;
    pos.mSegmentId  = lastSeg;
    pos.mDirFlags   = 0;
    pos.mHopIndex   = -1;
    if (((roadId < 0 || roadId >= RoadCount()) &&
            (pos.mNodeId < 0 || pos.mNodeId >= NodeCount())) ||
        lastVec < 0 || lastSeg < 0) {
        AimsRoadInvalidDump(67, roadId, 1.0, lastVec, lastSeg, 0);
    }
    return pos;
}

// Продвижение вдоль маршрута (hops)

// Фатальный ассерт "Incorrect hops sequence N" (в норме недостижим).
void AimsIncorrectHops(int line, const char* msg) {
    PrintAimsLog(0, 100, kAiMainFile, kAiMainId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

static const char* NameOrNull(const std::vector<char>& name) {
    return name.empty() ? nullptr : name.data();
}

// 0x4848F0 - строка дорожки hop'а в дамп маршрута.
static void DumpHopRoad(dRoad* road, FILE* f) {
    if (!road) {
        fprintf(f, "(NULL)");
        fprintf(f, "\n");
        return;
    }
    fprintf(f, " 0x%x ", road->mSegments[0]->mFlags);
    fprintf(f, "( %s <- %s -> %s )", NameOrNull(road->mStartNode->mName), NameOrNull(road->mName), NameOrNull(road->mEndNode->mName));
    fprintf(f, "\n");
}

// Файл - FILE* игрового CRT.
void DumpHops(const std::vector<Hop>* hops, const char* filename) {
    FILE* f = FilePath::OpenFile(filename, "wt");
    if (!f) {
        return;
    }
    for (const Hop& hop : *hops) {
        // mFlags читается со знаком.
        fprintf(f, "%s %x ", NameOrNull(gNodes[hop.mNodeId]->mName), (int32)(int16)hop.mFlags);
        DumpHopRoad(hop.mRoad, f);
    }
    fclose(f);
}

Hop* FindHopByNodeId(Hop* begin, Hop* end, int nodeId) {
    Hop* p = begin;
    for (; p != end; ++p) {
        if (p->mNodeId == nodeId) {
            break;
        }
    }
    return p;
}

// 0x457680 - то же по дороге.
static Hop* FindHopByRoad(Hop* begin, Hop* end, dRoad* road) {
    Hop* p = begin;
    for (; p != end; ++p) {
        if (p->mRoad == road) {
            break;
        }
    }
    return p;
}

int FindPositionInHops(std::vector<Hop>* hops, PositionId pos) {
    static const char* const kName = "findPosition(vector<Hop> & hops, PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (pos.mRoadId != -1) {
        Hop* begin  = hops->data();
        Hop* end    = hops->data() + hops->size();
        dRoad* road = gRoads[pos.mRoadId];
        Hop* f      = FindHopByRoad(begin, end, road);
        if (f != end) {
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return (int)(f - begin);
        }
    }
    if (pos.mNodeId != -1) {
        Hop* begin = hops->data();
        Hop* end   = hops->data() + hops->size();
        Hop* f     = FindHopByNodeId(begin, end, pos.mNodeId);
        if (f != end) {
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kName);
            return (int)(f - begin);
        }
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return -1;
}

// Позиция лежит на hop'е своей подсказки mHopIndex: совпала дорога либо узел
static bool PositionMatchesHintHop(const std::vector<Hop>& hops, const PositionId& pos) {
    if (pos.mHopIndex < 0 || pos.mHopIndex >= static_cast<int32>(hops.size())) {
        return false;
    }
    const Hop& hop = hops[pos.mHopIndex];
    if (pos.mRoadId >= 0 && pos.mRoadId < RoadCount() && gRoads[pos.mRoadId] == hop.mRoad) {
        return true;
    }
    return pos.mNodeId == hop.mNodeId;
}

// Проекция точки на маршрут игрока. Сегменты двух классов (A/B) - все вызовы
// через vtable.

PositionId GetRoadStartPositionFromRoad(dRoad* road) {
    PositionId p;
    p.mRoadId     = road->mId;
    p.mNodeId.mId = road->mStartNode->mId;
    p.mT          = 0.0;
    p.mVectorId   = 0;
    p.mSegmentId  = 0;
    p.mDirFlags   = 0;
    p.mHopIndex   = -1;
    if (p.mNodeId < 0 || p.mNodeId >= NodeCount()) {
        AimsRoadInvalidScalar(38, "NodeId", p.mNodeId);
    }
    // Валидность = дорога или узел в границах (как PositionId::IsValid)
    if ((p.mRoadId < 0 || p.mRoadId >= RoadCount()) &&
        (p.mNodeId < 0 || p.mNodeId >= NodeCount())) {
        AimsRoadInvalidDump(39, p.mRoadId, 0.0, 0, 0, 0);
    }
    return p;
}

PositionId GetRoadEndPositionFromRoad(dRoad* road) {
    const int segCount = road->SegmentCount();
    PositionId p;
    p.mRoadId     = road->mId;
    p.mNodeId.mId = road->mEndNode->mId;
    p.mT          = 1.0;
    p.mVectorId   = road->mSegments[segCount - 1]->VectorCount() - 1;
    p.mSegmentId  = segCount - 1;
    p.mDirFlags   = 0;
    p.mHopIndex   = -1;
    if (((p.mRoadId < 0 || p.mRoadId >= RoadCount()) &&
            (p.mNodeId < 0 || p.mNodeId >= NodeCount())) ||
        p.mVectorId < 0 || p.mSegmentId < 0) {
        AimsRoadInvalidDump(47, p.mRoadId, 1.0, p.mVectorId, p.mSegmentId, 0);
    }
    return p;
}

// 0x450440 - ближайшая к v точка на диапазоне сегментов [tA,vecA,segA ..
// tB,vecB,segB]: нормализация порядка границ свопами (по сегменту, ребру, затем
// t - при !(tB >= tA), NaN свопает), затем ranged-слот на крайних сегментах и
// full-слот на средних. Находка на стартовом и средних сегментах не выходит
// рано (копится флагом - более поздние сегменты могут улучшить *md), на
// хвостовом - выходит сразу. Возврат 1/0 = обновлён ли лучший (*outSeg =
// сегмент-победитель).
static int FindNearestOnSegmentRange(dRoadSegmentBase* const* segs, const dVector3* v, double* md, double* outT, int* outVec, int* outSeg, double tA, int vecA, int segA, double tB, int vecB, int segB) {
    while (true) {
        if (segB < segA) {
            double td = tA;
            tA        = tB;
            tB        = td;
            int ti    = vecA;
            vecA      = vecB;
            vecB      = ti;
            ti        = segA;
            segA      = segB;
            segB      = ti;
            continue;
        }
        if (segB != segA) {
            break;
        }
        if (vecB < vecA) {
            double td = tA;
            tA        = tB;
            tB        = td;
            int ti    = vecA;
            vecA      = vecB;
            vecB      = ti;
            continue;
        }
        if (vecB != vecA) {
            break;
        }
        if (!(tB >= tA)) { // NaN свопает
            double td = tA;
            tA        = tB;
            tB        = td;
            continue;
        }
        break;
    }
    if (segA == segB) {
        if (segs[segA]->FindNearestInRange(v, md, outT, outVec, tA, vecA, tB, vecB)) {
            *outSeg = segA;
            return 1;
        }
        return 0;
    }
    int found           = 0;
    dRoadSegmentBase* s = segs[segA];
    if (s->FindNearestInRange(v, md, outT, outVec, tA, vecA, 1.0, s->VectorCount() - 1)) {
        found   = 1;
        *outSeg = segA;
    }
    for (int i = segA + 1; i < segB; ++i) {
        if (segs[i]->FindNearest(v, md, outT, outVec)) {
            found   = 1;
            *outSeg = i;
        }
    }
    if (segs[segB]->FindNearestInRange(v, md, outT, outVec, 0.0, 0, tB, vecB)) {
        *outSeg = segB;
        return 1;
    }
    return found;
}

static const char* const kFindClosestName =
    "findClosest(dvector3 const & v, double & md, vector<Hop> & hops, "
    "PositionId & p, PositionId a, PositionId b)";

// 0x43C540 - ближайшая к v позиция на диапазоне hop'ов [a.mHopIndex ..
// b.mHopIndex]. Рекурсия глубины 1 при обратном порядке границ. *outP пишется
// только при улучшении *md на много-hop'овом пути; одно-hop'овый путь пишет
// безусловно, и без находки в outP уходят нули. Хвост правит бит реверса
// mDirFlags по флагу hop'а результата (outP->mHopIndex может быть и входным
// значением вызывателя). Дорога средних hop'ов не проверяется на null.
// Возврат всегда 0 (кроме проброса рекурсии).
static int FindClosestOnHops(const dVector3* v, double* md, std::vector<Hop>* hops, PositionId* outP, PositionId a, PositionId b) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kFindClosestName);
    // a == b покомпонентно; NaN в mT считается равным
    const bool tEqual = !(a.mT < b.mT) && !(a.mT > b.mT);
    if (a.mRoadId == b.mRoadId && a.mNodeId == b.mNodeId && tEqual &&
        a.mVectorId == b.mVectorId && a.mSegmentId == b.mSegmentId &&
        a.mDirFlags == b.mDirFlags) {
        *outP = a;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kFindClosestName);
        return 0;
    }
    if (a.mHopIndex > b.mHopIndex) {
        const int r = FindClosestOnHops(v, md, hops, outP, b, a); // своп границ
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kFindClosestName);
        return r;
    }
    double bestT = 0.0;
    int bestVec  = 0;
    int bestSeg  = 0;
    Hop* begin   = hops->data();

    if (a.mHopIndex == b.mHopIndex) {
        // один hop: диапазон сегментов [a .. b] его дороги
        dRoad* road = begin[a.mHopIndex].mRoad;
        if (road == nullptr) {
            *outP = a;
            StateDumpMark("\r\nCOMPL:");
            gStateDumpFile.WriteString(kFindClosestName);
            return 0;
        }
        if (b.mSegmentId < a.mSegmentId) {
            FindNearestOnSegmentRange(road->mSegments.data(), v, md, &bestT, &bestVec, &bestSeg, b.mT, b.mVectorId, b.mSegmentId, a.mT, a.mVectorId, a.mSegmentId);
        } else if (b.mSegmentId != a.mSegmentId) {
            dRoadSegmentBase* const* segs = road->mSegments.data();
            dRoadSegmentBase* s           = segs[a.mSegmentId];
            if (s->FindNearestInRange(v, md, &bestT, &bestVec, a.mT, a.mVectorId, 1.0, s->VectorCount() - 1)) {
                bestSeg = a.mSegmentId;
            }
            for (int j = a.mSegmentId + 1; j < b.mSegmentId; ++j) {
                if (segs[j]->FindNearest(v, md, &bestT, &bestVec)) {
                    bestSeg = j;
                }
            }
            if (segs[b.mSegmentId]->FindNearestInRange(v, md, &bestT, &bestVec, 0.0, 0, b.mT, b.mVectorId)) {
                bestSeg = b.mSegmentId;
            }
        } else if (b.mVectorId < a.mVectorId ||
                   (b.mVectorId == a.mVectorId && !(b.mT >= a.mT))) {
            // b раньше a внутри сегмента (NaN t - сюда) -> нормализатор
            FindNearestOnSegmentRange(road->mSegments.data(), v, md, &bestT, &bestVec, &bestSeg, b.mT, b.mVectorId, b.mSegmentId, a.mT, a.mVectorId, a.mSegmentId);
        } else {
            dRoadSegmentBase* s = road->mSegments[a.mSegmentId];
            if (s->FindNearestInRange(v, md, &bestT, &bestVec, a.mT, a.mVectorId, b.mT, b.mVectorId)) {
                bestSeg = a.mSegmentId;
            }
        }
        // Одно-hop'овый путь пишет outP безусловно, даже без находки
        outP->mRoadId     = begin[a.mHopIndex].mRoad->mId;
        outP->mNodeId.mId = -1;
        outP->mT          = bestT;
        outP->mVectorId   = bestVec;
        outP->mSegmentId  = bestSeg;
        outP->mDirFlags   = 0;
        outP->mHopIndex   = a.mHopIndex;
    } else {
        // диапазон hop'ов
        // Старт-hop: от a до границы его дороги по направлению hop'а
        Hop& ha = begin[a.mHopIndex];
        if (ha.mRoad != nullptr) {
            PositionId bound;
            if ((ha.mFlags & Hop::kHopReversed) != 0) {
                bound = GetRoadStartPositionFromRoad(ha.mRoad);
            } else {
                bound = GetRoadEndPositionFromRoad(ha.mRoad);
            }
            dRoadSegmentBase* const* segs = ha.mRoad->mSegments.data();
            int found                     = 0;
            if (bound.mSegmentId < a.mSegmentId) {
                found = FindNearestOnSegmentRange(segs, v, md, &bestT, &bestVec, &bestSeg, bound.mT, bound.mVectorId, bound.mSegmentId, a.mT, a.mVectorId, a.mSegmentId);
            } else if (bound.mSegmentId == a.mSegmentId &&
                       (bound.mVectorId < a.mVectorId ||
                           (bound.mVectorId == a.mVectorId && !(bound.mT >= a.mT)))) {
                found = FindNearestOnSegmentRange(segs, v, md, &bestT, &bestVec, &bestSeg, bound.mT, bound.mVectorId, bound.mSegmentId, a.mT, a.mVectorId, a.mSegmentId);
            } else if (a.mSegmentId == bound.mSegmentId) {
                if (segs[a.mSegmentId]->FindNearestInRange(
                        v, md, &bestT, &bestVec, a.mT, a.mVectorId, bound.mT, bound.mVectorId)) {
                    found   = 1;
                    bestSeg = a.mSegmentId;
                }
            } else {
                // bound.seg > a.seg: инлайн-диапазон
                dRoadSegmentBase* s = segs[a.mSegmentId];
                if (s->FindNearestInRange(v, md, &bestT, &bestVec, a.mT, a.mVectorId, 1.0, s->VectorCount() - 1)) {
                    found   = 1;
                    bestSeg = a.mSegmentId;
                }
                for (int j = a.mSegmentId + 1; j < bound.mSegmentId; ++j) {
                    if (segs[j]->FindNearest(v, md, &bestT, &bestVec)) {
                        found   = 1;
                        bestSeg = j;
                    }
                }
                if (segs[bound.mSegmentId]->FindNearestInRange(
                        v, md, &bestT, &bestVec, 0.0, 0, bound.mT, bound.mVectorId)) {
                    found   = 1;
                    bestSeg = bound.mSegmentId;
                }
            }
            if (found) {
                outP->mRoadId     = ha.mRoad->mId;
                outP->mNodeId.mId = -1;
                outP->mT          = bestT;
                outP->mVectorId   = bestVec;
                outP->mSegmentId  = bestSeg;
                outP->mDirFlags   = 0;
                outP->mHopIndex   = a.mHopIndex;
            }
        }
        // Средние hop'ы: полный скан всех сегментов, дорога не проверяется на null
        for (int hi = a.mHopIndex + 1; hi < b.mHopIndex; ++hi) {
            dRoad* road = begin[hi].mRoad;
            int hit     = 0;
            if (road->SegmentCount() != 0) {
                for (int i = 0; i < road->SegmentCount(); ++i) {
                    if (road->mSegments[i]->FindNearest(v, md, &bestT, &bestVec)) {
                        hit     = 1;
                        bestSeg = i;
                    }
                }
                if (hit) {
                    outP->mRoadId     = road->mId;
                    outP->mNodeId.mId = -1;
                    outP->mT          = bestT;
                    outP->mVectorId   = bestVec;
                    outP->mSegmentId  = bestSeg;
                    outP->mDirFlags   = 0;
                    outP->mHopIndex   = hi;
                }
            }
        }
        // Конец-hop: от границы его дороги (флаг инверсно старт-hop'у) до b
        Hop& hb = begin[b.mHopIndex];
        if (hb.mRoad != nullptr) {
            PositionId bound;
            if ((hb.mFlags & Hop::kHopReversed) != 0) {
                bound = GetRoadEndPositionFromRoad(hb.mRoad);
            } else {
                bound = GetRoadStartPositionFromRoad(hb.mRoad);
            }
            if (FindNearestOnSegmentRange(hb.mRoad->mSegments.data(), v, md, &bestT, &bestVec, &bestSeg, b.mT, b.mVectorId, b.mSegmentId, bound.mT, bound.mVectorId, bound.mSegmentId)) {
                outP->mRoadId     = hb.mRoad->mId;
                outP->mNodeId.mId = -1;
                outP->mT          = bestT;
                outP->mVectorId   = bestVec;
                outP->mSegmentId  = bestSeg;
                outP->mDirFlags   = 0;
                outP->mHopIndex   = b.mHopIndex;
            }
        }
    }
    // Хвост: бит реверса из флага hop'а результата (outP мог остаться входным)
    if (outP->mHopIndex >= 0 && outP->mHopIndex < static_cast<int32>(hops->size())) {
        if ((begin[outP->mHopIndex].mFlags & Hop::kHopReversed) != 0) {
            outP->mDirFlags |= kPositionReversed;
        } else {
            outP->mDirFlags &= ~kPositionReversed;
        }
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kFindClosestName);
    return 0;
}

static const char* const kGetPositionIdName = "getPositionId(dvector3 const & v)";

// Общий аккумулятор ioMinDist держит минимум расстояния по всем сегментам всех
// дорог; лучшие road/seg/t/vec собираются в PositionId.
PositionId GetPositionIdFromV(const dVector3* v) {
    ++gLoadCounters.mPositionIdFromV;
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kGetPositionIdName);

    double ioMinDist = 1.7976931348623157e308; // DBL_MAX
    double bestT     = 0.0;
    int bestVec      = 0;
    int bestSeg      = 0;
    int bestRoad     = 0; // читается только в found-ветке
    int notFound     = 1;

    const int roadCount = RoadCount();
    if (roadCount == 0) {
        AimsFatalMsg(0x39AE, "No roads defined");
    }

    for (int ri = 0; ri < roadCount; ++ri) {
        dRoad* road = gRoads[ri];
        int hit     = 0; // нашлось ли на этой дороге
        int nseg    = road->SegmentCount();
        for (int i = 0; i < nseg; ++i) {
            // Общий ioMinDist -> минимум по всем дорогам/сегментам.
            if (road->mSegments[i]->FindNearest(v, &ioMinDist, &bestT, &bestVec)) {
                hit     = 1;
                bestSeg = i;
            }
        }
        if (hit) {
            bestRoad = ri;
            notFound = 0;
        }
    }

    if (notFound) {
        AimsFatalMsg(0x39BC, "Internal error 59812");
    }

    PositionId cand;
    cand.mRoadId     = bestRoad;
    cand.mT          = bestT;
    cand.mNodeId.mId = -1;
    cand.mVectorId   = bestVec;
    cand.mSegmentId  = bestSeg;
    cand.mDirFlags   = 0;
    cand.mHopIndex   = -1;

    // Валидация (NaN mT ловится нижней границей).
    if (cand.mRoadId < 0 || cand.mRoadId >= RoadCount() ||
        !(cand.mT >= -0.0002) || cand.mT > 1.0002 ||
        cand.mVectorId < 0 || cand.mSegmentId < 0) {
        AimsInvalidId(0x39BF, cand);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kGetPositionIdName);
    return cand;
}

static const char* const kFindPlayerPositionName =
    "findPlayerPosition(vector<Hop> & hops, PositionId approxPosition, dvector3 const & v)";

// 0x43D460 - ближайшая к v позиция на всём маршруте hops: сид по
// approxPos.mRoadId (порог после сида *1.5 + 10.0), полный скан hop'ов с полным
// рестартом при пустой находке (bests = DBL_MAX), фолбэк getPositionIdFromV,
// снап к узлу последнего hop'а при dist < 0.1, валидация с ассертом.
static PositionId FindPlayerPosition(std::vector<Hop>* hops,
    PositionId approxPos,
    const dVector3* v) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kFindPlayerPositionName);
    Hop* begin = hops->data();
    Hop* end   = hops->data() + hops->size();
    if ((int)(end - begin) == 1) {
        PositionId r;
        r.mNodeId.mId = begin[0].mNodeId;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kFindPlayerPositionName);
        return r;
    }
    double bestDist = 1.7976931348623157e308; // DBL_MAX
    double bestT    = 0.0;
    int packVec     = 0;
    int packSeg     = 0;
    PositionId cand;
    cand.mRoadId     = -1;
    cand.mNodeId.mId = -1;
    cand.mT          = 0.0;
    cand.mVectorId   = 0;
    cand.mSegmentId  = 0;
    cand.mDirFlags   = 0;
    cand.mHopIndex   = -1;

    if (approxPos.mRoadId != -1) {
        // Сид: hop с дорогой approxPos
        dRoad* road = gRoads[approxPos.mRoadId];
        Hop* f      = FindHopByRoad(begin, end, road);
        if (f != end) {
            dRoad* sr = gRoads[approxPos.mRoadId];
            for (int i = 0; i < sr->SegmentCount(); ++i) {
                if (sr->mSegments[i]->FindNearest(v, &bestDist, &bestT, &packVec)) {
                    packSeg = i;
                }
            }
            cand.mRoadId     = approxPos.mRoadId;
            cand.mNodeId.mId = -1;
            cand.mT          = bestT;
            cand.mVectorId   = packVec;
            cand.mSegmentId  = packSeg;
            cand.mDirFlags   = 0;
            cand.mHopIndex   = (int)(f - begin);
            bestDist         = bestDist * 1.5 + 10.0; // расширить порог для полного скана
        }
    }
    // Полный скан hop'ов; при пустой находке - рестарт с bests = DBL_MAX
    while (true) {
        int foundFlag = 0;
        for (Hop* h = begin; h != end; ++h) {
            dRoad* road = h->mRoad;
            if (road == nullptr) {
                continue;
            }
            if (road->SegmentCount() == 0) {
                continue;
            }
            int hit = 0;
            for (int i = 0; i < road->SegmentCount(); ++i) {
                if (road->mSegments[i]->FindNearest(v, &bestDist, &bestT, &packVec)) {
                    hit     = 1;
                    packSeg = i;
                }
            }
            if (hit) {
                cand.mRoadId     = road->mId;
                cand.mNodeId.mId = -1;
                cand.mT          = bestT;
                cand.mVectorId   = packVec;
                cand.mSegmentId  = packSeg;
                cand.mHopIndex   = (int)(h - begin);
                // Бит реверса: hop входит в дорогу её конечным узлом
                if (gNodes[h->mNodeId] == road->mEndNode) {
                    cand.mDirFlags = kPositionReversed;
                } else {
                    cand.mDirFlags = 0;
                }
                foundFlag = 1;
            }
        }
        if (foundFlag != 0 || begin == end) {
            break;
        }
        bestDist = 1.7976931348623157e308;
        bestT    = 0.0;
        packVec  = 0;
        packSeg  = 0;
    }
    if (cand.mRoadId == -1) {
        cand = GetPositionIdFromV(v); // фолбэк - глобальный поиск
    }
    // Снап к узлу последнего hop'а
    if (begin != end) {
        dNode* node       = gNodes[end[-1].mNodeId];
        const double dist = Distance(GetCoordinatesByPosIdD(cand), node->mPos);
        if (0.1 > dist) { // NaN без снапа
            cand.mNodeId.mId = end[-1].mNodeId;
        }
    }
    // Валидация: NaN mT ловится нижней границей
    if ((!cand.IsRoadIdValid() && !cand.mNodeId.IsValid()) ||
        !(cand.mT >= -0.0002) || cand.mT > 1.0002 ||
        cand.mVectorId < 0 || cand.mSegmentId < 0) {
        AimsInvalidId(16145, cand);
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kFindPlayerPositionName);
    return cand;
}

// Ассерт "Error 0962X" (severity 1 завершает игру)
static void AimsTrajectoryError(int line, const char* msg) {
    PrintAimsLog(0, 1, kAiMainFile, kAiMainId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

PositionId FindPositionOnTrajectory(PlayerId player, const Vector3* pt) {
    static const char* const kName =
        "findPositionOnATrajectory(PlayerId player, vrVector const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    dVector3 v;
    v.x          = pt->x;
    v.y          = pt->y;
    v.z          = pt->z;
    PositionId r = FindPlayerPosition(&player->mHops, player->mPosition, &v);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return r;
}

// Имя трейса с пробелом на конце.
PositionId FindPositionOnTrajectory2(PlayerId player, const Vector3* pt, PositionId a, PositionId b) {
    static const char* const kName = "findPositionOnATrajectory2 ";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    std::vector<Hop>* hops = &player->mHops;
    if (b.mHopIndex == -1) {
        b.mHopIndex = FindPositionInHops(hops, b);
    }
    if (a.mHopIndex == -1) {
        a.mHopIndex = FindPositionInHops(hops, a);
    }
    if (b.mHopIndex == -1) {
        AimsTrajectoryError(16173, "Error 09623");
    }
    if (a.mHopIndex == -1) {
        AimsTrajectoryError(16175, "Error 09624");
    }
    if (!PositionMatchesHintHop(*hops, b)) {
        b.mHopIndex = FindPositionInHops(hops, b);
    }
    if (!PositionMatchesHintHop(*hops, a)) {
        a.mHopIndex = FindPositionInHops(hops, a);
    }
    if (b.mHopIndex == -1) {
        AimsTrajectoryError(16189, "Error 09625");
    }
    if (a.mHopIndex == -1) {
        AimsTrajectoryError(16191, "Error 09626");
    }
    dVector3 v;
    v.x            = pt->x;
    v.y            = pt->y;
    v.z            = pt->z;
    double md      = 1.7976931348623157e308; // DBL_MAX
    PositionId res = player->mPosition;      // ядро пишет сюда при находке
    FindClosestOnHops(&v, &md, hops, &res, a, b);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return res;
}

PositionId AdvancePositionInRoute(PlayerId playerId, AI_Player* ai, PositionId pos, double* offset, uint8 sendmessage) {
    static const char* const kName =
        "advancePosition(PlayerId playerid, AI_Player * player, PositionId pos, "
        "double & offset, bool sendmessage)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(0x3D6A, pos); // на входе без проверки диапазонов
    }

    // Выход и на *offset == 0.0, и на NaN.
    if (!(*offset < 0.0) && !(*offset > 0.0)) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return pos;
    }

    std::vector<Hop>* hops = &ai->mHops;
    if (ai->HopCount() == 1) {
        // Ровно один hop - узловая позиция последнего (единственного) hop'а.
        PositionId r;
        r.mNodeId.mId = ai->mHops.back().mNodeId;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return r;
    }

    // Результат не нужен: вызов ради валидации с ассертами.
    GetCoordinatesByPosIdD(pos);

    // Знак направления - исходный offset (до первого шага): дальше *offset
    // дожёвывается и перенегируется битом реверса.
    double savedOffset = *offset;

    pos = AdvancePositionOnRoad(pos, offset, 0);

    while (pos.mNodeId != -1) {
        int node      = pos.mNodeId;
        Hop* begin    = ai->mHops.data();
        Hop* end      = ai->mHops.data() + ai->mHops.size();
        Hop* found    = FindHopByNodeId(begin, end, node);
        pos.mHopIndex = (int)(found - begin);
        if (found == end) {
            break; // узла нет в маршруте
        }
        if (found == begin) {
            // Узел совпал с первым hop'ом - предпочесть более позднее
            // вхождение того же узла (маршрут может проходить узел дважды).
            Hop* p = found + 1;
            while (p != end && p->mNodeId != node) {
                ++p;
            }
            if (p == end) {
                p = begin;
            }
            found = p;
        }
        pos.mHopIndex = (int)(found - begin);

        // Вперёд строго при savedOffset > 0, NaN уходит в ветку "назад".
        if (savedOffset > 0.0) {
            dRoad* road = found->mRoad;
            if (!road) {
                break;
            }
            if (pos.IsRoadIdValid() && road == gRoads[pos.mRoadId]) {
                // Переход на уже текущую дорогу - зацикливание маршрута.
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
                pos.mDirFlags |= kPositionReversed; // въезд с конца - едем по дороге в реверсе
            } else {
                DumpHops(hops, "ilhops.txt");
                AimsIncorrectHops(0x3DAA, "Incorrect hops sequence 1");
            }
        } else {
            if (found == begin) {
                break; // назад с первого hop'а некуда
            }
            Hop* prev     = found - 1;
            pos.mHopIndex = (int)(prev - begin);
            dRoad* road   = prev->mRoad;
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
                pos.mDirFlags |= kPositionReversed; // назад через начало - реверс
            } else if (node == road->mEndNode->mId) {
                pos = GetRoadEndPosition(road->mId);
            } else {
                DumpHops(hops, "ilhops.txt");
                AimsIncorrectHops(0x3DD5, "Incorrect hops sequence 4");
            }
        }

        if (sendmessage) {
            dVector3 zero;
            zero.x = 0.0;
            zero.y = 0.0;
            zero.z = 0.0;
            OnNodePass(playerId, pos.mNodeId, zero);
            if (!PositionLooksValid(pos)) {
                AimsInvalidId(0x3DE0, pos);
            }
            AssertPositionRanges(pos, 0x3DE0);
            ai->UpdatePosition(&pos);
        }

        pos = AdvancePositionOnRoad(pos, offset, 0);
    }

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3DED, pos);
    }
    AssertPositionRanges(pos, 0x3DED);
    if (pos.mHopIndex == -1 && ai) {
        pos.mHopIndex = FindPositionInHops(hops, pos);
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}

PositionId AdvancePositionForPlayer(PlayerId playerId, PositionId pos, double* offset, uint8 sendmessage) {
    static const char* const kName =
        "advancePosition(PlayerId player, PositionId pos, double & offset, "
        "bool sendmessage)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(playerId)) {
        AimsPlayerAssert(0x3E16);
    }
    if (!pos.IsValid()) {
        AimsInvalidId(0x3E17, pos);
    }
    AssertPositionRanges(pos, 0x3E17);

    // Результат не нужен: вызов ради валидации с фатальным ассертом на
    // невалидной позиции.
    GetCoordinatesByPosIdD(pos);

    pos = AdvancePositionInRoute(playerId, &*playerId, pos, offset, sendmessage);

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3E1B, pos);
    }
    AssertPositionRanges(pos, 0x3E1B);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}

// Ориентация: базис по дороге + сглаживание

dVector3 DVec3Cross(const dVector3* a, const dVector3* b) {
    dVector3 out;
    out.x = a->y * b->z - a->z * b->y;
    out.y = b->x * a->z - b->z * a->x;
    out.z = b->y * a->x - b->x * a->y;
    return out;
}

dOrientation GetOrientationFromDir(const dVector3* center,
    const dVector3* dirIn) {
    static const char* const kName =
        "_getOrientation(dvector3 const & center, dvector3 const & direction)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    dVector3 dir = *dirIn;
    dVector3 up0;
    up0.x         = 0.0;
    up0.y         = 0.0;
    up0.z         = 1.0;
    double invDir = 1.0 / dir.Length();
    dir.x         = invDir * dir.x;
    dir.y         = dir.y * invDir;
    dir.z         = dir.z * invDir;

    // Кроссы считаются на ещё не нормированном right.
    dVector3 right = DVec3Cross(&dir, &up0);
    dVector3 up    = DVec3Cross(&right, &dir);

    double invUp = 1.0 / up.Length();
    up.x         = invUp * up.x;
    up.y         = up.y * invUp;
    up.z         = up.z * invUp;

    double invR = 1.0 / right.Length();
    right.x     = invR * right.x;
    right.y     = right.y * invR;
    right.z     = right.z * invR;

    dOrientation out;
    out.mRight  = right;
    out.mDir    = dir;
    out.mUp     = up;
    out.mCenter = *center;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

dOrientation GetOrientationAtPos(PositionId pos) {
    static const char* const kName = "_getOrientation(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3C30, pos);
    }
    AssertPositionRanges(pos, 0x3C30);

    dVector3 tangent = GetRoadTangentD(pos);
    dVector3 center  = GetCoordinatesByPosIdD(pos);
    dOrientation out = GetOrientationFromDir(&center, &tangent);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

dOrientation GetOrientationSmoothedD(PlayerId player, PositionId pos) {
    static const char* const kName =
        "_getOrientationSmoothed(PlayerId player, PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(0x3C3E, pos);
    }
    AssertPositionRanges(pos, 0x3C3E);

    // Без игрока - несглаженный базис.
    if (player == gPlayersPool.end()) {
        dOrientation o = GetOrientationAtPos(pos);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return o;
    }
    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(0x3C41);
    }
    if (IsRouteFinishedForPlayer(player)) {
        dOrientation o = GetOrientationAtPos(pos);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return o;
    }

    // Окно сглаживания: старт 15, обрезается остатками пробных advance +-15.1.
    // Остаток "не ноль" - упорядоченными сравнениями (NaN не проходит),
    // сравнения окна строгие.
    int window = 15;
    double rem = 15.1;
    AdvancePositionForPlayer(player, pos, &rem, 0); // результат не нужен, важен rem
    if (rem < 0.0 || rem > 0.0) {
        if (15.0 > 15.0 - rem) {
            window = (int)(15.0 - rem);
        }
    }
    rem = -15.1;
    AdvancePositionForPlayer(player, pos, &rem, 0);
    if (rem < 0.0 || rem > 0.0) {
        if ((double)window > rem + 15.0) {
            window = (int)(rem + 15.0);
        }
    }
    if (window <= 0) {
        dOrientation o = GetOrientationAtPos(pos);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return o;
    }

    dVector3 center  = GetCoordinatesByPosIdD(pos);
    dVector3 tangent = GetRoadTangentD(pos);
    dVector3 sum     = tangent;

    // Кольцо углов: центр в [36], вперёд пишется с [37] вверх, назад с [35]
    // вниз; окно <= 15 держит индексы в 22..50.
    double angles[52];
    int lo     = 36;
    int hi     = 37;
    angles[36] = atan2(tangent.y, tangent.x);

    for (int i = 0; i < 2; ++i) {
        PositionId cur = pos;
        int count      = 1;
        if (window > count) {
            double step = (i != 0) ? -1.0 : 1.0;
            do {
                double offs = step;
                cur         = AdvancePositionForPlayer(player, cur, &offs, 0);
                if (offs < 0.0 || offs > 0.0) {
                    break; // метр не дожёван - конец маршрута/дороги
                }
                dVector3 t = GetRoadTangentD(cur);
                sum.x      = sum.x + t.x;
                sum.y      = t.y + sum.y;
                sum.z      = t.z + sum.z;
                double ang = atan2(t.y, t.x);
                if (i != 0) {
                    --lo;
                    angles[lo] = ang;
                } else {
                    angles[hi] = ang;
                    ++hi;
                }
                ++count;
            } while (count < window);
        }
    }

    // Инкрементальное среднее с разворачиванием углов к опоре mean + 0.01.
    const double kPi    = 3.141592653589793;
    const double kTwoPi = 6.283185307179586;
    double mean         = angles[lo];
    double n            = 1.0;
    for (int k = lo + 1; k != hi; ++k) {
        double val = angles[k];
        n          = n + 1.0;
        double ref = mean + 0.01;
        // NaN здесь зацикливает разворот угла.
        while (!(val + kPi >= ref)) {
            val = val + kTwoPi;
        }
        while (val - kPi > ref) {
            val = val - kTwoPi;
        }
        mean = (mean * (n - 1.0) + val) / n;
    }

    // Z направления - из нормированной суммы касательных.
    sum.z = sum.z * (1.0 / sum.Length());

    dVector3 dir;
    double c       = cos(mean);
    double s       = sin(mean);
    double inv     = 1.0 / sqrt(c * c + s * s + sum.z * sum.z);
    dir.x          = inv * c;
    dir.y          = s * inv;
    dir.z          = sum.z; // не масштабируется
    dOrientation o = GetOrientationFromDir(&center, &dir);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return o;
}

Matrix GetOrientationSmoothed(PlayerId player, PositionId pos) {
    static const char* const kName =
        "getOrientationSmoothed(PlayerId player, PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    dOrientation o = GetOrientationSmoothedD(player, pos);
    Matrix out;
    out.right.x = (float)o.mRight.x;
    out.right.y = (float)o.mRight.y;
    out.right.z = (float)o.mRight.z;
    out.front.x = (float)o.mDir.x;
    out.front.y = (float)o.mDir.y;
    out.front.z = (float)o.mDir.z;
    out.up.x    = (float)o.mUp.x;
    out.up.y    = (float)o.mUp.y;
    out.up.z    = (float)o.mUp.z;
    out.pos.x   = (float)o.mCenter.x;
    out.pos.y   = (float)o.mCenter.y;
    out.pos.z   = (float)o.mCenter.z;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

// Каждая из 12 компонент усекается во float отдельно.
Matrix GetOrientationMatrixAtPos(PositionId pos) {
    static const char* const kName = "getOrientation(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x3CCE, pos);
    }
    AssertPositionRanges(pos, 0x3CCE);

    dOrientation o = GetOrientationAtPos(pos);
    Matrix out((float)o.mRight.x, (float)o.mRight.y, (float)o.mRight.z, (float)o.mDir.x, (float)o.mDir.y, (float)o.mDir.z, (float)o.mUp.x, (float)o.mUp.y, (float)o.mUp.z, (float)o.mCenter.x, (float)o.mCenter.y, (float)o.mCenter.z);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}

// Дорожные замеры AI-вождения

Vector3 RoadDirAndPitch(PositionId pos, int invert, double* outPitch) {
    Vector3 tang = GetRoadTangent(pos);
    if (invert) {
        tang.x = -tang.x;
        tang.y = -tang.y;
        tang.z = -tang.z;
    }
    if (outPitch) {
        // Тангаж - от нормали полного 3D-вектора, до обнуления z.
        Vector3 n = tang.Normalized();
        *outPitch = std::asin((double)n.z);
    }
    tang.z = 0.0f;
    return tang.Normalized();
}

double RoadLateralOffset(PositionId pos, Matrix pose, PlayerId player, int invertTangent, double* outHalfLaneWidth, double* outSideMarginScaled, int* outRoadFlags) {
    (void)player;

    Vector3 point = GetCoordinatesByPosId(pos);
    Vector3 delta;
    delta.x = pose.pos.x - point.x;
    delta.y = pose.pos.y - point.y;
    delta.z = 0.0f;

    Vector3 tang = GetRoadTangent(pos);
    if (invertTangent) {
        tang.x = -tang.x;
        tang.y = -tang.y;
        tang.z = -tang.z;
    }
    tang.z = 0.0f;
    tang   = tang.Normalized();

    // Проекция дельты на касательную (порядок пар: y, x, затем z).
    double proj = ((double)tang.y * delta.y + (double)tang.x * delta.x) + (double)tang.z * delta.z;

    // Перпендикулярный остаток: произведения x/y усекаются во float до
    // вычитания, z-произведение остаётся в double.
    Vector3 resid;
    float px   = (float)(tang.x * proj);
    float py   = (float)(tang.y * proj);
    resid.x    = delta.x - px;
    resid.y    = delta.y - py;
    resid.z    = (float)(delta.z - proj * tang.z);
    double len = resid.Length();

    // Знак - крест с gWorldUp; NaN уходит в ветку негейта.
    double s = ((double)delta.y * tang.x - (double)tang.y * delta.x) * gWorldUp.z + ((double)delta.x * tang.z - (double)tang.x * delta.z) * gWorldUp.y + ((double)tang.y * delta.z - (double)delta.y * tang.z) * gWorldUp.x;
    if (!(s >= 0.0)) {
        len = -len;
    }

    LocalRoadParameters rp;
    GetRoadParameters(pos, &rp);

    *outHalfLaneWidth    = rp.mRoadWidth * 0.5;
    *outSideMarginScaled = rp.mSideMargin * 10.0;
    *outRoadFlags        = rp.mFlags;
    return len;
}

double RoadCurvatureAhead(PositionId pos, double distAhead, PlayerId player, int reverseFlag) {
    double requested = distAhead;
    if (reverseFlag) {
        distAhead = -distAhead;
    }
    PositionId next = AdvancePositionForPlayer(player, pos, &distAhead, 0);
    double rem      = distAhead; // in/out: неизрасходованный остаток
    if (reverseFlag) {
        rem = -rem;
    }
    double arc = requested - rem;

    Vector3 dir0 = RoadDirAndPitch(pos, reverseFlag, nullptr);
    Vector3 dir1 = RoadDirAndPitch(next, reverseFlag, nullptr);

    // Порядок пар: z, y, затем x.
    double dot = ((double)dir1.z * dir0.z + (double)dir1.y * dir0.y) + (double)dir1.x * dir0.x;
    // Кламп [-1,1]: NaN проваливается в нижнюю ветку и клампится к -1 -> acos = pi.
    double c;
    if (!(dot > 1.0)) {
        c = dot;
        if (!(dot >= -1.0)) {
            c = -1.0;
        }
    } else {
        c = 1.0;
    }
    double angle = std::acos(c);

    double s = ((double)dir1.y * dir0.x - (double)dir0.y * dir1.x) * gWorldUp.z + ((double)dir0.z * dir1.x - (double)dir1.z * dir0.x) * gWorldUp.y + gWorldUp.x * ((double)dir1.z * dir0.y - (double)dir0.z * dir1.y);
    if (!(s >= 0.0)) {
        angle = -angle;
    }

    double denom = arc;
    if (!(arc >= 0.1)) { // NaN -> 0.1
        denom = 0.1;
    }
    return angle / denom;
}

int LookaheadPathCurvature(PositionId pos, PlayerId player, double* outCurv, double* outPitchRate, double* outConsumed, double window, int invert) {
    double windowOrig = window; // сохранён до негейта
    double quarter    = window * 0.25;

    Vector3 t0 = GetRoadTangent(pos);
    if (invert) {
        t0.x    = -t0.x;
        t0.y    = -t0.y;
        t0.z    = -t0.z;
        window  = -window;
        quarter = -quarter;
    }
    Vector3 t0h = t0;
    t0h.z       = 0.0f;
    t0h         = t0h.Normalized();

    PositionId p1 = AdvancePositionForPlayer(player, pos, &quarter, 0);
    Vector3 t1    = GetRoadTangent(p1);
    if (invert) {
        t1.x = -t1.x;
        t1.y = -t1.y;
        t1.z = -t1.z;
    }
    Vector3 t1h  = t1;
    t1h.z        = 0.0f;
    t1h          = t1h.Normalized();
    double dot01 = ((double)t1h.y * t0h.y + (double)t1h.x * t0h.x) + (double)t1h.z * t0h.z;

    PositionId p2 = AdvancePositionForPlayer(player, pos, &window, 0);
    window        = std::fabs(window); // |остаток| полного окна
    Vector3 t2    = GetRoadTangent(p2);
    if (invert) {
        t2.x = -t2.x;
        t2.y = -t2.y;
        t2.z = -t2.z;
    }
    Vector3 t2h  = t2;
    t2h.z        = 0.0f;
    t2h          = t2h.Normalized();
    double dot12 = ((double)t2h.y * t1h.y + (double)t2h.x * t1h.x) + (double)t2h.z * t1h.z;

    // Подмена при |dot01|*4 < |dot12| либо NaN.
    double d = dot01;
    if (!(std::fabs(dot01) * 4.0 >= std::fabs(dot12))) {
        d = dot12 * 0.25;
    }
    double c;
    if (!(d > 1.0)) {
        c = d;
        if (!(d >= -1.0)) {
            c = -1.0; // NaN -> -1 -> acos = pi
        }
    } else {
        c = 1.0;
    }
    double angle = std::acos(c);

    // Знак - крест полных касательных t0 (стартовой) и t1 (0.25-окна),
    // ненормированных; порядок сумм (Z*up.z + Y*up.y) + X*up.x.
    double cx = (double)t1.z * t0.y - (double)t1.y * t0.z;
    double cy = (double)t1.x * t0.z - (double)t1.z * t0.x;
    double cz = (double)t1.y * t0.x - (double)t0.y * t1.x;
    double s  = (cz * gWorldUp.z + cy * gWorldUp.y) + cx * gWorldUp.x;
    if (!(s >= 0.0)) {
        angle = -angle;
    }

    double scale = 4.0 / windowOrig;
    *outCurv     = scale * angle;

    Vector3 n1    = t1.Normalized();
    Vector3 n0    = t0.Normalized();
    *outPitchRate = std::asin((double)n1.z - (double)n0.z) * scale;
    *outConsumed  = windowOrig - window;

    int ret = 0;
    // На 1 ULP больше 0.015707963.
    if (std::fabs(*outCurv) > 0.015707963000000002) { // NaN не проходит
        ret = kLookaheadSharpCurve;
    }
    if (window > windowOrig * 0.5) { // NaN не проходит
        ret |= kLookaheadPathEnds;
    }
    return ret;
}

// Установка позиции игрока на дорожную сеть: свободная проекция точки на
// маршрут и текущий узел игрока.

// 0x405BB0 - индекс узла gNodes, ближайшего к v. Обновление best при
// !(dist >= best): NaN тоже обновляет.
NodeId GetNearestNodeId(const dVector3* v) {
    double best     = 1.0e36;
    int bestIdx     = 0;
    const int count = NodeCount();
    for (int i = 0; i < count; ++i) {
        double dist = Distance(*v, gNodes[i]->mPos);
        if (!(dist >= best)) {
            best    = dist;
            bestIdx = i;
        }
    }
    return NodeId(bestIdx);
}

// 0x40A6D0 - id текущего узла игрока: последний hop, либо узел позиции, либо
// ближайший узел к координатам позиции.
static NodeId GetPlayerCurrentNode(AI_Player* ai) {
    if (ai->mHops.empty()) {
        if (ai->mPosition.mNodeId == -1) {
            dVector3 coords = GetCoordinatesByPosIdD(ai->mPosition);
            return GetNearestNodeId(&coords);
        }
        return ai->mPosition.mNodeId;
    }
    return NodeId(ai->mHops.back().mNodeId); // последний hop
}

NodeId GetPlayerCurrentNodeById(PlayerId player) {
    return GetPlayerCurrentNode(&*player);
}

// Свободная установка позиции: спроецировать точку v на ближайшую дорогу
// маршрута (hops) через FindNearest всех сегментов; текущая дорога
// предпочтительна (её best раздувает порог поиска x1.5+10); снап к текущему узлу
// при dist<0.1; коммит через UpdatePosition.
void SetPlayerPositionFree(PlayerId player, const dVector3* v) {
    static const char* const kName =
        "_setPlayerPosition(PlayerId player, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* ai = &*player;
    Hop* begin    = ai->mHops.data();
    Hop* end      = ai->mHops.data() + ai->mHops.size();

    // Ровно один hop -> узловая позиция этого (последнего) hop'а.
    if (end - begin == 1) {
        PositionId nodePos;
        nodePos.mRoadId     = -1;
        nodePos.mNodeId.mId = end[-1].mNodeId;
        nodePos.mT          = 0.0;
        nodePos.mVectorId   = 0;
        nodePos.mSegmentId  = 0;
        nodePos.mDirFlags   = 0;
        nodePos.mHopIndex   = -1;
        ai->UpdatePosition(&nodePos);
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    // Аккумуляторы FindNearest (running best по всем сегментам маршрута).
    double ioMinDist = DBL_MAX;
    double outT      = 0.0;
    int outVectorId  = 0;
    int segIdx       = 0;

    PositionId best;
    best.mRoadId     = -1;
    best.mNodeId.mId = -1;
    best.mT          = 0.0;
    best.mVectorId   = 0;
    best.mSegmentId  = 0;
    best.mDirFlags   = 0;
    best.mHopIndex   = -1;

    PositionId cand = ai->mPosition; // mRoadId наследуется в сид-проходе

    // Сид от текущей дороги: раздувает порог поиска, предпочитая её сегменты.
    if (cand.mRoadId != -1) {
        dRoad* road = gRoads[cand.mRoadId];
        Hop* f      = FindHopByRoad(begin, end, road);
        if (f != end) {
            dRoad* r       = gRoads[cand.mRoadId];
            const int nSeg = r->SegmentCount();
            for (int s = 0; s < nSeg; ++s) {
                if (r->mSegments[s]->FindNearest(v, &ioMinDist, &outT, &outVectorId)) {
                    segIdx = s;
                }
            }
            cand.mVectorId   = outVectorId;
            cand.mSegmentId  = segIdx;
            cand.mNodeId.mId = -1;
            cand.mT          = outT;
            cand.mHopIndex   = -1;
            cand.mDirFlags   = 0;
            best             = cand;
            ioMinDist        = ioMinDist * 1.5 + 10.0;
            best.mHopIndex   = (int)(f - begin);
        }
    }

    // Два прохода по hops: сначала с сидовым порогом, затем (если ничего не
    // улучшило) с DBL_MAX - гарантированно найти ближайшую дорогу маршрута.
    bool found = false;
    for (;;) {
        if (begin != end) {
            for (Hop* h = begin; h != end; ++h) {
                dRoad* road = h->mRoad;
                if (!road) {
                    continue;
                }
                bool improved  = false;
                const int nSeg = road->SegmentCount();
                for (int s = 0; s < nSeg; ++s) {
                    if (road->mSegments[s]->FindNearest(v, &ioMinDist, &outT, &outVectorId)) {
                        improved = true;
                        segIdx   = s;
                    }
                }
                if (improved) {
                    cand.mRoadId     = road->mId;
                    cand.mVectorId   = outVectorId;
                    cand.mSegmentId  = segIdx;
                    cand.mNodeId.mId = -1;
                    cand.mT          = outT;
                    cand.mHopIndex   = -1;
                    cand.mDirFlags   = 0;
                    best             = cand;
                    best.mHopIndex   = (int)(h - begin);
                    // Реверс-бит: узел hop'а совпал с концом дороги?
                    if (gNodes[h->mNodeId] == road->mEndNode) {
                        best.mDirFlags |= kPositionReversed;
                    } else {
                        best.mDirFlags &= ~kPositionReversed;
                    }
                    found = true;
                }
            }
            if (found) {
                break;
            }
        }
        if (begin == end) {
            break;
        }
        ioMinDist   = DBL_MAX;
        outT        = 0.0;
        outVectorId = 0;
        segIdx      = 0;
    }

    // Ничего не спроецировалось -> глобальный фолбэк по точке.
    if (best.mRoadId == -1) {
        best = GetPositionIdFromV(v);
    }

    // Снап к текущему узлу игрока при близости координат (dist < 0.1).
    if (begin != end) {
        const NodeId nodeIdx = GetPlayerCurrentNode(ai);
        dNode* node          = gNodes[nodeIdx];
        double dist          = Distance(GetCoordinatesByPosIdD(best), node->mPos);
        // Снап при dist < 0.1 (NaN не снапит).
        if (dist < 0.1) {
            best.mNodeId = GetPlayerCurrentNode(ai);
        }
    }

    // Валидация + коммит.
    if (!PositionLooksValid(best)) {
        AimsInvalidId(16290, best);
    }
    ai->UpdatePosition(&best);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Фатальный ассерт неверного RoomId: "(%d)" + printAimsLog (severity 100
// завершает игру).
static void AimsInvalidRoomId(int line, int room) {
    sprintf(gAimsIntIdScratch, "(%d)", room);
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "RoomId", gAimsIntIdScratch);
}

// Спроецировать точку v на сегменты комнаты через FindNearest; PositionId из
// mRoadIdx/mSegIdx лучшего сегмента + outT/outVectorId. Пустая комната ->
// невалидная позиция.
PositionId GetPositionIdInRoom(RoomId room, const dVector3* v) {
    static const char* const kName = "getPositionId(RoomId room, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (room < 0 || (uint32)room >= (uint32)RoomCount()) {
        AimsInvalidRoomId(14790, room);
    }

    double ioMinDist = DBL_MAX;
    double outT      = 0.0;
    int outVectorId  = 0;
    int bestSeg      = 0;

    dRoom* r = GetRoom(room);
    if (r->mSegments.empty()) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return PositionId();
    }

    const int nSeg = (int)r->mSegments.size();
    for (int s = 0; s < nSeg; ++s) {
        if (r->mSegments[s]->FindNearest(v, &ioMinDist, &outT, &outVectorId)) {
            bestSeg = s;
        }
    }

    dRoadSegmentBase* seg = GetRoom(room)->mSegments[bestSeg];
    PositionId p;
    p.mT          = outT;
    p.mNodeId.mId = -1;
    p.mHopIndex   = -1;
    p.mRoadId     = seg->mRoadIdx;
    p.mVectorId   = outVectorId;
    p.mSegmentId  = seg->mSegIdx;
    p.mDirFlags   = 0;
    if (!PositionLooksValid(p)) {
        AimsInvalidId(14803, p);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return p;
}

PositionId GetPositionIdInRoomF(RoomId room, Vector3 v) {
    static const char* const kName = "getPositionId(RoomId room, vrVector _v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (room < 0 || (uint32)room >= (uint32)RoomCount()) {
        AimsInvalidRoomId(14878, room);
    }
    dVector3 dv;
    dv.x         = v.x;
    dv.y         = v.y;
    dv.z         = v.z;
    PositionId r = GetPositionIdInRoom(room, &dv);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return r;
}

// 0x480070 - id узла, общего для двух дорог: перебор пары {mStartNode,
// mEndNode} дороги roadA против той же пары дороги roadB; первый совпавший
// dNode* -> его mId. Нет общего узла (или любой roadId == -1) -> NodeId(-1).
static NodeId GetCommonNodeId(int roadA, int roadB) {
    if (roadA != -1 && roadB != -1) {
        dNode* const* nodesA = &gRoads[roadA]->mStartNode; // {mStartNode, mEndNode}
        dNode* const* nodesB = &gRoads[roadB]->mStartNode;
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                if (nodesA[i] == nodesB[j]) {
                    return NodeId(nodesA[i]->mId);
                }
            }
        }
    }
    return NodeId(-1);
}

// 0x43CDC0 - установка позиции вдоль маршрута: продвинуть текущую позицию на
// +-5.0, спроецировать точку v на диапазон маршрута [назад..вперёд] через
// FindClosestOnHops, снап к текущему узлу и гейт по расстоянию до цели; фолбэк
// на свободную проекцию.
static void SetPlayerPositionLimited(PlayerId player, const dVector3* v) {
    static const char* const kName =
        "_setPlayerPositionLimited(PlayerId player, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* ai          = &*player;
    std::vector<Hop>* hops = &ai->mHops;
    Hop* begin             = ai->mHops.data();
    Hop* end               = ai->mHops.data() + ai->mHops.size();

    if (begin == end) {
        // Пустой маршрут -> свободная проекция точки на дороги.
        SetPlayerPositionFree(player, v);
    } else {
        // Продвинуть текущую позицию вперёд (+5.0) и назад (-5.0) вдоль
        // маршрута; sendmessage=0 (без onNodePass/коммита).
        const double kAdvDist = 5.0;
        double distFwd        = kAdvDist;
        PositionId fwd        = AdvancePositionForPlayer(player, ai->mPosition, &distFwd, 0);
        double distBwd        = -kAdvDist;
        PositionId bwd        = AdvancePositionForPlayer(player, ai->mPosition, &distBwd, 0);

        // Оба конца должны остаться на своих hop'ах: дорога или узел совпал с
        // hop'ом-подсказкой (mHopIndex).
        bool fwdValid = PositionMatchesHintHop(*hops, fwd);
        if (!fwdValid) {
            FindPositionInHops(hops, fwd);
            SetPlayerPositionFree(player, v);
        } else {
            bool bwdValid = PositionMatchesHintHop(*hops, bwd);
            if (!bwdValid) {
                FindPositionInHops(hops, bwd);
                SetPlayerPositionFree(player, v);
            } else {
                // Оба конца валидны -> проекция v на диапазон [bwd..fwd].
                PositionId outP;
                double md = DBL_MAX;
                FindClosestOnHops(v, &md, hops, &outP, bwd, fwd);

                // Снап к текущему узлу игрока при dist < 0.1 (NaN не снапит).
                const NodeId nodeIdx = GetPlayerCurrentNodeById(player);
                dNode* curNode       = gNodes[nodeIdx];
                double distNode      = Distance(GetCoordinatesByPosIdD(outP), curNode->mPos);
                if (distNode < 0.1) {
                    outP.mNodeId = GetPlayerCurrentNodeById(player);
                }

                // Валидация.
                if (!PositionLooksValid(outP)) {
                    AimsInvalidId(16029, outP);
                }

                // Расстояние закоммиченной позиции до целевой точки v.
                dVector3 cc = GetCoordinatesByPosIdD(outP);
                double ex   = cc.x - v->x;
                double ey   = cc.y - v->y;
                double ez   = cc.z - v->z;
                double dist = Distance(cc, *v);
                // dist > 50.0 -> свободная проекция; иначе dist <= 3.0 или
                // sqrt(dy²+dx²) >= dz -> коммит. NaN уходит в коммит.
                if (dist > 50.0) {
                    SetPlayerPositionFree(player, v);
                } else if (!(dist > 3.0) ||
                           sqrt(ey * ey + ex * ex) >= ez) {
                    ai->UpdatePosition(&outP);
                } else {
                    SetPlayerPositionFree(player, v);
                }
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x43E510 - установка позиции с учётом комнаты: есть маршрут либо комната
// невалидна/пуста -> свободная проекция; иначе проекция точки на сегменты
// комнаты (GetPositionIdInRoom) + коммит.
static void SetPlayerPositionInRoom(RoomId room, PlayerId player, const dVector3* v) {
    static const char* const kName =
        "_setPlayerPosition(RoomId room, PlayerId player, dvector3 const & v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* ai = &*player;
    // При непустом маршруте GetRoom не трогается.
    if (!ai->mHops.empty() ||
        room == RoomId() || GetRoom(room)->mSegments.empty()) {
        SetPlayerPositionFree(player, v);
    } else {
        PositionId roomPos = GetPositionIdInRoom(room, v);
        if (!PositionLooksValid(roomPos)) {
            AimsInvalidId(16313, roomPos);
        }
        ai->UpdatePosition(&roomPos);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Общий хвост обёрток: при смене дороги (before.mRoadId != after.mRoadId)
// вызвать геймплейный onNodePass(player, общий-узел, дельта-координат).
static void SetPlayerPositionOnNodePassIfRoadChanged(PlayerId player,
    const PositionId& before,
    const PositionId& after) {
    if (before.mRoadId == after.mRoadId) {
        return;
    }
    dVector3 oldC = GetCoordinatesByPosIdD(before);
    dVector3 newC = GetCoordinatesByPosIdD(after);
    dVector3 delta;
    delta.x                 = newC.x - oldC.x;
    delta.y                 = newC.y - oldC.y;
    delta.z                 = newC.z - oldC.z;
    const NodeId commonNode = GetCommonNodeId(before.mRoadId, after.mRoadId);
    OnNodePass(player, commonNode, delta);
}

// Снимок позиции -> limited ? вдоль маршрута : свободная проекция -> повторный
// снимок -> при смене дороги onNodePass. GetRoadParameters без использования
// результата - ради state-dump и ассертов.
void SetPlayerPosition(PlayerId player, const dVector3* pos, char limited) {
    static const char* const kName =
        "setPlayerPosition(PlayerId player, dvector3 const & v, bool limited)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    PositionId before = player->mPosition;
    LocalRoadParameters rpBefore;
    GetRoadParameters(player->mPosition, &rpBefore);

    if (limited) {
        SetPlayerPositionLimited(player, pos);
    } else {
        SetPlayerPositionFree(player, pos);
    }

    PositionId after = player->mPosition;
    LocalRoadParameters rpAfter;
    GetRoadParameters(player->mPosition, &rpAfter);

    SetPlayerPositionOnNodePassIfRoadChanged(player, before, after);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Снимок -> (!limited || маршрут пуст) ? room-проекция : вдоль маршрута ->
// повторный снимок -> при смене дороги onNodePass.
void SetPlayerPositionByRoom(RoomId room, PlayerId player, const dVector3* pos, char limited) {
    static const char* const kName =
        "setPlayerPosition(RoomId room, PlayerId player, dvector3 const & v, "
        "bool limited)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* ai     = &*player;
    PositionId before = player->mPosition;
    LocalRoadParameters rpBefore;
    GetRoadParameters(player->mPosition, &rpBefore);

    if (!limited || ai->mHops.empty()) {
        SetPlayerPositionInRoom(room, player, pos);
    } else {
        SetPlayerPositionLimited(player, pos);
    }

    PositionId after = player->mPosition;
    LocalRoadParameters rpAfter;
    GetRoadParameters(player->mPosition, &rpAfter);

    SetPlayerPositionOnNodePassIfRoadChanged(player, before, after);

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// AI-трафик: смена полос. changeLanes - живой тик (updateWorld и MP-синхрон):
// арбитр AiLaneDecision решает, куда AI-машине держаться, при смене уходит
// vrPlayerMessage.

static int gChangeLanesTick = 0; // 0x68D1CC

// 0x420DB0 - мировая позиция игрока для AI-логики: кабина (mCabPos) при
// flags&1, иначе тягач (mPositionCoords).
static dVector3 AiPlayerWorldPos(AI_Player* ai) {
    const dVector3* src = (ai->mFlags & AI_Player::kFlagVrDriven) ? &ai->mCabPos : &ai->mPositionCoords;
    return *src;
}

// 0x4205B0 - арбитр полосы: на ближайшем впереди по маршруту узле-развилке
// (>2 дорог) сравнить касательные дороги подхода на +-8.0 от узловой позиции;
// знак z кросса -> kVrMsgLaneRight/Left/Straight. kVrMsgLaneFree - смены нет
// (терминал/далеко/спец-условие).
static int AiLaneDecision(AI_Player* ai) {
    std::vector<Hop>* hops = &ai->mHops;
    Hop* begin             = ai->mHops.data();
    // Hop сразу за тем, что содержит текущую позицию.
    Hop* hop = begin + (FindPositionInHops(hops, ai->mPosition) + 1);
    if (hop->mRoad == nullptr) {
        return kVrMsgLaneFree;
    }

    // Идти вперёд по hop'ам до узла-развилки (mList14+mList20 > 2) или терминала.
    int nodeId;
    for (;;) {
        nodeId      = hop->mNodeId;
        dNode* node = gNodes[nodeId];
        int conn    = (int)node->mList20.size() + (int)node->mList14.size();
        if (conn > 2) {
            break;
        }
        Hop* next = hop + 1;
        if (next->mRoad == nullptr) {
            return kVrMsgLaneFree;
        }
        hop = next;
    }

    // Считать дороги узла, чей первый сегмент без kFlagHighway.
    dNode* junction     = gNodes[nodeId];
    int nonHighwayCount = 0;
    for (int L = 0; L < 2; ++L) {
        const std::vector<dRoad*>& list = (L == 0) ? junction->mList14 : junction->mList20;
        const int n                     = (int)list.size();
        for (int k = 0; k < n; ++k) {
            dRoadSegmentBase* seg0 = list[k]->mSegments[0];
            if ((seg0->mFlags & dRoadSegmentBase::kFlagHighway) == 0) {
                ++nonHighwayCount;
            }
        }
    }

    // Узловая позиция на дороге подхода (hop->mRoad) со стороны развилки.
    dRoad* road = hop->mRoad;
    PositionId jpos;
    if (nodeId == road->mStartNode->mId) {
        jpos = GetRoadPosition(road->mId);
    } else if (nodeId == road->mEndNode->mId) {
        jpos = GetRoadEndPosition(road->mId);
        jpos.mDirFlags |= kPositionReversed;
    }

    // Далеко от развилки -> смены нет (NaN продолжает).
    const dVector3* vsrc = (ai->mFlags & AI_Player::kFlagVrDriven) ? &ai->mCabPos : &ai->mPositionCoords;
    dVector3 vpos        = *vsrc;
    if (Distance(vpos, GetCoordinatesByPosIdD(jpos)) > 128.0) {
        return kVrMsgLaneFree;
    }

    // Продвинуть узловую позицию вперёд (+8.0) и назад (-8.0) вдоль маршрута.
    // Хендл - end() пула: AdvancePositionInRoute его не разыменовывает, запись
    // берётся из отдельного аргумента ai.
    const PlayerId pool = gPlayersPool.end();
    double dist8        = 8.0;
    PositionId fwdPos   = AdvancePositionInRoute(pool, ai, jpos, &dist8, 0);
    double distN8       = -8.0;
    PositionId bwdPos   = AdvancePositionInRoute(pool, ai, jpos, &distN8, 0);

    // Оба конца не хайвей + ровно 2 не-хайвей дороги узла -> смены нет.
    LocalRoadParameters rp;
    GetRoadParameters(bwdPos, &rp);
    if ((rp.mFlags & dRoadSegmentBase::kFlagHighway) == 0) {
        GetRoadParameters(fwdPos, &rp);
        if ((rp.mFlags & dRoadSegmentBase::kFlagHighway) == 0 && nonHighwayCount == 2) {
            return kVrMsgLaneFree;
        }
    }

    // Касательные дорог в двух пробах, спроецированные на плоскость (z=0) и
    // нормализованные; знак z их кросса решает сторону.
    dVector3 a     = GetRoadTangentD(fwdPos);
    dVector3 b     = GetRoadTangentD(bwdPos);
    a.z            = 0.0;
    b.z            = 0.0;
    double fa      = 1.0 / sqrt(a.x * a.x + a.y * a.y);
    a.x            = fa * a.x;
    a.y            = a.y * fa;
    double fb      = 1.0 / sqrt(b.x * b.x + b.y * b.y);
    b.x            = fb * b.x;
    b.y            = b.y * fb;
    dVector3 cross = DVec3Cross(&a, &b);
    if (cross.z > 0.1) {
        return kVrMsgLaneRight;
    }
    if (cross.z >= -0.1) {
        return kVrMsgLaneStraight;
    }
    return kVrMsgLaneLeft;
}

// Тик смены полос: обойти PlayersPool, для каждой
// AI-машины (не главный игрок, слот VR заспавнен, маршрут не исчерпан, ближе
// 100 ед. к gAiActivityCenter) пересчитать полосу; при смене послать
// vrPlayerMessage и обновить mLaneCode.
void ChangeLanes() {
    static const char* const kName = "changeLanes()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    ++gChangeLanesTick;
    // Конец пула читается один раз.
    const PlayerId poolEnd = gPlayersPool.end();
    for (PlayerId i = gPlayersPool.begin(); i != poolEnd; ++i) {
        AI_Player* ai = &*i;
        if (!ai) {
            continue;
        }
        if (ai->mVrId == -1) {
            continue;
        }
        if (!AiVrSlotSpawned(ai->mVrId)) {
            continue;
        }
        if (ai->mRole == kRoleHuman) {
            continue; // главный игрок
        }
        if (IsRouteFinishedForPlayer(i)) {
            continue;
        }
        double dist = Distance(AiPlayerWorldPos(ai), gAiActivityCenter);
        // Пропуск при dist >= 100, NaN обрабатывается.
        if (dist >= 100.0) {
            continue;
        }
        int newLane = AiLaneDecision(ai);
        if (ai->mLaneCode == newLane) {
            continue;
        }
        VrPlayerMessage(i, newLane, nullptr);
        ai->mLaneCode = newLane;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Финальные пассы загрузки уровня.

void dRoad_InitName(dRoad* road) {
    char name[128];
    std::sprintf(name, "$$$_road_%d", road->mId);
    AssignCString(road->mName, name);
}

void dRoad_InitNames() {
    for (dRoad* road : gRoads) {
        dRoad_InitName(road);
    }
}

// 0x4844E0 - один проход сброса: slot 0 -> mRouteCost[0]/[1], slot 1 ->
// mRouteCost[2]/[3].
static void ResetAiRouteTablesPass(int slot) {
    const int nodeCount = NodeCount();

    for (dNode* node : gNodes) {
        delete[] node->mRouteTables[slot];
        node->mRouteTables[slot] = 0;
        // Изолированному узлу таблица не положена.
        if ((node->mFlags & dNode::kFlagIsolated) == 0) {
            node->mRouteTables[slot] = new uint8[nodeCount];
            std::memset(node->mRouteTables[slot], dNode::kRouteCodeUnknown, (size_t)nodeCount);
        }
    }

    for (dRoad* road : gRoads) {
        // Пишутся только mCost и mCached, паддинг слота не трогается.
        // Проход slot трогает пару слотов: 2*slot и 2*slot+1.
        for (int half = 0; half < 2; ++half) {
            dRoadRouteCostSlot& conn = road->mRouteCost[2 * slot + half];
            conn.mCost               = 0.0;
            conn.mCached             = 0;
        }
    }
}

void ResetAiRoutePasses() {
    for (int slot = 0; slot < 2; ++slot) {
        ResetAiRouteTablesPass(slot);
    }
}

void ResetAiRouteTables() {
    gNodeRouteCosts.assign((size_t)NodeCount(), DBL_MAX);
    ResetAiRoutePasses();
}

void BuildRoomAdjacentRoads() {
    // Шаг 1: дорога попадает в список каждой комнаты, которой принадлежит хоть
    // один её сегмент (дубликаты снимет unique в шаге 3).
    for (dRoad* road : gRoads) {
        for (dRoadSegmentBase* segment : road->mSegments) {
            segment->mRoom->mAdjacentRoads.push_back(road);
        }
    }

    // Шаг 2: развернуть список до соседей - у каждой дороги комнаты взять оба
    // концевых узла и все дороги, что в них сходятся (обе стороны узла).
    for (int r = 0; r < RoomCount(); ++r) {
        dRoom* room = GetRoom(r);

        std::vector<dRoad*> reachable;
        std::vector<dRoad*>& adjacent = room->mAdjacentRoads;
        for (dRoad* road : adjacent) {
            dNode* ends[2] = {road->mStartNode, road->mEndNode};
            for (int e = 0; e < 2; ++e) {
                for (dRoad* starting : ends[e]->mList14) {
                    reachable.push_back(starting);
                }
                for (dRoad* ending : ends[e]->mList20) {
                    reachable.push_back(ending);
                }
            }
        }
        adjacent.insert(adjacent.end(), reachable.begin(), reachable.end());

        // Шаг 3: sort + unique + обрезка хвоста: результат - отсортированное
        // множество указателей, от реализации сортировки не зависит.
        if (!adjacent.empty()) {
            std::sort(adjacent.begin(), adjacent.end(), std::less<dRoad*>());
            const auto newEnd = std::unique(adjacent.begin(), adjacent.end());
            adjacent.resize(static_cast<size_t>(newEnd - adjacent.begin()));
        }
    }
}

namespace {

// PositionId() без учёта mHopIndex. NaN-параметр считается нулём.
int32 IsUndefinedPosition(const PositionId& p) {
    return p.mRoadId == -1 && p.mNodeId.mId == -1 && !(p.mT < 0.0 || p.mT > 0.0) && p.mVectorId == 0 && p.mSegmentId == 0 && p.mDirFlags == 0;
}

} // namespace

int32 FindRoadRoomBlock(const char* roomName, const Vector3* pos, BlockBase** outRoom, PositionId* outPos, int32 allowGlobal) {
    int32 found = 0;
    *outRoom    = nullptr;
    LocalRoadParameters rp;
    const RoomId room = GetRoomIdByName(roomName);
    if (room.mId != -1) {
        *outPos = GetPositionIdInRoomF(room, *pos);
        if (!IsUndefinedPosition(*outPos)) {
            GetRoadParameters(*outPos, &rp);
            *outRoom = BlockContainer::FindBlockByName(nullptr, rp.mRoomName);
            if (*outRoom) {
                found = 1;
            }
        }
    }
    if (*outRoom || !allowGlobal) {
        return found;
    }
    *outPos = GetPositionIdFromVecF(*pos);
    if (IsUndefinedPosition(*outPos)) {
        return found;
    }
    GetRoadParameters(*outPos, &rp);
    *outRoom = BlockContainer::FindBlockByName(nullptr, rp.mRoomName);
    return *outRoom ? 2 : found;
}

int32 IsOneWayRoad(PositionId pos) {
    LocalRoadParameters rp;
    GetRoadParameters(pos, &rp);
    return (rp.mFlags & dRoadSegmentBase::kFlagOneWayMask) != 0 ? 1 : 0;
}

PositionId GetRightDirection(PositionId pos) {
    static const char* const kName = "getRightDirection(PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!PositionLooksValid(pos)) {
        AimsInvalidId(0x46E1, pos);
    }
    AssertPositionRanges(pos, 0x46E1);

    LocalRoadParameters rp;
    GetRoadParameters(pos, &rp);
    if (rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) {
        pos.mDirFlags |= kPositionReversed;
    } else if (rp.mFlags & dRoadSegmentBase::kFlagOneWayForward) {
        pos.mDirFlags &= ~kPositionReversed;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return pos;
}

PositionId GetRightDirectionPlayer(PlayerId player, PositionId pos) {
    static const char* const kName = "getRightDirection(PlayerId player, PositionId pos)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (!pos.IsValid()) {
        AimsInvalidId(0x46F3, pos);
    }
    AssertPositionRanges(pos, 0x46F3);

    PositionId out;
    if (player == gPlayersPool.end()) {
        out = GetRightDirection(pos);
    } else {
        if (IsPlayerIdInvalid(player)) {
            AimsPlayerAssert(0x46F8);
        }
        const DeliveryOrder* const order = GetAiPlayerVehData(&*player);
        if (!order || static_cast<size_t>(order->mDestTownId) >= gTowns.size()) {
            out = GetRightDirection(pos);
        } else {
            LocalRoadParameters rp;
            GetRoadParameters(pos, &rp);
            if (rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) {
                pos.mDirFlags |= kPositionReversed;
            } else if (rp.mFlags & dRoadSegmentBase::kFlagOneWayForward) {
                pos.mDirFlags &= ~kPositionReversed;
            }
            const PositionId dest(gTowns[static_cast<size_t>(order->mDestTownId)]->mUnloadNodeId);
            double cost           = 0.0;
            std::vector<Hop> hops = TraceRouteBetweenPositions(kRouteModeRestricted, pos, dest, &cost);
            NormalizeRouteHopDirections(&hops);
            if (hops.empty()) {
                out = GetRightDirection(pos);
            } else {
                if (hops.front().mFlags & Hop::kHopReversed) {
                    pos.mDirFlags |= kPositionReversed;
                } else {
                    pos.mDirFlags &= ~kPositionReversed;
                }
                out = pos;
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return out;
}
