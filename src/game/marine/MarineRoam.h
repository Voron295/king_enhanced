#pragma once
#include "core/common.h"
#include "game/marine/MarineBinCell.h"
#include "game/marine/MarineRoamEdge.h"
#include "game/marine/MarineRoamFacet.h"
#include "game/marine/MarineRoamNode.h"
#include "game/marine/MarineRoamTriangle.h"
#include "game/marine/MarineSortList.h"
#include "math/Vector3.h"

class MarineSurface;

// ROAM-менеджер адаптивной триангуляции моря: строит и держит MarineSurface и
// адаптивную сетку - плоская топология в grid-координатах дробится и сливается у
// камеры каждый кадр, высота волны применяется в вершинах при отрисовке

// Элемент временного списка неиспользуемых grid-узлов, который строит и тут же
// дренирует GcNodes: интрузивное кольцо без ключа, нагрузка - grid-узел
struct MarineGcEntry {
    MarineGcEntry* mNext;  // узел кольца - сам элемент
    MarineGcEntry* mPrev;
    MarineRoamNode* mNode; // узел-кандидат на удаление
};

// Параметры волновой симуляции
struct MarineWavePhysics {
    MarineSurface* mSurface; // владелец
    float mWavelength;       // speed / (9.81 * 0.13), в конце *= 1000
    float mHeight;           // p1^2 * 9.81 / 2pi, промежуточная высота
    float mDirection;        // atan2 ветра, но всегда зануляется
    float mWindSpeed;        // |ветер|, кламп 12
    float mPatchSize;        // 3000
    float mAmplitude;        // текущая амплитуда, не прыгает
    float mAmplitudeTarget;  // целевая, к ней тянется mAmplitude
};

// Хелперы волновой физики для MarineRoam::WaveInit и MarineMesh::WindToWave

// Из скорости ветра получить wavelength, height и амплитуду. speed приходит
// неусечённым, кламп 12.0 сравнивает именно его; возвращается тоже неусечённая
// амплитуда. twoPi - параметр: у вызывающих свои константы 2pi
double MarineWaveFromSpeed(MarineWavePhysics* p, double speed, float twoPi);

// Гейт пены: активна, пока амплитуда в [1.2, 1.45]; NaN - выключено. amplitude в
// double: сравнивается неусечённое значение, а не записанное поле
void MarineWaveUpdateSurf(MarineSurface* surface, double amplitude);

class MarineRoam {
public:
    MarineSurface* mSurface {};         // рендерабл, создаёт Build
    MarineBinCell** mCellArray {};      // корни бинтри по ячейкам
    MarineRoamNode** mNodeArray {};     // узлы
    uint32 mNeedRefine {};              // dirty: RebuildBuffers -> RefineStep
    uint32 mNeedRecompute {};           // dirty: RebuildBuffers -> RecomputeWeights
    MarineSortList* mEdgeList {};       // список рёбер
    MarineSortList* mTriList {};        // активный сорт-список треугольников (по mPriority)
    uint16 mNodeCount {};               // число узлов в mNodeArray
    uint16 mTriCount {};                // число треугольников
    MarineRoamTriangle* mTriIter {};    // refine-итератор по mTriList (RecomputeWeights/GcNodes)
    MarineRoamEdge* mEdgeIter {};       // итератор по mEdgeList (RecomputeWeights)
    uint32 mCellCount {};               // число ячеек (аргумент AllocArrays)
    uint16 mEdgeCount {};               // число рёбер
    Vector3 mPos;                       // центр патча (-400, 3500, 0); при работе - позиция камеры
    Vector3 mDir;                       // направление сетки (1, 1, 0); при работе - направление взгляда камеры
    double mClockMs {};                 // время моря: сумма шагов StepWater, мс
    MarineWavePhysics* mWavePhysics {}; // параметры волны

    // 0x60D290 - массивы сетки: nodeCap * 12 / cellCount * 4
    int AllocArrays(int nodeCap, int cellCount);
    // 0x60D330 - инициализация списков и счётчиков
    void InitLists();
    // 0x60D1C0 - per-frame сборка буферов: dirty-пересчёт, surface->BeginFrame,
    // EmitVertex по узлам, обход mTriList -> EmitTriangle
    int RebuildBuffers();
    // 0x60CF10 - пересчёт весов обоих списков с бюджетом по времени: треугольники
    // до 2 мс, рёбра - остаток текущей миллисекунды. Возврат всегда 1
    int RecomputeWeights();
    // 0x60D0F0 - шаг адаптивного уточнения: схлопывание рёбер и дробление
    // треугольников до бюджета GetSubdivLevel. 0 - делать нечего
    int RefineStep();
    // 0x60D3D0 - полный пересчёт весов треугольников (бюджет 1000 мс) и дробление до
    // бюджета; путь загрузки уровня. Возврат - последний GetSubdivLevel
    uint32 AdaptiveRefine();
    // 0x60D710 - убрать из mNodeArray узлы, которых нет ни в одном треугольнике.
    // Возврат всегда 0
    int GcNodes();
    // 0x612930 - достройка топологии после Build: прогнать bintree-ячейки, связать
    // рёбрами треугольники-сиблинги, слить рёбра и подчистить узлы. a2 не используется
    int Finalize(int a2);
    // 0x612840 - карвинг: рекурсивно вырезать из меша прямоугольный угол карты.
    // Треугольник ячейки классифицируется против угла и сносится, дробится (чтобы
    // приблизить границу) или остаётся. Возврат не читается
    int ProcessCellTree(MarineBinCell* cell);
    // 0x60FBD0 - создать mWavePhysics и заполнить параметры волны
    void WaveInit(Vector3 wind);
    // 0x60FEA0 - главный построитель меша. pos - центр патча (читаются x/y);
    // sizeX/sizeY - размеры патча (4500/2000 -> Nx = 9, Ny = 4: 50 узлов, 36 ячеек,
    // 72 треугольника); a5 не используется. 1 - успех, 0 - отказ new корневой ячейки
    int Build(const Vector3* pos, float sizeX, float sizeY, int a5);
    MarineRoam();

