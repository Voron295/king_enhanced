#pragma once
#include "graphics/rhi/Programs.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/BoundSphere.h"

#include <vector>

namespace scene3d {

// Состояние Scene3D, с которым отрисовка поставлена в список
struct LateState {
    RenderMatrix mWorld {};
    uint32 mView {};
    uint32 mEnvironment {};
    float mTime {};
    float mEnvMatrix[4][4] {};
    float mEnvCamera[4] {};
    Rect mViewport {};
    bool mViewportSet {};
    rhi::CullMode mCull {rhi::CullMode::Back};
    // Освещаемая отрисовка: набор ламп поддерева и сфера в мире (радиус < 0 -
    // неизвестна, центр - начало объекта)
    bool mLit {};
    uint32 mLightSet {};
    BoundSphere mBounds;
};

enum class LateKind : uint8 {
    Dynamic,
    Static,
    Batched,
};

// Отрисовка, отложенная до конца освещения. Вершины и индексы из памяти
// скопированы: к проигрыванию память вызывающего уже другая, а кольца кадра
// проигрывание заливает заново
struct LateDraw {
    LateKind mKind {};
    MaterialDesc mMaterial {};
    DynamicDraw mDynamic {};
    StaticDraw mStatic {};
    UvAnimation mUvAnimation {};
    LateState mState {};
    // Смещения копий в общем хранилище; ~0u - копии нет
    uint32 mVertices {~0u};
    uint32 mIndices {~0u};
};

// Список отрисовок G-фазы, которые рисуются после освещения как в прямом пути:
// прозрачное, без записи глубины, без теста глубины. Блоки вида и окружения
// хранятся по разу на изменение
class LateDrawList {
public:
    void Clear();
    bool IsEmpty() const { return mDraws.empty(); }
    const std::vector<LateDraw>& GetDraws() const { return mDraws; }
    LateDraw& Add() { return mDraws.emplace_back(); }

    uint32 AddView(const rhi::SceneViewConstants& view);
    uint32 AddEnvironment(const rhi::SceneEnvironmentConstants& environment);
    const rhi::SceneViewConstants& GetView(uint32 index) const { return mViews[index]; }
    const rhi::SceneEnvironmentConstants& GetEnvironment(uint32 index) const { return mEnvironments[index]; }

    // Копия байтов; смещение кратно 4
    uint32 AddBytes(const void* data, uint32 size);
    const void* GetBytes(uint32 offset) const { return mBytes.data() + offset; }
    uint32 GetByteCount() const { return static_cast<uint32>(mBytes.size()); }

private:
    std::vector<LateDraw> mDraws;
    std::vector<rhi::SceneViewConstants> mViews;
    std::vector<rhi::SceneEnvironmentConstants> mEnvironments;
    std::vector<uint8> mBytes;
};

} // namespace scene3d
