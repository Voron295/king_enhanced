#pragma once
#include "core/common.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameLights.h"
#include "graphics/LightData.h"
#include "graphics/RenderList.h"
#include "graphics/RendererBase.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/ColorVertex.h"
#include "graphics/scene3d/MaterialDesc.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "graphics/scene3d/ViewBase.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

#include <vector>

class BlockLamp;
class ModelInstanceState;
class GfxSurface;
class GameModule;
class Material;
class Texture;
class Mask;
class TheGame;
struct MeshVertex;
class RendererBase;
class Renderer;

class BlockBase;
struct BlockGlowElement;

struct EffectMaterialOverride;
struct GlowOutline;

// 0x652760 - игровой 3D-рендерер (vtable). Держит методы, которые работают с полями
// RendererBase; свои данные - только кэши IsPointVisible и GetInverseOrigin.
class Renderer : public RendererBase {
public:
    // Привязка маски BlitMask относительно точки
    enum : int32 {
        kAlignLeftTop      = 0,
        kAlignCenterTop    = 1,
        kAlignRightTop     = 2,
        kAlignLeftMiddle   = 3,
        kAlignCenter       = 4,
        kAlignRightMiddle  = 5,
        kAlignLeftBottom   = 6,
        kAlignCenterBottom = 7,
        kAlignRightBottom  = 8,
    };

    // Отладочный диффуз материала (ini "showfacemode")
    enum : int32 {
        kShowFaceOff   = 0,
        kShowFaceRed   = 1,
        kShowFaceGreen = 2,
        kShowFaceBlue  = 3,
    };

    void SetupFromGameModule(GameModule* module) override; // 0x5ED940
    // Объект удаляется по указателю на базу
    virtual ~Renderer() = default;

    // 0x5ED910
    Renderer(GfxSurface* surface);

