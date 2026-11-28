#include "MarineRoam.h"

#include "MarineGlobals.h"
#include "MarineLut.h"
#include "MarineSurface.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/marine/MarineFoam.h"
#include "math/Vector3.h" // Vector3::LengthSq в WaveInit

#include <cmath>
#include <cstdlib>
#include <cstring> // memset (GcNodes)
#include <vector>

// Ассерт-лог
static const KingReportErrorFn ReportError = KingReportError;

// Коды и строки ассертов mygreed.cpp
static const int32 kAppErrOutOfMemory = static_cast<int32>(0x88762714);
static const int32 kAppErrGeneric     = static_cast<int32>(0x88762711);
static const char* const kAssertFmt   = " File = %s, Line = #%ld, Date = %s ";
static const char* const kAssertFile  = "C:\\Nek\\VRAPPLVS\\marine\\mygreed.cpp";
static const char* const kAssertDate  = "Dec  4 2007";

static MarineRoamTriangle* TriFromNode(SortListNode* node) {
    return static_cast<MarineRoamTriangle*>(node);
}

// 0x60D290 - выделить массивы узлов и ячеек: mNodeArray = malloc(12 * nodeCap),
// mCellArray = malloc(4 * cellCount). 1 - успех; при отказе malloc освобождается
// nodeArray и возвращается 0
int MarineRoam::AllocArrays(int nodeCap, int cellCount) {
    mNodeArray = static_cast<MarineRoamNode**>(malloc(sizeof(MarineRoamNode*) * 3u * nodeCap));
    mCellArray = static_cast<MarineBinCell**>(malloc(sizeof(MarineBinCell*) * cellCount));
    mCellCount = static_cast<uint32>(cellCount);
    if (mNodeArray && mCellArray) {
        return 1;
    }
    if (mNodeArray) { // delete nodeArray + обнулить
        free(mNodeArray);
        mNodeArray = nullptr;
    }
    return 0;
}

// 0x60D330 - обнулить первый элемент массивов и dirty-флаги, создать два пустых
// сортированных контейнера (mTriList первым, затем mEdgeList), обнулить счётчики
void MarineRoam::InitLists() {
    mNodeArray[0]  = nullptr;
    mCellArray[0]  = nullptr;
    mNeedRefine    = 0;
    mNeedRecompute = 0;
    mTriList       = new MarineSortList(); // создаётся первым
    mEdgeList      = new MarineSortList(); // вторым
    mNodeCount     = 0;
    mTriCount      = 0;
}

// 0x60D1C0 - per-frame пересборка буферов адаптивной сетки (из MarineMesh::StepWater):
//   1) dirty-шаги: mNeedRecompute -> RecomputeWeights, mNeedRefine -> RefineStep;
//      возврат кладётся обратно во флаг;
//   2) surface->BeginFrame();
//   3) EmitVertex по всем узлам;
//   4) обход mTriList (cold, затем hot) -> EmitTriangle на треугольник.
// Конец подсписка - узел элемента == head->mPrev
int MarineRoam::RebuildBuffers() {
    if (mNeedRecompute) {
        mNeedRecompute = RecomputeWeights();
    }
    if (mNeedRefine) {
        mNeedRefine = RefineStep();
    }

    MarineSurface* s = mSurface;
    s->BeginFrame();
    for (uint32 i = 0; i < mNodeCount; ++i) {
        s->EmitVertex(mNodeArray[i]);
    }

    // Обход сортированного списка треугольников (cold -> hot)
    MarineSortList* const list     = mTriList;
    MarineRoamTriangle* const cold = static_cast<MarineRoamTriangle*>(list->mCold);
    MarineRoamTriangle* const hot  = static_cast<MarineRoamTriangle*>(list->mHot);
    MarineRoamTriangle* tri        = cold ? cold : hot;
    while (tri) {
        s->EmitTriangle(tri->mFacet.mNode0->mIndex, tri->mFacet.mNode1->mIndex, tri->mFacet.mNode2->mIndex, tri);

        SortListNode* const node = tri;
        if (cold && node == static_cast<SortListNode*>(cold)->mPrev) {
            // последний узел cold-подсписка -> голова hot
            tri = hot;
            continue;
        }
        if (hot && node == static_cast<SortListNode*>(hot)->mPrev) {
            break;
        }
        if (!node->mNext) {
            break;
        }
        tri = static_cast<MarineRoamTriangle*>(node->mNext);
    }
    return 1;
}

// Обход сортированного списка "cold целиком, затем hot": следующий элемент или 0
// (конец). Конец подсписка - узел элемента == head->mPrev
static MarineRoamTriangle* NextTriInWalk(MarineSortList* list, MarineRoamTriangle* tri) {
    SortListNode* const triNode = tri;
    if (list->mCold && triNode == list->mCold->mPrev) {
        return static_cast<MarineRoamTriangle*>(list->mHot); // конец cold -> голова hot
    }
    if (list->mHot && triNode == list->mHot->mPrev) {
        return nullptr; // конец hot -> конец обхода
    }
    return TriFromNode(triNode->mNext);
}

static MarineRoamEdge* NextEdgeInWalk(MarineSortList* list, MarineRoamEdge* edge) {
    if (list->mCold && edge == static_cast<MarineRoamEdge*>(list->mCold)->prev()) {
        return static_cast<MarineRoamEdge*>(list->mHot);
    }
    if (list->mHot && edge == static_cast<MarineRoamEdge*>(list->mHot)->prev()) {
        return nullptr;
    }
    return edge->next();
}

// 0x60CF10 - пересчёт весов обоих списков; возврат всегда 1, так что пересчёт идёт
// каждый кадр. Итераторы mTriIter/mEdgeIter переживают кадр, за кадр
// обрабатывается сколько влезло в бюджет: треугольники - до 2 мс, рёбра - остаток
// текущей миллисекунды после цикла треугольников. Инициализация итератора
// треугольников - cold ?: hot, рестарт после конца обхода - FirstTri(); у рёбер
// наоборот (FirstEdge() и cold ?: hot), и поведение различается. Следующий элемент
// вычисляется до Reinsert; веса усекаются до float
int MarineRoam::RecomputeWeights() {
    const uint32 startTime = MmTimeGetTime();
    uint32 mark            = startTime;

    // Треугольники (бюджет 2 мс)
    if (!mTriIter) {
        MarineSortList* const list = mTriList;
        mTriIter                   = static_cast<MarineRoamTriangle*>(list->mCold ? list->mCold : list->mHot);
    }
    if (mTriIter) {
        do {
            MarineRoamTriangle* const tri  = mTriIter;
            const float priority           = static_cast<float>(mSurface->TriWeight(
                tri->mFacet.mNode0,
                tri->mFacet.mNode1,
                tri->mFacet.mNode2,
                &tri->mFacet)); // подобъект треугольника
            MarineSortList* const list     = mTriList;
            MarineRoamTriangle* const next = NextTriInWalk(list, tri);
            list->ReinsertTri(tri, priority);
            mTriIter = next ? next : list->FirstTri();
            mark     = MmTimeGetTime();
        } while (mark - startTime < 2);
    }

    // Рёбра (остаток текущей миллисекунды)
    if (!mEdgeIter) {
        mEdgeIter = mEdgeList->FirstEdge();
    }
    if (mEdgeIter) {
        do {
            MarineRoamEdge* const edge = mEdgeIter;
            // Нет второго треугольника (mCellB == 0) - его тройка узлов и гейт уходят
            // нулями; &mFacetA тело EdgeWeight не читает
            const double weight        = edge->mCellB
                                             ? mSurface->EdgeWeight(
                                            edge->mFacetA.mNode0,
                                            edge->mFacetA.mNode1,
                                            edge->mFacetA.mNode2,
                                            &edge->mFacetA,
                                            edge->mFacetB.mNode0,
                                            edge->mFacetB.mNode1,
                                            edge->mFacetB.mNode2,
                                            &edge->mFacetB)
                                             : mSurface->EdgeWeight(
                                            edge->mFacetA.mNode0, edge->mFacetA.mNode1, edge->mFacetA.mNode2, &edge->mFacetA, nullptr, nullptr, nullptr, nullptr);
            MarineSortList* const list = mEdgeList;
            MarineRoamEdge* const next = NextEdgeInWalk(list, edge);
            list->ReinsertEdge(edge, static_cast<float>(weight));
            if (next) {
                mEdgeIter = next;
            } else {
                MarineSortList* const l = mEdgeList;
                mEdgeIter               = static_cast<MarineRoamEdge*>(l->mCold ? l->mCold : l->mHot);
            }
        } while (MmTimeGetTime() - mark < 1);
    }
    return 1;
}

