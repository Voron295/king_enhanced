#include "TerrainRoam.h"

#include "TerrainSurface.h"
#include "core/GameClock.h"
#include "game/marine/MarineRoam.h" // SortList: общие примитивы Unlink/UnlinkEdge/IsEmpty
#include "math/EngineAxes.h"

#include <cstdlib>
#include <math.h>
#include <string.h>
#include <vector>

// ROAM-ядро террейна. Набор усечений (что во float, что в double) и порядок
// слагаемых значимы

// Обход "cold целиком, затем hot": узел треугольника на +4 (после vptr), узел ребра на +0
static TerrainRoamTriangle* TriFromNode(SortListNode* n) {
    return static_cast<TerrainRoamTriangle*>(n);
}
static TerrainRoamTriangle* NextTriInWalk(void* listPtr, TerrainRoamTriangle* tri) {
    SortList* const list     = static_cast<SortList*>(listPtr);
    SortListNode* const node = tri;
    if (list->mCold && node == list->mCold->mPrev) {
        return static_cast<TerrainRoamTriangle*>(list->mHot); // конец cold -> голова hot
    }
    if (list->mHot && node == list->mHot->mPrev) {
        return nullptr;              // конец hot -> конец обхода
    }
    return TriFromNode(node->mNext); // next == 0 -> конец
}
static TerrainRoamEdge* NextEdgeInWalk(void* listPtr, TerrainRoamEdge* edge) {
    SortList* const list     = static_cast<SortList*>(listPtr);
    SortListNode* const node = static_cast<SortListNode*>(edge);
    if (list->mCold && node == list->mCold->mPrev) {
        return static_cast<TerrainRoamEdge*>(list->mHot);
    }
    if (list->mHot && node == list->mHot->mPrev) {
        return nullptr;
    }
    return static_cast<TerrainRoamEdge*>(node->mNext);
}

// 0x609C50 - вставить rec перед pos (в хвост кольца, pos - голова)
static void VertexRecLinkBefore(VertexRec* rec, VertexRec* pos) {
    rec->mNext        = pos;
    rec->mPrev        = pos->mPrev;
    pos->mPrev->mNext = rec;
    pos->mPrev        = rec;
}

// 0x608E60
VertexData TerrainRoam::CopyNodeVertexData(const uint16* indexPtr) {
    return mVertexDataArray[*indexPtr];
}

// 0x61C1E0
VertexData VertexData_Midpoint(const VertexData* a, const VertexData* b) {
    VertexData out;
    const float* const fa = reinterpret_cast<const float*>(a);
    const float* const fb = reinterpret_cast<const float*>(b);
    float* const fo       = reinterpret_cast<float*>(&out);
    for (int i = 0; i < 6; ++i) {
        fo[i] = (fa[i] + fb[i]) * 0.5f;
    }
    for (int i = 6; i < 10; ++i) {
        fo[i] = fb[i];
    }
    return out;
}

// 0x609CD0
uint16* TerrainRoam::AddNodeCore(const uint32* gridPair) {
    VertexData built             = mSurface->BuildVertexData(gridPair);
    mVertexDataArray[mNodeCount] = built;
    uint16* const idx            = new uint16;
    *idx                         = mNodeCount;
    TerrainRoamNode* const node  = &mNodeArray[mNodeCount];
    node->mIndexPtr              = idx;
    node->mVertexRec             = nullptr;
    node->mGridX                 = gridPair[0];
    node->mGridY                 = gridPair[1];
    ++mNodeCount;
    return idx;
}

// 0x608AB0. interpVD даёт вызывающий - середина ребра родителей, откуда едет вершина
uint16* TerrainRoam::AddNode(const uint32* gridPair, const VertexData* interpVD, uint32 lodLevel) {
    VertexData built             = mSurface->BuildVertexData(gridPair);
    mVertexDataArray[mNodeCount] = built;
    uint16* const idx            = new uint16;
    *idx                         = mNodeCount;
    TerrainRoamNode* const node  = &mNodeArray[mNodeCount];
    node->mIndexPtr              = idx;
    node->mGridX                 = gridPair[0];
    node->mGridY                 = gridPair[1];
    node->mVertexRec             = nullptr;
    ++mNodeCount;

    VertexData builtCopy = CopyNodeVertexData(idx);
    VertexRec* const rec = new VertexRec(mBuildTime, node, interpVD, &builtCopy, lodLevel, this);
    if (!mVertexRecList) {
        mVertexRecList = rec;
    } else {
        VertexRecLinkBefore(rec, mVertexRecList);
    }
    return idx;
}

// 0x608430
void TerrainRoam::RemoveTriangle(TerrainRoamTriangle* tri) {
    if (tri == mTriIter) {
        mTriIter = NextTriInWalk(mTriList, tri);
    }
    --mTriCount;
    mTriList->Unlink(tri);
}

// 0x608E90
void TerrainRoam::RemoveEdge(TerrainRoamEdge* edge) {
    if (edge == mEdgeIter) {
        mEdgeIter = NextEdgeInWalk(mEdgeList, edge);
    }
    --mEdgeCount;
    edge->mCellA->mChild0->mTriangle->mEdge = nullptr;
    edge->mCellA->mChild1->mTriangle->mEdge = nullptr;
    if (edge->mCellB) {
        edge->mCellB->mChild0->mTriangle->mEdge = nullptr;
        edge->mCellB->mChild1->mTriangle->mEdge = nullptr;
    }
    mEdgeList->Unlink(edge);
}

// 0x6084A0
TerrainRoamTriangle* TerrainRoam::MakeTriangle(uint16* node0, uint16* node1, uint16* node2, uint32 lodLevel) {
    TerrainRoamTriangle* tri = new TerrainRoamTriangle();
    if (!tri) {
        return nullptr;
    }
    tri->mFacet.mNode0    = node0;
    tri->mFacet.mNode1    = node1;
    tri->mFacet.mNode2    = node2;
    tri->mFacet.mLodLevel = lodLevel;

    // Реальные узлы через index-ptr -> mNodeArray[*ptr]
    TerrainRoamNode* n0 = &mNodeArray[*node0];
    TerrainRoamNode* n1 = &mNodeArray[*node1];
    TerrainRoamNode* n2 = &mNodeArray[*node2];

    // Середина базового ребра (n0 - n2) в grid-координатах: сумма * 0.5, усечение к int
    const uint32 midX = (uint32)((double)((uint64)n0->mGridX + n2->mGridX) * 0.5);
    const uint32 midY = (uint32)((double)((uint64)n0->mGridY + n2->mGridY) * 0.5);

    TerrainSurface* surf = mSurface;
    // Мировые координаты вершин: grid * scale + offset; n0 остаётся double, n1/n2
    // усечены до float
    const double n0wx = (double)n0->mGridX * surf->mScaleX + surf->mOffsetX;
    const double n0wy = (double)n0->mGridY * surf->mScaleY + surf->mOffsetY;
    const float n1wx  = (float)((double)n1->mGridX * surf->mScaleX + surf->mOffsetX);
    const float n1wy  = (float)((double)n1->mGridY * surf->mScaleY + surf->mOffsetY);
    const float n2wx  = (float)((double)n2->mGridX * surf->mScaleX + surf->mOffsetX);
    const float n2wy  = (float)((double)n2->mGridY * surf->mScaleY + surf->mOffsetY);

    // Центроид: (n2 + n1 + n0) / 3, порядок слагаемых значим
    const float cx         = (float)(((double)n2wx + n1wx + n0wx) * 0.33333334f);
    const float cy         = (float)(((double)n2wy + n1wy + n0wy) * 0.33333334f);
    tri->mFacet.mCentroidX = cx;
    tri->mFacet.mCentroidY = cy;

    // errorRadius - макс. расстояние центроид - вершина (сравнение квадратов, затем sqrt)
    double dmax    = (n0wx - cx) * (n0wx - cx) + (n0wy - cy) * (n0wy - cy);          // n0 (double)
    const float d1 = (float)((n1wx - cx) * (n1wx - cx) + (n1wy - cy) * (n1wy - cy)); // n1
    if (dmax <= d1) {
        dmax = d1;
    }
    const float d2 = (float)((n2wx - cx) * (n2wx - cx) + (n2wy - cy) * (n2wy - cy)); // n2
    if (dmax <= d2) {
        dmax = d2;
    }
    tri->mFacet.mErrorRadius = (float)sqrt(dmax);

    // Высотная ошибка базового ребра: |avg(h0, h2) - h(середина)|
    const float h0   = surf->mTileSelector->SampleHeight(n0->mGridX, n0->mGridY);
    const float h2   = surf->mTileSelector->SampleHeight(n2->mGridX, n2->mGridY);
    const float avg  = (float)(((double)h2 + h0) * 0.5);
    const float hmid = surf->mTileSelector->SampleHeight(midX, midY);
    float err        = avg - hmid;
    if (err < 0.0f) {
        err = -err;
    }
    tri->mFacet.mError = err;

    ++mTriCount;
    // Экранный вес (LOD)
    tri->mFacet.mPriority = surf->TriWeight(&tri->mFacet);

    mTriList->InsertTri(tri);
    return tri;
}

