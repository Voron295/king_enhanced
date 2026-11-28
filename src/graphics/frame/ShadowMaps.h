#pragma once
#include "graphics/frame/ShadowSettings.h"
#include "graphics/rhi/Device.h"
#include "math/Rect.h"

struct RenderMatrix;

// Вид тени кадра: участок атласа, плоскости и матрица из мира в uv атласа и глубину
struct ShadowMapView {
    Rect mRegion {};
    float mNear {};
    float mFar {};
    // По строкам, точка умножается слева; uv и глубина - после деления на w
    double mWorldToAtlas[4][4] {};
};

// Карта каскада: матрица из мира в uv слоя и глубину (орто, w = 1), дальняя
// граница (по глубине вида главной камеры или радиус сферы вокруг mCenter),
// тексель в мире
struct CascadeMapView {
    double mWorldToLayer[4][4] {};
    double mCenter[3] {};
    float mSplit {};
    float mTexel {};
};

// Каскады кадра для прохода света
struct CascadeFrame {
    uint32 mCount {};
    CascadeMapView mViews[rhi::kShadowMaxCascades] {};
    float mBlend {};
    // Выбор каскада по расстоянию до центра его сферы, иначе - по глубине вида
    bool mSpheres {};
    // Ближняя граница первого каскада: ближняя плоскость главного вида при выборе по
    // глубине, 0 - при выборе по сферам
    float mStart {};
    ShadowFilter mFilter {ShadowFilter::Single};
    float mPcfRadius {1.0f};
    bool mDebugColors {};
};

// Атлас карт теней (D32F, сетка 4 x 4 ячейки), массив каскадов (D32F, слой на
// каскад) и константы прохода света rhi::ShadowConstants. Верхний ряд атласа -
// карты фар машины игрока (по 2 x 1 ячейки на фару), ниже - общие ячейки прочих
// источников: прожектор занимает ячейку, луч фары - её половину по высоте
// (полосу). Виды атласа рисует ShadowViews, каскады - CascadeShadows; матрицы
// переводятся из мира в вид главной камеры при проходе света
class ShadowMaps {
public:
    static constexpr uint32 kGridCells   = 4;
    static constexpr uint32 kSharedCells = kGridCells * (kGridCells - 1);
    static constexpr uint32 kStrips      = kSharedCells * 2;

    bool Init(rhi::Device* device);
    void Shutdown();
    // Атлас размера gShadowSettings; false - не создан
    bool PrepareAtlas();
    uint32 GetAtlasSize() const { return mAtlasSize; }
    rhi::RenderTarget GetAtlasTarget() const { return mAtlasTarget; }
    // Атлас для выборки; без атласа - пустая текстура глубины
    rhi::Texture GetSampledAtlas() const { return mAtlas.IsValid() ? mAtlas : mEmptyAtlas; }
    rhi::Sampler GetCompareSampler() const { return mCompareSampler; }
    rhi::Buffer GetConstants() const { return mConstants; }
    // Растёт при каждом создании атласа: карты прежнего атласа недействительны
    uint32 GetGeneration() const { return mGeneration; }
    // Участок луча фары машины игрока: side 0 - левая, 1 - правая; две ячейки в ширину
    Rect PlayerBeamRegion(uint32 side) const;
    // Общие ячейки: номер полосы (у ячейки - её верхней полосы) или -1, если места
    // нет. Полоса берётся сначала в ячейке, где вторая полоса уже занята
    int32 AllocateShared(bool fullCell);
    void FreeShared(int32 strip, bool fullCell);
    Rect SharedRegion(int32 strip, bool fullCell) const;
    uint32 GetSharedMask() const { return mSharedMask; }

    // Массив каскадов: count слоёв стороной size; false - не создан
    bool PrepareCascades(uint32 count, uint32 size);
    void ReleaseCascades();
    uint32 GetCascadeLayers() const { return mCascadeLayers; }
    uint32 GetCascadeSize() const { return mCascadeSize; }
    rhi::RenderTarget GetCascadeTarget(uint32 layer) const { return layer < mCascadeLayers ? mCascadeTargets[layer] : rhi::RenderTarget {}; }
    // Массив для выборки; без массива - пустой массив глубины
    rhi::Texture GetSampledCascades() const { return mCascades.IsValid() ? mCascades : mEmptyCascades; }
    // Растёт при каждом создании массива каскадов
    uint32 GetCascadeGeneration() const { return mCascadeGeneration; }
    // Каскады кадра; без вызова за кадр каскадов нет
    void SetCascades(const CascadeFrame& frame) { mCascadeFrame = frame; }

    void BeginFrame();
    // Матрица вида, нарисованного в region цели стороной targetSize: камера Scene3D
    // (вид и проекция) и её вьюпорт в координатах кадра frameWidth x frameHeight ->
    // uv цели и глубина
    static void WorldToTarget(const RenderMatrix& view, const RenderMatrix& projection, const Rect& viewport, uint32 frameWidth, uint32 frameHeight, const Rect& region, uint32 targetSize, double (&out)[4][4]);
    // Вид, нарисованный в region атласа: камера Scene3D (вид и проекция), её вьюпорт
    // в координатах кадра frameWidth x frameHeight. Номер вида или -1
    int32 AddView(const RenderMatrix& view, const RenderMatrix& projection, const Rect& viewport, uint32 frameWidth, uint32 frameHeight, const Rect& region, float nearPlane, float farPlane);
    // Вид, нарисованный в прошлых кадрах и оставшийся в атласе
    int32 AddView(const ShadowMapView& view);
    uint32 GetViewCount() const { return mViewCount; }
    const ShadowMapView& GetView(uint32 index) const { return mViews[index]; }
    // Константы видов кадра для вида главной камеры mainView (мир -> вид)
    void Upload(const RenderMatrix& mainView, bool valid);
    // Атлас и виды кадра для просмотра G-буфера
    void FillDebug(rhi::DeferredDebugConstants& c) const;

private:
    void ReleaseAtlas();

    rhi::Device* mDevice {};
    rhi::Texture mAtlas;
    rhi::RenderTarget mAtlasTarget;
    rhi::Texture mEmptyAtlas;
    rhi::Sampler mCompareSampler;
    rhi::Buffer mConstants;
    rhi::Texture mCascades;
    rhi::RenderTarget mCascadeTargets[rhi::kShadowMaxCascades];
    rhi::Texture mEmptyCascades;
    uint32 mCascadeLayers {};
    uint32 mCascadeSize {};
    uint32 mCascadeGeneration {};
    CascadeFrame mCascadeFrame;
    uint32 mAtlasSize {};
    uint32 mGeneration {};
    // Занятые полосы общих ячеек, бит на полосу
    uint32 mSharedMask {};
    ShadowMapView mViews[rhi::kShadowMaxViews];
    uint32 mViewCount {};
};

extern ShadowMaps gShadowMaps;