// 0x60D0F0 - шаг адаптивного уточнения; возврат уходит в mNeedRefine (0 гасит флаг).
// Пока самое "тяжёлое" ребро (минимум ключа) выгоднее самого важного треугольника
// (максимум приоритета) - схлопывать рёбра, затем дробить треугольники до бюджета
// GetSubdivLevel. Оба цикла ограничены gMarineRefineSteps. Сравнение mTriCount с
// бюджетом беззнаковое. FirstTri() не проверяется на null: пустой mTriList уронит чтение
int MarineRoam::RefineStep() {
    if (!gMarineRefineEnabled) {
        return 0;
    }
    if (mEdgeList->IsEmpty()) {
        return 0;
    }
    const float edgeKey = mEdgeList->FirstEdge()->mKey;
    if (mTriList->FirstTri()->mFacet.mPriority < static_cast<double>(edgeKey)) {
        return 0; // дробить нечего; ребро "дороже" лучшего треугольника
    }

    const uint32 budget = static_cast<uint32>(mSurface->GetSubdivLevel());
    for (uint32 i = 0; i < gMarineRefineSteps; ++i) {
        if (mEdgeList->IsEmpty()) {
            break;
        }
        MergeEdge(mEdgeList->FirstEdge(), this); // он же дренит DrainEdges
    }
    for (uint32 j = 0; j < gMarineRefineSteps; ++j) {
        if (static_cast<uint32>(mTriCount) >= budget) {
            break;
        }
        // Дробить самый тяжёлый треугольник очереди (список убывающий)
        SplitCell(mTriList->FirstTri()->mFacet.mCell, this);
    }
    return 1;
}

// 0x60D3D0 - полный проход по треугольникам с пересчётом веса и дробление до бюджета;
// путь загрузки уровня. Цикл дробления без лимита шагов, GetSubdivLevel
// переспрашивается на каждой итерации; сравнение с бюджетом беззнаковое
uint32 MarineRoam::AdaptiveRefine() {
    // Пересчитанный треугольник встаёт в hot-кольцо впереди обхода, так что
    // обход по живому списку не кончается сам; поэтому каждый треугольник
    // пересчитывается ровно один раз по снимку списка
    std::vector<MarineRoamTriangle*> tris;
    tris.reserve(mTriCount);
    MarineSortList* const triList = mTriList;
    for (MarineRoamTriangle* tri = static_cast<MarineRoamTriangle*>(triList->mCold ? triList->mCold : triList->mHot);
         tri;
         tri = NextTriInWalk(triList, tri)) {
        tris.push_back(tri);
    }
    for (MarineRoamTriangle* const tri : tris) {
        const float priority = static_cast<float>(mSurface->TriWeight(
            tri->mFacet.mNode0,
            tri->mFacet.mNode1,
            tri->mFacet.mNode2,
            &tri->mFacet));
        triList->ReinsertTri(tri, priority);
    }
    mTriIter = nullptr;

    uint32 budget = static_cast<uint32>(mSurface->GetSubdivLevel());
    while (static_cast<uint32>(mTriCount) < budget) {
        MarineRoamTriangle* const tri = mTriList->FirstTri();
        SplitCell(tri->mFacet.mCell, this);
        budget = static_cast<uint32>(mSurface->GetSubdivLevel());
    }
    return budget;
}

// 0x60D710 - выбросить из mNodeArray узлы, на которые не ссылается ни один
// треугольник: (1) пометить используемые узлы по mIndex; (2) собрать непомеченные
// во временное кольцо gMarineGcHead/gMarineGcCount; (3) дренировать кольцо -
// swap-remove узла из массива (последний переезжает на его место и получает его
// mIndex), удаление узла и элемента кольца. Возврат всегда 0. Буфер пометок не
// освобождается - утечка 4 * mNodeCount байт за вызов
int MarineRoam::GcNodes() {
    uint32* const used = static_cast<uint32*>(malloc(4u * mNodeCount));
    memset(used, 0, 4u * mNodeCount);

    // (1) Пометить узлы, участвующие хотя бы в одном треугольнике
    MarineSortList* const triList = mTriList;
    MarineRoamTriangle* e =
        static_cast<MarineRoamTriangle*>(triList->mCold ? triList->mCold : triList->mHot);
    while (e) {
        used[e->mFacet.mNode0->mIndex] = 1;
        used[e->mFacet.mNode1->mIndex] = 1;
        used[e->mFacet.mNode2->mIndex] = 1;
        e                              = NextTriInWalk(mTriList, e);
    }

    // (2) Непомеченные - во временное кольцо (новый элемент встаёт перед головой)
    for (uint32 i = 0; i < mNodeCount; ++i) {
        if (used[i]) {
            continue;
        }
        MarineGcEntry* const entry = new MarineGcEntry;
        if (!entry) {
            continue;
        }
        MarineRoamNode* const node = mNodeArray[i];
        entry->mPrev               = entry; // кольцо-одиночка
        entry->mNext               = entry;
        entry->mNode               = node;
        ++gMarineGcCount;
        if (gMarineGcHead) {
            entry->mNext                = gMarineGcHead;
            entry->mPrev                = gMarineGcHead->mPrev;
            gMarineGcHead->mPrev->mNext = entry;
            gMarineGcHead->mPrev        = entry;
        } else {
            gMarineGcHead = entry;
        }
    }

    // (3) Дренировать кольцо: swap-remove узла из массива, удаление узла и элемента
    while (gMarineGcHead) {
        MarineGcEntry* const entry = gMarineGcHead;
        MarineRoamNode* const node = entry->mNode;
        const uint16 index         = node->mIndex;
        --mNodeCount;
        if (index != mNodeCount) {
            mNodeArray[index]         = mNodeArray[mNodeCount]; // последний - на место дырки
            mNodeArray[index]->mIndex = index;
        }
        mNodeArray[mNodeCount] = nullptr;
        if (node) {
            delete node;
        }

        --gMarineGcCount;
        MarineGcEntry* const next = entry->mNext;
        gMarineGcHead             = next;
        if (entry == next) { // кольцо было одиночкой - список пуст
            gMarineGcHead = nullptr;
        }
        next->mPrev         = entry->mPrev;
        entry->mPrev->mNext = next;
        delete entry;
    }
    return 0;
}

// 0x60D6E0 - схлопнуть все рёбра списка. Возврат - последний FirstEdge (всегда 0)
int MarineRoam::DrainEdges() {
    MarineRoamEdge* edge = mEdgeList->FirstEdge();
    while (edge) {
        // MergeEdge сама убирает ребро из списка
        MergeEdge(edge, this);
        edge = mEdgeList->FirstEdge();
    }
    return 0;
}

// Один шаг главного цикла Finalize: треугольнику нужно ребро, если он и его сиблинг
// по bintree образуют пару, которую можно схлопнуть; return - переход к следующему
// треугольнику. Партнёр ищется зеркально: нагрузка mChild0 - по mRightNeighbor,
// mChild1 - по mLeftNeighbor; "оба ребёнка держат tri" сводится к ветке mChild0.
// Партнёр - mParent сравниваемых цепочек и может быть 0 (у корневых ячеек 0 == 0) -
// тогда ветка "партнёра нет"
void MarineRoam::TryCreateEdgeForTri(MarineRoamTriangle* tri) {
    if (tri->mEdge) { // ребро уже есть
        return;
    }
    if (!tri->mLeftNeighbor && !tri->mRightNeighbor) {
        return;
    }
    MarineBinCell* const parent = tri->mFacet.mCell->mParent;
    if (!parent->mChild0 || !parent->mChild1) {
        return;
    }

    MarineBinCell* partner;
    const bool isChild1 = (parent->mChild1->mTriangle == tri);
    const bool isChild0 = (parent->mChild0->mTriangle == tri);
    if (!isChild1 && !isChild0) {
        return;
    }

    if (isChild1 && !isChild0) {
        // tri - нагрузка mChild1: партнёр через mLeftNeighbor
        MarineRoamTriangle* const n1 = tri->mLeftNeighbor;
        if (!n1) {
            if (tri->mRightNeighbor->mRightNeighbor) {
                return; // недостижимо
            }
            partner = nullptr;
        } else {
            MarineRoamTriangle* const nextInChain = n1->mLeftNeighbor;
            if (!nextInChain) {
                return;
            }
            partner = n1->mFacet.mCell->mParent;
            if (partner != nextInChain->mFacet.mCell->mParent) {
                return; // цепочки под разными родителями
            }
        }
    } else {
        // tri - нагрузка mChild0 (или обоих): партнёр через mRightNeighbor
        MarineRoamTriangle* const n2 = tri->mRightNeighbor;
        if (!n2) {
            if (tri->mLeftNeighbor->mLeftNeighbor) {
                return; // недостижимо
            }
            partner = nullptr;
        } else {
            MarineRoamTriangle* const nextInChain = n2->mRightNeighbor;
            if (!nextInChain) {
                return;
            }
            partner = n2->mFacet.mCell->mParent;
            if (partner != nextInChain->mFacet.mCell->mParent) {
                return;
            }
        }
    }

    if (!partner) {
        // Партнёра нет: ребро создаётся, только если дед существует и у него не
        // хватает одного из детей
        MarineBinCell* const grand = parent->mParent;
        if (!grand) {
            return;
        }
        if (grand->mChild0 && grand->mChild1) {
            return;
        }
    }
    CreateEdge(parent, partner);
}

