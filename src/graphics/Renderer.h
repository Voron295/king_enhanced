#pragma once
#include "core/common.h"
#include "graphics/DisplayState.h"
#include "graphics/FrameLights.h"
#include "graphics/LightData.h"
#include "graphics/RenderCollector.h"
#include "graphics/RenderList.h"
#include "graphics/RenderView.h"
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
class CollectedView;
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
class Scene3D;
struct MeshPrimitiveData;

class BlockBase;
struct BlockGlowElement;

struct EffectMaterialOverride;
struct GlowOutline;

// 0x652760 - игровой 3D-рендерер (vtable). Описание вида - RenderView, состояние обхода
// (стеки матриц, окна порталов, видимость) - RenderCollector; рендерер ставит по ним
// камеру и мировую матрицу в Scene3D и рисует.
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
    explicit Renderer(Scene3D& scene);
    // Контекст, в который пишет рендерер
    Scene3D& GetScene() const { return mScene; }
    // Рисование идёт в главный вид кадра
    bool InPrimaryView() const;

    // 0x5B4CD0 - блит маски по id блиттером DrawMask2: проекция полной матрицей при
    // projectByCamera == 1, привязка alignType kAlign*, отсев вне вьюпорта; счётчик gMasksCount
    void BlitMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 maskId);

    // 0x5B4C60 - блит маски материала (materialId -> mMaskId при
    // MATERIAL_HAS_MASK)
    void BlitMaterialMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 materialId);

    // 0x5B0FB0 - материал отрисовки из арены: по цепочке родителей mParentId
    // проходится раскраска экземпляра (от passIdx), lightmapFlag - освещение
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
    // Вершины меша, индексами в которые рисуются его элементы; nullptr - у меша их нет
    void SetMesh(const MeshPrimitiveData* mesh) { mMesh = mesh; }
    const MeshPrimitiveData* GetMesh() const { return mMesh; }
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
    void ForceRefList(const BlockBase* source, int32 list) { mCollector.ForceRefList(source, list); }
    const BlockBase* GetForcedRefSource() const { return mCollector.GetForcedRefSource(); }
    int32 GetForcedRefList() const { return mCollector.GetForcedRefList(); }

    // Описание вида: настраивается до SetCameraTransform, при обходе только читается
    const RenderView& GetView() const { return mView; }
    RenderView& EditView() { return mView; }
    // Палитра кадра: цвета материалов и тумана - её индексы
    GraphicsPalette* GetPalette() const;
    // Поверхность экранного элемента, чей вид рисуется: 2D поверх кадра (маски, отрезки)
    GfxSurface* GetOverlaySurface() const { return mOverlaySurface; }
    void SetOverlaySurface(GfxSurface* surface) { mOverlaySurface = surface; }

    // Состояние экземпляра, чья модель сейчас обходится
    const ModelInstanceState* GetInstanceState() const { return mCollector.GetInstanceState(); }

    // --- Трансформ-стеки ---

    // 0x5AE070 - задаёт view+proj, сбрасывает стеки на уровень 1, строит обратную view
    // и полные матрицы; в VIEW уходит view * RotationX(-pi/2) *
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

    // Раскраска экземпляра, чья модель обходится: шагов по цепочке родителей материала
    int32 GetPaint() const;
    // Прозрачность уровня плавного LOD в обходе и у рисования
    uint8 GetFadeAlpha() const { return mCollector.GetFadeAlpha(); }
    void SetFadeAlpha(uint8 alpha) {
        mCollector.SetFadeAlpha(alpha);
        mDrawFade = alpha;
    }

    // Вершины стеков обхода
    const Matrix& GetWorldMatrix() const { return mCollector.GetWorldMatrix(); }
    const Matrix& GetFullMatrix() const { return mCollector.GetFullMatrix(); }
    const Matrix& GetProjMatrix() const { return mCollector.GetProjMatrix(); }
    int32 GetViewportHalfW() const { return mCollector.GetViewportHalfW(); }

    // 0x5ADE30 - вьюпорт и проекция из вершины стека проекций (ось глубины - Y). Зовётся только
    // из SetCameraTransform
    void ApplyViewportAndProjection();
    // Камера Scene3D, которую дал бы SetCameraTransform(view, proj) вида base при этих
    // плоскостях отсечения
    static scene3d::ViewBase BuildSceneCamera(const RenderView& base, const Matrix& view, const Matrix& proj, double nearPlane, double farPlane);

    // 0x5AE4E0 - позиция камеры в мировых координатах
    Vector3* GetWorldCameraPos();

    // 0x5AE4F0 - позиция камеры в текущем локальном пространстве
    Vector3* GetCameraPos() { return mCollector.GetCameraPos(); }
    // Глаз LOD вида (иначе камера) в мире и в текущем
    // локальном пространстве
    Vector3 GetLodWorldPos() const { return mCollector.GetLodWorldPos(); }
    Vector3 GetLodLocalPos() { return mCollector.GetLodLocalPos(); }
    // Расстояние от глаза LOD до точки текущего локального пространства
    float GetLodDistance(const Vector3& local) const { return mCollector.GetLodDistance(local); }
    float GetLodDepth(const Vector3& local) const { return mCollector.GetLodDepth(local); }
    // Состояние обхода, по которому рисует рендерер
    const RenderCollector& GetCollector() const { return mCollector; }
    RenderCollector::SortBuffer& GetSortBuffer() { return mCollector.GetSortBuffer(); }

    // 0x5AD110 - регистрирует источник света и кладёт запись в стек света: mPosition/mDirection
    // переводятся текущей мировой матрицей, собранный RenderLight отдаётся менеджеру света.
    // Каждому вызову соответствует ровно один PopLight или конец прохода (EndRenderPass).
    // subtree - сфера поддерева лампы в текущем пространстве, если
    // лампа светит только ему: счётчики кадра, а при отложенном освещении - предел дальности.
    // source - блок лампы для отладочной панели
    void ApplyLight(LightData* light, const BoundSphere* subtree = nullptr, const BlockLamp* source = nullptr);
    // Описание вида, по которому рисуется дальше; Scene3D не трогается
    void SetView(const RenderView& view) { mView = view; }
    // Вид, собранный без рендерера: BeginView делает его описание описанием рендерера и
    // ставит камеру и окружение в Scene3D, ReplayView проигрывает его список
    void BeginView(const CollectedView& view);
    void ReplayView(const CollectedView& view, int renderFlags);
    // Подготовка помеченных корней списка вида после сбора, до отрисовки: описание и
    // контексты вида ставятся только в рендерер, сцена не трогается; после неё у рендерера
    // прежние описание и состояние сборщика
    void PrepareListed(const CollectedView& view, int renderFlags);
    // Свет вида, нарисованного посреди чужого прохода (тени, грани куба): снимается в конце
    // вида до отметки начала, свет прохода остаётся
    uint32 BeginViewLights() const { return static_cast<uint32>(mLightStack.size()); }
    void EndViewLights(uint32 mark);

    // Флаги рендера области обхода: общие gRenderStateFlags с поправками контейнеров
    // (туман BlockEnv, группа без глубины)
    uint32 GetRegionFlags() const { return mCollector.GetRegionFlags(); }
    RenderCollector::RegionOverride GetRegionOverride() const { return mCollector.GetRegionOverride(); }
    void SetRegionOverride(const RenderCollector::RegionOverride& value) { mCollector.SetRegionOverride(value); }
    void OverrideRegionFlag(uint32 flag, bool on) { mCollector.OverrideRegionFlag(flag, on); }
    // Вызовы обхода блоков за проход, со сбором проигранных списков: отладочный счётчик
    void CountBlockVisit() { ++mBlockVisits; }
    int32 GetBlockVisits() const { return mBlockVisits; }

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

    // 0x5B4F00 - камера с лицевой стороны плоскости (в локальных координатах):
    // dot(camPosLocal, normal) + dist > 0.001. Возврат 0/1
    int IsCameraFrontOfPlane(Plane* plane) { return mCollector.IsCameraFrontOfPlane(plane); }

    // 0x5B4F50 - frustum-тест bounding-сферы: 0 вне, kClipInside целиком внутри, иначе
    // маска пересекаемых плоскостей
    int IsPointVisible(BoundSphere* sphere) { return mCollector.IsPointVisible(sphere); }
    // То же для сферы, заданной в пространстве space; relative - space стоит в текущем
    // пространстве, иначе в мире. Стек матриц не меняется
    int IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative) { return mCollector.IsSphereVisible(sphere, space, relative); }

    // Плоскости отсечения IsPointVisible для текущей полной матрицы уровня (после
    // SetCameraTransform - в мире); точка внутри при dot(p, normal) + dist >= 0
    void GetFrustumPlanes(Plane (&planes)[RenderCollector::kFrustumPlaneCount]) { mCollector.GetFrustumPlanes(planes); }

    // pos аффинной инверсии (GetInverse) матрицы m - начало вида в системе
    // узла. Соседние и вложенные LOD одного объекта спрашивают одну матрицу
    const Vector3& GetInverseOrigin(const Matrix& m) { return mCollector.GetInverseOrigin(m); }

    // 0x5B56A0 - push портального окна: клип квада 4 угла, NDC-bbox, суб-проекция
    // + суб-вьюпорт (mirrorFlag - матрица отражения в world). 0 = портал не виден или стеки на пределе
    int PushPortalWindow(Vector3* corners, int mirrorFlag);

    // 0x5B60B0 - pop портального окна (снимает проекцию, вьюпорт, world-трансформ)
    void PopPortalWindow();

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
            mRenderer->mCollector.BeginPortalWindowsIgnored();
        }
        ~PortalWindowsIgnoredScope() { mRenderer->mCollector.EndPortalWindowsIgnored(); }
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
              mOuter(renderer->mCollector.GetInstanceState()) {
            if (state) {
                mRenderer->mCollector.SetInstanceState(state);
            }
        }
        ~InstanceStateScope() { mRenderer->mCollector.SetInstanceState(mOuter); }
        InstanceStateScope(const InstanceStateScope&)            = delete;
        InstanceStateScope& operator=(const InstanceStateScope&) = delete;

    private:
        Renderer* mRenderer;
        const ModelInstanceState* mOuter;
    };

    // Пока область жива, поддерево контейнера с ответом проверки видимости visibility
    // принято, если сфера целиком в виде
    class SubtreeAcceptScope {
    public:
        SubtreeAcceptScope(Renderer* renderer, int visibility)
            : mScope(renderer->mCollector, visibility) {}

    private:
        RenderCollector::SubtreeAcceptScope mScope;
    };

    // Пока область жива, рисуется содержимое окна зеркальной комнаты
    class MirrorRoomScope {
    public:
        explicit MirrorRoomScope(Renderer* renderer)
            : mRenderer(renderer) {
            mRenderer->mCollector.BeginMirrorRoom();
        }
        ~MirrorRoomScope() { mRenderer->mCollector.EndMirrorRoom(); }
        MirrorRoomScope(const MirrorRoomScope&)            = delete;
        MirrorRoomScope& operator=(const MirrorRoomScope&) = delete;

    private:
        Renderer* mRenderer;
    };

    // 0x5B4970 - 3D-отрезок: обе точки через полную матрицу вершины стека, клип frustum, проекция на
    // поверхность цели и DrawLine
    void DrawLine3D(Vector3 from, Vector3 to, int32 color);

    // 0x5AE940 - начало кадра/прохода рендера: сброс стат-счётчиков кадра, стека света и кэша
    // материала
    void BeginRenderPass();

    // 0x5AE9E0 - конец кадра/прохода: снимок стат-аккумулятора в поля, поп всего стека света
    void EndRenderPass();