// 0x609900. Ячейки и ребро создаёт вызывающий (SplitCell, одиночная ветка); возврат 1
int TerrainRoam::SplitTriangle(TerrainRoamTriangle* tri, TerrainRoamTriangle** out1, TerrainRoamTriangle** out2) {
    TerrainRoamNode* const n0 = &mNodeArray[*tri->mFacet.mNode0];
    TerrainRoamNode* const n2 = &mNodeArray[*tri->mFacet.mNode2];
    // Середина: X, потом Y; беззнаково, усечение к int
    uint32 mid[2];
    mid[0]            = (uint32)((double)((uint64)n2->mGridX + n0->mGridX) * 0.5);
    mid[1]            = (uint32)((double)((uint64)n2->mGridY + n0->mGridY) * 0.5);
    const uint32 lod1 = tri->mFacet.mLodLevel + 1;

    if (tri->mEdge) {
        TerrainRoamEdge* const edge = tri->mEdge;
        // Детач с проверкой каждого ребёнка, затем RemoveEdge повторяет его без проверок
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
        RemoveEdge(edge);
        delete edge;
    }
    RemoveTriangle(tri);

    // Новый узел с геоморфом: interp - середина вершин n0/n2 (UV из n2)
    VertexData vd2       = CopyNodeVertexData(n2->mIndexPtr); // node2 первым
    VertexData vd0       = CopyNodeVertexData(n0->mIndexPtr);
    VertexData interp    = VertexData_Midpoint(&vd0, &vd2);
    uint16* const newIdx = AddNodeCore(mid);
    VertexData built     = CopyNodeVertexData(newIdx);
    VertexRec* const rec = new VertexRec(mBuildTime, &mNodeArray[*newIdx], &interp, &built, lod1, this);
    if (!mVertexRecList) {
        mVertexRecList = rec;
    } else {
        VertexRecLinkBefore(rec, mVertexRecList);
    }

    // Две половинки и перевязка соседей
    TerrainRoamTriangle* const newE = MakeTriangle(tri->mFacet.mNode1, newIdx, tri->mFacet.mNode0, lod1);
    *out1                           = newE;
    TerrainRoamTriangle* const newF = MakeTriangle(tri->mFacet.mNode2, newIdx, tri->mFacet.mNode1, lod1);
    *out2                           = newF;
    newE->mLeftNeighbor             = newF;
    newF->mRightNeighbor            = newE;
    newE->mRightNeighbor            = tri->mBaseNeighbor;
    newF->mLeftNeighbor             = tri->mBaseNeighbor;
    newE->mBaseNeighbor             = tri->mLeftNeighbor;
    newF->mBaseNeighbor             = tri->mRightNeighbor;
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
    return 1;
}

// Валидация ячеек и Setup фасетов для CreateEdge: нормализация-свап детей в чужой
// ячейке, асимметричный winding A/B. Нагрузки проверяются в разном порядке: у cellA
// сначала mChild1->tri, у cellB - mChild0->tri
static int TerrainEdgeSetup(TerrainRoamEdge* edge, TerrainBinCell* cellA, TerrainBinCell* cellB) {
    if (!cellA->mParent || !cellA->mChild0 || !cellA->mChild1 || !cellA->mChild1->mTriangle || !cellA->mChild0->mTriangle) {
        return 0;
    }
    edge->mCellA = cellA;
    {
        TerrainBinCell* const c0 = cellA->mChild0;
        TerrainBinCell* const c1 = cellA->mChild1;
        if (c0->mTriangle->mLeftNeighbor != c1->mTriangle) {
            cellA->mChild0        = c1;
            edge->mCellA->mChild1 = c0;
        }
    }
    {
        TerrainRoamTriangle* const t0 = edge->mCellA->mChild0->mTriangle;
        TerrainRoamTriangle* const t1 = edge->mCellA->mChild1->mTriangle;
        edge->mFacetA.Setup(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, edge->mCellA);
    }
    edge->mKey   = edge->mFacetA.mPriority; // всегда 0
    edge->mCellB = nullptr;
    if (!cellB) {
        return 1;
    }
    if (!cellB->mParent || !cellB->mChild0 || !cellB->mChild1 || !cellB->mChild0->mTriangle || !cellB->mChild1->mTriangle) {
        return 0;
    }
    edge->mCellB = cellB;
    {
        TerrainBinCell* const c0 = cellB->mChild0;
        TerrainBinCell* const c1 = cellB->mChild1;
        if (c0->mTriangle->mLeftNeighbor != c1->mTriangle) {
            cellB->mChild0        = c1;
            edge->mCellB->mChild1 = c0;
        }
    }
    {
        TerrainRoamTriangle* const t0 = edge->mCellB->mChild0->mTriangle;
        TerrainRoamTriangle* const t1 = edge->mCellB->mChild1->mTriangle;
        // Winding асимметричен относительно фасета A
        edge->mFacetB.Setup(t1->mFacet.mNode0, t1->mFacet.mNode2, t0->mFacet.mNode2, edge->mCellB);
    }
    if (edge->mFacetB.mPriority >= edge->mKey) { // мёртво: mPriority всегда 0
        edge->mKey = edge->mFacetB.mPriority;
    }
    return 1;
}

// Центроид и errorRadius фасета по трём узлам: n0 остаётся double, n1/n2 - float.
// Порядок слагаемых d1 у фасетов A и B разный (y² + x² против x² + y²) - параметр d1XFirst
static void TerrainEdgeFacetGeometry(TerrainRoam* mesh, TerrainRoamFacet* facet, int d1XFirst) {
    TerrainSurface* const surf      = mesh->mSurface;
    const TerrainRoamNode* const n0 = &mesh->mNodeArray[*facet->mNode0];
    const TerrainRoamNode* const n1 = &mesh->mNodeArray[*facet->mNode1];
    const TerrainRoamNode* const n2 = &mesh->mNodeArray[*facet->mNode2];
    const double w0x                = (double)n0->mGridX * surf->mScaleX + surf->mOffsetX;
    const double w0y                = (double)n0->mGridY * surf->mScaleY + surf->mOffsetY;
    const float w1x                 = (float)((double)n1->mGridX * surf->mScaleX + surf->mOffsetX);
    const float w1y                 = (float)((double)n1->mGridY * surf->mScaleY + surf->mOffsetY);
    const float w2x                 = (float)((double)n2->mGridX * surf->mScaleX + surf->mOffsetX);
    const float w2y                 = (float)((double)n2->mGridY * surf->mScaleY + surf->mOffsetY);
    const float cx                  = (float)(((double)w2x + w1x + w0x) * 0.33333334f);
    const float cy                  = (float)(((double)w2y + w1y + w0y) * 0.33333334f);
    const float dy0                 = (float)(w0y - cy); // усечён, в отличие от MakeTriangle
    double dmax                     = (w0x - cx) * (w0x - cx) + dy0 * dy0;
    float d1;
    if (d1XFirst) {
        d1 = (float)((w1x - cx) * (w1x - cx) + (w1y - cy) * (w1y - cy));
    } else {
        d1 = (float)((w1y - cy) * (w1y - cy) + (w1x - cx) * (w1x - cx));
    }
    if (dmax <= d1) {
        dmax = d1;
    }
    const float d2 = (float)((w2x - cx) * (w2x - cx) + (w2y - cy) * (w2y - cy));
    if (dmax <= d2) {
        dmax = d2;
    }
    facet->mCentroidX   = cx;
    facet->mCentroidY   = cy;
    facet->mErrorRadius = (float)sqrt(dmax);
}

