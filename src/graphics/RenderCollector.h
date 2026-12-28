#pragma once
#include "core/common.h"
#include "graphics/PolyClipper.h"
#include "graphics/RenderList.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"

#include <algorithm>
#include <vector>

class BlockBase;
class ModelElement;
class Material;
class ModelInstanceState;
struct ModelFaceRun;
struct RenderView;

// Обход вида: стеки мировых, полных и проекционных матриц, стек вьюпортов окон порталов,
// проверки видимости по ним, поправки области, состояние экземпляра модели и список
// отрисовки. Сцену и устройство не трогает
class RenderCollector {
public:
    // Ёмкость матричных стеков и стека вьюпортов
    static constexpr int32 kMatrixStackSize = 20;
    // Предел вершин матричных стеков: на нём push мировой матрицы не делается, а портал
    // не открывается - так обрывается рекурсия зеркал, смотрящих друг в друга
    static constexpr int32 kMatrixStackLimit = 18;
    // Плоскости отсечения IsPointVisible
    static constexpr uint32 kFrustumPlaneCount = 6;

    explicit RenderCollector(const RenderView& view);
    RenderCollector(const RenderCollector&)            = delete;
    RenderCollector& operator=(const RenderCollector&) = delete;

    const RenderView& GetView() const { return mView; }

    // Текущий вьюпорт - базовый вьюпорт вида, в fixed-point 12.20: X/Y = 0,
    // HalfW/HalfH = ((w-1)/2) << 20. Проекция: x = X + HalfW * (1 + x/y), y = Y + HalfH * (1 - z/y)
    void ResetViewport();

    // Камера вида: стеки сбрасываются на уровень 1 (view * proj, мир - единичная), вьюпорт -
    // базовый
    void SetCamera(const Matrix& view, const Matrix& proj);
    // Push мировой матрицы; relative - домножить на текущую вершину. false - стек на пределе,
    // матрица не положена
    bool PushWorld(const Matrix& local, bool relative);
    // Pop парного PushWorld (уровень 1 не выталкивается); true - вершина снята
    bool PopWorld();
    // Окно портала: клип квада 4 угла, суб-проекция и суб-вьюпорт (mirrorFlag - матрица
    // отражения в мировом стеке). 0 - портал не виден или стеки на пределе; 1 - окно и
    // мировая матрица положены
    int PushPortalWindow(Vector3* corners, int mirrorFlag);
    // true - мировая матрица окна снята
    bool PopPortalWindow();

    const Matrix& GetWorldMatrix() const { return mWorldMatrixStack[mWorldMatrixTop]; }
    // Мир объекта -> камера -> проекция (деление на y даёт NDC) и её аффинная инверсия
    const Matrix& GetFullMatrix() const { return mFullMatrixStack[mFullMatrixTop]; }
    const Matrix& GetFullInverse() const { return mFullMatrixInvStack[mFullMatrixTop]; }
    // Проекция с окнами порталов
    const Matrix& GetProjMatrix() const { return mProjMatrixStack[mProjMatrixTop]; }
    int32 GetViewportX() const { return mViewportX; }
    int32 GetViewportY() const { return mViewportY; }
    int32 GetViewportHalfW() const { return mViewportHalfW; }
    int32 GetViewportHalfH() const { return mViewportHalfH; }

    // Позиция камеры в текущем локальном пространстве
    Vector3* GetCameraPos() { return &mFullMatrixInvStack[mFullMatrixTop].pos; }
    // Глаз LOD вида (иначе камера) в мире и в текущем локальном пространстве
    Vector3 GetLodWorldPos() const;
    Vector3 GetLodLocalPos();
    // Расстояние от глаза LOD до точки текущего локального пространства
    float GetLodDistance(const Vector3& local) const;
    // Глубина точки текущего локального пространства в виде главной камеры, как её меряет
    // LOD главного вида; точка не перед главной камерой или вида нет - расстояние от глаза LOD
    float GetLodDepth(const Vector3& local) const;

