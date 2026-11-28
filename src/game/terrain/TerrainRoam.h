#pragma once
#include "VertexData.h"
#include "core/common.h"
#include "game/terrain/TerrainBinCell.h"
#include "game/terrain/TerrainRoamEdge.h"
#include "game/terrain/TerrainRoamFacet.h"
#include "game/terrain/TerrainRoamNode.h"
#include "game/terrain/TerrainRoamTriangle.h"
#include "game/terrain/TerrainSortList.h"
#include "game/terrain/VertexRec.h"
#include "math/Vector3.h"

#include <cstdio>
#include <span>

// ROAM-менеджер живого террейна: держит TerrainSurface (рендер и хайтмап),
// адаптивную сетку (bintree-ячейки, grid-узлы, треугольники, рёбра), сорт-списки
// refine и кольцо геоморф-записей VertexRec (плавная анимация вершин)

class TerrainSurface;

class TerrainRoam {
public:
    // 0x614420. delete mSurface и DestroyMeshData
    virtual ~TerrainRoam();
    // 0x600C20
    virtual int Ret0Stub1() {
        return 0;
    }

    // Зануление списков, счётчиков и массива ячеек, mBuildTime = timeGetTime
    TerrainRoam();

    TerrainSurface* mSurface;
    TerrainBinCell** mCellArray;     // корни bintree по ячейкам сетки
    TerrainRoamNode* mNodeArray {};  // узлы по значению
    VertexData* mVertexDataArray {}; // параллельный массив вершин
    uint32 mNeedRefine {};           // dirty: RebuildBuffers -> RefineStep
    uint32 mNeedRecompute {};        // dirty: RebuildBuffers -> RecomputeWeights
    TerrainSortList* mEdgeList;      // рёбра, ключ mKey по возрастанию
    TerrainSortList* mTriList;       // треугольники, ключ mPriority по убыванию
    uint16 mNodeCount;
    uint16 mTriCount;
    VertexRec* mVertexRecList;        // кольцо геоморф-записей (голова)
    uint32 mBuildTime;                // timeGetTime, штамп для VertexRec
    TerrainRoamTriangle* mTriIter {}; // refine-итератор, переживает кадр
    TerrainRoamEdge* mEdgeIter {};
    uint32 mCellCount;                // число корневых ячеек
    uint16 mEdgeCount;
    // Сохранённый вид: пишет SetView, читает BuildFrustum; forward нормализован
    Vector3 mSavedViewPos;
    Vector3 mSavedForward;
    Vector3 mSavedUp;
    uint32 mRenderTime {}; // timeGetTime перед RebuildBuffers, пишет Terrain::StepFrame
    // 0x6084A0 - создать треугольник на тройке index-ptr, посчитать центроид,
    // errorRadius, mError и mPriority (TriWeight) и вставить в mTriList
    TerrainRoamTriangle* MakeTriangle(uint16* node0, uint16* node1, uint16* node2, uint32 lodLevel);

    // 0x608E60 - копия VertexData узла по index-ptr
    VertexData CopyNodeVertexData(const uint16* indexPtr);
    // 0x609CD0 - завести grid-узел: BuildVertexData в mVertexDataArray[mNodeCount],
    // новый index-ptr, заполнить узел, ++count. Возвращает index-ptr; VertexRec
    // создаёт вызывающий
    uint16* AddNodeCore(const uint32* gridPair);
    // 0x608AB0 - AddNodeCore, геоморф-запись VertexRec (built из массива, interp от
    // вызывающего) и вставка в кольцо
    uint16* AddNode(const uint32* gridPair, const VertexData* interpVD, uint32 lodLevel);
    // 0x608430 - вынуть треугольник из mTriList (поправка mTriIter, --mTriCount);
    // сам треугольник не удаляет
    void RemoveTriangle(TerrainRoamTriangle* tri);
    // 0x608E90 - вынуть ребро из mEdgeList: поправка mEdgeIter, --mEdgeCount, отвязка
    // 4 треугольников и UnlinkEdge; ребро не удаляет. mCellA не проверяется на null,
    // mCellB проверяется
    void RemoveEdge(TerrainRoamEdge* edge);
    // 0x609900 - раздробить треугольник пополам новым узлом на середине гипотенузы:
    // снос ребра, RemoveTriangle, новый узел и VertexRec, 2x MakeTriangle, перевязка
    // соседей. Ячейки строит SplitCell; возврат всегда 1
    int SplitTriangle(TerrainRoamTriangle* tri, TerrainRoamTriangle** out1, TerrainRoamTriangle** out2);
    // 0x607380 - форсированное дробление ROAM: цепочка base-соседей через глобальный
    // стек, ромбы парой, одиночки половиной
    static void SplitCell(TerrainBinCell* cell, TerrainRoam* mesh);
    // 0x608F10 - ребро на паре ячеек: 3 фасета, нормализация детей (свап в чужой
    // ячейке), Setup A/B, вес, вставка в mEdgeList. 0 при отказе валидации
    TerrainRoamEdge* CreateEdge(TerrainBinCell* cellA, TerrainBinCell* cellB);
    // 0x60A020 - создать ребро треугольнику, если он с сиблингом образует
    // схлопываемую пару
    void TryCreateEdgeForTri(TerrainRoamTriangle* tri);