// Экранный вес фасета для CreateEdge
static float TerrainEdgeFacetWeight(TerrainSurface* surf, const TerrainRoamFacet* facet) {
    const float viewX = surf->mViewPos.x;
    const float viewY = surf->mViewPos.y;
    const float dx0   = facet->mCentroidX - viewX;
    const float dy0   = facet->mCentroidY - viewY;
    const float dist  = (float)(sqrt((double)dx0 * dx0 + (double)dy0 * dy0) - facet->mErrorRadius);
    if (dist <= 0.0f) {
        return 1000.0f;
    }
    if (dist > 1500.0f) {
        return 1e-5f / dist; // битово float(1e-5)
    }
    if (dist < 50.0f) {
        return 1000.0f;
    }
    if (!Terrain_CircleInWedge(&facet->mCentroidX, viewX, viewY, surf->mFrustum[0], surf->mFrustum[1], surf->mFrustum[2], surf->mFrustum[3])) {
        return 1e-5f / dist;
    }
    if (facet->mLodLevel < 8) {
        return (float)(10.0 / ((double)dist + 1.0));
    }
    if (dist < 500.0f || Terrain_CircleInWedge(&facet->mCentroidX, viewX, viewY, surf->mFrustum[4], surf->mFrustum[5], surf->mFrustum[6], surf->mFrustum[7])) {
        return (float)((double)facet->mError / dist + 0.05f);
    }
    return (float)(((double)facet->mError / dist + 0.05f) * 0.5f);
}

// 0x608F10. Центроид и радиус обоих фасетов пишутся в их поля; комбинация весов:
//   две ячейки: mKey = max(weightA, weightB);
//   одна ячейка: mKey = max(weightA, 0) (пути с весом 1000 кламп минуют).
// mError у рёберных фасетов никто не пишет, поэтому формула фактически 0 / dist + 0.05
TerrainRoamEdge* TerrainRoam::CreateEdge(TerrainBinCell* cellA, TerrainBinCell* cellB) {
    TerrainRoamEdge* const edge = new TerrainRoamEdge();
    if (!TerrainEdgeSetup(edge, cellA, cellB)) {
        delete edge;
        return nullptr;
    }
    // Штамп обратной ссылки на 4 треугольниках
    if (cellA) {
        cellA->mChild0->mTriangle->mEdge = edge;
        cellA->mChild1->mTriangle->mEdge = edge;
    }
    if (cellB) {
        cellB->mChild0->mTriangle->mEdge = edge;
        cellB->mChild1->mTriangle->mEdge = edge;
    }

    // Геометрия фасета A (d1 = y² + x²)
    TerrainEdgeFacetGeometry(this, &edge->mFacetA, 0);

    TerrainSurface* const surf = mSurface;
    float key;
    if (edge->mCellB) {
        // Геометрия фасета B (d1 = x² + y²)
        TerrainEdgeFacetGeometry(this, &edge->mFacetB, 1);
        const float wA = TerrainEdgeFacetWeight(surf, &edge->mFacetA);
        const float wB = surf->FacetWeight(&edge->mFacetB);
        key            = (wA <= wB) ? wB : wA; // max, в том числе на NaN
    } else {
        const float wA = TerrainEdgeFacetWeight(surf, &edge->mFacetA);
        // Кламп >= 0 только на формульных путях; для 1000 он ничего не меняет
        key = (wA <= 0.0f) ? 0.0f : wA;
    }
    edge->mKey = key;
    mEdgeList->InsertEdge(edge);
    ++mEdgeCount;
    return edge;
}

// 0x60A020 - создать ребро, если tri с сиблингом по bintree образует схлопываемую
// пару; проверки деда (parent->mParent) в ветке "партнёра нет" нет
void TerrainRoam::TryCreateEdgeForTri(TerrainRoamTriangle* tri) {
    if (tri->mEdge) {
        return;
    }
    if (!tri->mLeftNeighbor && !tri->mRightNeighbor) {
        return;
    }
    TerrainBinCell* const parent = tri->mFacet.mCell->mParent;
    if (!parent->mChild0 || !parent->mChild1) {
        return;
    }

    const bool isChild1 = (parent->mChild1->mTriangle == tri);
    const bool isChild0 = (parent->mChild0->mTriangle == tri);
    if (!isChild1 && !isChild0) {
        return;
    }

    TerrainBinCell* partner;
    if (isChild1 && !isChild0) {
        // tri - нагрузка mChild1: партнёр через mLeftNeighbor
        TerrainRoamTriangle* const n1 = tri->mLeftNeighbor;
        if (!n1) {
            if (tri->mRightNeighbor->mRightNeighbor) {
                return;
            }
            partner = nullptr;
        } else {
            TerrainRoamTriangle* const nextInChain = n1->mLeftNeighbor;
            if (!nextInChain) {
                return;
            }
            partner = n1->mFacet.mCell->mParent;
            if (partner != nextInChain->mFacet.mCell->mParent) {
                return;
            }
        }
    } else {
        // tri - нагрузка mChild0 (или обоих): партнёр через mRightNeighbor
        TerrainRoamTriangle* const n2 = tri->mRightNeighbor;
        if (!n2) {
            if (tri->mLeftNeighbor->mLeftNeighbor) {
                return;
            }
            partner = nullptr;
        } else {
            TerrainRoamTriangle* const nextInChain = n2->mRightNeighbor;
            if (!nextInChain) {
                return;
            }
            partner = n2->mFacet.mCell->mParent;
            if (partner != nextInChain->mFacet.mCell->mParent) {
                return;
            }
        }
    }
    CreateEdge(parent, partner);
}

// Форсированное дробление

// Split-стек: индекс с единицы, слот [0] не используется. Границы не проверяются:
// длинная цепочка base-соседей пишет за массив
static TerrainRoamTriangle* gTerrainSplitStack[70] = {}; // 0x7242D4
static int32 gTerrainSplitTop                      = 0;

