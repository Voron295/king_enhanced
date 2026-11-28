// Загрузчик дорожной сети Way::LoadAllFiles: анкерный контейнер, резолв анкеров
// в узлы, сборка дорог и их финализация.
//
// Анкерный контейнер - std::list<AnchorNode>, живёт один вызов LoadAllFiles.
// Записи хранят прямые AnchorNode* - адреса элементов списка стабильны при
// вставках. find - не равенство позиций, а близость: первый узел в 0.1
// евклидова расстояния (NaN тоже матчит).

#include "game/road/Way.h"

#include "core/GameHeap.h"
#include "core/StringCompare.h"
#include "core/common.h"
#include "game/ai/Player.h" // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/road/Road.h"
#include "game/road/RoadBSpline.h"
#include "game/road/RoadGlobals.h"
#include "game/road/RoadSegmentB.h"
#include "game/road/WayRegistry.h"
#include "game/world/WorldLoad.h" // DrawLoadingBarSkip3
#include "io/FilePath.h"
#include "math/dVector3.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <new>
#include <string>
#include <vector>

static uint32 gWayByteCount = 0; // 0x68D1C4

// Счётчик тиков полосы загрузки; BuildRoadFromAnchors дёргает
// DrawLoadingBarSkip3 каждые 64 дороги.
static uint32 gLoadBarCounter = 0; // 0x68D108

// Анкерный контейнер

struct AnchorNode;

// Запись сегмента в анкере: сегмент + оба анкера-конца. Обе записи (в узле A и
// в узле B) идентичны: {seg, nodeA, nodeB}.
struct AnchorRec {
    dRoadSegmentBase* mSeg;
    AnchorNode* mAnchorA;
    AnchorNode* mAnchorB;
};

// Анкер - точка, в которой сходятся концы сегментов.
struct AnchorNode {
    uint32 mVisited = 0;             // visited-бит сборщика дорог
    dVector3 mPos {};                // ключ (позиция конца сегмента)
    dNode* mResolved = nullptr;      // привязанный узел (пишет ResolveAnchors)
    std::vector<AnchorRec> mRecords; // записи {seg, anchorA, anchorB}
    dRoom* mRoom       = nullptr;
    WayModule* mModule = nullptr;
};

using AnchorList = std::list<AnchorNode>;

// find-or-create анкер по позиции: первый узел в 0.1 евклидова расстояния
// (NaN матчит), иначе новый узел в конец списка; room/module пишутся в новый узел.
static AnchorNode* FindOrCreateAnchor(AnchorList& anchors, const dVector3* pos, dRoom* room, WayModule* module) {
    for (AnchorNode& it : anchors) {
        double dist = Distance(*pos, it.mPos);
        if (!(dist >= 0.1)) { // NaN тоже сюда
            return &it;
        }
    }
    AnchorNode& n = anchors.emplace_back();
    n.mPos        = *pos;
    n.mRoom       = room;
    n.mModule     = module;
    return &n;
}

// 0x405C50 - анкеры обоих концов сегмента (GetPointAt t=0 и t=1, последний
// вектор) + запись {seg, A, B} в вектор каждого анкера.
static void RegisterSegmentEndpoints(AnchorList& anchors, dRoadSegmentBase* seg, dRoom* room, WayModule* module) {
    dVector3 a = seg->GetPointAt(0.0, 0);
    dVector3 b = seg->GetPointAt(1.0, seg->VectorCount() - 1);

    AnchorNode* na = FindOrCreateAnchor(anchors, &a, room, module);
    AnchorNode* nb = FindOrCreateAnchor(anchors, &b, room, module);

    AnchorRec rec;
    rec.mSeg     = seg;
    rec.mAnchorA = na;
    rec.mAnchorB = nb;
    na->mRecords.push_back(rec);
    nb->mRecords.push_back(rec);
}

// CRC-32 файлов .way

// Таблица CRC-32 (полином 0x04C11DB7, старший бит первым).
static uint32 gCrc32Table[256];

// 0x488370
static void BuildCrc32Table() {
    for (uint32 i = 0; i < 256; ++i) {
        uint32 c = i << 24;
        for (int k = 0; k < 8; ++k) {
            c = (c & 0x80000000) ? ((c << 1) ^ 0x04C11DB7) : (c << 1);
        }
        gCrc32Table[i] = c;
    }
}

// 0x4883B0 - таблица строится при первом вызове (гейт - её элемент 1).
static void Crc32Update(uint32* crc, const uint8* data, int32 count) {
    if (gCrc32Table[1] == 0) {
        BuildCrc32Table();
    }
    uint32 c = *crc;
    for (int32 i = 0; i < count; ++i) {
        c = (c << 8) ^ gCrc32Table[(c >> 24) ^ data[i]];
    }
    *crc = c;
}

