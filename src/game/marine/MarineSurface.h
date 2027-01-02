#pragma once
#include "core/common.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Vector3.h"

#include <vector>

class Material;
class Renderer;
struct MarineFoam;
struct MarineRoamFacet;    // аргумент TriWeight/EdgeWeight
struct MarineRoamNode;     // вершины тех же функций
struct MarineRoamTriangle; // аргумент EmitTriangle
struct MaterialSequence;

// Вершина водной поверхности, раскладка scene3d::VertexFormat::Lit3: позиция,
// нормаль и три набора UV. Пока вершина не построена, первые три float заняты не
// позицией, а {sentinel, gridX, gridY}: их пишет EmitVertex, а BuildNearVertex/
// BuildVertexPlain сверяют sentinel и перезаписывают вершину целиком
struct MarineVertex { // 48 байт = stride VB
    Vector3 mPos;     // позиция (до построения: x = sentinel, y = gridX, z = gridY)
    Vector3 mNormal;  // нормаль волны (у near-вершин gMarineUpNormal)
    float mU0, mV0;   // UV0 - базовые и пенные
    float mU1, mV1;   // UV1 - они же, делённые на 1.2
    float mU2, mV2;   // UV2 - env-map отражение
};

// Динамический водный рендерабл побережья; создаёт его MarineRoam::Build.
// Держит буферы адаптивной сетки кадра (ROAM): один вершинный и два индексных -
// LOD-бакеты (near/foam-детальный и far/plain по mLodLevel фасета: <= 7 - #1, > 7 -
// #2). Draw: два прохода по одним вершинам с двумя наборами индексов, затем пена
// MarineFoam::Draw
class MarineSurface {
public:
    float mViewX;               // позиция камеры X (для env-отражения)
    float mViewY;               // позиция камеры Y
    float mViewZ;               // позиция камеры Z
    float mFlowDirX;            // направление течения и сетки X (пишет SetView)
    float mFlowDirY;            // направление течения и сетки Y
    float mFlowDirZ;            // направление течения и сетки Z
    uint32 mTime;               // время анимации, мс (из Update)
    int32 mMaxCol;              // макс. столбец сетки (clamp mViewCol в SetView)
    int32 mMaxRow;              // макс. строка сетки (clamp mViewRow)
    MarineSurface* mChildList;  // список дочерних surface (dtor -> FreeVB/FreeIB)
    float mWaveSpaceTangential; // пространственный делитель тангенциальной фазы
    float mWaveSpacePerp;       // пространственный делитель перпендикулярной фазы
    float mWaveTimeTangential;  // временной делитель тангенциальной фазы
    float mWaveTimePerp;        // временной делитель перпендикулярной фазы
    float mAmplitude;           // амплитуда волны
    // Направление ветра в радианах (аргумент табличных sin/cos). MarineWave_Init
    // зануляет его и считает из него mWindSin/mWindCos, так что направление модели
    // фиксировано
    float mWindAngle;
    float mWindSin;              // sin направления ветра
    float mWindCos;              // cos направления ветра
    float mNormalZScale;         // z-компонента сырой нормали волны (BuildVertexPlain)
    float mFoamDirA;             // масштаб направления брызг A (BuildVertexPlain)
    float mFoamDirB;             // масштаб направления брызг B (BuildVertexPlain)
    float mUvDivX;               // делитель базовых и пенных UV по X (10)
    float mUvDivY;               // делитель базовых и пенных UV по Y (10)
    MarineFoam* mFoam;           // система брызг и пены
    Material* mFoamMaterial;     // материал пены для MarineFoam::Draw
    uint32 mVertexCount;         // число вершин в VB
    MarineVertex* mVertexBuffer; // вершинный буфер, ёмкость 3N вершин
    uint32 mIndexCount1;         // число индексов бакета #1 (near/foam)
    uint16* mIndexBuffer1;       // индексный буфер #1, ёмкость 4N индексов
    uint32 mIndexCount2;         // число индексов бакета #2 (far/plain)
    uint16* mIndexBuffer2;       // индексный буфер #2
    float mViewCol;              // столбец камеры в сетке (SetView, clamp [0, mMaxCol])
    float mViewRow;              // строка камеры в сетке (clamp [0, mMaxRow])
    float mUvOriginX;            // начало UV-сетки по X (столбец последней пересборки)
    float mUvOriginY;            // начало UV-сетки по Y (строка последней пересборки)
    float mPatchW;               // ширина патча (4500)
    float mPatchH;               // высота патча (2000)
    float mCenterX;              // центр патча по X (-400, GetSubdivLevel)
    float mCenterY;              // центр патча по Y (3500)
    float mMinX;                 // минимум патча по X (mCenterX - mPatchW * 0.5)
    float mMaxX;                 // максимум патча по X (mCenterX + mPatchW * 0.5)
    float mMaxY;                 // максимум патча по Y (mCenterY + mPatchH * 0.5)
    float mMinY;                 // минимум патча по Y (mCenterY - mPatchH * 0.5)
    float mCellSizeX;            // размер ячейки по X (3.90625)
    float mCellSizeY;            // размер ячейки по Y
    // Анимированная последовательность материалов воды: создаёт AllocSeaMaterialRef
    // при активации сегмента моря, кадр гонит Update, материал кадра берёт Draw
    MaterialSequence* mMaterialRef;
    // Вершины кадра в кольце Scene3D: оба бакета и все виды кадра рисуют одну заливку
    scene3d::FrameVertices mFrameVertices {};