    // Камера с лицевой стороны плоскости в локальных координатах: 0/1
    int IsCameraFrontOfPlane(Plane* plane);
    // Сфера в текущем пространстве: 0 вне, kClipInside целиком внутри, иначе маска
    // пересекаемых плоскостей
    int IsPointVisible(BoundSphere* sphere);
    // То же для сферы, заданной в пространстве space; relative - space стоит в текущем
    // пространстве, иначе в мире
    int IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative);

    // Контейнер, чья сфера целиком в виде, принимает поддерево: сферы под ним считаются
    // внутри без проверки. Принятие держится, пока пирамида вида не сузилась: окно портала
    // его снимает, проверка без окон порталов сохраняет
    struct Acceptance {
        int32 mProjTop {-1};
        bool mUnclipped {};
    };
    void AcceptSubtree() { mAcceptance = {mProjMatrixTop, UsesUnclippedPlanes()}; }
    bool IsSubtreeAccepted() const;
    // Пока область жива, поддерево контейнера с ответом проверки видимости visibility
    // принято, если сфера целиком в виде
    class SubtreeAcceptScope {
    public:
        SubtreeAcceptScope(RenderCollector& collector, int visibility)
            : mCollector(collector),
              mOuter(collector.mAcceptance) {
            if (visibility == kClipInside) {
                mCollector.AcceptSubtree();
            }
        }
        ~SubtreeAcceptScope() { mCollector.mAcceptance = mOuter; }
        SubtreeAcceptScope(const SubtreeAcceptScope&)            = delete;
        SubtreeAcceptScope& operator=(const SubtreeAcceptScope&) = delete;

    private:
        RenderCollector& mCollector;
        Acceptance mOuter;
    };
    // Плоскости отсечения IsPointVisible для текущей полной матрицы уровня; точка внутри при
    // dot(p, normal) + dist >= 0
    void GetFrustumPlanes(Plane (&planes)[kFrustumPlaneCount]);
    // pos аффинной инверсии матрицы m - начало вида в системе узла. Соседние и вложенные
    // LOD одного объекта спрашивают одну матрицу
    const Vector3& GetInverseOrigin(const Matrix& m);

    // Проверка видимости без окон порталов, кроме окон зеркальных комнат
    void BeginPortalWindowsIgnored();
    void EndPortalWindowsIgnored() { --mPortalWindowsIgnored; }
    // Обходится содержимое окна зеркальной комнаты
    void BeginMirrorRoom() { ++mMirrorRoomDepth; }
    void EndMirrorRoom() { --mMirrorRoomDepth; }

    // Флаги рендера области обхода: общие gRenderStateFlags с туманом вида и поправками
    // контейнеров (группа без глубины)
    uint32 GetRegionFlags() const;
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

    // Прозрачность уровня плавного LOD 0..255: уходит в запись списка
    uint8 GetFadeAlpha() const { return mFadeAlpha; }
    void SetFadeAlpha(uint8 alpha) { mFadeAlpha = alpha; }

    // Блок-ссылка source рисует список детей list вместо своего активного; nullptr
    // снимает подмену. Активный список самого блока не меняется
    void ForceRefList(const BlockBase* source, int32 list) {
        mForcedRefSource = source;
        mForcedRefList   = list;
    }
    const BlockBase* GetForcedRefSource() const { return mForcedRefSource; }
    int32 GetForcedRefList() const { return mForcedRefList; }
    // Элемент element этого вида рисует прогон run вместо своего; nullptr снимает подмену. Сам элемент
    // не меняется: его модель в это время могут собирать другие виды
    void ForceElementRun(const ModelElement* element, const ModelFaceRun* run) {
        mForcedElement = element;
        mForcedRun     = run;
    }
    const ModelFaceRun* GetForcedRun(const ModelElement* element) const { return element == mForcedElement ? mForcedRun : nullptr; }

    // Состояние экземпляра, чья модель сейчас обходится
    const ModelInstanceState* GetInstanceState() const { return mInstanceState; }
    void SetInstanceState(const ModelInstanceState* state) { mInstanceState = state; }

    // Порядок обхода детей, отсортированных по ключу: элементы одного контейнера лежат в общем
    // буфере с begin до конца, вложенные сортировки дописывают свои после них. Буфер растёт до
    // наибольшего набора и дальше память не выделяет
    struct SortItem {
        double mKey;
        uint32 mOrder; // порядок постановки: при равных ключах раньше поставленный идёт первым
        BlockBase* mBlock;
    };
    using SortBuffer = std::vector<SortItem>;
    SortBuffer& GetSortBuffer() { return mSortBuffer; }
    // Сортирует элементы буфера с begin, обходит их (reverse - от большего ключа) и снимает
    template <class Visit>
    static void VisitSorted(SortBuffer& buffer, size_t begin, bool reverse, Visit visit) {
        std::sort(buffer.begin() + begin, buffer.end(), [](const SortItem& a, const SortItem& b) {
            return a.mKey < b.mKey || (a.mKey == b.mKey && a.mOrder < b.mOrder);
        });
        const size_t end = buffer.size();
        for (size_t i = 0; i < end - begin; ++i) {
            // Обход ребёнка может дописать буфер и переложить его: элемент читается по номеру
            visit(buffer[reverse ? end - 1 - i : begin + i].mBlock);
        }
        buffer.resize(begin);
    }

    void CountBlockVisit() { ++mList.mBlockVisits; }

    // Список отрисовки вида. Между BeginList и EndList идёт сбор
    void BeginList();
    // Конец сбора. Группы непрозрачных кусков собирает FinishList: в любом потоке, до отрисовки
    void EndList() { mCollecting = false; }
    void FinishList();
    bool IsCollecting() const { return mCollecting; }
    const RenderList& GetList() const { return mList; }
    RenderList::Entry& AddEntry(RenderList::Kind kind, uint32 context);
    // Корень отрисовки в текущем контексте; inside - целиком в виде
    void AddRoot(BlockBase* block, bool inside, bool prepared = false);
    // Куски модели model с материалами materials в текущем контексте: между BeginModel и EndModel их
    // добавляет AddPiece. Непрозрачный идёт в очередь, остальные - записью модели
    void BeginModel(BlockBase* model, const Material* materials);
    void AddPiece(const ModelPiece& piece);
    void EndModel();
    ModelStats& EditModelStats() { return mList.mModelStats; }
    // Свет лампы source на записи до парного AddLightPop; аргументы Renderer::ApplyLight
    void AddLightPush(LightData* light, const BoundSphere* subtree, const BlockLamp* source);
    void AddLightPop();
    // Отладочный оверлей блока в текущем контексте
    void AddOverlay(BlockBase* block) { AddEntry(RenderList::Kind::Overlay, CurrentContext()).mBlock = block; }
    void CountEffect(rhi::EffectPath path) { ++mList.mEffectDraws[path]; }
    void CountCulled() { ++mList.mCulled; }
    // Номер контекста текущего состояния: последний, если состояние то же, иначе новый
    uint32 CurrentContext();
    uint32 CaptureContext();
    // Стеки, поправки и состояние области контекста index списка list (своего или
    // чужого сборщика того же вида); возврат - его ключ
    const RenderList::Key& RestoreContext(const RenderList& list, uint32 index);
    // Текущее состояние - единственным контекстом списка state, который очищается
    void SaveState(RenderList& state);

