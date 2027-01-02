#pragma once
#include "VertexData.h"
#include "core/common.h"
#include "game/terrain/TerrainHeightTiles.h"
#include "game/terrain/TerrainTile.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Vector3.h"

#include <cstdio>
#include <span>

struct TerrainRoamFacet;    // аргумент TriWeight/FacetWeight
struct TerrainRoamTriangle; // аргумент EmitTriangle
class Renderer;
class Material;

// Рендерабл живого террейна: инлайн-буферы индексов (2x9999 uint16), два
// материала, параметры хайтмапа и 3 LOD-тайла высот и нормалей (terrain0/1/2.raw)

// Клин видимости на плоскости XY с вершиной в камере: направления двух границ, видимое -
// слева от каждой. Правая направлена от камеры, левая - к ней. Нулевой клин пропускает всё
struct TerrainWedge {
    float mRightX {};
    float mRightY {};
    float mLeftX {};
    float mLeftY {};

    // 0x6083D0 - задевает ли клин окружность; dx, dy - её центр относительно камеры
    bool Touches(float dx, float dy, float radius) const {
        return !(dy * mRightX - dx * mRightY < -radius) && !(dy * mLeftX - dx * mLeftY < -radius);
    }
};

class TerrainSurface {
public:
    // 0x61B890. Освобождает только свои 3 тайла и селектор: mVertexArray
    // принадлежит мешу, индекс-буферы встроены
    virtual ~TerrainSurface();
    // 0x61BF60 - бюджет треугольников
    virtual int GetTriBudget() {
        return mTriBudget;
    }
    // 0x61BCD0 - селектор, 3 тайла 257x257, чтение .raw и расчёт нормалей.
    // Аргументы (nx << 8, ny << 8) уходят в mTileGridX/Y и больше не читаются
    virtual int InitTiles(uint32 gridSizeX, uint32 gridSizeY, std::span<FILE* const> tileFiles);
    // 0x61BB50 - обнулить счётчики кадра; возврат 0
    virtual int BeginFrame();
    // 0x61BF70 - подключить вершинный буфер меша
    virtual VertexData* SetVertexArray(VertexData* vertices);
    // 0x61BB60 - треугольник в индекс-буфер A или B по высоте Z вершин (любая >=
    // gTerrainHeightSplit - B). Порядок индексов i0, i2, i1; tri не используется.
    // Ёмкость 9999 не проверяется
    virtual void EmitTriangle(uint32 i0, uint32 i1, uint32 i2, TerrainRoamTriangle* tri);
    // 0x61BEB0 - бакеты A и B своими материалами, вершины - один кусок кадра на оба
    // бакета и все виды кадра
    virtual void Draw(Renderer* renderer);