// 0x4886E0 - дописать файл в бегущий CRC (в конце инверсия)
// и счётчик байт. Возврат: 0, 1 - файл не открылся, 2 - нет памяти.
static int Crc32File(uint32* crc, uint32* byteCount, const char* filename) {
    uint8* buf = static_cast<uint8*>(malloc(0x4000));
    if (!buf) {
        return 2;
    }
    FILE* const file = FilePath::OpenFile(filename, "rb");
    if (!file) {
        free(buf);
        return 1;
    }
    int32 n = static_cast<int32>(fread(buf, 1, 0x4000, file));
    while (n != 0) {
        *byteCount += n;
        Crc32Update(crc, buf, n);
        n = static_cast<int32>(fread(buf, 1, 0x4000, file));
    }
    *crc = ~*crc;
    fclose(file);
    free(buf);
    return 0;
}

// Построение сегмента из записи-источника

// Класс B (кривые): B-сплайн из точек + цикл билдера кривой.
static dRoadSegmentBase* CreateSegmentClassB(WaySegmentRecord* rec) {
    dRoadSegmentB* seg = new dRoadSegmentB;

    dRoadBSpline bspline = RoadBSplineFromPoints(rec->mPoints.data());
    std::vector<dRoadVecPoly> curveRecs;
    bspline.BuildCurveRecords(&curveRecs);

    // Билдер каждой кривой из записи (dRoadVecPoly) + append.
    dRoadCurve curve;
    for (dRoadVecPoly& r : curveRecs) {
        curve.Build(&r);
        seg->mCurves.push_back(curve);
    }
    return seg;
}

// Класс A (полилиния): пред-проход геометрии (вырожденное ребро < 1e-10 ->
// удаление точки с рестартом; ребро > 10000 -> warn) + new + ctor (база +
// mData). Вырожденность - !(len>=1e-10) (NaN удаляет), warn - len>10000 (NaN
// не варнит).
static dRoadSegmentBase* CreateSegmentClassA(WaySegmentRecord* rec, const char* warnName) {
    // Пред-проход: удаление вырожденных рёбер; после каждого удаления обход
    // начинается с первой точки.
    std::vector<dVector3>& points = rec->mPoints;
    size_t idx                    = 0;
    while (idx + 1 < points.size()) {
        const dVector3& p = points[idx];
        const dVector3& q = points[idx + 1];
        double len        = Distance(q, p);
        if (!(len >= 1.0e-10)) {
            points.erase(points.begin() + static_cast<ptrdiff_t>(idx + 1));
            idx = 0;
            continue;
        }
        if (len > 10000.0) {
            char msg[128];
            sprintf(msg, "%d [%g %g %g]  [%g %g %g]", static_cast<int32>(idx), p.x, p.y, p.z, q.x, q.y, q.z);
            PrintAimsLog(563, 100, kAiMainFile, kAiMainId, 1771, "Erroneous Bline segment data found ", warnName, msg);
        }
        ++idx;
    }

    // Пред-проход мог оставить одну точку
    if (rec->mPoints.size() < 2) {
        PrintAimsLog(563, 1, kAiMainFile, kAiMainId, 1789, "Empty or single-point road segment found (1)", warnName, gPoolFreeListsText);
    }

    return new dRoadSegment(rec->mPoints);
}

// Резолв анкеров в узлы, сборка дорог из цепочек анкеров и финализация
// (индексы сегментов, длины дорог, AABB).

// Уникальное имя "$$$_<prefix>_<N>" в общий скретч-буфер; счётчик
// gNodeNameCounter общий с createNewPlayer и др. Буфер перезаписывается каждым
// вызовом - вызыватель тут же копирует имя в узел ctor'ом dNode.
char* GetNewNodeName(const char* prefix) {
    static char dest[0x80];
    sprintf(dest, "$$$_%s_%d", prefix, gNodeNameCounter);
    ++gNodeNameCounter;
    return dest;
}

// 0x4882F0 - расширить AABB {min, max} точкой pt. min пишется при
// !(pt >= min) (NaN тоже пишет); max - при pt > max (NaN и равенство не пишут).
static void AabbMerge(dVector3* aabbMin, const dVector3* pt) {
    dVector3* mn = aabbMin;
    dVector3* mx = aabbMin + 1;
    if (!(pt->x >= mn->x)) {
        mn->x = pt->x;
    }
    if (!(pt->y >= mn->y)) {
        mn->y = pt->y;
    }
    if (!(pt->z >= mn->z)) {
        mn->z = pt->z;
    }
    if (pt->x > mx->x) {
        mx->x = pt->x;
    }
    if (pt->y > mx->y) {
        mx->y = pt->y;
    }
    if (pt->z > mx->z) {
        mx->z = pt->z;
    }
}