    // 0x609D50 - схлопнуть ребро: RemoveEdge, MergePair/MergeDiamond, ячейки
    // становятся листьями, delete edge, TryCreateEdgeForTri новым
    static void MergeEdge(TerrainRoamEdge* edge, TerrainRoam* mesh);
    // 0x60A130 - слить пару треугольников одной ячейки в один уровнем выше (граница
    // меша - второй ячейки нет)
    void MergePair(TerrainRoamTriangle* t0, TerrainRoamTriangle* t1, TerrainRoamTriangle** out);
    // 0x60A3D0 - слить ромб (2 + 2 треугольника двух ячеек) в два уровнем выше. lod
    // newB берётся от t0; удаление в порядке t1, t2, t3, t0
    void MergeDiamond(TerrainRoamTriangle* t0, TerrainRoamTriangle* t1, TerrainRoamTriangle* t2, TerrainRoamTriangle* t3, TerrainRoamTriangle** outA, TerrainRoamTriangle** outB);
    // Утилизировать средний узел слитой пары: развязать кольцо VertexRec и удалить
    // запись, swap-remove узла и VertexData из параллельных массивов, поправить
    // внешний index-ptr переехавшего узла, удалить index-ptr
    void RemoveNode(uint16* indexPtr);

    // 0x60CA50 - схлопнуть все рёбра (полный дренаж перед резким сдвигом камеры)
    void DrainAllEdges();
    // 0x60C620 - полный проход весов (бюджет 1000 мс) и дробление до GetTriBudget.
    // Путь загрузки и скачка камеры
    uint32 AdaptiveRefine();
    // 0x60BDB0 - per-frame пересчёт весов обоих списков, бюджет по итерациям
    // (400 треугольников / 200 рёбер), reinsert только при изменении веса
    void RecomputeWeights();
    // 0x60C0D0 - шаг баланса split-vs-merge (до 50 итераций): пока лучший
    // треугольник дороже дешёвого ребра - дробить, при переборе бюджета или
    // вырождении - схлопывать. Возврат -> mNeedRefine
    int RefineStep();
    // 0x60C220 - per-frame пересборка: dirty-шаги, BeginFrame, геоморф-GC кольца
    // VertexRec, SetVertexArray, тороидальная регенерация UV, эмиссия треугольников.
    // Возврат всегда 1
    int RebuildBuffers();

    // 0x60C490 - аллокация параллельных массивов узлов и вершин (vertex-буфер на
    // 1 байт больше) и массива корневых ячеек. Проверяются только mNodeArray/mCellArray
    int AllocArrays(int nodeCap, int cellCount);
    // 0x60C560 - memset массивов, зануление итераторов и dirty-флагов, создание двух
    // SortList (mTriList первым)
    void InitLists(int nodeCap, int cellCount);
    // 0x61A830 - главный построитель: surface, параметры патча, InitTiles, сетка
    // (nx + 1) x (ny + 1) узлов с шагом 256, 2 треугольника на ячейку (диагональ по
    // чётности (x ^ y) & 1), линковка соседей, SetRoots, вырез обоих треугольников
    // угловых ячеек [0] и [8], BuildFrustum по нулевому виду, первичный AdaptiveRefine
    int Build(const Vector3* pos, float sizeX, float sizeY, std::span<FILE* const> tileFiles);
    // Сетка пробы куба окружения на тайлах высот source (их не читает и не
    // освобождает): тот же патч, клин во все стороны, свой бюджет; первичный refine
    // от viewPos
    int BuildShared(const TerrainSurface& source, const Vector3& viewPos, int32 triBudget);
    // Сетка корневых ячеек nx x ny на готовой mSurface и первичный AdaptiveRefine
    int BuildMesh(uint32 nx, uint32 ny);
    // 0x60C870 - тяжёлый снос треугольника: из списка, отвязка соседей, снос ребра,
    // delete tri, отцеп и снос его bincell-листа с поддеревом
    void DestroyTriangle(TerrainRoamTriangle* tri);
    // 0x60BB20 - снос меша: дренаж рёбер и треугольников, free узловых массивов,
    // снос деревьев ячеек. mVertexDataArray, оба SortList и кольцо VertexRec не
    // освобождаются - утечка
    void DestroyMeshData();
    // 0x60CA80 - GC узлов, не используемых ни одним треугольником, с компакцией
    // параллельных массивов. Mark-буфер не освобождается - утечка
    void RemoveUnusedNodes();
};

// 0x61C1E0 - середина двух VertexData: позиция и нормаль = (a + b) * 0.5, оба
// UV-набора копируются из b без усреднения
VertexData VertexData_Midpoint(const VertexData* a, const VertexData* b);