    // 0x607000. Патч, сетку и параметры волны Build ставит после из своих аргументов
    MarineSurface();

    // Виртуалы
    virtual ~MarineSurface();                                     // 0x610800
    virtual void SetView(const Vector3* eye, const Vector3* dir); // 0x612590
    virtual int GetSubdivLevel();                                 // 0x612520
    virtual int GetBufferCapacity();                              // 0x612510
    // Максимальная глубина дробления (11): TriWeight даёт вес 0 и SplitCell
    // прекращает дробление при mLodLevel >= неё
    virtual int GetMaxLodDepth();             // 0x612500
    virtual int Init(int maxCol, int maxRow); // 0x612290
    virtual int Update(uint32 time);          // 0x611FB0
    virtual int BeginFrame();                 // 0x610EE0
    // Обе весовые функции считают "три узла-вершины + дескриптор треугольника":
    // TriWeight - для одного, EdgeWeight - для пары смежных. facetA не читается,
    // facetB - только гейт "второй треугольник есть"
    virtual double EdgeWeight(MarineRoamNode* a0, MarineRoamNode* a1, MarineRoamNode* a2, MarineRoamFacet* facetA, MarineRoamNode* b0, MarineRoamNode* b1, MarineRoamNode* b2, MarineRoamFacet* facetB); // 0x610B30
    // facet - подобъект треугольника, а не сам треугольник: тело читает facet->mLodLevel
    virtual double TriWeight(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, MarineRoamFacet* facet); // 0x610920
    virtual double SampleWaveHeight(const Vector3* pos);                                                          // 0x611E20
    virtual void FreeVB();                                                                                        // 0x611E00
    virtual void FreeIB();                                                                                        // 0x611DC0
    virtual void EmitVertex(const MarineRoamNode* node);                                                          // 0x611D50
    virtual void EmitTriangle(uint16 i0, uint16 i1, uint16 i2, MarineRoamTriangle* triangle);                     // 0x610F00
    virtual void Draw(Renderer* renderer);                                                                        // 0x6123E0

    // 0x60E000 - создать последовательность материалов воды и привязать её к surface;
    // для воды приходит count = 1 и массив из одного "mat_sea0". Возвращает mMaterialRef
    MaterialSequence* AllocSeaMaterialRef(uint32 count, Material* const* materials);

private:
    // Бакет индексов материалом текущего кадра последовательности; материал
    // описывается и для пустого бакета: его смешивание, туман и глубину наследуют
    // следующие отрисовки
    void DrawBucket(Renderer* renderer, const MarineVertex* vertices, scene3d::FrameVertices* source, const uint16* indices, uint32 indexCount);
    // Вершины кадра с UV отражения неба от точки eye: UV в mVertexBuffer посчитаны от
    // камеры главного вида, и в грани куба слой отражения лёг бы со сдвигом
    const MarineVertex* PrepareEnvVertices(const Scene3D& scene, const Vector3& eye);
    // Near-вершина (mLodLevel <= 7): плоский (z = 0) отражающий и пенный оверлей
    void BuildNearVertex(uint16 idx);
    // Far-вершина (mLodLevel > 7): волновая вершина, z - высота волны
    void BuildFarVertex(uint16 idx, uint32 splitKey);
    // 0x612080 - env-map отражение near-вершины в текстурные UV
    void ComputeReflectUV(float worldX, float worldY, float worldZ, const float* upDir, float* outReflU, float* outReflV) const;
    // 0x6114F0 - построение и запись волновой вершины VB[index], спавн пены на гребне
    void BuildVertexPlain(const uint32* gridPair, uint16 index);

    std::vector<MarineVertex> mEnvVertices;
    Vector3 mEnvEye {};
    scene3d::FrameVertices mEnvFrameVertices {};
};