// Шаг сэмплирования bbox: FinalizeRoads гоняет им StepVector вдоль каждого
// сегмента.
static const double kBboxSampleStep = 0.05001;

// 0x405B30 - первый узел gNodes в 0.1 евклидова расстояния от pos без
// kFlagIsolated (NaN матчит). Возврат узла или nullptr.
static dNode* FindNodeForAnchor(dVector3 pos) {
    for (dNode* n : gNodes) {
        double dist = Distance(pos, n->mPos);
        if (!(dist >= 0.1) && (n->mFlags & dNode::kFlagIsolated) == 0) {
            return n;
        }
    }
    return nullptr;
}

// 0x405D50 - собрать дорогу(и) из цепочек анкеров, начиная с anchor
// (рекурсивно). Идёт по записям anchor'а; для каждого
// неиспользованного сегмента (без kFlagUsed) строит dRoad, шагая по
// пасс-тру анкерам (ровно 2 записи, без узла) до анкера с узлом; сегменты
// против направления дороги разворачивает. Затем рекурсия от конечного анкера
// + push дороги в gRoads и в списки узлов концов.
static void BuildRoadFromAnchors(AnchorNode* anchor) {
    if (anchor->mVisited != 0) {
        return; // уже посещён
    }
    if ((gLoadBarCounter & 0x3F) == 0) {
        DrawLoadingBarSkip3();
    }
    ++gLoadBarCounter;

    dNode* startNode    = anchor->mResolved;
    AnchorRec* recStart = anchor->mRecords.data();
    anchor->mVisited |= 1;
    AnchorRec* recEnd = anchor->mRecords.data() + anchor->mRecords.size();

    for (AnchorRec* rec = recStart; rec != recEnd; ++rec) {
        if (rec->mSeg->mFlags & dRoadSegmentBase::kFlagUsed) {
            continue; // сегмент уже вошёл в другую дорогу
        }

        dRoad* road      = new dRoad;
        road->mStartNode = startNode;

        // Обход цепочки анкеров от anchor до анкера с узлом.
        AnchorNode* cur = anchor;
        AnchorRec* cr   = rec;
        dNode* endNode  = nullptr;
        while (true) {
            dRoadSegmentBase* s = cr->mSeg;
            if (s->mFlags & dRoadSegmentBase::kFlagUsed) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 1413, "Internal error", gPoolFreeListsText, gPoolFreeListsText);
            }
            s->mFlags |= dRoadSegmentBase::kFlagUsed;

            if (cr->mAnchorA == cur) {
                cur = cr->mAnchorB;
            } else if (cr->mAnchorB == cur) {
                cur = cr->mAnchorA;
                s->Reverse(); // сегмент против направления дороги
            } else {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 1426, "Internal error", gPoolFreeListsText, gPoolFreeListsText);
            }

            road->mSegments.push_back(s);

            endNode = cur->mResolved;
            if (endNode != nullptr) {
                break; // дорога кончается в узле
            }
            // Пасс-тру анкер (2 записи, без узла): выбрать другую запись.
            AnchorRec* r0 = cur->mRecords.data();
            if (s == r0->mSeg) {
                cr = r0 + 1; // текущий = записи[0] -> продолжить записью[1]
            } else {
                cr = r0;     // продолжить записью[0]
                // Ассерт: обе записи ссылаются на один сегмент.
                if (r0->mSeg == r0[1].mSeg) {
                    PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 1446, "Internal error", gPoolFreeListsText, gPoolFreeListsText);
                }
            }
        }

        road->mEndNode = endNode;
        BuildRoadFromAnchors(cur);          // рекурсия от конечного анкера
        gRoads.push_back(road);
        startNode->mList14.push_back(road); // дороги, начинающиеся в startNode
        endNode->mList20.push_back(road);   // дороги, кончающиеся в endNode
    }
}