private:
    // Возврат - номер установленного набора ламп
    uint32 UpdateLightSet();
    // Источник главного вида в список вида отложенного освещения, предложения теням и
    // огням куба. p, d - позиция и направление в мире. Возврат - номер лампы, которая
    // светит только своим наборам, иначе -1
    int32 ListDeferredLight(const LightData& light, const BoundSphere* subtree, const BlockLamp* source, const Vector3& p, const Vector3& d, const RenderLight& d3d);
    // Счётчики кадра: источник считается один раз
    static void CountLight(LightData* light, bool subtree);

    Scene3D& mScene;
    // Меш, чьи элементы рисуются
    const MeshPrimitiveData* mMesh {};
    bool mLightPass {};

    void ReplayList(const RenderList& list, int renderFlags);
    void RestoreContext(const RenderList& list, uint32 index);

    // Состояние обхода до проигрывания списка: восстанавливается после него
    RenderList mReplayOuter;
    int32 mBlockVisits {};
    GfxSurface* mOverlaySurface {};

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
    // Вьюпорт (x, y, halfW, halfH в fixed-point 12.20) в окне вида view
    static ViewportOut BuildViewportOut(const RenderView& view, int32 x, int32 y, int32 halfW, int32 halfH);
    // Проекция вида view из матрицы пропорций: ось глубины - Y
    static RenderMatrix BuildProjection(const RenderView& view, const Matrix& proj, double nearPlane, double farPlane);
    // Матрица вида в осях Scene3D
    static Matrix SceneView(const Matrix& view);
    void ApplyFogToScene();
    void ApplyAmbientToScene();

    RenderView mView;
    RenderCollector mCollector {mView};
    // Отрезки DrawLine3D
    PolyClipper mLineClipper;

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
    // Прозрачность рисуемого: из записи списка или прямого обхода
    uint8 mDrawFade {0xFF};
    float mAppliedTransparency {};
    int32 mAppliedRegion {};

    // Описание материала mat (уже после пропуска родителей) в mAppliedMaterial
    void BuildAppliedMaterial(Material* mat, int32 lightmapFlag, int32 showFaceMode);
};

// Рендерер видов кадра: пишет в gScene3D
extern Renderer gRenderer;
