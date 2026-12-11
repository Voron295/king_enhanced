#pragma once
#include "core/common.h"
#include "graphics/PolyClipper.h"
#include "graphics/RenderList.h"
#include "math/BoundSphere.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"

class BlockBase;
class ModelInstanceState;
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

    // Вьюпорт вида в fixed-point 12.20: X/Y = 0, HalfW/HalfH = ((w-1)/2) << 20. Проекция:
    // x = X + HalfW * (1 + x/y), y = Y + HalfH * (1 - z/y)
    void SetBaseViewport(uint32 width, uint32 height);

    // Камера вида: стеки сбрасываются на уровень 1 (view * proj, мир - единичная)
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

    // Камера с лицевой стороны плоскости в локальных координатах: 0/1
    int IsCameraFrontOfPlane(Plane* plane);
    // Сфера в текущем пространстве: 0 вне, kClipInside целиком внутри, иначе маска
    // пересекаемых плоскостей
    int IsPointVisible(BoundSphere* sphere);
    // Сфера, заданная в пространстве space, попадает в вид; relative - space стоит в
    // текущем пространстве, иначе в мире
    bool IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative);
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

    // Флаги рендера области обхода: общие gRenderStateFlags с поправками контейнеров
    // (туман BlockEnv, группа без глубины)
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

    // Блок-ссылка source рисует список детей list вместо своего активного; nullptr
    // снимает подмену. Активный список самого блока не меняется
    void ForceRefList(const BlockBase* source, int32 list) {
        mForcedRefSource = source;
        mForcedRefList   = list;
    }
    const BlockBase* GetForcedRefSource() const { return mForcedRefSource; }
    int32 GetForcedRefList() const { return mForcedRefList; }

    // Состояние экземпляра, чья модель сейчас обходится
    const ModelInstanceState* GetInstanceState() const { return mInstanceState; }
    void SetInstanceState(const ModelInstanceState* state) { mInstanceState = state; }

    // Вызовы BlockBase::Render за проход: отладочный счётчик
    void CountBlockVisit() { ++mBlockVisits; }
    void ResetBlockVisits() { mBlockVisits = 0; }
    int32 GetBlockVisits() const { return mBlockVisits; }

    // Список отрисовки вида. Между BeginList и EndList идёт сбор
    void BeginList();
    void EndList() { mCollecting = false; }
    bool IsCollecting() const { return mCollecting; }
    const RenderList& GetList() const { return mList; }
    RenderList::Entry& AddEntry(RenderList::Kind kind, uint32 context);
    void CountCulled() { ++mList.mCulled; }
    // Ключ контекста из состояния обхода; поля рисования заполняет вызывающий
    void FillKey(RenderList::Key& key) const;
    // Номер контекста с ключом key: последний, если ключ совпал, иначе новый
    uint32 CurrentContext(const RenderList::Key& key);
    uint32 CaptureContext(const RenderList::Key& key);
    // Стеки и поправки области контекста index; возврат - его ключ
    const RenderList::Key& RestoreContext(uint32 index);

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
    void PushViewport();
    void SaveLevels(RenderList::Context& context);
    void RestoreLevels(const RenderList::Context& context);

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

    // Снимок gTransformGeneration: меняется при каждом изменении мирового стека
    int32 mTransformStamp {};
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

    // Последний ответ GetInverseOrigin и его матрица
    Matrix mInverseOriginMatrix;
    Vector3 mInverseOrigin;
    bool mInverseOriginValid {};

    uint32 mRegionOn {};
    uint32 mRegionOff {};
    const BlockBase* mForcedRefSource {};
    int32 mForcedRefList {};
    const ModelInstanceState* mInstanceState {};
    int32 mBlockVisits {};

    RenderList mList;
    bool mCollecting {};
};