// 0x4060E0 - пасс 1: каждому анкеру привязать dNode (найти близкий без флага 8
// либо, если у анкера не ровно 2 сегмента, создать авто-узел "anode"); пасс 2 -
// от каждого непосещённого анкера с узлом собрать дороги, рестарт сканирования
// с головы после каждой сборки.
static void ResolveAnchorsToNodes(AnchorList& anchors) {
    // Пасс 1: резолв.
    for (AnchorNode& a : anchors) {
        dNode* node = FindNodeForAnchor(a.mPos);
        if (!node) {
            if ((int)a.mRecords.size() != 2) {
                dNode* nn = new dNode(GetNewNodeName("anode"));
                gNodes.push_back(nn);
                nn->mRoom   = a.mRoom;
                nn->mModule = a.mModule;
                nn->mPos    = a.mPos;
                node        = nn;
            }
        }
        a.mResolved = node;
    }

    // Пасс 2: сборка дорог (рестарт с головы после каждой BuildRoad).
    while (true) {
        auto a = anchors.begin();
        while (a != anchors.end() && !(a->mVisited == 0 && a->mResolved != nullptr)) {
            ++a;
        }
        if (a == anchors.end()) {
            break;
        }
        BuildRoadFromAnchors(&*a);
    }
}

// 0x4062B0 - по каждой дороге: (1) пронумеровать сегменты (seg->mSegIdx) и
// сложить их в список комнаты (dRoom::mSegments); (2) mLength = сумма
// TotalLength сегментов, mCumLength = накопленная длина сети; (3) AABB дороги
// сэмплированием сегментов через StepVector + getCoordinatesByPosIdD + AabbMerge.
static void FinalizeRoads() {
    double cum  = 0.0; // накопитель длины по всей сети (переживает итерации)
    int roadIdx = 0;
    for (dRoad* road : gRoads) {
        // (1) индекс сегмента + вставка в список комнаты.
        int segIdx = 0;
        for (dRoadSegmentBase* seg : road->mSegments) {
            seg->mSegIdx = segIdx;
            seg->mRoom->mSegments.push_back(seg);
            seg->mRoadIdx = roadIdx; // обратная ссылка сегмент -> индекс дороги
            ++segIdx;
        }

        // (2) длина дороги (сумма TotalLength) + накопленная длина сети.
        double len = 0.0;
        {
            int n = static_cast<int>(road->mSegments.size());
            for (int k = 0; k < n; ++k) {
                len = road->mSegments[k]->TotalLength() + len;
            }
        }
        road->mLength    = len;
        cum              = cum + road->mLength;
        road->mCumLength = cum;

        // (3) AABB: по каждому сегменту шагать StepVector от (t=0, vec=0),
        //     сэмплируя координаты в каждой достигнутой точке.
        int segCount = static_cast<int>(road->mSegments.size());
        for (int si = 0; si < segCount; ++si) {
            PositionId v27;
            v27.mRoadId     = roadIdx;
            v27.mNodeId.mId = -1;
            v27.mT          = 0.0;
            v27.mVectorId   = 0;
            v27.mSegmentId  = si;
            v27.mDirFlags   = 0;
            v27.mHopIndex   = -1;

            int r = road->mSegments[si]->StepVector(&v27.mT, kBboxSampleStep, &v27.mVectorId);
            while (r == 0) {
                dVector3 coord = GetCoordinatesByPosIdD(v27);
                AabbMerge(&road->mBBoxMin, &coord);
                r = road->mSegments[si]->StepVector(&v27.mT, kBboxSampleStep, &v27.mVectorId);
            }
        }
        ++roadIdx;
    }
}

// Компаратор имён файлов: возрастание, регистронезависимо.
static bool WayNameLess(const std::string& a, const std::string& b) {
    return CompareNoCase(a.c_str(), b.c_str()) < 0;
}