    // 0x5B4CD0 - блит маски по id блиттером DrawMask2: проекция полной матрицей при
    // projectByCamera == 1, привязка alignType kAlign*, отсев вне вьюпорта; счётчик gMasksCount
    void BlitMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 maskId);

    // 0x5B4C60 - блит маски материала (materialId -> mMaskId при
    // MATERIAL_HAS_MASK)
    void BlitMaterialMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 materialId);

    // 0x5B0FB0 - материал отрисовки из арены: цепочка родителей mParentId
    // пропускается mMaterialPassSkip раз (от passIdx), lightmapFlag - освещение
    // нормалями, showFaceMode kShowFace* - отладочный R/G/B диффуз. Описание для
    // Scene3D пересобирается при смене материала, прохода, прозрачности или флагов
    // тумана и глубины области. false - палитры нет, рисовать нечем
    bool PrepareStaticMaterial(Material* mat, int32 lightmapFlag, int32 showFaceMode, int32 passIdx);

    // Полное состояние отрисовки материала без записи в устройство: стадии по цепочке
    // mInternalId, цвета, смешивание, туман и глубина
    scene3d::MaterialDesc BuildMaterialDesc(const Material* mat, int32 lightmapFlag, int32 showFaceMode, const EffectMaterialOverride* effect = nullptr) const;

    // Описание материала для отрисовки Scene3D: та же цепочка родителей, что у
    // PrepareStaticMaterial от прохода 0. false - палитры нет, рисовать нечем
    bool DescribeMaterial(Material* mat, int32 lightmapFlag, scene3d::MaterialDesc* desc, const EffectMaterialOverride* effect = nullptr);
    // Флаги всех слоёв цепочки mInternalId
    int32 GetMaterialChainFlags(const Material* mat) const;
    // Учёт отрисовки модели в статистике кадра (rhi::MeshPath)
    void CountMeshDraw(uint32 path, const Material* mat, bool cullCcw);
    // Цепочка материала анимирует координаты текстур (MOVE, ROTATION, ENV)
    bool IsMaterialAnimated(const Material* mat) const;
    // Отрисовка из арены модуля материалом последнего PrepareStaticMaterial: вершины
    // range, индексы [firstIndex, firstIndex + indexCount) (0 - без индексов).
    // false - не нарисовано
    // animation - материал элемента, чья цепочка анимирует координаты текстур в
    // вершинной стадии (faceAnimation - вариант граней); reverseCull - отсечение,
    // обратное отсечению вида (грани Face::kCullCCW)
    bool DrawStatic(const StaticMeshRange& range, uint32 firstIndex, uint32 indexCount, uint32 uvCount, bool vertexSpecular, const Material* animation = nullptr, bool faceAnimation = false, bool reverseCull = false);
    // Сфера следующих DrawStatic в пространстве текущей матрицы (выбор ламп
    // отложенного прозрачного); nullptr - неизвестна
    void SetDrawBounds(const BoundSphere* bounds) { mDrawBounds = bounds; }
    // Анимация координат текстур цепочки mat по наборам UV в вершинной стадии; false - цепочка не
    // анимирует
    bool BuildUvAnimation(const Material* mat, bool face, scene3d::UvAnimation* animation) const;
    // Буферы арены готовы (или создаются сейчас) для отрисовки материалом с
    // освещением lit
    bool CanDrawStatic(const StaticMeshRange& range, bool lit);

    // 0x5B2FA0 - billboard-рендер элемента BlockGlow (TRIANGLEFAN вокруг pos по осям right/up к
    // камере). Реализация в BlockGlow.cpp
    void RenderGlowElement(BlockGlowElement* elem, Vector3 pos, rhi::EffectPath path, const EffectMaterialOverride* effect = nullptr);
    // Тот же билборд по контуру, собранному вызывающим
    void RenderGlowOutline(const GlowOutline& outline, Vector3 pos, rhi::EffectPath path, const EffectMaterialOverride* effect);

    // Блок-ссылка source на время отрисовки рисует список детей list вместо своего
    // активного; nullptr снимает подмену. Активный список самого блока не меняется
    void ForceRefList(const BlockBase* source, int32 list) {
        mForcedRefSource = source;
        mForcedRefList   = list;
    }
    const BlockBase* GetForcedRefSource() const { return mForcedRefSource; }
    int32 GetForcedRefList() const { return mForcedRefList; }

    // Состояние экземпляра, чья модель сейчас обходится
    const ModelInstanceState* GetInstanceState() const { return mInstanceState; }

    // --- Трансформ-стеки ---

    // 0x5AE070 - задаёт view+proj, сбрасывает стеки на уровень 1, строит обратную view
    // (mProjMatrixStack[0]) и полные матрицы; в VIEW уходит view * RotationX(-pi/2) *
    // Scale(1, 1, -1)
    void SetCameraTransform(Matrix* view, Matrix* proj);
    // Две его половины: стеки рендерера (хватает для сбора списка) и камера Scene3D по ним
    void SetCameraStacks(const Matrix& view, const Matrix& proj);
    void ApplyCameraToScene();

    // 0x5AE510 - push мировой матрицы; relative - домножить на текущую вершину. false -
    // стек на пределе, матрица не положена
    bool SetupWorldTransform(Matrix* localMat, bool relative);

    // 0x5AE830 - pop мировой матрицы парного SetupWorldTransform (уровень 1 не выталкивается)
    void ResetWorldTransform();

    // 0x5ADE30 - вьюпорт и проекция из вершины mProjMatrixStack (ось глубины - Y). Зовётся только
    // из SetCameraTransform
    void ApplyViewportAndProjection();
    // Камера Scene3D, которую дал бы SetCameraTransform(view, proj) при этих плоскостях
    // отсечения; состояние рендерера не меняется
    scene3d::ViewBase BuildSceneCamera(const Matrix& view, const Matrix& proj, double nearPlane, double farPlane) const;

    // 0x5AE4E0 - позиция камеры в мировых координатах (&mProjMatrixStack[0].pos)
    Vector3* GetWorldCameraPos();

    // 0x5AE4F0 - позиция камеры в текущем локальном пространстве
    Vector3* GetCameraPos();
    // Глаз LOD (RendererBase::SetLodEye, иначе камера) в мире и в текущем
    // локальном пространстве
    Vector3 GetLodWorldPos();
    Vector3 GetLodLocalPos();
    // Расстояние от глаза LOD до точки текущего локального пространства
    float GetLodDistance(const Vector3& local);
    // Глубина точки текущего локального пространства в виде главной камеры
    // (Scene3D::GetViewBase), как её меряет LOD главного вида; точка не перед
    // главной камерой или вида нет - расстояние от глаза LOD
    float GetLodDepth(const Vector3& local);
    // Ортографическая проекция следующих SetCameraTransform: полуширина и
    // полувысота вида в мире; 0 - перспектива
    void SetOrtho(float halfWidth, float halfHeight) {
        mOrthoHalfWidth  = halfWidth;
        mOrthoHalfHeight = halfHeight;
    }
    bool IsOrtho() const { return mOrthoHalfWidth > 0.0f; }

    // 0x5AD110 - регистрирует источник света и кладёт запись в стек света: mPosition/mDirection
    // переводятся текущей мировой матрицей, собранный RenderLight отдаётся менеджеру света.
    // Каждому вызову соответствует ровно один PopLight или конец прохода (EndRenderPass).
    // subtree - сфера поддерева лампы в текущем пространстве, если
    // лампа светит только ему: счётчики кадра, а при отложенном освещении - предел дальности.
    // source - блок лампы для отладочной панели
    void ApplyLight(LightData* light, const BoundSphere* subtree = nullptr, const BlockLamp* source = nullptr);
    // Вид рисуется в два шага: обход от block собирает список отрисовки, затем список
    // проигрывается
    void RenderTree(BlockBase* block, int renderFlags);
    // То же по шагам: в один список можно собрать несколько деревьев с одними флагами.
    // Между BeginList и EndList рендерер в сцену и устройство ничего не ставит
    void BeginList();
    void CollectTree(BlockBase* block, int renderFlags);
    void EndList();
    void ReplayList(int renderFlags);
    bool IsCollecting() const { return mCollecting; }
    // Ребёнок контейнера при сборе: корень отрисовки - в список, контейнер обходится
    void CollectChild(BlockBase* child, int renderFlags);
    // Отрисовка ребёнка контейнера, который сбор обходит
    void RenderChild(BlockBase* child, int renderFlags);

    // Флаги рендера области обхода: общие gRenderStateFlags с поправками контейнеров
    // (туман BlockEnv, группа без глубины). Поправки свои у каждого рендерера
    uint32 GetRegionFlags() const { return (gRenderStateFlags & ~mRegionOff) | mRegionOn; }
    struct RegionOverride {
        uint32 mOn {};
        uint32 mOff {};
    };
    RegionOverride GetRegionOverride() const { return {mRegionOn, mRegionOff}; }
    void SetRegionOverride(const RegionOverride& value) {
        mRegionOn  = value.mOn;
        mRegionOff = value.mOff;
    }
    // Бит flag области обхода включён или выключен независимо от общего значения
    void OverrideRegionFlag(uint32 flag, bool on) {
        mRegionOn  = on ? mRegionOn | flag : mRegionOn & ~flag;
        mRegionOff = on ? mRegionOff & ~flag : mRegionOff | flag;
    }
    // Вызовы BlockBase::Render за проход: отладочный счётчик
    int32 mBlockVisits {};

    // Проход света кадра главного вида: PreRender подаёт лампы в gFrameLights и в список
    // вида отложенного освещения; менеджер света и стек света не трогаются
    void SetLightPass(bool on) { mLightPass = on; }
    bool InLightPass() const { return mLightPass; }
    // Лампа прохода света при текущей мировой матрице; subtree == nullptr - скрытая
    // лампа, светит всему
    void CollectLight(LightData* light, const BoundSphere* subtree, const BlockLamp* source);
    // Скрытые лампы стадии - менеджеру света, как их подал бы PreRender стадии
    void ReplayLights(FrameLights::Stage stage);
    // Дальность света лампы в списке вида отложенного освещения при мировой
    // матрице world: по затуханию, урезанная сферой поддерева лампы
    static float GetDeferredLampRange(const BlockLamp& lamp, const Matrix& world);
    // Лампа, до которой обход главного вида не дошёл: в список вида тем же
    // источником, что дал бы ApplyLight из BlockLamp::Render при мировой матрице world
    void AddOffscreenLamp(const BlockLamp& lamp, const Matrix& world);

    // 0x5ADBB0 - снимает верхнюю запись стека света
    void PopLight();

    // 0x5ADC10 - кэш нормированных границ тумана; при kRenderFog - цвет из палитры
    // и границы в Scene3D
    void SetFog(double fogStart, double fogEnd, int colorIdx);

    // 0x5ADD80 - ambient (кэш R в mAmbientR); g/b < 0 - "как r"; ARGB в сцену
    void SetAmbient(double r, double g, double b);

    // 0x5B4F00 - камера с лицевой стороны плоскости (в локальных координатах):
    // dot(camPosLocal, normal) + dist > 0.001. Возврат 0/1
    int IsCameraFrontOfPlane(Plane* plane);

    // 0x5B4F50 - frustum-тест bounding-сферы: 0 вне, 64 целиком внутри, иначе
    // маска пересекаемых плоскостей -> mClipPlaneMask
    int IsPointVisible(BoundSphere* sphere);
    // Сфера, заданная в пространстве space, попадает в вид; relative - space стоит в
    // текущем пространстве, иначе в мире. Стек матриц не меняется
    bool IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative);

    // Плоскости отсечения IsPointVisible для текущей полной матрицы уровня (после
    // SetCameraTransform - в мире); точка внутри при dot(p, normal) + dist >= 0
    static constexpr uint32 kFrustumPlaneCount = 6;
    void GetFrustumPlanes(Plane (&planes)[kFrustumPlaneCount]);

    // pos аффинной инверсии (GetInverse) матрицы m - начало вида в системе
    // узла. Соседние и вложенные LOD одного объекта спрашивают одну матрицу
    const Vector3& GetInverseOrigin(const Matrix& m);

    // 0x5B56A0 - push портального окна: клип квада 4 угла, NDC-bbox, суб-проекция
    // + суб-вьюпорт (mirrorFlag - матрица отражения в world). 0 = портал не виден или стеки на пределе
    int PushPortalWindow(Vector3* corners, int mirrorFlag);

    // 0x5B60B0 - pop портального окна (снимает проекцию, вьюпорт, world-трансформ)
    int PopPortalWindow();

    // Окно портала сужает проверку видимости до проёма. Машина, кузов которой торчит из своей комнаты
    // в комнату камеры, этим окном обрезается, хотя на экране видна целиком. Пока область жива,
    // сферы проверяются по плоскостям вида без окон порталов; окна зеркальных комнат (портал с
    // именем mirror*) остаются: за ними отражённое не должно выходить из рамки. Область ставится
    // после того, как объект целиком признан видимым: сам объект проверяется с окном. За стеной
    // комнаты части машины не защищены ничем, кроме буфера глубины, поэтому область нужна только
    // тем, кто торчит из комнаты
    class PortalWindowsIgnoredScope {
    public:
        explicit PortalWindowsIgnoredScope(Renderer* renderer)
            : mRenderer(renderer) {
            if (mRenderer->mPortalWindowsIgnored++ == 0) {
                mRenderer->UpdateUnclippedMatrix();
            }
        }
        ~PortalWindowsIgnoredScope() { --mRenderer->mPortalWindowsIgnored; }
        PortalWindowsIgnoredScope(const PortalWindowsIgnoredScope&)            = delete;
        PortalWindowsIgnoredScope& operator=(const PortalWindowsIgnoredScope&) = delete;

    private:
        Renderer* mRenderer;
    };

    // Пока область жива, модель обходится с состоянием экземпляра state; без него остаётся
    // состояние объемлющего экземпляра
    class InstanceStateScope {
    public:
        InstanceStateScope(Renderer* renderer, const ModelInstanceState* state)
            : mRenderer(renderer),
              mOuter(renderer->mInstanceState) {
            if (state) {
                mRenderer->mInstanceState = state;
            }
        }
        ~InstanceStateScope() { mRenderer->mInstanceState = mOuter; }
        InstanceStateScope(const InstanceStateScope&)            = delete;
        InstanceStateScope& operator=(const InstanceStateScope&) = delete;

    private:
        Renderer* mRenderer;
        const ModelInstanceState* mOuter;
    };

    // Пока область жива, рисуется содержимое окна зеркальной комнаты
    class MirrorRoomScope {
    public:
        explicit MirrorRoomScope(Renderer* renderer)
            : mRenderer(renderer) {
            ++mRenderer->mMirrorRoomDepth;
        }
        ~MirrorRoomScope() { --mRenderer->mMirrorRoomDepth; }
        MirrorRoomScope(const MirrorRoomScope&)            = delete;
        MirrorRoomScope& operator=(const MirrorRoomScope&) = delete;

    private:
        Renderer* mRenderer;
    };

    // 0x5B4970 - 3D-отрезок: обе точки через mFullMatrixStack[top], клип frustum, проекция на
    // mSurface и DrawLine
    void DrawLine3D(Vector3 from, Vector3 to, int32 color);

    // 0x5AE940 - начало кадра/прохода рендера: сброс стат-счётчиков кадра, стека света и кэша
    // материала, опциональный clear устройства (clearArg >= 0 -> цвет)
    void BeginRenderPass(int clearArg);

    // 0x5AE9E0 - конец кадра/прохода: снимок стат-аккумулятора в поля, поп всего стека света
    void EndRenderPass();