private:
    struct FrustumPlane {
        Vector3 mNormal;
        float mDist {};
        int32 mBit {};
    };

    // Проверка видимости идёт по базовой проекции, без окон порталов
    bool UsesUnclippedPlanes() const { return mPortalWindowsIgnored > 0 && mMirrorRoomDepth == 0 && mProjMatrixTop > 1; }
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
    void PushViewport();
    RenderList::Key ContextKey() const;
    // То, что рисуется без проверки глубины, делит непрозрачное: порядок относительно него важен
    void EndOpaqueBlocks();
    // Накопленные куски модели - записью списка
    void FlushModel();
    // Для каждого контекста - первый с тем же состоянием отрисовки куска
    void MatchContexts();
    void SaveLevels(RenderList& list, RenderList::Context& context) const;
    void RestoreLevels(const RenderList& list, const RenderList::Context& context);

    const RenderView& mView;

    // Полные матрицы мир объекта -> камера -> проекция и их аффинные инверсии; вершина
    // mFullMatrixTop общая
    Matrix mFullMatrixStack[kMatrixStackSize];
    Matrix mFullMatrixInvStack[kMatrixStackSize];
    // [1..] - проекции, порталы кладут обрезанную. [0] не используется
    Matrix mProjMatrixStack[kMatrixStackSize];
    // Мир объекта -> мир
    Matrix mWorldMatrixStack[kMatrixStackSize];
    int32 mFullMatrixTop {};
    int32 mProjMatrixTop {};
    int32 mWorldMatrixTop {};
    // Число неудачных PushWorld, ещё не снятых парным PopWorld
    int32 mWorldOverflowDepth {};

    // Текущий вьюпорт и стек сохранённых (глубина равна mProjMatrixTop)
    int32 mViewportX {};
    int32 mViewportY {};
    int32 mViewportHalfW {};
    int32 mViewportHalfH {};
    int32 mViewportStackX[kMatrixStackSize] {};
    int32 mViewportStackY[kMatrixStackSize] {};
    int32 mViewportStackHalfW[kMatrixStackSize] {};
    int32 mViewportStackHalfH[kMatrixStackSize] {};
    int32 mViewportStackDepth {};

    // Поколение мирового стека: растёт при каждом его изменении
    int32 mTransformStamp {1};
    PolyClipper mClipper;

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
    // Те же матрицы, что в mFullMatrixStack, но с базовой проекцией; ведутся, пока
    // проверка видимости идёт без окон порталов
    Matrix mUnclippedMatrixStack[kMatrixStackSize];
    int32 mMirrorRoomDepth {};
    Acceptance mAcceptance;

    // Последний ответ GetInverseOrigin и его матрица
    Matrix mInverseOriginMatrix;
    Vector3 mInverseOrigin;
    bool mInverseOriginValid {};

    uint32 mRegionOn {};
    uint32 mRegionOff {};
    uint8 mFadeAlpha {0xFF};
    const BlockBase* mForcedRefSource {};
    int32 mForcedRefList {};
    const ModelElement* mForcedElement {};
    const ModelFaceRun* mForcedRun {};
    const ModelInstanceState* mInstanceState {};

    RenderList mList;
    // Блок очереди непрозрачного для каждой лампы, чей свет сейчас действует, и для света вне ламп
    std::vector<uint32> mOpaqueBlocks;
    std::vector<uint32> mSameContext;
    BlockBase* mModel {};
    const Material* mModelMaterials {};
    // Первый кусок модели, ещё не вошедший в запись
    uint32 mModelPieces {};
    bool mCollecting {};
    SortBuffer mSortBuffer;
};