uint32 Way_LoadAllFiles() {
    gWayCrc       = 0xFFFFFFFF;
    gWayByteCount = 0;
    AnchorList anchors;

    // Фаза 0-1: перечислить *.way.
    std::string dir(gWayDirPrefix.data(), gWayDirPrefix.size());
    std::vector<std::string> names;
    for (const FileEntry& file : FilePath::ListFiles(dir.c_str(), "*.way")) {
        names.push_back(dir + file.mName);
    }

    // Фаза 2: детерминированная сортировка по _stricmp-возрастанию (ключи -
    // полные пути, уникальны).
    std::sort(names.begin(), names.end(), WayNameLess);

    // Фаза 3: пер-файловый разбор.
    for (std::string& path : names) {
        DrawLoadingBarSkip3();
        Way src;
        Crc32File(&gWayCrc, &gWayByteCount, path.c_str());
        src.LoadFromFilename(&path[0]);

        for (WayRoom& room : src.mRooms) {
            const char* roomName = room.mName.empty() ? nullptr
                                                      : room.mName.data();
            dRoom* droom         = GetOrCreateDRoom(roomName);
            WayModule* module    = GetOrCreateWayModule(src.mModuleName.data());
            // droom может быть найденным, а не свежим.
            droom->mModuleName = src.mModuleName;

            // --- сегменты комнаты ---
            for (WaySegmentRecord* rec : room.mSegments) {
                if (rec->mPoints.size() <= 1) {
                    PrintAimsLog(563, 1, kAiMainFile, kAiMainId, 1729, "Empty or single-point road segment found", roomName, gPoolFreeListsText);
                }
                // Ширина дороги в начале и конце сегмента
                if (rec->mWidth.size() < 2) {
                    PrintAimsLog(563, 100, kAiMainFile, kAiMainId, 0, "Way: bad WDTH", roomName, gPoolFreeListsText);
                }
                // Кривая класса B строится по четырём контрольным точкам
                if ((rec->mFlags & WaySegmentRecord::kFlagClassB) && rec->mPoints.size() < 4) {
                    PrintAimsLog(563, 100, kAiMainFile, kAiMainId, 0, "Way: bad spline", roomName, gPoolFreeListsText);
                }

                dRoadSegmentBase* seg;
                if (rec->mFlags & WaySegmentRecord::kFlagClassB) {
                    seg = CreateSegmentClassB(rec);
                } else {
                    seg = CreateSegmentClassA(rec, roomName);
                }

                // общий хвост сегмента
                seg->mTrafficClass = rec->mTrafficClass;
                seg->mSideMargin   = rec->mSideMargin;
                seg->mWidthRange   = rec->mWidth;
                seg->mRoom         = droom;
                seg->mModule       = module;

                if (rec->mFlags & WaySegmentRecord::kFlagOneWayForward) {
                    seg->mFlags |= dRoadSegmentBase::kFlagOneWayForward;
                }
                if (rec->mFlags & WaySegmentRecord::kFlagOneWayBackward) {
                    seg->mFlags = (seg->mFlags & ~dRoadSegmentBase::kFlagOneWayMask) | dRoadSegmentBase::kFlagOneWayBackward;
                }
                if (rec->mFlags & WaySegmentRecord::kFlagHighway) {
                    seg->mFlags |= dRoadSegmentBase::kFlagHighway;
                }
                if (rec->mFlags & WaySegmentRecord::kFlagHidden) {
                    seg->mFlags |= dRoadSegmentBase::kFlagHidden;
                }
                if (rec->mFlags & WaySegmentRecord::kFlagClosed) {
                    seg->mFlags |= dRoadSegmentBase::kFlagClosed | dRoadSegmentBase::kFlagClosedPermanent;
                }

                module->mLength = seg->TotalLength() + module->mLength;

                if (!(rec->mFlags & WaySegmentRecord::kFlagClassB) && seg->VectorCount() < 1) {
                    PrintAimsLog(563, 1, kAiMainFile, kAiMainId, 1824, "Empty or single-point road segment found (2)", roomName, gPoolFreeListsText);
                }

                RegisterSegmentEndpoints(anchors, seg, droom, module);
            }

            // --- узлы-анкеры комнаты (дедуп по имени, "Duplicate node found") ---
            for (WayRoomNode* src_node : room.mNodes) {
                const char* nm = src_node->mName.empty() ? nullptr
                                                         : src_node->mName.data();

                // Дедуп по имени узла.
                dNode** const nodesEnd = gNodes.data() + gNodes.size();
                dNode** found          = FindRoadNodeByName(gNodes.data(), nodesEnd, nm);

                if (found == nodesEnd) {
                    dNode* nn = new dNode(nm);
                    gNodes.push_back(nn);
                    dNode* back = gNodes.back();
                    if (src_node->mFlags & WayRoomNode::kFlagIsolated) {
                        back->mFlags |= dNode::kFlagIsolated;
                    }
                    if (src_node->mFlags & WayRoomNode::kFlagRoamTarget) {
                        back->mFlags |= dNode::kFlagRoamTarget;
                    }
                    found = &gNodes.back();
                } else {
                    PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 1848, "Duplicate node found", nm, gPoolFreeListsText);
                }

                dNode* node   = *found;
                node->mPos    = src_node->mPos;
                node->mRoom   = droom;
                node->mModule = module;
                if (src_node->mHasBasis) {
                    node->mFlags |= dNode::kFlagHasBasis;
                    memcpy(&node->mBasisRight, src_node->mBasis, 0x60);
                }
            }
        }
    }

    // Фаза 4: резолв анкеров -> dNode, сборка дорог, затем teardown списка
    // анкеров, затем финализация дорог.
    ResolveAnchorsToNodes(anchors);
    anchors.clear();

    FinalizeRoads(); // индексы сегментов / длины дорог / AABB
    return 0;
}
