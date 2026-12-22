#pragma once
#include "game/world/SceneView.h"
#include "graphics/CollectedView.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/ShadowMaps.h"
#include "graphics/frame/VehicleLight.h"
#include "math/Matrix.h"

#include <memory>
#include <vector>

class BlockLamp;
class Renderer;
class SceneElement;
class Vehicle;

// Камера вида тени в мире: поза (right, front, up, pos), тангенсы половин углов,
// плоскости
struct ShadowFrustum {
    Matrix mCamera;
    float mTanX {};
    float mTanY {};
    float mNear {};
    float mFar {};
};

enum class ShadowSourceKind : uint8 {
    // Луч фары машины игрока: место всегда, карта - своя пара ячеек
    PlayerBeam,
    // Луч фары чужой машины: полоса общей ячейки
    Beam,
    // Прожектор BlockLamp: общая ячейка целиком
    Lamp,
};

// Теневой источник: держит место (сила идёт к 1) или отдал его (гаснет до 0 и
// освобождает участок атласа). Ключ - владелец (машина или BlockLamp), номер огня и вид
struct ShadowSource {
    bool mActive {};
    const void* mOwner {};
    uint8 mSlot {};
    ShadowSourceKind mKind {};
    char mName[64] {};

    // Кадр: подан ли источник, номер в списке вида, луч фары и вклад
    bool mOffered {};
    int32 mLightIndex {-1};
    VehicleLight mLight;
    Vector3 mPosition {};
    float mContribution {};

    bool mHeld {};
    // Время с получения места, с
    float mHeldTime {};
    float mStrength {};
    // Полоса общих ячеек (ShadowMaps::AllocateShared); у фар игрока не используется
    int32 mStrip {-1};

    // Карта в атласе: камера и вид, с которыми нарисована, поколение атласа, кадров
    // с отрисовки; у прожектора - его поза при отрисовке
    ShadowFrustum mFrustum;
    ShadowMapView mMap;
    bool mMapValid {};
    uint32 mMapGeneration {};
    uint32 mMapAge {};
    Vector3 mMapPosition {};
    Vector3 mMapDirection {};
    float mMapRange {};
    float mMapCos {};

    // Отладка кадра: номер вида атласа, нарисована ли карта заново, обход
    int32 mView {-1};
    bool mDrawn {};
    uint32 mDraws {};
    uint32 mRooms {};
    uint32 mRoomsTotal {};
};

// Виды теней кадра отложенного освещения: выбор теневых источников, их камеры,
// обход сцены без побочных эффектов в участки атласа gShadowMaps, номер вида и
// сила тени в записи источника. Кандидаты - лучи фар всех машин и прожекторы
// BlockLamp; фары игрока держат место всегда, прочие - по вкладу с гистерезисом.
// Вид рисует все комнаты загруженных модулей, пересекающие пирамиду карты, без
// порталов
class ShadowViews {
public:
    static constexpr uint32 kPlayerBeams = 2;
    // Фары игрока и по источнику на полосу общих ячеек
    static constexpr uint32 kMaxSources = kPlayerBeams + ShadowMaps::kStrips;

    // Начало G-фазы главного вида, до подачи огней машин
    void BeginFrame();
    // Луч фары машины (mSlot 0 - левая, 1 - правая): номер в списке вида gDeferredRenderer
    void OfferBeam(const Vehicle* vehicle, const VehicleLight& light, int32 index, bool player);
    // Прожектор лампы: номер в списке вида
    void OfferLamp(const BlockLamp* lamp, int32 index);
    // Подготовка кадра после света главного вида: выбор источников, их камеры, виды - на сбор
    void Prepare(SceneElement* game);
    // В G-фазе главного вида: карты собранных видов и тени источников
    void Draw();
    void Shutdown();

    const ShadowSource& GetSource(uint32 index) const { return mSources[index]; }

private:
    struct Offer {
        const void* mOwner {};
        uint8 mSlot {};
        ShadowSourceKind mKind {};
        int32 mIndex {-1};
        VehicleLight mLight;
        const Vehicle* mVehicle {};
        // Точка источника в мире: экземпляры одной лампы различаются ею
        Vector3 mPosition {};
        float mContribution {};
        // Источник предложения после сопоставления кадра
        ShadowSource* mSource {};
    };

    // Вид кадра между сбором и рисованием. Виды рисуются в порядке сбора: от него
    // зависят номера видов атласа
    struct SourceView {
        CollectedView mCollected;
        SceneViewDesc mDesc;
        SceneViewCapture mCapture;
        Vector3 mLodEye;
        ShadowSource* mSource {};
        Rect mRegion;
        ShadowFrustum mFrustum;
        bool mReuse {};
    };

    ShadowSource* Find(const Offer& offer);
    ShadowSource* Take(Offer& offer);
    void Release(ShadowSource& source);
    void Select(bool enabled);
    void AddSourceView(SceneElement* game, ShadowSource& source);
    void DrawView(SourceView& view);
    bool CanReuse(const ShadowSource& source, const rhi::DeferredLightConstants& light) const;

    std::vector<Offer> mOffers;
    // Кандидаты выбора: вклад и номер предложения
    std::vector<std::pair<float, uint32>> mCandidates;
    ShadowSource mSources[kMaxSources];
    SourceView mViews[rhi::kShadowMaxViews];
    uint32 mViewCount {};
    // Подготовка кадра прошла, виды ждут отрисовки
    bool mDrawPending {};
    uint64 mPrepareTicks {};
    float mStep {};
    Vector3 mCameraPos {};
};

extern ShadowViews gShadowViews;