    Vector3 mViewPos;              // позиция камеры, сырая копия
    Vector3 mViewDir;              // нормализованное направление вида; x/y - ориентация фрустума
    Vector3 mViewUp;               // третий вектор вида, сырая копия
    uint32 mTileGridX {};          // nx << 8 из InitTiles; не читается
    uint32 mTileGridY {};
    float mOriginStepX {};         // 24.0f - порог гистерезиса UV-origin по X
    float mOriginStepY {};         // 24.0f - по Y
    TerrainWedge mOuterWedge;      // грубое усечение
    TerrainWedge mInnerWedge;      // вне него вес вдвое меньше при dist >= 500
    VertexData* mVertexArray {};   // вершины меша
    uint32 mVertexCount {};        // RebuildBuffers = mNodeCount
    uint32 mIndexCountA {};        // счётчики индекс-буферов, зануляет BeginFrame
    uint32 mIndexCountB {};
    uint16 mIndexBufferA[9999] {}; // бакет A, суша
    uint16 mIndexBufferB[9999] {}; // бакет B, высокие вершины
    Material* mMaterialA {};       // материал бакета A
    Material* mMaterialMid {};     // материал "ter050"; читателей нет
    Material* mMaterialB {};       // материал бакета B
    uint32 mInitFlag {};           // 1 после Build или сдвига origin - RebuildBuffers регенерирует UV
    float mSizeX {};               // размер патча X
    float mSizeY {};               // размер патча Y
    float mCenterX {};             // центр патча X
    float mCenterY {};             // центр патча Y
    float mOffsetX {};             // мировой minX, сдвиг grid -> world по X
    float mMaxX {};                // мировой maxX
    float mMaxY {};                // мировой maxY
    float mOffsetY {};             // мировой minY
    float mScaleX {};              // масштаб grid -> world по X = sizeX / (nx << 8)
    float mScaleY {};              // масштаб grid -> world по Y = sizeY / (ny << 8)
    Vector3 mHalfCellX;            // (mScaleX / 2, 0, 0)
    Vector3 mHalfCellY;            // (0, mScaleY / 2, 0)
    // Движущийся UV-origin в grid-координатах; 30000.0 - ещё не ставился
    float mUvOriginX {};
    float mUvOriginY {};
    TerrainHeightTiles* mTileSelector {}; // 3 LOD-тайла
    scene3d::FrameVertices mFrameVertices {};
    int32 mTriBudget {3000};
    // Тайлы высот чужие: их освобождает поверхность-владелец
    bool mSharedTiles {};
    // Поверхность пробы куба окружения: клин усечения во все стороны, UV-origin
    // ведёт основная поверхность
    bool mProbeView {};

    // Значения полям даёт Build
    TerrainSurface() = default;

    // Материал описывается и для пустого бакета: его смешивание, туман и глубину
    // наследуют следующие отрисовки
    void DrawBucket(Renderer* renderer, Material* material, const uint16* indices, uint32 indexCount);
    // 0x608BE0 - собрать интерполированную вершину по grid-узлу:
    // world = grid * scale + offset, высота и нормаль из хайтмапа, два набора UV
    VertexData BuildVertexData(const uint32* gridPair);
    // 0x61BC20 - высота по grid-паре
    float SampleHeight(const uint32* gridPair);
    // 0x615D30 - высота в мировой точке (x, y) по сетке шага 4; вне границ - 450.0
    double SampleHeightAt(const Vector3* pos);

    // 0x61B9A0 - LOD-вес треугольника (экранная ошибка ROAM): 0, если lodLevel
    // достиг потолка или треугольник вне усечения или дальше 1500; 1000, если камера
    // внутри errorRadius или ближе 50; иначе mError / dist (с половинным штрафом при
    // частичном усечении, dist >= 500, lod >= 8) либо 10 / (dist + 1) при lod < 8
    float TriWeight(const TerrainRoamFacet* facet);

    // 0x609740 - экранный вес фасета для рёберной очереди. За 1500 и вне клина -
    // 1e-5 / dist, lod-гейт - 8, формула mError / dist + 0.05 (вдвое меньше вне
    // внутреннего клина). mError у рёберных фасетов всегда 0
    float FacetWeight(const TerrainRoamFacet* facet);

    // 0x607230 - ёмкость узловых буферов
    int GetNodeBufferCapacity() const {
        return 3000;
    }

    // 0x607190 - mViewPos = pos, mViewDir = normalize(fwd), mViewUp = up
    void StoreViewParams(const Vector3* pos, const Vector3* fwd, const Vector3* up);

    // 0x614C70 - тороидальный гистерезис UV-origin (пороги mOriginStepX/Y, сдвиг
    // взводит mInitFlag) и построение клиньев из нормализованного forward.xy,
    // повёрнутого на +-полууглы конфига. У mProbeView клинья нулевые: все проверки
    // клина проходят
    void BuildFrustum(const Vector3* pos, const Vector3* fwd, const Vector3* up);
    // UV-origin основной поверхности; сдвиг взводит mInitFlag
    void FollowUvOrigin(const TerrainSurface& source);
};

// 0x607220 - потолок глубины дробления ROAM: lodLevel >= потолка - вес 0
inline int Terrain_GetMaxSubdivDepth() {
    return 12;
}