    // 0x60DC70. Своя часть; базовую часть освобождает BaseDtor, вызываемый последним
    virtual ~MarineRoam();
    // 0x600C20
    virtual int Ret0Stub1();

private:
    // 0x6062A0 - создать треугольник на тройке узлов, взвесить (surface->TriWeight) и
    // вставить в mTriList. splitKey - уровень дробления: Build передаёт 0, SplitCell -
    // parent->mLodLevel + 1, merge-хелперы - на 1 меньше
    MarineRoamTriangle* MakeTriangle(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, uint32 splitKey);
    // 0x60D6E0 - схлопнуть все рёбра списка
    int DrainEdges();
    // Один шаг главного цикла Finalize: решить, нужно ли треугольнику ребро, и создать его
    void TryCreateEdgeForTri(MarineRoamTriangle* tri);
    // 0x606230 - вынуть треугольник из mTriList: подвинуть refine-итератор, если он
    // стоял на этом треугольнике, уменьшить mTriCount и отвязать от списка
    void RemoveTriangle(MarineRoamTriangle* tri);
    // 0x606AF0 - слияние пары треугольников в один (ребро с одной ячейкой): вынуть
    // оба из списка, создать общий треугольник уровнем выше, перевязать соседей,
    // утилизировать освободившийся grid-узел и удалить оба исходных
    void MergePair(MarineRoamTriangle* t0, MarineRoamTriangle* t1, MarineRoamTriangle** out);
    // 0x606CC0 - слияние ромба: четыре треугольника -> два. {t0, t1} - пара ячейки A,
    // {t2, t3} - пара ячейки B. Уровень второго нового треугольника берётся из t0, а не
    // из t2: при разных уровнях половин ромба получится неверный LOD. Соседи
    // перевязываются до записи соседей новых треугольников - важно, если сосед сам из
    // сливаемых
    void MergeDiamond(MarineRoamTriangle* t0, MarineRoamTriangle* t1, MarineRoamTriangle* t2, MarineRoamTriangle* t3, MarineRoamTriangle** outA, MarineRoamTriangle** outB);
    // 0x6066D0 - схлопнуть ребро: ячейки пары теряют детей, вместо 4 (или 2)
    // треугольников остаётся 2 (или 1), сами ячейки становятся листьями
    static void MergeEdge(MarineRoamEdge* edge, MarineRoam* roam);
    // 0x605870 - дробление: RefineStep берёт из mTriList треугольник с максимальным
    // приоритетом и дробит его. Форсированное дробление: сперва дробится base-сосед,
    // отсюда стек-прогулка по mBaseNeighbor и главный цикл, разбирающий стек парами
    // (ромб) либо поодиночке
    static void SplitCell(MarineBinCell* cell, MarineRoam* mesh);
    // 0x606370 - завести grid-узел и зарегистрировать его в mNodeArray; gridPair =
    // {mGridX, mGridY}
    MarineRoamNode* AddNode(const uint32* gridPair);
    // Утилизация освободившегося grid-узла: swap-remove из mNodeArray и delete
    void RemoveNode(MarineRoamNode* node);
    // 0x606430 - создать ребро по паре bintree-ячеек, взвесить и вставить в mEdgeList.
    // cellB может быть 0 (ребро с одним треугольником). 0, если Setup отказал
    MarineRoamEdge* CreateEdge(MarineBinCell* cellA, MarineBinCell* cellB);
    // 0x6063B0 - вынуть ребро из mEdgeList: подвинуть mEdgeIter, уменьшить mEdgeCount,
    // развязать обратные ссылки mEdge у треугольников ребра и отвязать от списка. Само
    // ребро удаляет вызывающий
    void RemoveEdge(MarineRoamEdge* edge);
    // Развязать обратные ссылки mEdge у треугольников ребра. Одиночное дробление в
    // SplitCell использует свой вариант с проверкой каждого ребёнка на null
    void DetachEdgeFromTriangles(MarineRoamEdge* edge);
    // Карвинг (вырезание угла карты); все три зовёт только ProcessCellTree.
    // 0x612720 - попадает ли grid-узел вне вырезаемого угла
    int IsNodeOutsideCarveCorner(const uint32* gridPair);
    // 0x6127A0 - классифицировать треугольник против угла по трём вершинам:
    // 1 - целиком в углу (сносить), 2 - пересекает границу (дробить), 4 - целиком вне
    int ClassifyTriRegion(MarineRoamTriangle* tri);
    // 0x60D4D0 - снести треугольник вместе с его ячейкой-листом: подвинуть итераторы,
    // отцепить от списка и соседей, снести ребро, затем удалить треугольник и ячейку
    void DestroyCarvedTriangle(MarineRoamTriangle* tri);

    // 0x60CD40 - разрушение базовой части: списки, массивы узлов и ячеек, счётчики
    void BaseDtor();
};