// 0x607380 - форсированное дробление: засев стека, главный цикл, ромб, одиночка.
// Новый узел несёт VertexData и геоморф; одиночное дробление - SplitTriangle,
// хвосты обеих веток - CreateEdge. Глубину дробления ограничивают вызывающие
void TerrainRoam::SplitCell(TerrainBinCell* cell, TerrainRoam* mesh) {
    // Результат не используется
    (void)Terrain_GetMaxSubdivDepth();

    // Засев стека: треугольник ячейки и цепочка base-соседей. NULL тоже пушится -
    // маркер "цепочка упёрлась в границу меша"
    {
        TerrainRoamTriangle* t                 = cell->mTriangle;
        gTerrainSplitStack[++gTerrainSplitTop] = t;
        for (;;) {
            gTerrainSplitStack[++gTerrainSplitTop] = t->mBaseNeighbor;
            if (!t->mBaseNeighbor || t->mBaseNeighbor->mBaseNeighbor == t) {
                break;
            }
            t = t->mBaseNeighbor;
        }
    }

    // Главный цикл: разбор стека с конца
    for (;;) {
        // Снять пару (вершина с единицы, проверка после каждого dec)
        TerrainRoamTriangle* triA = nullptr;
        TerrainRoamTriangle* triB = nullptr;
        if (gTerrainSplitTop) {
            triA = gTerrainSplitStack[gTerrainSplitTop--];
            if (gTerrainSplitTop) {
                triB = gTerrainSplitStack[gTerrainSplitTop--];
            }
        }

        if (triA && triB) {
            // Ромб: взаимные base-соседи дробятся вместе. Середина общей гипотенузы:
            // X, потом Y, беззнаково
            TerrainRoamNode* const n0 = &mesh->mNodeArray[*triA->mFacet.mNode0];
            TerrainRoamNode* const n2 = &mesh->mNodeArray[*triA->mFacet.mNode2];
            uint32 mid[2];
            mid[0]            = (uint32)((double)((uint64)n2->mGridX + n0->mGridX) * 0.5);
            mid[1]            = (uint32)((double)((uint64)n2->mGridY + n0->mGridY) * 0.5);
            const uint32 lod1 = triA->mFacet.mLodLevel + 1; // снимается до RemoveTriangle

            // Ребро triA: детач без проверок детей, RemoveEdge повторяет его
            if (triA->mEdge) {
                TerrainRoamEdge* const edge             = triA->mEdge;
                edge->mCellA->mChild0->mTriangle->mEdge = nullptr;
                edge->mCellA->mChild1->mTriangle->mEdge = nullptr;
                if (edge->mCellB) {
                    edge->mCellB->mChild0->mTriangle->mEdge = nullptr;
                    edge->mCellB->mChild1->mTriangle->mEdge = nullptr;
                }
                mesh->RemoveEdge(edge);
                delete edge;
            }
            mesh->RemoveTriangle(triA);

            // Новый узел с геоморфом: interp - середина вершин n0/n2 (UV из n2)
            VertexData vd2        = mesh->CopyNodeVertexData(n2->mIndexPtr); // node2 первым
            VertexData vd0        = mesh->CopyNodeVertexData(n0->mIndexPtr);
            VertexData interp     = VertexData_Midpoint(&vd0, &vd2);
            uint16* const newNode = mesh->AddNode(mid, &interp, lod1);

            TerrainRoamTriangle* const newA = mesh->MakeTriangle(
                triA->mFacet.mNode1, newNode, triA->mFacet.mNode0, lod1);
            TerrainRoamTriangle* const newB = mesh->MakeTriangle(
                triA->mFacet.mNode2, newNode, triA->mFacet.mNode1, lod1);

            // Ребро triB - тот же блок, что у triA
            if (triB->mEdge) {
                TerrainRoamEdge* const edge             = triB->mEdge;
                edge->mCellA->mChild0->mTriangle->mEdge = nullptr;
                edge->mCellA->mChild1->mTriangle->mEdge = nullptr;
                if (edge->mCellB) {
                    edge->mCellB->mChild0->mTriangle->mEdge = nullptr;
                    edge->mCellB->mChild1->mTriangle->mEdge = nullptr;
                }
                mesh->RemoveEdge(edge);
                delete edge;
            }
            mesh->RemoveTriangle(triB);
            TerrainRoamTriangle* const newC = mesh->MakeTriangle(
                triB->mFacet.mNode1, newNode, triB->mFacet.mNode0, triB->mFacet.mLodLevel + 1);
            TerrainRoamTriangle* const newD = mesh->MakeTriangle(
                triB->mFacet.mNode2, newNode, triB->mFacet.mNode1, triB->mFacet.mLodLevel + 1);

            // Перевязка: кольцо newA-newB-newC-newD вокруг общего узла, base-слоты
            // наследуют внешних соседей
            newA->mRightNeighbor = newD;
            newD->mLeftNeighbor  = newA;
            newB->mLeftNeighbor  = newC;
            newC->mRightNeighbor = newB;
            newA->mLeftNeighbor  = newB;
            newB->mRightNeighbor = newA;
            newA->mBaseNeighbor  = triA->mLeftNeighbor;
            newB->mBaseNeighbor  = triA->mRightNeighbor;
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

            // Четыре ячейки-листа; mLodLevel ставится здесь
            TerrainBinCell* const cellA0  = new TerrainBinCell();
            TerrainBinCell* const cellA1  = new TerrainBinCell();
            TerrainBinCell* const cellB0  = new TerrainBinCell();
            TerrainBinCell* const cellB1  = new TerrainBinCell();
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

            if (!gTerrainSplitTop) {
                // Хвост ромба; результат не нужен
                mesh->CreateEdge(triA->mFacet.mCell, triB->mFacet.mCell);
                delete triA;
                delete triB;
                return;
            }
            // Вернуть в стек того из новых, кто смежен со следующим кандидатом
            // (подсмотреть вершину без попа, затем пуш)
            {
                TerrainRoamTriangle* const peeked = gTerrainSplitStack[gTerrainSplitTop];
                ++gTerrainSplitTop;
                gTerrainSplitStack[gTerrainSplitTop] =
                    (triB->mLeftNeighbor == peeked) ? newC : newD;
            }
            delete triA;
            delete triB;
            continue;
        }

        // Одиночка: пары нет (граница меша)
        TerrainRoamTriangle* const tri = triA ? triA : triB;
        TerrainRoamTriangle* newE;
        TerrainRoamTriangle* newF;
        mesh->SplitTriangle(tri, &newE, &newF);

        TerrainBinCell* const cellE = new TerrainBinCell();
        TerrainBinCell* const cellF = new TerrainBinCell();
        // Порядок заполнения другой, чем в ромбе, включая "newF раньше newE" в
        // обратных ссылках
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

        if (!gTerrainSplitTop) {
            // Ребро с одной ячейкой (граница меша)
            mesh->CreateEdge(tri->mFacet.mCell, nullptr);
            delete tri;
            return;
        }
        {
            TerrainRoamTriangle* const peeked = gTerrainSplitStack[gTerrainSplitTop];
            ++gTerrainSplitTop;
            gTerrainSplitStack[gTerrainSplitTop] =
                (tri->mLeftNeighbor == peeked) ? newE : newF;
        }
        delete tri;
    }
}

// Слияние (обратное дроблению)

// Утилизировать узел: развязать и удалить геоморф-запись, swap-remove узла и
// VertexData из параллельных массивов, правка внешнего index-ptr переехавшего
// узла, удаление index-ptr
void TerrainRoam::RemoveNode(uint16* indexPtr) {
    const uint16 idx = *indexPtr;
    --mNodeCount;
    VertexRec* const vr = mNodeArray[idx].mVertexRec;
    if (vr) {
        VertexRec* const head = mVertexRecList;
        if (head->mNext == vr && head->mPrev == vr) {
            // Кольцо из <= 2 элементов
            if (head == vr) {
                mVertexRecList = nullptr;
            } else {
                head->mNext           = head;
                mVertexRecList->mPrev = mVertexRecList->mNext;
            }
        } else {
            if (head == vr) {
                mVertexRecList = vr->mNext;
            }
            vr->mNext->mPrev = vr->mPrev;
            vr->mPrev->mNext = vr->mNext;
        }
        VertexRec* const vr2 = mNodeArray[idx].mVertexRec; // перечитывается
        if (vr2) {
            delete vr2;                                    // ~VertexRec обнуляет обратную ссылку узла
        }
    }
    if (idx != mNodeCount) {
        mNodeArray[idx]            = mNodeArray[mNodeCount]; // 4 поля узла
        mVertexDataArray[idx]      = mVertexDataArray[mNodeCount];
        *mNodeArray[idx].mIndexPtr = idx;                    // чинит внешний index-ptr
        VertexRec* const moved     = mNodeArray[idx].mVertexRec;
        if (moved) {
            moved->mNode = &mNodeArray[idx]; // обратная ссылка геоморфа
        }
    }
    delete indexPtr; // index-ptr утилизируемого узла
}