// Слияние - операция, обратная дроблению: RefineStep берёт из mEdgeList ребро с
// минимальным ключом и схлопывает его (MergeEdge), а из mTriList - треугольник с
// максимальным приоритетом и дробит (SplitCell)

// 0x606230
void MarineRoam::RemoveTriangle(MarineRoamTriangle* tri) {
    if (tri == mTriIter) {
        mTriIter = NextTriInWalk(mTriList, tri);
    }
    --mTriCount;
    mTriList->Unlink(tri);
}

// 0x606370 - завести grid-узел и положить его в mNodeArray
MarineRoamNode* MarineRoam::AddNode(const uint32* gridPair) {
    MarineRoamNode* const node = new MarineRoamNode();
    mNodeArray[mNodeCount]     = node;
    node->mGridX               = gridPair[0];
    node->mGridY               = gridPair[1];
    node->mIndex               = mNodeCount;
    ++mNodeCount;
    return node;
}

// Утилизировать grid-узел: на его место переезжает последний узел массива и получает
// его индекс, хвост зануляется
void MarineRoam::RemoveNode(MarineRoamNode* node) {
    const uint16 idx = node->mIndex;
    --mNodeCount;
    if (idx != mNodeCount) {
        mNodeArray[idx]         = mNodeArray[mNodeCount];
        mNodeArray[idx]->mIndex = idx;
    }
    mNodeArray[mNodeCount] = nullptr;
    delete node;
}

