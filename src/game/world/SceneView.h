#pragma once
#include "core/JobPool.h"
#include "core/common.h"
#include "graphics/Renderer.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Rect.h"

#include <vector>

class BlockBase;
class ModelInstanceState;
class CollectedView;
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
    // Вид, в который собирается обход
    CollectedView* mCollected {};
    // Блок комнаты начала обхода; с kDrawNoPortals - только он
    BlockBase* mRoom {};
    // Голова списка загруженных модулей: вместо обхода от mRoom по порталам
    // рисуется каждая комната модулей, пересекающая mVolume, без порталов
    GameModule* mModules {};
    // Объём отбора комнат; nullptr - пирамида камеры вида
    const ViewVolume* mVolume {};
    // Туман, фоновый свет, детализация; плоскости - если свои не заданы
    const RoomRenderParams* mParams {};
    // Фон (купол неба) до обхода: свой вид mBackgroundCollected камерой вида с плоскостями
    // из mParams, после него глубина цели вида вне кадра очищается. Туман и фоновый свет
    // фона - из mBackgroundParams, без них - из mParams. mBackgroundState - состояние
    // экземпляра обхода фона (своя матрица купола неба)
    BlockBase* mBackground {};
    CollectedView* mBackgroundCollected {};
    const RoomRenderParams* mBackgroundParams {};
    const ModelInstanceState* mBackgroundState {};
    int32 mBackgroundFlags {};
    RenderPass mPass {RenderPass::Shadow};
    // Биты ViewCaps
    uint32 mCaps {};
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

// Туман и фоновый свет вида из параметров
void SetViewEnvironment(RenderView& view, const RoomRenderParams& params);
// Вид рисуется в два шага: сбор в mCollected (и фона в mBackgroundCollected) только
// читает сцену, рисует собранное renderer
void CollectSceneView(const SceneViewDesc& desc);
void DrawSceneView(const SceneViewDesc& desc, Renderer* renderer);

// Сбор видов вне кадра заданиями. Подготовка кадра решает, какие виды нужны, и добавляет их,
// Start отдаёт все сразу. До Wait нельзя менять то, что читает сбор: комнаты и машины,
// купол неба главного вида, gRenderStateFlags и базу вида gScene3D
class SceneViewCollection {
public:
    // Описание и всё, на что оно указывает, живут до отрисовки вида
    void Add(const SceneViewDesc& desc) { mViews.push_back(&desc); }
    void Start();
    // Группы непрозрачных кусков вида, собранного в главном потоке
    void Finish(CollectedView& view);
    void Wait() { mJobs.Wait(); }

private:
    std::vector<const SceneViewDesc*> mViews;
    JobGroup mJobs;
};

extern SceneViewCollection gSceneViewCollection;