// 0x60A130
void TerrainRoam::MergePair(TerrainRoamTriangle* t0, TerrainRoamTriangle* t1, TerrainRoamTriangle** out) {
    RemoveTriangle(t0);
    RemoveTriangle(t1);

    // Новый треугольник - уровнем выше, вершины {t0.n2, t0.n0, t1.n0}
    TerrainRoamTriangle* const merged =
        MakeTriangle(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, t0->mFacet.mLodLevel - 1);
    merged->mBaseNeighbor  = t0->mRightNeighbor;
    merged->mLeftNeighbor  = t0->mBaseNeighbor;
    merged->mRightNeighbor = t1->mBaseNeighbor;

    // Обратные ссылки соседей: 3-way, 3-way, 2-way(left), 2-way(right); в последнем
    // блоке правится t1->mLeftNeighbor, хотя merged на него не ссылается
    if (t0->mBaseNeighbor) {
        if (t0->mBaseNeighbor->mBaseNeighbor == t0) {
            t0->mBaseNeighbor->mBaseNeighbor = merged;
        } else if (t0->mBaseNeighbor->mRightNeighbor == t0) {
            t0->mBaseNeighbor->mRightNeighbor = merged;
        } else {
            t0->mBaseNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t1->mBaseNeighbor) {
        if (t1->mBaseNeighbor->mBaseNeighbor == t1) {
            t1->mBaseNeighbor->mBaseNeighbor = merged;
        } else if (t1->mBaseNeighbor->mRightNeighbor == t1) {
            t1->mBaseNeighbor->mRightNeighbor = merged;
        } else {
            t1->mBaseNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t0->mRightNeighbor) {
        if (t0->mRightNeighbor->mBaseNeighbor == t0) {
            t0->mRightNeighbor->mBaseNeighbor = merged;
        } else {
            t0->mRightNeighbor->mLeftNeighbor = merged;
        }
    }
    if (t1->mLeftNeighbor) {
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

// 0x60A3D0. Сначала обратные ссылки, потом соседи новых; уровень newB - от t0;
// удаление в порядке t1, t2, t3, t0
void TerrainRoam::MergeDiamond(TerrainRoamTriangle* t0, TerrainRoamTriangle* t1, TerrainRoamTriangle* t2, TerrainRoamTriangle* t3, TerrainRoamTriangle** outA, TerrainRoamTriangle** outB) {
    RemoveTriangle(t0);
    RemoveTriangle(t1);
    RemoveTriangle(t2);
    RemoveTriangle(t3);

    TerrainRoamTriangle* const newA =
        MakeTriangle(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, t0->mFacet.mLodLevel - 1);
    TerrainRoamTriangle* const newB =
        MakeTriangle(t2->mFacet.mNode2, t2->mFacet.mNode0, t3->mFacet.mNode0,
            t0->mFacet.mLodLevel - 1); // уровень от t0

    // Обратные ссылки: все четыре блока 3-way по tX->mBaseNeighbor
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

    // Соседи новых - после обратных ссылок
    newA->mBaseNeighbor  = newB;
    newA->mRightNeighbor = t1->mBaseNeighbor;
    newA->mLeftNeighbor  = t0->mBaseNeighbor;
    newB->mLeftNeighbor  = t2->mBaseNeighbor;
    newB->mRightNeighbor = t3->mBaseNeighbor;
    newB->mBaseNeighbor  = newA;

    RemoveNode(t0->mFacet.mNode1); // общая вершина ромба (один узел на 4 треугольника)
    *outA = newA;
    *outB = newB;
    delete t1; // порядок t1, t2, t3, t0
    delete t2;
    delete t3;
    delete t0;
}

// 0x609D50
void TerrainRoam::MergeEdge(TerrainRoamEdge* edge, TerrainRoam* mesh) {
    // 0-1) Вынуть ребро из mEdgeList: поправка mEdgeIter, --mEdgeCount, детач 4
    //      треугольников, UnlinkEdge
    mesh->RemoveEdge(edge);

    // 2) Слияние: пара (2->1, второй ячейки нет - граница) либо ромб (4->2).
    TerrainRoamTriangle* newTriA;
    TerrainRoamTriangle* newTriB = nullptr;
    if (!edge->mCellB) {
        mesh->MergePair(edge->mCellA->mChild0->mTriangle,
            edge->mCellA->mChild1->mTriangle,
            &newTriA);
    } else {
        mesh->MergeDiamond(edge->mCellA->mChild0->mTriangle,
            edge->mCellA->mChild1->mTriangle,
            edge->mCellB->mChild0->mTriangle,
            edge->mCellB->mChild1->mTriangle,
            &newTriA,
            &newTriB);
    }

    // 3) Ячейки ребра теряют детей и становятся листьями с новой нагрузкой
    {
        TerrainBinCell* const cellA = edge->mCellA;
        delete cellA->mChild0;
        delete cellA->mChild1;
        cellA->mChild1        = nullptr;
        cellA->mChild0        = nullptr;
        cellA->mTriangle      = newTriA;
        newTriA->mFacet.mCell = cellA;
    }
    if (edge->mCellB) {
        TerrainBinCell* const cellB = edge->mCellB;
        delete cellB->mChild0;
        delete cellB->mChild1;
        cellB->mChild1        = nullptr;
        cellB->mChild0        = nullptr;
        cellB->mTriangle      = newTriB;
        newTriB->mFacet.mCell = cellB;
    }
    delete edge;

    // 4) Новым треугольникам может понадобиться своё ребро уровнем выше.
    mesh->TryCreateEdgeForTri(newTriA);
    if (newTriB) {
        mesh->TryCreateEdgeForTri(newTriB);
    }
}

// Refine-драйверы (per-frame)

// Гейт refine и глобальный стек геоморф-GC кадра (ёмкость 500)
// 0x685A98
static int32 gTerrainRefineEnabled     = 1;
static VertexRec* gTerrainGcStack[500] = {};
static int32 gTerrainGcTop             = 0;

// 0x60C090 - дистанция камера - фасет с вычетом errorRadius, кламп снизу нулём
static float Terrain_FacetViewDistance(const float* centroid, float viewX, float viewY) {
    const float dx = centroid[0] - viewX;
    const float dy = centroid[1] - viewY;
    float dist     = (float)(sqrt((double)dx * dx + (double)dy * dy) - centroid[2]);
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

// 0x60CA50 - схлопнуть все рёбра (полный дренаж перед резкой сменой вида)
void TerrainRoam::DrainAllEdges() {
    TerrainRoamEdge* edge = mEdgeList->FirstEdge();
    while (edge) {
        MergeEdge(edge, this); // сам вынимает ребро из списка
        edge = mEdgeList->FirstEdge();
    }
}

// 0x60C620
uint32 TerrainRoam::AdaptiveRefine() {
    // Треугольник с нулевым весом встаёт в хвост hot-кольца, и обход живого списка
    // с двумя такими не кончается; поэтому каждый треугольник пересчитывается
    // ровно один раз по снимку списка
    std::vector<TerrainRoamTriangle*> tris;
    tris.reserve(mTriCount);
    TerrainSortList* const triList = mTriList;
    for (TerrainRoamTriangle* tri = static_cast<TerrainRoamTriangle*>(triList->mCold ? triList->mCold : triList->mHot); tri; tri = NextTriInWalk(triList, tri)) {
        tris.push_back(tri);
    }
    for (TerrainRoamTriangle* const tri : tris) {
        triList->ReinsertTri(tri, mSurface->TriWeight(&tri->mFacet));
    }
    mTriIter = nullptr;

    uint32 budget = (uint32)mSurface->GetTriBudget();
    while ((uint32)mTriCount < budget) { // беззнаково
        TerrainRoamTriangle* const tri = mTriList->FirstTri();
        SplitCell(tri->mFacet.mCell, this);
        budget = (uint32)mSurface->GetTriBudget();
    }
    return budget;
}

// 0x60BDB0 - per-frame пересчёт весов обоих списков: бюджет по итерациям
// (400 треугольников / 200 рёбер), reinsert только при изменении веса. Вес
// треугольника - через клампнутую дистанцию Terrain_FacetViewDistance, вес ребра -
// max(FacetWeight A/B) либо max(weightA, 0). При конце обхода итератор начинается с cold ?: hot
void TerrainRoam::RecomputeWeights() {
    // Треугольники (400 итераций)
    if (!mTriIter) {
        TerrainSortList* const l = mTriList;
        mTriIter                 = static_cast<TerrainRoamTriangle*>(l->mCold ? l->mCold : l->mHot);
    }
    if (mTriIter) {
        for (int i = 400; i; --i) {
            TerrainSurface* const surf          = mSurface;
            TerrainRoamTriangle* const tri      = mTriIter;
            const TerrainRoamFacet* const facet = &tri->mFacet;
            float w;
            if (facet->mLodLevel < (uint32)Terrain_GetMaxSubdivDepth()) {
                const float dist = Terrain_FacetViewDistance(&facet->mCentroidX,
                    surf->mViewPos.x,
                    surf->mViewPos.y);
                if (dist <= 1500.0f) {
                    if (dist < 50.0f) {
                        w = 1000.0f;
                    } else if (Terrain_CircleInWedge(&facet->mCentroidX,
                                   surf->mViewPos.x,
                                   surf->mViewPos.y,
                                   surf->mFrustum[0],
                                   surf->mFrustum[1],
                                   surf->mFrustum[2],
                                   surf->mFrustum[3])) {
                        if (facet->mLodLevel >= 8u) {
                            if (dist < 500.0f || Terrain_CircleInWedge(&facet->mCentroidX,
                                                     surf->mViewPos.x,
                                                     surf->mViewPos.y,
                                                     surf->mFrustum[4],
                                                     surf->mFrustum[5],
                                                     surf->mFrustum[6],
                                                     surf->mFrustum[7])) {
                                w = facet->mError / dist;
                            } else {
                                w = facet->mError * 0.5f / dist;
                            }
                        } else {
                            w = (float)(10.0 / ((double)dist + 1.0));
                        }
                    } else {
                        w = 0.0f; // вне грубого клина
                    }
                } else {
                    w = 0.0f; // дальше 1500
                }
            } else {
                w = 0.0f; // потолок дробления
            }
            TerrainRoamTriangle* const next = NextTriInWalk(mTriList, tri);
            if (tri->mFacet.mPriority != w) {
                mTriList->ReinsertTri(tri, w);
            }
            if (next) {
                mTriIter = next;
            } else {
                TerrainSortList* const l = mTriList;
                mTriIter                 = static_cast<TerrainRoamTriangle*>(l->mCold ? l->mCold : l->mHot);
            }
        }
    }

    // Рёбра (200 итераций)
    if (!mEdgeIter) {
        TerrainSortList* const l = mEdgeList;
        mEdgeIter                = static_cast<TerrainRoamEdge*>(l->mCold ? l->mCold : l->mHot);
    }
    if (mEdgeIter) {
        for (int i = 200; i; --i) {
            TerrainRoamEdge* const edge = mEdgeIter;
            float w;
            if (edge->mCellB) {
                const float wA = mSurface->FacetWeight(&edge->mFacetA);
                const float wB = mSurface->FacetWeight(&edge->mFacetB); // &facetB всегда != 0
                w              = (wA > wB) ? wA : wB;
            } else {
                w = mSurface->FacetWeight(&edge->mFacetA);
                if (w <= 0.0f) {
                    w = 0.0f;
                }
            }
            TerrainRoamEdge* const next = NextEdgeInWalk(mEdgeList, edge);
            if (w != edge->mKey) {
                mEdgeList->ReinsertEdge(edge, w);
            }
            if (next) {
                mEdgeIter = next;
            } else {
                TerrainSortList* const l = mEdgeList;
                mEdgeIter                = static_cast<TerrainRoamEdge*>(l->mCold ? l->mCold : l->mHot);
            }
        }
    }
}

// 0x60C0D0 - шаг баланса split-vs-merge (до 50 итераций): пока лучший треугольник
// дороже самого дешёвого ребра - дробить; вырожденный (вес < 0.0002) или перебор
// бюджета - схлопывать. Возврат уходит в mNeedRefine (0 гасит флаг)
int TerrainRoam::RefineStep() {
    if (!gTerrainRefineEnabled) {
        return 0;
    }
    if (mEdgeList->IsEmpty()) {
        return 0;
    }
    for (uint32 i = 0; !mEdgeList->IsEmpty(); ++i) {
        if (i >= 50u) {
            break;
        }
        const float edgeKey = mEdgeList->FirstEdge()->mKey;
        if (mTriList->FirstTri()->mFacet.mPriority <= edgeKey) {
            break; // ребро "дороже" лучшего треугольника - баланс достигнут
        }
        if (mTriList->FirstTri()->mFacet.mPriority < 0.0002f || (uint32)mTriCount > (uint32)mSurface->GetTriBudget()) {
            MergeEdge(mEdgeList->FirstEdge(), this);
        } else {
            SplitCell(mTriList->FirstTri()->mFacet.mCell, this);
        }
    }
    if (mEdgeList->IsEmpty()) {
        return 0;
    }
    const float edgeKey = mEdgeList->FirstEdge()->mKey;
    return mTriList->FirstTri()->mFacet.mPriority > edgeKey;
}

// 0x60C220. mNeedRecompute не гасится (пересчёт каждый кадр), mNeedRefine гасится
int TerrainRoam::RebuildBuffers() {
    mBuildTime = MmTimeGetTime();
    if (mNeedRecompute) {
        RecomputeWeights();
    }
    if (mNeedRefine) {
        mNeedRefine = RefineStep();
    }

    TerrainSurface* const surf = mSurface;
    surf->BeginFrame();

    // Геоморф-GC: обход кольца, истёкшие - в глобальный стек (ёмкость 500), затем
    // дренаж с развязкой кольца
    VertexRec* rec = mVertexRecList;
    if (rec) {
        do {
            if (rec->UpdateGeomorph(mBuildTime) && gTerrainGcTop < 500) {
                gTerrainGcStack[gTerrainGcTop++] = rec;
            }
            rec = rec->mNext;
        } while (rec != mVertexRecList);
        while (gTerrainGcTop) {
            VertexRec* const dead = gTerrainGcStack[--gTerrainGcTop];
            if (!dead) {
                break;
            }
            VertexRec* const head = mVertexRecList;
            if (head->mNext == dead && head->mPrev == dead) {
                if (head == dead) {
                    mVertexRecList = nullptr;
                } else {
                    head->mNext           = head;
                    mVertexRecList->mPrev = mVertexRecList->mNext;
                }
            } else {
                if (head == dead) {
                    mVertexRecList = dead->mNext;
                }
                dead->mNext->mPrev = dead->mPrev;
                dead->mPrev->mNext = dead->mNext;
            }
            delete dead; // ~VertexRec обнуляет обратную ссылку узла
        }
    }

    surf->SetVertexArray(mVertexDataArray);
    const uint32 initFlag = surf->mInitFlag; // читается до записи счётчика
    surf->mVertexCount    = mNodeCount;
    if (initFlag) {
        surf->mInitFlag = 0;
        if (mNodeCount) {
            // Тороидальная регенерация UV после сдвига origin: u1 = (grid - origin) * 0.125,
            // u2 = (grid - origin) * 0.33333334
            for (uint32 i = 0; i < mNodeCount; ++i) {
                const TerrainRoamNode* const node = &mNodeArray[i];
                const double dx                   = (double)node->mGridX - surf->mUvOriginX;
                const double dy                   = (double)node->mGridY - surf->mUvOriginY;
                const float u1x                   = (float)(dx * 0.125f);
                const float u1y                   = (float)(dy * 0.125f);
                const float u2x                   = (float)(dx * 0.33333334f);
                const float u2y                   = (float)(dy * 0.33333334f);
                VertexData* const vd              = &mVertexDataArray[i];
                vd->mU1x                          = u1x;
                vd->mU1y                          = u1y;
                vd->mU2x                          = u2x;
                vd->mU2y                          = u2y;
                if (node->mVertexRec) {
                    node->mVertexRec->SetTargetUV0(u1x, u1y);
                    node->mVertexRec->SetTargetUV1(u2x, u2y);
                }
            }
        }
    }

    // Эмиссия треугольников (cold -> hot)
    {
        TerrainSortList* const l = mTriList;
        TerrainRoamTriangle* tri =
            static_cast<TerrainRoamTriangle*>(l->mCold ? l->mCold : l->mHot);
        while (tri) {
            surf->EmitTriangle(*tri->mFacet.mNode0, *tri->mFacet.mNode1, *tri->mFacet.mNode2, tri);
            tri = NextTriInWalk(mTriList, tri);
        }
    }
    return 1;
}

// Построение и снос

// Кольцо node-GC для RemoveUnusedNodes; элемент = {mNext, mPrev, mIndexPtr узла}
struct TerrainNodeGcEntry {
    TerrainNodeGcEntry* mNext;
    TerrainNodeGcEntry* mPrev;
    uint16* mIndexPtr;
};
static TerrainNodeGcEntry* gTerrainNodeGcHead = nullptr; // 0x725D70
static int32 gTerrainNodeGcCount              = 0;       // 0x725D74

// Vector3-поля зануляет NSDMI
TerrainRoam::TerrainRoam() {
    mEdgeCount     = 0;
    mEdgeList      = nullptr;
    mTriList       = nullptr;
    mVertexRecList = nullptr;
    mTriCount      = 0;
    mNodeCount     = 0;
    mCellArray     = nullptr;
    mCellCount     = 0;
    mBuildTime     = MmTimeGetTime();
    mSurface       = nullptr;
}

// 0x614420
TerrainRoam::~TerrainRoam() {
    if (mSurface) {
        delete mSurface;
        mSurface = nullptr;
    }
    DestroyMeshData();
}

// 0x60BB20
void TerrainRoam::DestroyMeshData() {
    // 1) Дренаж рёбер: голова cold ?: hot, RemoveEdge и delete
    for (;;) {
        TerrainSortList* const el = mEdgeList;
        if (!el->mCold && !el->mHot) {
            break;
        }
        TerrainRoamEdge* const edge =
            static_cast<TerrainRoamEdge*>(el->mCold ? el->mCold : el->mHot);
        RemoveEdge(edge);
        delete edge;
    }
    // 2) Дренаж треугольников: RemoveTriangle и delete
    for (;;) {
        TerrainSortList* const tl = mTriList;
        if (!tl->mCold && !tl->mHot) {
            break;
        }
        TerrainRoamTriangle* const tri =
            static_cast<TerrainRoamTriangle*>(tl->mCold ? tl->mCold : tl->mHot);
        RemoveTriangle(tri);
        delete tri;
    }
    // 3) Узловые массивы: освобождается только mNodeArray, mVertexDataArray течёт
    if (mNodeArray) {
        free(mNodeArray);
        mNodeArray = nullptr;
    }
    // 4) Деревья ячеек
    if (mCellArray) {
        for (uint32 i = 0; i < mCellCount; ++i) {
            TerrainBinCell* const cell = mCellArray[i];
            if (cell) {
                delete cell;
                mCellArray[i] = nullptr;
            }
        }
        delete mCellArray;
        mCellArray = nullptr;
    }
    mTriCount  = 0;
    mNodeCount = 0;
    mCellCount = 0;
}

// 0x60C490. Проверяются только mNodeArray и mCellArray; при отказе - откат и 0
int TerrainRoam::AllocArrays(int nodeCap, int cellCount) {
    mNodeArray = static_cast<TerrainRoamNode*>(malloc((uint32)nodeCap * sizeof(TerrainRoamNode)));
    mVertexDataArray =
        static_cast<VertexData*>(malloc((uint32)nodeCap * sizeof(VertexData) + 1u));
    mCellArray = static_cast<TerrainBinCell**>(malloc((uint32)cellCount * sizeof(TerrainBinCell*)));
    mCellCount = (uint32)cellCount;
    if (!mNodeArray || !mCellArray) {
        // Удалить узловые буферы и обнулить
        if (mNodeArray) {
            free(mNodeArray);
            mNodeArray = nullptr;
        }
        if (mVertexDataArray) {
            free(mVertexDataArray);
            mVertexDataArray = nullptr;
        }
        return 0;
    }
    return 1;
}

// 0x60C560. mTriList создаётся первым
void TerrainRoam::InitLists(int nodeCap, int cellCount) {
    memset(mNodeArray, 0, (uint32)nodeCap * sizeof(TerrainRoamNode));
    memset(mCellArray, 0, (uint32)cellCount * sizeof(TerrainBinCell*));
    mTriIter       = nullptr;
    mEdgeIter      = nullptr;
    mNeedRefine    = 0;
    mNeedRecompute = 0;
    mTriList       = new TerrainSortList();
    mEdgeList      = new TerrainSortList();
    mNodeCount     = 0;
    mTriCount      = 0;
}

// Корневых ячеек сетки по оси: усечение size * const
static uint32 TerrainGridCells(float size) {
    return (uint32)(int64)((double)size * 0.0010908151743934f);
}

// Поверхность патча без тайлов высот
static TerrainSurface* TerrainCreateSurface(float centerX, float centerY, float sizeX, float sizeY, uint32 nx, uint32 ny) {
    TerrainSurface* const surface = new TerrainSurface();
    surface->mTileGridX           = 0;
    surface->mTileGridY           = 0;
    surface->mIndexCountB         = 0;
    surface->mIndexCountA         = 0;
    surface->mTileSelector        = nullptr;
    surface->mInitFlag            = 1;

    // Параметры патча; центр читается обратно из поля
    surface->mSizeX       = sizeX;
    surface->mSizeY       = sizeY;
    surface->mCenterX     = centerX;
    surface->mCenterY     = centerY;
    const float scaleX    = (float)((double)sizeX / (double)(int64)(nx << 8));
    surface->mScaleX      = scaleX;
    const double scaleYd  = (double)sizeY / (double)(int64)(ny << 8);
    const double halfX    = (double)sizeX * 0.5;
    surface->mOffsetX     = (float)(surface->mCenterX - halfX);
    surface->mMaxX        = (float)(halfX + surface->mCenterX);
    const double halfY    = (double)sizeY * 0.5;
    surface->mMaxY        = (float)(halfY + surface->mCenterY);
    surface->mOffsetY     = (float)(surface->mCenterY - halfY);
    surface->mScaleY      = (float)scaleYd;
    surface->mHalfCellX.x = scaleX * 0.5f;
    surface->mHalfCellX.y = 0.0f;
    surface->mHalfCellX.z = 0.0f;
    surface->mHalfCellY.x = 0.0f; // порядок (0, scaleY / 2, 0)
    surface->mHalfCellY.y = (float)(scaleYd * 0.5);
    surface->mHalfCellY.z = 0.0f;
    surface->mOriginStepX = 24.0f; // гистерезис UV-origin
    surface->mOriginStepY = 24.0f;
    return surface;
}

// 0x61A830. При параметрах игры 3000x3000: nx = ny = 3, 9 ячеек, 16 узлов,
// 18 треугольников; вырезаются угловые ячейки [0] и [8]
int TerrainRoam::Build(const Vector3* pos, float sizeX, float sizeY, std::span<FILE* const> tileFiles) {
    const uint32 nx               = TerrainGridCells(sizeX);
    const uint32 ny               = TerrainGridCells(sizeY);
    TerrainSurface* const surface = TerrainCreateSurface(pos->x, pos->y, sizeX, sizeY, nx, ny);
    surface->InitTiles(nx << 8, ny << 8, tileFiles);
    mSurface = surface;
    return BuildMesh(nx, ny);
}

int TerrainRoam::BuildShared(const TerrainSurface& source, const Vector3& viewPos, int32 triBudget) {
    const uint32 nx               = TerrainGridCells(source.mSizeX);
    const uint32 ny               = TerrainGridCells(source.mSizeY);
    TerrainSurface* const surface = TerrainCreateSurface(source.mCenterX, source.mCenterY, source.mSizeX, source.mSizeY, nx, ny);
    surface->mTileGridX           = nx << 8;
    surface->mTileGridY           = ny << 8;
    surface->mUvOriginX           = source.mUvOriginX;
    surface->mUvOriginY           = source.mUvOriginY;
    surface->mTileSelector        = source.mTileSelector;
    surface->mSharedTiles         = true;
    surface->mProbeView           = true;
    surface->mTriBudget           = triBudget;
    mSurface                      = surface;
    mSavedViewPos                 = viewPos;
    mSavedForward                 = gWorldFront;
    mSavedUp                      = gWorldUp;
    return BuildMesh(nx, ny);
}

int TerrainRoam::BuildMesh(uint32 nx, uint32 ny) {
    const uint32 cellCount = nx * ny;
    AllocArrays(mSurface->GetNodeBufferCapacity(), (int)cellCount);
    InitLists(mSurface->GetNodeBufferCapacity(), (int)cellCount);

    // Корневые ячейки; mLodLevel выставит SetRoots
    for (uint32 i = 0; i < cellCount; ++i) {
        TerrainBinCell* const cell = new TerrainBinCell();
        mCellArray[i]              = cell;
        if (!cell) {
            return 0; // surface и созданные ячейки утекают
        }
    }

    // Временные сетки: узлы (nx + 1) x (ny + 1) и пары треугольников по ячейкам.
    // Отказ malloc только логируется
    uint16** const nodeTemp =
        static_cast<uint16**>(malloc(sizeof(uint16*) * (nx + 1) * (ny + 1)));
    TerrainRoamTriangle** const triTemp =
        static_cast<TerrainRoamTriangle**>(malloc(2 * sizeof(TerrainRoamTriangle*) * cellCount));

    // Узлы: координаты с шагом 256, row-major nodeTemp[y * (nx + 1) + x]
    for (uint32 x = 0; x <= nx; ++x) {
        for (uint32 y = 0; y <= ny; ++y) {
            uint32 gridPair[2]           = {x << 8, y << 8};
            VertexData built             = mSurface->BuildVertexData(gridPair);
            mVertexDataArray[mNodeCount] = built;
            uint16* const idx =
                mNodeArray[mNodeCount].Init(gridPair, mNodeCount);
            ++mNodeCount;
            nodeTemp[y * (nx + 1) + x] = idx;
        }
    }

    // Треугольники: по 2 на ячейку, по колонкам (k соответствует mCellArray[k / 2])
    for (uint32 x = 1, k = 0; x <= nx; ++x) {
        for (uint32 y = 1; y <= ny; ++y, k += 2) {
            uint16* const n00 = nodeTemp[(y - 1) * (nx + 1) + (x - 1)];
            uint16* const n10 = nodeTemp[(y - 1) * (nx + 1) + x];
            uint16* const n01 = nodeTemp[y * (nx + 1) + (x - 1)];
            uint16* const n11 = nodeTemp[y * (nx + 1) + x];
            if (((x ^ y) & 1) != 0) {
                triTemp[k]     = MakeTriangle(n11, n10, n00, 0);
                triTemp[k + 1] = MakeTriangle(n00, n01, n11, 0);
            } else {
                triTemp[k]     = MakeTriangle(n10, n00, n01, 0);
                triTemp[k + 1] = MakeTriangle(n01, n11, n10, 0);
            }
        }
    }

    // Линковка соседей
    for (uint32 x = 1, k = 0; x <= nx; ++x) {
        for (uint32 y = 1; y <= ny; ++y, k += 2) {
            TerrainRoamTriangle* const tri1 = triTemp[k];
            TerrainRoamTriangle* const tri2 = triTemp[k + 1];
            TerrainRoamTriangle* nb2;
            if (((x ^ y) & 1) != 0) {
                tri1->mLeftNeighbor  = (x == nx) ? nullptr : triTemp[k + 2 * ny];
                tri1->mBaseNeighbor  = tri2;
                tri1->mRightNeighbor = (y == 1) ? nullptr : triTemp[k - 1];
                tri2->mLeftNeighbor  = (x == 1) ? nullptr : triTemp[k + 1 - 2 * ny];
                tri2->mBaseNeighbor  = tri1;
                nb2                  = (y == ny) ? nullptr : triTemp[k + 2];
            } else {
                tri1->mLeftNeighbor  = (y == 1) ? nullptr : triTemp[k - 1];
                tri1->mBaseNeighbor  = tri2;
                tri1->mRightNeighbor = (x == 1) ? nullptr : triTemp[k - 2 * ny];
                tri2->mLeftNeighbor  = (y == ny) ? nullptr : triTemp[k + 2];
                tri2->mBaseNeighbor  = tri1;
                nb2                  = (x == nx) ? nullptr : triTemp[k + 2 * ny + 1];
            }
            tri2->mRightNeighbor = nb2; // общий хвост обеих веток
        }
    }

    // Корни бинтри
    for (uint32 i = 0; i < cellCount; ++i) {
        mCellArray[i]->SetRoots(triTemp[2 * i], triTemp[2 * i + 1]);
    }

    // Вырезать оба треугольника угловых ячеек [0] и [8] противоположных углов
    // сетки 3x3; жёстко привязано к cellCount = 9
    DestroyTriangle(mCellArray[0]->mChild0->mTriangle);
    DestroyTriangle(mCellArray[0]->mChild1->mTriangle);
    DestroyTriangle(mCellArray[8]->mChild0->mTriangle);
    DestroyTriangle(mCellArray[8]->mChild1->mTriangle);

    // Проверка взаимности соседей только логировалась; выполнение продолжается
    {
        TerrainSortList* const list = mTriList;
        TerrainRoamTriangle* tri    = static_cast<TerrainRoamTriangle*>(
            list->mCold ? list->mCold : list->mHot);
        while (tri) {
            tri = NextTriInWalk(mTriList, tri);
        }
    }

    // Фрустум по сохранённому виду (у основной сетки пока нулевому) и первичный refine
    mSurface->BuildFrustum(&mSavedViewPos, &mSavedForward, &mSavedUp);
    mNeedRecompute = 1;
    mNeedRefine    = 1;
    AdaptiveRefine();
    free(nodeTemp);
    free(triTemp);
    return 1;
}

// 0x60C870
void TerrainRoam::DestroyTriangle(TerrainRoamTriangle* tri) {
    TerrainBinCell* const cell = tri->mFacet.mCell; // читается до сноса

    RemoveTriangle(tri);

    // Отвязка обратных ссылок соседей: base - 3-way с безусловным else, боковые -
    // 2-way с запасным mBaseNeighbor
    if (tri->mBaseNeighbor) {
        TerrainRoamTriangle* const nb = tri->mBaseNeighbor;
        if (nb->mBaseNeighbor == tri) {
            nb->mBaseNeighbor = nullptr;
        } else if (nb->mLeftNeighbor == tri) {
            nb->mLeftNeighbor = nullptr;
        } else {
            nb->mRightNeighbor = nullptr;
        }
    }
    if (tri->mRightNeighbor) {
        TerrainRoamTriangle* const nr = tri->mRightNeighbor;
        if (nr->mLeftNeighbor == tri) {
            nr->mLeftNeighbor = nullptr;
        } else {
            nr->mBaseNeighbor = nullptr;
        }
    }
    if (tri->mLeftNeighbor) {
        TerrainRoamTriangle* const nl = tri->mLeftNeighbor;
        if (nl->mRightNeighbor == tri) {
            nl->mRightNeighbor = nullptr;
        } else {
            nl->mBaseNeighbor = nullptr;
        }
    }

    // Снос ребра целиком: RemoveEdge и delete
    if (tri->mEdge) {
        TerrainRoamEdge* const edge = tri->mEdge;
        RemoveEdge(edge);
        delete edge;
    }

    delete tri;

    // Ячейка-лист без родителя не удаляется - утечка
    if (!cell->mParent) {
        return;
    }
    delete cell;
}

// 0x60CA80. Mark-буфер не освобождается - утечка
void TerrainRoam::RemoveUnusedNodes() {
    uint32* const used = static_cast<uint32*>(malloc(4u * mNodeCount));
    memset(used, 0, 4u * mNodeCount);

    // (1) Пометить узлы всех треугольников
    {
        TerrainSortList* const list = mTriList;
        TerrainRoamTriangle* tri    = static_cast<TerrainRoamTriangle*>(
            list->mCold ? list->mCold : list->mHot);
        while (tri) {
            used[*tri->mFacet.mNode0] = 1;
            used[*tri->mFacet.mNode1] = 1;
            used[*tri->mFacet.mNode2] = 1;
            tri                       = NextTriInWalk(mTriList, tri);
        }
    }

    // (2) Непомеченные - во временное кольцо (вставка перед головой)
    for (uint32 i = 0; i < mNodeCount; ++i) {
        if (used[i]) {
            continue;
        }
        TerrainNodeGcEntry* const entry = new TerrainNodeGcEntry;
        if (!entry) {
            continue;
        }
        entry->mPrev     = entry;
        entry->mNext     = entry;
        entry->mIndexPtr = mNodeArray[i].mIndexPtr;
        ++gTerrainNodeGcCount;
        if (gTerrainNodeGcHead) {
            TerrainNodeGcEntry* const head = gTerrainNodeGcHead;
            entry->mNext                   = head;
            entry->mPrev                   = head->mPrev;
            head->mPrev->mNext             = entry;
            head->mPrev                    = entry;
        } else {
            gTerrainNodeGcHead = entry;
        }
    }

    // (3) Дренаж кольца: swap-remove узла и VertexData, правка внешнего index-ptr,
    //     снос геоморф-записи, удаление index-ptr
    while (gTerrainNodeGcHead) {
        TerrainNodeGcEntry* const entry = gTerrainNodeGcHead;
        uint16* const indexPtr          = entry->mIndexPtr;
        const uint16 idx                = *indexPtr;
        --mNodeCount;

        VertexRec* const vr = mNodeArray[idx].mVertexRec;
        if (vr) {
            VertexRec* const head = mVertexRecList;
            if (head->mNext == vr && head->mPrev == vr) {
                if (head == vr) {
                    mVertexRecList = nullptr;
                } else {
                    head->mNext           = head;
                    mVertexRecList->mPrev = mVertexRecList->mNext;
                }
            } else {
                if (head == vr) {
                    mVertexRecList = vr->mNext;
                }
                vr->mNext->mPrev = vr->mPrev;
                vr->mPrev->mNext = vr->mNext;
            }
            VertexRec* const vr2 = mNodeArray[idx].mVertexRec; // перечитывается
            if (vr2) {
                delete vr2;
            }
        }
        if (idx != mNodeCount) {
            mNodeArray[idx]            = mNodeArray[mNodeCount];
            mVertexDataArray[idx]      = mVertexDataArray[mNodeCount];
            *mNodeArray[idx].mIndexPtr = idx;
            VertexRec* const moved     = mNodeArray[idx].mVertexRec;
            if (moved) {
                moved->mNode = &mNodeArray[idx];
            }
        }
        if (indexPtr) {
            delete indexPtr;
        }

        // Развязать и удалить элемент кольца (каждый раз голова)
        --gTerrainNodeGcCount;
        TerrainNodeGcEntry* const next = entry->mNext;
        gTerrainNodeGcHead             = (next == entry) ? nullptr : next;
        entry->mNext->mPrev            = entry->mPrev;
        entry->mPrev->mNext            = entry->mNext;
        delete entry;
    }
}