// 0x606AF0. Четвёртый блок обратных ссылок правит t1->mLeftNeighbor на новый
// треугольник, хотя новый на этот треугольник не ссылается
void MarineRoam::MergePair(MarineRoamTriangle* t0, MarineRoamTriangle* t1, MarineRoamTriangle** out) {
    RemoveTriangle(t0);
    RemoveTriangle(t1);

    // Новый треугольник - уровнем выше (splitKey - 1), вершины {t0.n2, t0.n0, t1.n0}
    MarineRoamTriangle* const merged =
        MakeTriangle(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, t0->mFacet.mLodLevel - 1);
    merged->mBaseNeighbor  = t0->mRightNeighbor;
    merged->mLeftNeighbor  = t0->mBaseNeighbor;
    merged->mRightNeighbor = t1->mBaseNeighbor;

    // Обратные ссылки соседей; порядок блоков и число веток в каждом значимы
    if (t0->mBaseNeighbor) { // 3-way
        if (t0->mBaseNeighbor->mBaseNeighbor == t0) {
            t0->mBaseNeighbor->mBaseNeighbor = merged;
        } else if (t0->mBaseNeighbor->mRightNeighbor == t0) {
            t0->mBaseNeighbor->mRightNeighbor = merged;
        } else {
            t0->mBaseNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t1->mBaseNeighbor) { // 3-way
        if (t1->mBaseNeighbor->mBaseNeighbor == t1) {
            t1->mBaseNeighbor->mBaseNeighbor = merged;
        } else if (t1->mBaseNeighbor->mRightNeighbor == t1) {
            t1->mBaseNeighbor->mRightNeighbor = merged;
        } else {
            t1->mBaseNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t0->mRightNeighbor) { // 2-way
        if (t0->mRightNeighbor->mBaseNeighbor == t0) {
            t0->mRightNeighbor->mBaseNeighbor = merged;
        } else {
            t0->mRightNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t1->mLeftNeighbor) { // 2-way
        if (t1->mLeftNeighbor->mBaseNeighbor == t1) {
            t1->mLeftNeighbor->mBaseNeighbor = merged;
        } else {
            t1->mLeftNeighbor->mRightNeighbor = merged;
        }
    }

    *out = merged;
    RemoveNode(t0->mFacet.mNode1); // средняя вершина пары освободилась
    delete t0;
    delete t1;
}

// 0x606CC0
void MarineRoam::MergeDiamond(MarineRoamTriangle* t0, MarineRoamTriangle* t1, MarineRoamTriangle* t2, MarineRoamTriangle* t3, MarineRoamTriangle** outA, MarineRoamTriangle** outB) {
    RemoveTriangle(t0);
    RemoveTriangle(t1);
    RemoveTriangle(t2);
    RemoveTriangle(t3);

    // Пара ячейки A -> newA, пара ячейки B -> newB, обе уровнем выше; уровень newB от t0
    MarineRoamTriangle* const newA =
        MakeTriangle(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, t0->mFacet.mLodLevel - 1);
    MarineRoamTriangle* const newB =
        MakeTriangle(t2->mFacet.mNode2, t2->mFacet.mNode0, t3->mFacet.mNode0, t0->mFacet.mLodLevel - 1);

    // Сначала обратные ссылки, потом соседи новых (в MergePair наоборот): разница
    // видна, если сосед сам из сливаемых. Все четыре блока - 3-way по tX->mBaseNeighbor
    if (t0->mBaseNeighbor) {
        if (t0->mBaseNeighbor->mBaseNeighbor == t0) {
            t0->mBaseNeighbor->mBaseNeighbor = newA;
        } else if (t0->mBaseNeighbor->mRightNeighbor == t0) {
            t0->mBaseNeighbor->mRightNeighbor = newA;
        } else {
            t0->mBaseNeighbor->mLeftNeighbor = newA;
        }
    }
    if (t1->mBaseNeighbor) {
        if (t1->mBaseNeighbor->mBaseNeighbor == t1) {
            t1->mBaseNeighbor->mBaseNeighbor = newA;
        } else if (t1->mBaseNeighbor->mRightNeighbor == t1) {
            t1->mBaseNeighbor->mRightNeighbor = newA;
        } else {
            t1->mBaseNeighbor->mLeftNeighbor = newA;
        }
    }
    if (t2->mBaseNeighbor) {
        if (t2->mBaseNeighbor->mBaseNeighbor == t2) {
            t2->mBaseNeighbor->mBaseNeighbor = newB;
        } else if (t2->mBaseNeighbor->mRightNeighbor == t2) {
            t2->mBaseNeighbor->mRightNeighbor = newB;
        } else {
            t2->mBaseNeighbor->mLeftNeighbor = newB;
        }
    }
    if (t3->mBaseNeighbor) {
        if (t3->mBaseNeighbor->mBaseNeighbor == t3) {
            t3->mBaseNeighbor->mBaseNeighbor = newB;
        } else if (t3->mBaseNeighbor->mRightNeighbor == t3) {
            t3->mBaseNeighbor->mRightNeighbor = newB;
        } else {
            t3->mBaseNeighbor->mLeftNeighbor = newB;
        }
    }

    // Соседи новых треугольников
    newA->mBaseNeighbor  = newB; // половинки ромба смежны по гипотенузе
    newA->mRightNeighbor = t1->mBaseNeighbor;
    newA->mLeftNeighbor  = t0->mBaseNeighbor;
    newB->mLeftNeighbor  = t2->mBaseNeighbor;
    newB->mRightNeighbor = t3->mBaseNeighbor;
    newB->mBaseNeighbor  = newA;

    RemoveNode(t0->mFacet.mNode1); // общая вершина ромба, один узел на 4 треугольника
    *outA = newA;
    *outB = newB;
    delete t0;
    delete t1;
    delete t2;
    delete t3;
}

// 0x6066D0
void MarineRoam::MergeEdge(MarineRoamEdge* edge, MarineRoam* roam) {
    // 0-1) Вынуть ребро из mEdgeList
    roam->RemoveEdge(edge);

    // 2) Слияние: ромб (4 -> 2) либо пара (2 -> 1, если второй ячейки нет)
    MarineRoamTriangle* newTriA;
    MarineRoamTriangle* newTriB;
    if (!edge->mCellB) {
        newTriB = nullptr;
        roam->MergePair(edge->mCellA->mChild0->mTriangle,
            edge->mCellA->mChild1->mTriangle,
            &newTriA);
    } else {
        roam->MergeDiamond(edge->mCellA->mChild0->mTriangle,
            edge->mCellA->mChild1->mTriangle,
            edge->mCellB->mChild0->mTriangle,
            edge->mCellB->mChild1->mTriangle,
            &newTriA,
            &newTriB);
    }

    // 3) Ячейки ребра теряют детей и становятся листьями с новой нагрузкой
    {
        MarineBinCell* const cellA = edge->mCellA;
        delete cellA->mChild0;
        delete cellA->mChild1;
        cellA->mChild1                 = nullptr;
        cellA->mChild0                 = nullptr;
        cellA->mTriangle               = newTriA;
        cellA->mTriangle->mFacet.mCell = cellA; // связь взаимная
    }
    if (edge->mCellB) {
        MarineBinCell* const cellB = edge->mCellB;
        delete cellB->mChild0;
        delete cellB->mChild1;
        cellB->mChild1                 = nullptr;
        cellB->mChild0                 = nullptr;
        cellB->mTriangle               = newTriB;
        cellB->mTriangle->mFacet.mCell = cellB;
    }
    delete edge;

    // 4) Новым треугольникам может понадобиться своё ребро (уровнем выше)
    roam->TryCreateEdgeForTri(newTriA);
    if (newTriB) {
        roam->TryCreateEdgeForTri(newTriB);
    }
}

// Дробление - операция, обратная MergeEdge: раздробить треугольник ячейки пополам
// новым узлом на середине гипотенузы (mNode0 - mNode2). У base-соседа появилась бы
// T-вершина, поэтому дробление форсированное:
//   1) прогулка по mBaseNeighbor набирает в стек цепочку соседей, которые надо
//      раздробить раньше, до границы меша или взаимной пары ("ромб");
//   2) главный цикл разбирает стек с конца: взаимную пару дробит вместе (ромб:
//      4 новых треугольника, один общий узел), одиночку - пополам (2 новых);
//   3) на каждой итерации в стек возвращается тот из новых треугольников, который
//      смежен со следующим кандидатом.
// Стек сходится сам: итерация - два попа и один пуш

// 0x605870
void MarineRoam::SplitCell(MarineBinCell* cell, MarineRoam* mesh) {
    // Ф1: предел LOD достигнут - треугольник переставляется в очереди с весом 0,
    // чтобы RefineStep не выбирал его снова. Сравнение беззнаковое; cell->mTriangle
    // не проверяется на null
    if (cell->mLodLevel >= static_cast<uint32>(mesh->mSurface->GetMaxLodDepth())) {
        mesh->mTriList->ReinsertTri(cell->mTriangle, 0.0f);
        return;
    }

    // Ф2: засеять стек треугольником и цепочкой его base-соседей. NULL тоже пушится -
    // маркер "цепочка упёрлась в границу меша", главный цикл разбирает его как
    // одиночку. Границы стека не проверяются
    {
        MarineRoamTriangle* t         = cell->mTriangle;
        gSplitStack[++gSplitStackTop] = t;
        for (;;) {
            gSplitStack[++gSplitStackTop] = t->mBaseNeighbor;
            if (!t->mBaseNeighbor || t->mBaseNeighbor->mBaseNeighbor == t) {
                break;
            }
            t = t->mBaseNeighbor;
        }
    }

    // Главный цикл
    for (;;) {
        // Ф3: снять со стека пару; вершина с единицы, проверка после каждого dec
        MarineRoamTriangle* triA = nullptr;
        MarineRoamTriangle* triB = nullptr;
        if (gSplitStackTop) {
            triA = gSplitStack[gSplitStackTop--];
            if (gSplitStackTop) {
                triB = gSplitStack[gSplitStackTop--];
            }
        }

        if (triA && triB) {
            // Ф4: ромб - взаимные base-соседи дробятся вместе. Середина общей
            // гипотенузы считается беззнаково: X, потом Y (у одиночки наоборот)
            const int32 midX = static_cast<int32>(
                (triA->mFacet.mNode2->mGridX + triA->mFacet.mNode0->mGridX) * 0.5f);
            const int32 midY = static_cast<int32>(
                (triA->mFacet.mNode0->mGridY + triA->mFacet.mNode2->mGridY) * 0.5f);
            const uint32 mid[2] = {static_cast<uint32>(midX), static_cast<uint32>(midY)};

            // Ребро пары больше не описывает эти ячейки. Детач здесь, и RemoveEdge
            // делает его второй раз: свести к голому RemoveEdge нельзя - удвоились бы
            // поправка mEdgeIter, --mEdgeCount и UnlinkEdge
            if (triA->mEdge) {
                MarineRoamEdge* const edge = triA->mEdge;
                mesh->DetachEdgeFromTriangles(edge);
                mesh->RemoveEdge(edge);
                delete edge;
            }
            mesh->RemoveTriangle(triA);
            MarineRoamNode* const newNode  = mesh->AddNode(mid);
            MarineRoamTriangle* const newA = mesh->MakeTriangle(
                triA->mFacet.mNode1, newNode, triA->mFacet.mNode0, triA->mFacet.mLodLevel + 1);
            MarineRoamTriangle* const newB = mesh->MakeTriangle(
                triA->mFacet.mNode2, newNode, triA->mFacet.mNode1, triA->mFacet.mLodLevel + 1);

            if (triB->mEdge) {
                MarineRoamEdge* const edge = triB->mEdge;
                mesh->DetachEdgeFromTriangles(edge);
                mesh->RemoveEdge(edge);
                delete edge;
            }
            mesh->RemoveTriangle(triB);
            MarineRoamTriangle* const newC = mesh->MakeTriangle(
                triB->mFacet.mNode1, newNode, triB->mFacet.mNode0, triB->mFacet.mLodLevel + 1);
            MarineRoamTriangle* const newD = mesh->MakeTriangle(
                triB->mFacet.mNode2, newNode, triB->mFacet.mNode1, triB->mFacet.mLodLevel + 1);

            // Перевязка: четыре новых треугольника смыкаются в кольцо newA-newB-newC-newD
            // вокруг общего узла, base-слоты наследуют внешних соседей исходной пары
            newA->mRightNeighbor = newD;
            newD->mLeftNeighbor  = newA;
            newB->mLeftNeighbor  = newC;
            newC->mRightNeighbor = newB;
            newA->mLeftNeighbor  = newB;
            newB->mRightNeighbor = newA;
            newA->mBaseNeighbor  = triA->mLeftNeighbor;
            newB->mBaseNeighbor  = triA->mRightNeighbor;
            // Обратные ссылки у внешних соседей triA: запасной слот у первого
            // mRightNeighbor, у второго mLeftNeighbor
            if (triA->mLeftNeighbor) {
                if (triA->mLeftNeighbor->mBaseNeighbor == triA) {
                    triA->mLeftNeighbor->mBaseNeighbor = newA;
                } else {
                    triA->mLeftNeighbor->mRightNeighbor = newA;
                }
            }
            if (triA->mRightNeighbor) {
                if (triA->mRightNeighbor->mBaseNeighbor == triA) {
                    triA->mRightNeighbor->mBaseNeighbor = newB;
                } else {
                    triA->mRightNeighbor->mLeftNeighbor = newB;
                }
            }
            newC->mLeftNeighbor  = newD;
            newD->mRightNeighbor = newC;
            newC->mBaseNeighbor  = triB->mLeftNeighbor;
            newD->mBaseNeighbor  = triB->mRightNeighbor;
            if (triB->mLeftNeighbor) {
                if (triB->mLeftNeighbor->mBaseNeighbor == triB) {
                    triB->mLeftNeighbor->mBaseNeighbor = newC;
                } else {
                    triB->mLeftNeighbor->mRightNeighbor = newC;
                }
            }
            if (triB->mRightNeighbor) {
                if (triB->mRightNeighbor->mBaseNeighbor == triB) {
                    triB->mRightNeighbor->mBaseNeighbor = newD;
                } else {
                    triB->mRightNeighbor->mLeftNeighbor = newD;
                }
            }

            // Четыре ячейки-листа под новые треугольники
            MarineBinCell* const cellA0 = new MarineBinCell;
            MarineBinCell* const cellA1 = new MarineBinCell;
            MarineBinCell* const cellB0 = new MarineBinCell;
            MarineBinCell* const cellB1 = new MarineBinCell;

            // Заполнение: на ячейку - mParent, mTriangle, mLodLevel; затем обратные ссылки
            // треугольников; затем дети родителя; затем родитель теряет нагрузку.
            // mLodLevel берётся из своего треугольника, что держит инвариант
            // mLodLevel == mCell->mLodLevel
            cellA0->mParent               = triA->mFacet.mCell;
            cellA0->mTriangle             = newA;
            cellA0->mLodLevel             = triA->mFacet.mLodLevel + 1;
            cellA1->mParent               = triA->mFacet.mCell;
            cellA1->mTriangle             = newB;
            cellA1->mLodLevel             = triA->mFacet.mLodLevel + 1;
            newA->mFacet.mCell            = cellA0;
            newB->mFacet.mCell            = cellA1;
            triA->mFacet.mCell->mChild0   = cellA0;
            triA->mFacet.mCell->mChild1   = cellA1;
            triA->mFacet.mCell->mTriangle = nullptr;

            cellB0->mParent               = triB->mFacet.mCell;
            cellB0->mTriangle             = newC;
            cellB0->mLodLevel             = triB->mFacet.mLodLevel + 1;
            cellB1->mParent               = triB->mFacet.mCell;
            cellB1->mTriangle             = newD;
            cellB1->mLodLevel             = triB->mFacet.mLodLevel + 1;
            newC->mFacet.mCell            = cellB0;
            newD->mFacet.mCell            = cellB1;
            triB->mFacet.mCell->mChild0   = cellB0;
            triB->mFacet.mCell->mChild1   = cellB1;
            triB->mFacet.mCell->mTriangle = nullptr;

            // Стек пуст - цель достигнута: связать получившуюся пару ячеек ребром и выйти
            if (!gSplitStackTop) {
                // Хвост ромба - CreateEdge, результат не нужен
                mesh->CreateEdge(triA->mFacet.mCell, triB->mFacet.mCell);
                delete triA;
                delete triB;
                return;
            }
            // Вернуть в стек того из новых, что смежен со следующим кандидатом
            // (подсмотреть вершину без попа, затем пуш)
            {
                MarineRoamTriangle* const peeked = gSplitStack[gSplitStackTop];
                ++gSplitStackTop;
                gSplitStack[gSplitStackTop] = (triB->mLeftNeighbor == peeked) ? newC : newD;
            }
            delete triA;
            delete triB;
            continue;
        }

        // Ф5: одиночное дробление - у треугольника нет пары (граница меша); работаем
        // с тем из снятых, кто не NULL
        MarineRoamTriangle* const tri = triA ? triA : triB;

        // Середина: Y, потом X
        const int32 midY = static_cast<int32>(
            (tri->mFacet.mNode2->mGridY + tri->mFacet.mNode0->mGridY) * 0.5f);
        const int32 midX = static_cast<int32>(
            (tri->mFacet.mNode0->mGridX + tri->mFacet.mNode2->mGridX) * 0.5f);
        const uint32 mid[2] = {static_cast<uint32>(midX), static_cast<uint32>(midY)};

        if (tri->mEdge) {
            MarineRoamEdge* const edge = tri->mEdge;
            // Здесь каждый ребёнок проверяется на null, поэтому DetachEdgeFromTriangles
            // не годится; mCellA по-прежнему без проверки
            if (edge->mCellA->mChild0) {
                edge->mCellA->mChild0->mTriangle->mEdge = nullptr;
            }
            if (edge->mCellA->mChild1) {
                edge->mCellA->mChild1->mTriangle->mEdge = nullptr;
            }
            if (edge->mCellB) {
                if (edge->mCellB->mChild0) {
                    edge->mCellB->mChild0->mTriangle->mEdge = nullptr;
                }
                if (edge->mCellB->mChild1) {
                    edge->mCellB->mChild1->mTriangle->mEdge = nullptr;
                }
            }
            mesh->RemoveEdge(edge); // снова сбросит mEdge
            delete edge;
        }
        mesh->RemoveTriangle(tri);
        MarineRoamNode* const newNode  = mesh->AddNode(mid);
        MarineRoamTriangle* const newE = mesh->MakeTriangle(
            tri->mFacet.mNode1, newNode, tri->mFacet.mNode0, tri->mFacet.mLodLevel + 1);
        MarineRoamTriangle* const newF = mesh->MakeTriangle(
            tri->mFacet.mNode2, newNode, tri->mFacet.mNode1, tri->mFacet.mLodLevel + 1);

        // Перевязка: в слоты, куда в ромбе уходили перекрёстные ссылки на детей
        // партнёра, здесь пишется один и тот же base-сосед исходного треугольника
        newE->mLeftNeighbor  = newF;
        newF->mRightNeighbor = newE;
        newE->mRightNeighbor = tri->mBaseNeighbor;
        newF->mLeftNeighbor  = tri->mBaseNeighbor;
        newE->mBaseNeighbor  = tri->mLeftNeighbor;
        newF->mBaseNeighbor  = tri->mRightNeighbor;
        if (tri->mLeftNeighbor) {
            if (tri->mLeftNeighbor->mBaseNeighbor == tri) {
                tri->mLeftNeighbor->mBaseNeighbor = newE;
            } else {
                tri->mLeftNeighbor->mRightNeighbor = newE;
            }
        }
        if (tri->mRightNeighbor) {
            if (tri->mRightNeighbor->mBaseNeighbor == tri) {
                tri->mRightNeighbor->mBaseNeighbor = newF;
            } else {
                tri->mRightNeighbor->mLeftNeighbor = newF;
            }
        }

        MarineBinCell* const cellE = new MarineBinCell;
        MarineBinCell* const cellF = new MarineBinCell;

        // Порядок заполнения другой, чем в ромбе: mTriangle обеих, mLodLevel обеих,
        // дети и нагрузка родителя, затем mParent и обратные ссылки треугольников
        cellE->mTriangle             = newE;
        cellF->mTriangle             = newF;
        cellE->mLodLevel             = tri->mFacet.mLodLevel + 1;
        cellF->mLodLevel             = tri->mFacet.mLodLevel + 1;
        tri->mFacet.mCell->mChild0   = cellE;
        tri->mFacet.mCell->mChild1   = cellF;
        tri->mFacet.mCell->mTriangle = nullptr;
        cellE->mParent               = tri->mFacet.mCell;
        cellF->mParent               = tri->mFacet.mCell;
        newF->mFacet.mCell           = cellF;
        newE->mFacet.mCell           = cellE;

        if (!gSplitStackTop) {
            // Одиночный хвост: ребро с одной ячейкой (граница меша)
            mesh->CreateEdge(tri->mFacet.mCell, nullptr);
            delete tri;
            return;
        }
        {
            MarineRoamTriangle* const peeked = gSplitStack[gSplitStackTop];
            ++gSplitStackTop;
            gSplitStack[gSplitStackTop] = (tri->mLeftNeighbor == peeked) ? newE : newF;
        }
        delete tri;
    }
}

// Создание ребра: ребро связывает пару соседних bintree-ячеек и живёт в mEdgeList

// 0x606430. mKey всегда получает результат EdgeWeight
MarineRoamEdge* MarineRoam::CreateEdge(MarineBinCell* cellA, MarineBinCell* cellB) {
    MarineRoamEdge* const edge = new MarineRoamEdge();
    if (!edge->Setup(cellA, cellB)) {
        delete edge;
        return nullptr;
    }
    // Штамп обратной ссылки на всех четырёх треугольниках ребра по исходным cellA/cellB
    if (cellA) { // недостижимо-ложная проверка
        cellA->mChild0->mTriangle->mEdge = edge;
        cellA->mChild1->mTriangle->mEdge = edge;
    }
    if (cellB) {
        cellB->mChild0->mTriangle->mEdge = edge;
        cellB->mChild1->mTriangle->mEdge = edge;
    }
    // Вес ребра; гейт - поле mCellB, а не аргумент cellB: без второй ячейки
    // B-половина уходит нулями
    double key;
    if (edge->mCellB) {
        key = mSurface->EdgeWeight(edge->mFacetA.mNode0, edge->mFacetA.mNode1, edge->mFacetA.mNode2, &edge->mFacetA, edge->mFacetB.mNode0, edge->mFacetB.mNode1, edge->mFacetB.mNode2, &edge->mFacetB);
    } else {
        key = mSurface->EdgeWeight(edge->mFacetA.mNode0, edge->mFacetA.mNode1, edge->mFacetA.mNode2, &edge->mFacetA, nullptr, nullptr, nullptr, nullptr);
    }
    edge->mKey = static_cast<float>(key); // затирает мёртвый max из Setup
    mEdgeList->InsertEdge(edge);
    ++mEdgeCount;
    return edge;
}

// 0x6063B0 - вынуть ребро из mEdgeList и развязать обратные ссылки; само ребро
// удаляет вызывающий. mCellA и его дети разыменовываются без проверки на null,
// mCellB - с проверкой
void MarineRoam::RemoveEdge(MarineRoamEdge* edge) {
    // 0) Если итератор рёбер стоял на этом ребре - подвинуть
    if (edge == mEdgeIter) {
        mEdgeIter = NextEdgeInWalk(mEdgeList, edge);
    }
    --mEdgeCount;
    // 1) Развязать обратные ссылки у 4 (или 2) треугольников ребра
    DetachEdgeFromTriangles(edge);
    // 2) Отвязать от списка
    mEdgeList->Unlink(edge);
}

// Развязать обратные ссылки треугольников ребра. mCellA и его дети - без проверки
// на null, mCellB - с проверкой
void MarineRoam::DetachEdgeFromTriangles(MarineRoamEdge* edge) {
    edge->mCellA->mChild0->mTriangle->mEdge = nullptr;
    edge->mCellA->mChild1->mTriangle->mEdge = nullptr;
    if (edge->mCellB) {
        edge->mCellB->mChild0->mTriangle->mEdge = nullptr;
        edge->mCellB->mChild1->mTriangle->mEdge = nullptr;
    }
}

// Карвинг - вырезание прямоугольного угла карты {worldX <= -1700 && worldY <= 3750}
// из морского меша: треугольник сносится (целиком в углу), дробится (пересекает
// границу - чтобы ступенька меша точнее повторила её) или остаётся (целиком вне).
// Карвинг останавливается на уровне 10, на один раньше предела дробления 11

// 0x60A7C0 - треугольник достиг предельного для карвинга уровня дробления
// (беззнаково, порог 10)
static int MarineTriAtCarveDepthCap(MarineRoamTriangle* tri) {
    return tri->mFacet.mLodLevel >= 10u;
}

// 0x612720 - лежит ли grid-узел вне вырезаемого угла. Координаты беззнаковые;
// Y считается, только если X не прошёл
int MarineRoam::IsNodeOutsideCarveCorner(const uint32* gridPair) {
    const MarineSurface* const surface = mSurface;
    const double worldX                = static_cast<double>(gridPair[0]) * surface->mCellSizeX + surface->mMinX;
    if (worldX > -1700.0f) {
        return 1;
    }
    const double worldY = static_cast<double>(gridPair[1]) * surface->mCellSizeY + surface->mMinY;
    if (worldY > 3750.0f) {
        return 1;
    }
    return 0;
}

// 0x6127A0 - классификация треугольника против вырезаемого угла; все три
// предиката вычисляются до ветвления
int MarineRoam::ClassifyTriRegion(MarineRoamTriangle* tri) {
    const uint32 pair0[2] = {tri->mFacet.mNode0->mGridX, tri->mFacet.mNode0->mGridY};
    const uint32 pair1[2] = {tri->mFacet.mNode1->mGridX, tri->mFacet.mNode1->mGridY};
    const uint32 pair2[2] = {tri->mFacet.mNode2->mGridX, tri->mFacet.mNode2->mGridY};
    const int out0        = IsNodeOutsideCarveCorner(pair0);
    const int out1        = IsNodeOutsideCarveCorner(pair1);
    const int out2        = IsNodeOutsideCarveCorner(pair2);
    if (out0 && out1 && out2) {
        return 4; // целиком вне угла - оставить
    }
    if (!out0 && !out1 && !out2) {
        return 1; // целиком в углу - вырезать
    }
    return 2;     // пересекает границу - дробить
}

// 0x60D4D0 - снести треугольник вместе с его ячейкой-листом. Ячейка берётся до
// разрушения треугольника. Проверки "сосед не признаёт нас" только логируются, а
// поле зануляется в любом случае. У ячейки без родителя (корень) ячейка не удаляется
void MarineRoam::DestroyCarvedTriangle(MarineRoamTriangle* tri) {
    MarineBinCell* const cell = tri->mFacet.mCell; // захвачена на входе

    // 1-2) Вынуть из списка треугольников, подвинув refine-итератор
    RemoveTriangle(tri);

    // 3) Отцепиться от соседей в порядке mBaseNeighbor, mRightNeighbor, mLeftNeighbor
    if (tri->mBaseNeighbor) {
        if (tri->mBaseNeighbor->mBaseNeighbor == tri) {
            tri->mBaseNeighbor->mBaseNeighbor = nullptr;
        } else if (tri->mBaseNeighbor->mLeftNeighbor == tri) {
            tri->mBaseNeighbor->mLeftNeighbor = nullptr;
        } else {
            // Зануление и при непрошедшей проверке взаимности
            tri->mBaseNeighbor->mRightNeighbor = nullptr;
        }
    }
    if (tri->mRightNeighbor) {
        if (tri->mRightNeighbor->mLeftNeighbor == tri) {
            tri->mRightNeighbor->mLeftNeighbor = nullptr;
        } else {
            tri->mRightNeighbor->mBaseNeighbor = nullptr;
        }
    }
    if (tri->mLeftNeighbor) {
        if (tri->mLeftNeighbor->mRightNeighbor == tri) {
            tri->mLeftNeighbor->mRightNeighbor = nullptr;
        } else {
            tri->mLeftNeighbor->mBaseNeighbor = nullptr;
        }
    }

    // 4) Если треугольник был привязан к ребру - вынуть ребро из списка
    if (tri->mEdge) {
        RemoveEdge(tri->mEdge);
        // Поле перечитывается, а RemoveEdge только что занулила mEdge у всех
        // треугольников ребра, включая tri: delete не срабатывает, ребро утекает
        delete tri->mEdge;
    }

    // 5) Снести сам треугольник
    delete tri;

    // 6) Ячейка-лист уходит вместе с треугольником
    if (!cell->mParent) {
        // Корневую ячейку карвинг не удаляет
        return;
    }
    delete cell;
}

// 0x612840 - рекурсивный карвинг поддерева ячейки. Возврат никем не читается;
// опустевшие внутренние ячейки не удаляются
int MarineRoam::ProcessCellTree(MarineBinCell* cell) {
    if (cell->mTriangle) {
        const int region = ClassifyTriRegion(cell->mTriangle);
        if (region == 1) {
            DestroyCarvedTriangle(cell->mTriangle);
            return 1;
        }
        if (region == 2) {
            if (MarineTriAtCarveDepthCap(cell->mTriangle)) {
                DestroyCarvedTriangle(cell->mTriangle);
                return 1;
            }
            // Дробим и уходим в рекурсию по свежим детям
            SplitCell(cell, this);
        } else if (region == 4) {
            return 1;
        } else {
            // Недостижимо: ClassifyTriRegion возвращает только 1/2/4
            return 0;
        }
    }
    int out0 = 0;
    if (cell->mChild0) {
        out0 = ProcessCellTree(cell->mChild0);
    }
    int out1 = 0;
    if (cell->mChild1) { // перечитывается после первой рекурсии
        out1 = ProcessCellTree(cell->mChild1);
    }
    return out0 & out1;
}

// 0x612930 - достройка топологии после Build:
//   1) по всем ячейкам: ProcessCellTree на каждого ребёнка и DrainEdges после
//      каждого (gMarineLodCap на время цикла подменяется на 10, читателей у него нет);
//   2) обход mTriList: связать рёбрами треугольники-сиблинги (TryCreateEdgeForTri);
//   3) DrainEdges и GcNodes (её возврат - возврат Finalize, всегда 0).
// a2 не используется
int MarineRoam::Finalize(int /*a2*/) {
    const uint32 savedLodCap = gMarineLodCap;
    gMarineLodCap            = 10;
    for (uint32 i = 0; i < mCellCount; ++i) {
        ProcessCellTree(mCellArray[i]->mChild0);
        DrainEdges();
        ProcessCellTree(mCellArray[i]->mChild1);
        DrainEdges();
    }
    gMarineLodCap = savedLodCap;

    MarineSortList* const triList = mTriList;
    MarineRoamTriangle* e =
        static_cast<MarineRoamTriangle*>(triList->mCold ? triList->mCold : triList->mHot);
    while (e) {
        TryCreateEdgeForTri(e);
        e = NextTriInWalk(mTriList, e);
    }

    DrainEdges();
    return GcNodes();
}

// 0x60FBD0 - создать MarineWavePhysics и заполнить параметры волны и производные поля
// surface. Два прогона одной формулы: от глобального вектора ветра (конструирование),
// затем от аргумента (как MarineMesh::WindToWave). Второй прогон кладёт свежую
// амплитуду в mAmplitudeTarget, а mAmplitude оставляет от первого - к цели её тянет
// StepWater. mWavelength хранится во float, но квадрат берётся от неусечённого
// значения; оба клампа (12.0 и 1.5) сравнивают неусечённое значение; mWavelength *= 1000
// в конце читает поле, уже усечённое
// Из скорости ветра получить wavelength, height и амплитуду. speed приходит
// неусечённым; возвращается неусечённая амплитуда
double MarineWaveFromSpeed(MarineWavePhysics* p, double speed, float twoPi) {
    p->mWindSpeed = static_cast<float>(speed);
    if (speed > 12.0f) {
        p->mWindSpeed = 12.0f;
    }
    // Делится скорость из поля, уже усечённая и склампленная
    const double wavelength = p->mWindSpeed / (9.8100004f * 0.13f);
    p->mWavelength          = static_cast<float>(wavelength);
    // Квадрат - от неусечённого wavelength
    const double height    = wavelength * wavelength * 9.8100004f / twoPi;
    p->mHeight             = static_cast<float>(height);
    const double amplitude = height * 0.024691358f + 0.30000001f;
    p->mAmplitude          = static_cast<float>(amplitude);
    if (amplitude > 1.5f) { // сравнение по неусечённой
        p->mAmplitude = 1.5f;
    }
    return amplitude;
}

// Гейт звука прибоя: пена активна, пока амплитуда в [1.2, 1.45].
void MarineWaveUpdateSurf(MarineSurface* surface, double amplitude) {
    if (!surface->mFoam) {
        return;
    }
    const int active         = (amplitude >= 1.2f && amplitude <= 1.45f) ? 1 : 0;
    surface->mFoam->mEnabled = static_cast<uint32>(active);
}

void MarineRoam::WaveInit(Vector3 wind) {
    MarineWavePhysics* const p = new MarineWavePhysics;
    p->mSurface                = mSurface;

    // Прогон 1: от глобального вектора ветра. Длина берётся от локальной копии
    // глобала, а atan2 читает сам глобал
    p->mDirection   = static_cast<float>(std::atan2(gMarineWind.x, gMarineWind.y));
    const Vector3 w = gMarineWind;
    MarineWaveFromSpeed(p, std::sqrt(w.LengthSq()), gMarineTwoPiRoam);

    MarineSurface* const surface = p->mSurface;
    p->mWavelength               = static_cast<float>(p->mWavelength * 1000.0f);
    p->mPatchSize                = 3000.0f;
    p->mDirection                = 0.0f; // направление модели фиксировано
    surface->mWindAngle          = 0.0f;
    // В cos идёт литерал 0.0, а в sin - только что занулённое поле
    surface->mWindCos = static_cast<float>(MarineCosLut(0.0f));
    surface->mWindSin = static_cast<float>(MarineSinLut(surface->mWindAngle));

    surface->mAmplitude = p->mAmplitude;
    MarineWaveUpdateSurf(surface, p->mAmplitude);

    const float twoPi             = gMarineTwoPiRoam;
    surface->mWaveTimeTangential  = static_cast<float>(1000000.0f / twoPi);
    surface->mWaveTimePerp        = static_cast<float>(p->mWavelength / twoPi);
    surface->mWaveSpaceTangential = static_cast<float>(p->mHeight * 5.0f / twoPi);
    surface->mWaveSpacePerp       = static_cast<float>(p->mHeight / twoPi);
    // Направления пены - из уже усечённых полей surface
    surface->mFoamDirA = static_cast<float>(surface->mWaveSpaceTangential * -1000.0f / surface->mWaveTimeTangential);
    surface->mFoamDirB = static_cast<float>(surface->mWaveSpacePerp * -1000.0f / surface->mWaveTimePerp);
    mWavePhysics       = p;

    // Прогон 2 - от аргумента
    const float previousAmplitude = p->mAmplitude; // прежняя, её и оставим
    p->mDirection                 = static_cast<float>(std::atan2(wind.x, wind.y));
    // Порядок суммирования: z2 + y2 + x2
    const double speed = std::sqrt(static_cast<double>(wind.z) * wind.z + static_cast<double>(wind.y) * wind.y + static_cast<double>(wind.x) * wind.x);
    MarineWaveFromSpeed(p, speed, gMarineTwoPiRoam);

    p->mWavelength      = static_cast<float>(p->mWavelength * 1000.0f);
    p->mPatchSize       = 3000.0f;
    p->mDirection       = 0.0f;
    p->mAmplitudeTarget = p->mAmplitude;     // свежая - это цель
    p->mAmplitude       = previousAmplitude; // текущая остаётся прежней

    surface->mAmplitude = previousAmplitude;
    MarineWaveUpdateSurf(surface, previousAmplitude);
}

// mPos/mDir зануляет NSDMI Vector3
MarineRoam::MarineRoam()
    : mTime(MmTimeGetTime()) {
}

// 0x60DC70
MarineRoam::~MarineRoam() {
    if (mSurface) {
        delete mSurface;
        mSurface = nullptr;
    }
    if (mWavePhysics) {
        delete mWavePhysics;
        mWavePhysics = nullptr;
    }
    BaseDtor();
}

// 0x600C20
int MarineRoam::Ret0Stub1() {
    return 0;
}

// 0x60CD40 - разрушение базовой части меша: mEdgeList, mTriList, узлы (удаление
// каждого и free массива), ячейки (разрушение поддерева и delete массива), обнуление
// итераторов и счётчиков
void MarineRoam::BaseDtor() {
    if (mEdgeList) {
        delete mEdgeList;
        mEdgeList = nullptr;
    }
    if (mTriList) {
        delete mTriList;
        mTriList = nullptr;
    }
    if (mNodeArray) {
        for (uint32 i = 0; i < mNodeCount; ++i) {
            if (mNodeArray[i]) {
                delete mNodeArray[i];
            }
        }
        free(mNodeArray);
        mNodeArray = nullptr;
    }
    if (mCellArray) {
        for (uint32 i = 0; i < mCellCount; ++i) {
            MarineBinCell* cell = mCellArray[i];
            if (cell) {
                delete cell;
                mCellArray[i] = nullptr;
            }
        }
        if (mCellArray) {
            free(mCellArray);
            mCellArray = nullptr;
        }
    }
    mTriIter   = nullptr;
    mEdgeIter  = nullptr;
    mTriCount  = 0;
    mNodeCount = 0;
    mCellCount = 0;
}

// Создать треугольник на тройке узлов, взвесить и вставить в mTriList: вершины ->
// mLodLevel = 0 -> ++mTriCount -> TriWeight -> InsertTri
MarineRoamTriangle* MarineRoam::MakeTriangle(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, uint32 splitKey) {
    MarineRoamTriangle* const tri = new MarineRoamTriangle();
    tri->mFacet.mNode2            = n2;
    tri->mFacet.mNode0            = n0;
    tri->mFacet.mNode1            = n1;
    tri->mFacet.mLodLevel         = splitKey;
    ++mTriCount;
    tri->mFacet.mPriority = static_cast<float>(mSurface->TriWeight(
        n0,
        n1,
        n2,
        &tri->mFacet)); // подобъект треугольника
    mTriList->InsertTri(tri);
    return tri;
}

// 0x60FEA0 - главный построитель меша: surface, сетка узлов (Nx + 1) x (Ny + 1), по
// 2 треугольника на каждую из Nx * Ny ячеек, линковка соседей, корни бинтри,
// Finalize и первый adaptive-проход. При sizeX = 4500, sizeY = 2000: Nx = 9, Ny = 4 -
// 50 узлов, 36 ячеек, 72 треугольника. 1 - успех, 0 - отказ new корневой ячейки;
// a5 не используется
int MarineRoam::Build(const Vector3* pos, float sizeX, float sizeY, int a5) {
    // Сетка Nx x Ny: size * 0.002f в double, ceil, усечение
    const uint32 nx        = static_cast<uint32>(static_cast<int64>(
        std::ceil(static_cast<double>(sizeX) * 0.002f)));
    const uint32 ny        = static_cast<uint32>(static_cast<int64>(
        std::ceil(static_cast<double>(sizeY) * 0.002f)));
    const uint32 cellCount = nx * ny;
    const uint32 nodeCount = (nx + 1) * (ny + 1);
    const uint32 triCount  = 2 * cellCount;

    MarineSurface* const surface = new MarineSurface();

    // Параметры патча: halfX/halfY в поля не пишутся, mCenterX/mCenterY читаются
    // обратно из поля, уже усечённые до float
    surface->mPatchW    = sizeX;
    const double halfX  = sizeX * 0.5;
    surface->mPatchH    = sizeY;
    surface->mCenterX   = pos->x;
    const double minX   = surface->mCenterX - halfX;
    surface->mCenterY   = pos->y;
    surface->mMinX      = static_cast<float>(minX);
    surface->mMaxX      = static_cast<float>(halfX + surface->mCenterX);
    const double halfY  = sizeY * 0.5;
    surface->mMaxY      = static_cast<float>(halfY + surface->mCenterY);
    surface->mMinY      = static_cast<float>(surface->mCenterY - halfY);
    surface->mCellSizeX = static_cast<float>(
        sizeX / static_cast<double>(static_cast<int64>(nx << 7)));
    surface->mCellSizeY = static_cast<float>(
        sizeY / static_cast<double>(static_cast<int64>(ny << 7)));

    surface->Init(static_cast<int32>(nx << 7), static_cast<int32>(ny << 7));
    mSurface = surface;
    AllocArrays(surface->GetBufferCapacity(), static_cast<int>(cellCount));
    InitLists();

    // Корневые ячейки бинтри - по одной на ячейку сетки; mLodLevel выставит SetRoots
    for (uint32 i = 0; i < cellCount; ++i) {
        MarineBinCell* const cell = new MarineBinCell;
        cell->mParent             = nullptr;
        cell->mChild1             = nullptr;
        cell->mChild0             = nullptr;
        cell->mTriangle           = nullptr;
        mCellArray[i]             = cell;
        if (!cell) {
            return 0; // surface и созданные ячейки утекают
        }
    }

    // Временные массивы: сетка узлов и пары треугольников по ячейкам, живут только
    // внутри Build. Отказ malloc только логируется
    MarineRoamNode** const nodeTemp =
        static_cast<MarineRoamNode**>(malloc(sizeof(MarineRoamNode*) * nodeCount));
    MarineRoamTriangle** const triTemp =
        static_cast<MarineRoamTriangle**>(malloc(sizeof(MarineRoamTriangle*) * triCount));
    if (!nodeTemp || !triTemp) {
        ReportError(kAppErrOutOfMemory, kAssertFmt, kAssertFile, 50, kAssertDate);
    }

    // Узлы сетки (Nx + 1) x (Ny + 1), координаты с шагом 128: nodeTemp[y * (Nx + 1) + x]
    for (uint32 x = 0; x <= nx; ++x) {
        for (uint32 y = 0; y <= ny; ++y) {
            MarineRoamNode* const node = new MarineRoamNode();
            mNodeArray[mNodeCount]     = node;
            node->mGridX               = x << 7;
            node->mGridY               = y << 7;
            node->mIndex               = mNodeCount++;
            nodeTemp[y * (nx + 1) + x] = node;
        }
    }

    // Треугольники: по 2 на ячейку, пары в triTemp по колонкам (внешний цикл - x),
    // поэтому пара i соответствует mCellArray[i]. Диагональ ячейки - по чётности (x ^ y)
    for (uint32 x = 1, k = 0; x <= nx; ++x) {
        for (uint32 y = 1; y <= ny; ++y, k += 2) {
            MarineRoamNode* const n00 = nodeTemp[(y - 1) * (nx + 1) + (x - 1)];
            MarineRoamNode* const n10 = nodeTemp[(y - 1) * (nx + 1) + x];
            MarineRoamNode* const n01 = nodeTemp[y * (nx + 1) + (x - 1)];
            MarineRoamNode* const n11 = nodeTemp[y * (nx + 1) + x];
            if (((x ^ y) & 1) == 0) {
                // Чётная ячейка - диагональ (x-1, y-1)-(x, y)
                triTemp[k]     = MakeTriangle(n11, n10, n00, 0);
                triTemp[k + 1] = MakeTriangle(n00, n01, n11, 0);
            } else {
                // Нечётная ячейка - диагональ (x, y-1)-(x-1, y)
                triTemp[k]     = MakeTriangle(n10, n00, n01, 0);
                triTemp[k + 1] = MakeTriangle(n01, n11, n10, 0);
            }
        }
    }

    // Линковка соседей, та же чётность. mBaseNeighbor - всегда парный треугольник
    // своей ячейки (общая гипотенуза); mLeftNeighbor/mRightNeighbor - треугольники
    // соседних ячеек, на границе сетки 0. Пара ячейки (x, y) лежит по
    // k = 2 * ((x - 1) * Ny + (y - 1)); соседняя колонка - k +- 2 * Ny, строка - k +- 2
    for (uint32 x = 1, k = 0; x <= nx; ++x) {
        for (uint32 y = 1; y <= ny; ++y, k += 2) {
            MarineRoamTriangle* const tri1 = triTemp[k];
            MarineRoamTriangle* const tri2 = triTemp[k + 1];
            MarineRoamTriangle* nb2;
            if (((x ^ y) & 1) == 0) {
                tri1->mLeftNeighbor  = (x == nx) ? nullptr : triTemp[k + 2 * ny];     // tri1(x+1,y)
                tri1->mBaseNeighbor  = tri2;
                tri1->mRightNeighbor = (y == 1) ? nullptr : triTemp[k - 1];           // tri2(x,y-1)
                tri2->mLeftNeighbor  = (x == 1) ? nullptr : triTemp[k + 1 - 2 * ny];  // tri2(x-1,y)
                tri2->mBaseNeighbor  = tri1;
                nb2                  = (y == ny) ? nullptr : triTemp[k + 2];          // tri1(x,y+1)
            } else {
                tri1->mLeftNeighbor  = (y == 1) ? nullptr : triTemp[k - 1];           // tri2(x,y-1)
                tri1->mBaseNeighbor  = tri2;
                tri1->mRightNeighbor = (x == 1) ? nullptr : triTemp[k - 2 * ny];      // tri1(x-1,y)
                tri2->mLeftNeighbor  = (y == ny) ? nullptr : triTemp[k + 2];          // tri1(x,y+1)
                tri2->mBaseNeighbor  = tri1;
                nb2                  = (x == nx) ? nullptr : triTemp[k + 2 * ny + 1]; // tri2(x+1,y)
            }
            tri2->mRightNeighbor = nb2;                                               // общий хвост обеих веток
        }
    }

    // Привязать корни бинтри к парам треугольников
    for (uint32 i = 0; i < cellCount; ++i) {
        mCellArray[i]->SetRoots(triTemp[2 * i], triTemp[2 * i + 1]);
    }

    // Проверка взаимности соседей только логируется, выполнение продолжается
    {
        MarineSortList* const list = mTriList;
        MarineRoamTriangle* tri    = static_cast<MarineRoamTriangle*>(
            list->mCold ? list->mCold : list->mHot);
        while (tri) {
            if (tri->mLeftNeighbor && tri->mLeftNeighbor->mRightNeighbor != tri) {
                ReportError(kAppErrGeneric, kAssertFmt, kAssertFile, 136, kAssertDate);
            }
            if (tri->mRightNeighbor && tri->mRightNeighbor->mLeftNeighbor != tri) {
                ReportError(kAppErrGeneric, kAssertFmt, kAssertFile, 140, kAssertDate);
            }
            // Здесь null тоже проваливает проверку
            if (!tri->mBaseNeighbor || tri->mBaseNeighbor->mBaseNeighbor != tri) {
                ReportError(kAppErrGeneric, kAssertFmt, kAssertFile, 144, kAssertDate);
            }
            tri = NextTriInWalk(mTriList, tri);
        }
    }

    Finalize(a5);
    mSurface->SetView(&mPos, &mDir);
    mNeedRecompute = 1;
    mNeedRefine    = 1;
    AdaptiveRefine();
    free(nodeTemp);
    free(triTemp);
    return 1;
}
