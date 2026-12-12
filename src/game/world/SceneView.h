#pragma once
#include "core/common.h"
#include "graphics/Renderer.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Rect.h"

class BlockBase;
class GameModule;
class RoomRenderParams;

// Камера, с которой вид ушёл в Scene3D: вид и проекция D3D, вьюпорт в координатах
// кадра (mViewportSet false - вся цель). При обходе списка комнат - сколько
// комнат прошло отбор по объёму и сколько их всего
struct SceneViewCapture {
    RenderMatrix mView {};
    RenderMatrix mProjection {};
    Rect mViewport {};
    bool mViewportSet {};
    uint32 mRooms {};
    uint32 mRoomsTotal {};
};

// Выпуклый объём в мире: точка внутри при dot(p, normal) + dist >= 0 для всех плоскостей
struct ViewVolume {
    static constexpr uint32 kMaxPlanes = 8;
    Plane mPlanes[kMaxPlanes] {};
    uint32 mCount {};

    bool Intersects(const BoundSphere& sphere, float margin) const;
};

// Обход сцены произвольной камерой без побочных эффектов (тени, грани кубов
// окружения, отладочный вид): без PreRender и 2D-задника, со свежим маркером
// кадра. Цель - текущая цель FrameRenderer (вид вне кадра)
struct SceneViewDesc {
    Renderer* mRenderer {};
    // Блок комнаты начала обхода; с kDrawNoPortals - только он
    BlockBase* mRoom {};
    // Голова списка загруженных модулей: вместо обхода от mRoom по порталам
    // рисуется каждая комната модулей, пересекающая mVolume, без порталов
    GameModule* mModules {};
    // Объём отбора комнат; nullptr - пирамида камеры вида
    const ViewVolume* mVolume {};
    // Туман, фоновый свет, детализация; плоскости - если свои не заданы
    const RoomRenderParams* mParams {};
    // Фон (купол неба) до обхода: камерой вида с плоскостями из mParams, после него
    // глубина цели вида вне кадра очищается. Туман и фоновый свет фона - из
    // mBackgroundParams, без них - из mParams
    BlockBase* mBackground {};
    const RoomRenderParams* mBackgroundParams {};
    int32 mBackgroundFlags {};
    RenderPass mPass {RenderPass::Shadow};
    // Биты BlockBase::kDraw*
    int32 mFlags {};
    // Блоки вне обхода комнат (море переднего плана): после комнат камерой вида и
    // с mFlags
    BlockBase* const* mExtraBlocks {};
    uint32 mExtraBlockCount {};
    // Поза камеры в мире: right, front (направление взгляда), up, pos
    Matrix mCamera;
    // Перспектива: 2 tan половины угла обзора по ширине и высоте (2 - 90 град)
    float mViewScaleX {2.0f};
    float mViewScaleY {2.0f};
    // Ортографическая проекция: полуширина и полувысота в мире; 0 - перспектива
    float mOrthoHalfWidth {};
    float mOrthoHalfHeight {};
    // Ближняя и дальняя плоскости; 0 - из mParams
    float mNearPlane {};
    float mFarPlane {};
    // Глаз LOD в мире и наибольший масштаб проекции его вида; nullptr - камера вида.
    // У теней - главная камера: тень отбрасывает та же модель, что видна на экране
    const Vector3* mLodEye {};
    float mLodProjScale {};
    double mTimePassed {};
    // Камера вида после установки; nullptr - не нужна
    SceneViewCapture* mCapture {};
};

void RenderSceneView(const SceneViewDesc& desc);
// Туман и фоновый свет вида из параметров
void SetViewEnvironment(Renderer* renderer, const RoomRenderParams& params);
// То же двумя шагами для вида без фона и добавочных блоков. Сбор только читает сцену и
// пишет в рендерер вида; между сбором и рисованием рендерер вида не трогается
void CollectSceneView(const SceneViewDesc& desc);
void DrawSceneView(const SceneViewDesc& desc);
