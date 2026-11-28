#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <cstdio>
#include <span>

class TerrainRoam;
class TerrainDetailGridLayer;
class TerrainDetailChunkLayer;
class TheGame;
class Renderer;
class ColPoint;

// Внешний фасад живого террейна и генератор рендер-ресурса "$$GeneratorOfTerrain":
// меш, копия последнего вида (дельта-гейты SetView), геометрия патча и слоты
// слоёв растительности (kust/tree23/tree45/aa2/aa3). Синглтон gTerrain: создаёт
// PreLoadGame из трёх terrainN.raw через LoadTerrainData(3550, -4500, 0, 3000,
// 3000), удаляет EndLevel
class Terrain {
public:
    TerrainRoam* mMesh = nullptr;
    Vector3 mLastViewPos; // копия вида прошлого SetView (дельта-гейт)
    // Нормализованный forward прошлого SetView; на первом кадре нулевой, поэтому
    // первый SetView идёт резким путём
    Vector3 mLastForward;
    Vector3 mCenter; // центр патча (3550, -4500, 0)
    float mSizeX {}; // 3000.0
    float mSizeY {}; // 3000.0
    // Сетки растительности: LoadTerrainData ставит стартовые значения (ближняя
    // выключена, дальняя 40x40), SetDetailDensity - живые из слайдеров графики.
    // Число инстансов чанк-слоя = CellsX * CellsY; шаг клетки = размер патча / count
    int32 mNearCellsX {};                         // клетки ближней сетки ("kust", патч 250);
    int32 mNearCellsY {};                         // LoadTerrainData: 0
    float mNearStepX {};                          // 250 / mNearCellsX; при count = 0 -
    float mNearStepY {};                          // +inf делением на ноль
    int32 mFarCellsX {};                          // клетки дальней сетки (деревья, патч 750);
    int32 mFarCellsY {};                          // LoadTerrainData: 40
    float mFarStepX {};                           // 750 / mFarCellsX (18.75 при 40)
    float mFarStepY {};
    TerrainDetailGridLayer* mGridLayer = nullptr; // раскладчик растительности
    TerrainDetailChunkLayer* mChunkLayers[5] {};  // kust/tree23/tree45/aa2/aa3

    Terrain()                          = default;
    Terrain(const Terrain&)            = delete;
    Terrain& operator=(const Terrain&) = delete;
    // 0x614830
    ~Terrain();

    // 0x614280 - поля патча, new TerrainRoam, Build, конфиг. Возвращает this
    Terrain* LoadTerrainData(float posX, float posY, float posZ, float sizeX, float sizeY, std::span<FILE* const> tileFiles);

    // 0x6148F0 - per-frame установка вида. Сдвиг >= 50 или поворот >= 45 гр. -
    // резкий путь: полный дренаж рёбер, подмена forward у двух точек интереса в
    // одиночной игре, немедленный AdaptiveRefine; иначе плавный. Возврат игнорируется
    Vector3* SetView(const Vector3* pos, const Vector3* forward, const Vector3* up);

    // 0x614F00 - установка вида при загрузке модуля: bbox-гейт патча (Y-min
    // сравнивается с половиной sizeX, а не sizeY), вне бокса - форс-направление по
    // ближайшей точке интереса (при равенстве диагональ (1, -1, 0)), AdaptiveRefine
    // и RemoveUnusedNodes
    void SetViewBBox(const Vector3* pos, const Vector3* forward, const Vector3* up);

    // Отрисовка готового шага кадра: поверхность и пять чанк-слоёв растительности.
    // Грани куба окружения рисуют сетку пробы, пока она есть
    void Draw(Renderer* renderer);
    // Шаг кадра по камере игры до всех видов (TheGame::PrepareFrame): SetView,
    // RebuildBuffers, раскладка растительности (grid-Driver)
    void StepFrame();
    // Шаг сетки пробы куба окружения от точки съёмки pos: не больше раза за кадр и
    // до отрисовки граней. Сетка строится при первом шаге на тайлах высот основной,
    // уточняется во все стороны от pos; растительность не трогает
    void StepProbe(const Vector3& pos);
    // Патч террейна ближе range по горизонтали от точки
    bool IsInRange(const Vector3& pos, double range) const;
    // Grid-слой и чанк-слои 0..3; пятый не проверяется
    bool HasDetailLayers() const { return mGridLayer && mChunkLayers[0] && mChunkLayers[1] && mChunkLayers[2] && mChunkLayers[3]; }

    // 0x614480 - плотности сеток растительности по слайдерам графики (grf, dtl в
    // долях): count = trunc(grf * dtl * K), K = 40 дальняя / 20 ближняя, count < 5 -
    // 0; шаг = патч / count (+inf при 0)
    void SetDetailDensity(float grf, float dtl);

    // 0x614500 - создать grid-слой (если слот пуст) и 5 чанк-слоёв (только если
    // пусты все пять). Сетевой режим влияет только на выбор модуля мешей
    void CreateDetailLayers(TheGame* game);

    // Сэмплеры растительности для TerrainDetailGridLayer::Driver.
    // 0x616BA0 - точка внутри патча; верхняя граница обеих осей с полем -60, нижняя - без
    int IsInsideDetailPatch(const Vector3* pos);
    // 0x6167E0 - высота с диагональной билинейной интерполяцией по сетке шага 4;
    // вне границ surface - 450.0
    double SampleDetailHeight(float x, float y);
    // 0x6152E0 - билинейно интерполированная нормаль той же сетки шага 4; вне
    // границ - (0, 0, 1)
    void SampleDetailNormal(float x, float y, Vector3* out);

    // Коллизия террейна для CollisionOfTerrainCB.
    // 0x6164B0 - заметание сферы по отрезку start -> end шагами по 5.0; при касании
    // пишет точку и нормаль, возврат 1
    int SweepSphere(const Vector3* start, const Vector3* end, float radius, Vector3* outPoint, Vector3* outNormal);
    // 0x615730 - сфера на отрезке против плоскости рельефа по 4 пробам высоты
    // вокруг середины отрезка
    int CollideSphereSegment(const Vector3* p0, const Vector3* p1, float radius, Vector3* outPoint, Vector3* outNormal);

private:
    TerrainRoam* mProbeMesh = nullptr;
    Vector3 mProbeViewPos; // точка прошлого StepProbe (дельта-гейт)
};

inline Terrain* gTerrain = nullptr; // 0x6F33D4

// 0x5693E0 - рендер-callback ресурса "$$GeneratorOfTerrain"
int GeneratorOfTerrainCB(void* resource, Renderer* renderer);

// 0x5694E0 - callback ресурса "$$CollisionOfTerrain": заметание сферы запроса по
// его отрезку; при попадании кладёт в point статические параметры и форму террейна
int CollisionOfTerrainCB(void* resource, ColPoint* point);