private:
    struct FrustumPlane {
        Vector3 mNormal;
        float mDist {};
        int32 mBit {};
    };

    void BuildFrustumPlanes(const Matrix& full, double farRange, double nearVal);
    void FillFrustumPlanes(FrustumPlane* planes, const Matrix& full, double farRange, double nearVal) const;
    void UpdateFrustumPlanes();
    void UpdateWorldPlanes();
    // Маска IsPointVisible для сферы в мире
    int TestWorldSphere(const Vector3& center, float radius);
    // Наибольший масштаб вершины мирового стека
    float GetWorldScale();
    // Матрица вершины стека мира с базовой проекцией вместо окна портала
    void UpdateUnclippedMatrix();

    // Плоскости IsPointVisible и входные данные, из которых они построены
    FrustumPlane mFrustumPlanes[kFrustumPlaneCount] {};
    Matrix mFrustumMatrix;
    double mFrustumFar {};
    double mFrustumNear {};
    bool mFrustumValid {};
    // Плоскости вида в мире и входные данные, из которых они построены
    FrustumPlane mWorldPlanes[kFrustumPlaneCount] {};
    Matrix mWorldPlanesProj;
    Matrix mWorldPlanesView;
    double mWorldPlanesFar {};
    double mWorldPlanesNear {};
    bool mWorldPlanesOrtho {};
    bool mWorldPlanesValid {};
    float mWorldScale {1.0f};
    int32 mWorldScaleStamp {};
    int32 mPortalWindowsIgnored {};
    // Те же матрицы, что в mFullMatrixStack, но с базовой проекцией; ведутся, пока область
    // PortalWindowsIgnoredScope жива
    Matrix mUnclippedMatrixStack[kMatrixStackSize];
    int32 mMirrorRoomDepth {};

    // Последний ответ GetInverseOrigin и его матрица
    Matrix mInverseOriginMatrix;
    Vector3 mInverseOrigin;
    bool mInverseOriginValid {};

    // Возврат - номер установленного набора ламп
    uint32 UpdateLightSet();
    // Источник главного вида в список вида отложенного освещения, предложения теням и
    // огням куба. p, d - позиция и направление в мире. Возврат - номер лампы, которая
    // светит только своим наборам, иначе -1
    int32 ListDeferredLight(const LightData& light, const BoundSphere* subtree, const BlockLamp* source, const Vector3& p, const Vector3& d, const RenderLight& d3d);
    // Счётчики кадра: источник считается один раз
    static void CountLight(LightData* light, bool subtree);

    bool mLightPass {};

    // Номер контекста текущего состояния в списке отрисовки
    uint32 CurrentContext();
    RenderList::Key ContextKey() const;
    uint32 CaptureContext();
    void RestoreContext(uint32 index);

    RenderList mRenderList;
    uint32 mRegionOn {};
    uint32 mRegionOff {};
    // Аргументы последних SetFog и SetAmbient: контекст списка восстанавливает их точно
    double mFogStart {};
    double mFogEnd {};
    double mAmbientG {};
    double mAmbientB {};
    bool mCollecting {};
    bool mReplaying {};

    // Запись стека света (BlockLamp: ApplyLight -> дети -> PopLight; скрытые лампы держат
    // запись до конца прохода). Глубина не ограничена: менеджер света и список вида
    // отложенного освещения сами отказывают сверх своих пределов, и запись помнит, принят ли свет
    struct LightStackEntry {
        // Номер лампы поддерева в списке вида отложенного освещения, -1 - не лампа поддерева
        int32 mDeferredId {-1};
        // Узел в менеджере света: снимается вместе с записью
        bool mSubmitted {};
    };
    std::vector<LightStackEntry> mLightStack;

    struct ViewportOut {
        int32 mX {};
        int32 mY {};
        int32 mHalfW {};
        int32 mHalfH {};
        // Вьюпорт в координатах кадра, обрезанный окном
        Rect mRect {};
    };
    ViewportOut BuildViewportOut() const;
    // Проекция из матрицы пропорций вида: ось глубины - Y
    RenderMatrix BuildProjection(const Matrix& proj, double nearPlane, double farPlane) const;
    // Матрица вида в осях Scene3D
    static Matrix SceneView(const Matrix& view);

    // Число неудачных SetupWorldTransform, ещё не снятых парным ResetWorldTransform
    int32 mWorldOverflowDepth {};

    const BlockBase* mForcedRefSource {};
    int32 mForcedRefList {};
    const ModelInstanceState* mInstanceState {};

    float mOrthoHalfWidth {};
    float mOrthoHalfHeight {};

    // Вершины и индексы билборда RenderGlowElement
    std::vector<scene3d::ColorVertex> mGlowVertices;
    std::vector<uint16> mGlowIndices;

    // Описание материала последнего PrepareStaticMaterial, его материал (после
    // пропуска родителей), освещение и отладочная раскраска
    scene3d::MaterialDesc mAppliedMaterial {};
    bool mAppliedMaterialValid {};
    const BoundSphere* mDrawBounds {};
    Material* mAppliedSource {};
    bool mAppliedLit {};
    bool mAppliedShowFace {};
    // С чем собрано mAppliedMaterial: проход кэша материалов, прозрачность объекта
    // и материала, флаги тумана и глубины области
    uint32 mAppliedPass {};
    uint8 mAppliedFade {};
    float mAppliedTransparency {};
    int32 mAppliedRegion {};

    // Описание материала mat (уже после пропуска родителей) в mAppliedMaterial
    void BuildAppliedMaterial(Material* mat, int32 lightmapFlag, int32 showFaceMode);
};
