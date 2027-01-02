#pragma once
#include "game/world/SceneView.h"
#include "graphics/CollectedView.h"
#include "graphics/frame/ShadowMaps.h"
#include "math/Matrix.h"

#include <memory>
#include <vector>

class BlockLamp;
class Renderer;
class SceneElement;

// Каскад: карта (матрица из мира в слой, дальняя граница, центр выбора, тексель),
// камера орто-вида, с которой она нарисована, и сфера рамки
struct ShadowCascade {
    bool mValid {};
    uint32 mGeneration {};
    // Кадров с отрисовки; mDrawn - нарисована в этом кадре
    uint32 mAge {};
    bool mDrawn {};
    CascadeMapView mMap;
    // Поза орто-камеры (right, front - к земле, up, pos), полусторона рамки,
    // плоскости вдоль луча
    Matrix mCamera;
    float mHalfSize {};
    float mNear {};
    float mFar {};
    // Ближняя граница каскада (глубина вида или радиус) и сфера рамки с центром,
    // привязанным к текселю
    float mStart {};
    Vector3 mCenter {};
    float mRadius {};
    uint32 mDraws {};
    uint32 mRooms {};
    uint32 mRoomsTotal {};
};

// Каскадные тени направленного источника отложенного освещения: один набор
// каскадов на более яркий из солнца и луны (Renderer::ApplyLight предлагает
// направленные лампы без поддерева). Сила тени - по яркости источника и его
// высоте над горизонтом; смена источника - через гашение старой тени. Каскад -
// орто-вид вдоль квантованного направления света, рамка - сфера с центром,
// привязанным к текселю: вокруг машины игрока (или камеры) радиусом границы
// каскада либо вокруг среза пирамиды главной камеры (ShadowSettings::CascadeCenter);
// обход - все комнаты загруженных модулей, пересекающие объём вида, глубина
// отбрасывающих между источником и рамкой зажимается
class CascadeShadows {
public:
    static constexpr uint32 kMaxCascades = rhi::kShadowMaxCascades;

    // Чем задан центр сфер каскадов в этом кадре
    enum class CenterSource : uint8 {
        None,
        Player,
        Camera,
        CameraSlices,
    };

    // Пятна-тени оригинала: под машинами и TrashBox, под деревьями
    enum class BlobKind : uint8 {
        Contact,
        Tree,
    };

    // Направленная лампа без поддерева: номер в списке вида gDeferredRenderer
    void OfferLight(const BlockLamp* lamp, int32 index);
    // Подготовка кадра после света главного вида: выбор источника, подгонка, каскады - на сбор
    void Prepare(SceneElement* game);
    // В G-фазе главного вида: карты собранных каскадов, кадр каскадов и тень записи
    void Draw();
    void Shutdown();

    // Отладка: каскады не перерисовываются (камера летает, карты стоят); прямой
    // свет источника окрашен по номеру каскада
    void SetFrozen(bool frozen) { mFrozen = frozen; }
    bool IsFrozen() const { return mFrozen; }
    void SetDebugColors(bool enabled) { mDebugColors = enabled; }
    bool HasDebugColors() const { return mDebugColors; }

    // Состояние кадра для раздела "Тени"
    const char* GetSourceName() const { return mSourceName; }
    bool IsMoon() const { return mMoon; }
    float GetBrightness() const { return mBrightness; }
    float GetElevation() const { return mElevation; }
    float GetAzimuth() const { return mAzimuth; }
    float GetStrength() const { return mStrength; }
    float GetFade() const { return mFade; }
    float GetDistance() const { return mDistance; }
    CenterSource GetCenterSource() const { return mCenterSource; }
    // Доля перехода центра между машиной и камерой (1 - на месте) и расстояние от
    // камеры до машины игрока (отрицательное - машины нет)
    float GetCenterBlend() const { return mCenterBlend; }
    float GetPlayerDistance() const { return mPlayerDistance; }
    // Множитель прозрачности пятна в текущем виде (ShadowSettings::BlobShadows):
    // 1 - как в оригинале (forward, зеркала, без тени солнца), 0 - пятно не рисуется.
    // Пятна рисуются при обходе главного вида, до каскадов кадра: доля тени солнца -
    // с прошлого кадра
    float BlobAlpha(BlobKind kind) const;
    // Доля тени солнца для пятен: 0 - нет каскадов солнца или тень слабая, 1 - полная
    float GetBlobWeight() const { return mBlobWeight; }
    // true - каскад выбирается по расстоянию до центра сферы, false - по глубине вида
    bool UsesSpheres() const { return mSpheres; }
    uint32 GetCascadeCount() const { return mCount; }
    const ShadowCascade& GetCascade(uint32 index) const { return mCascades[index]; }

private:
    struct Offer {
        const BlockLamp* mLamp {};
        int32 mIndex {-1};
    };
    struct Candidate {
        const BlockLamp* mLamp {};
        int32 mIndex {-1};
        bool mMoon {};
        float mBrightness {};
        // Синус высоты источника над горизонтом
        float mElevation {};
        Vector3 mDirection {};
        float mStrength {};
    };

    void Invalidate();
    // Центр сфер каскадов вокруг машины игрока или камеры eye; step - время кадра, с
    Vector3 UpdateCenter(const Vector3& eye, float step);
    // Камера каскада по сфере (центр, радиус), запас рамки margin в текселях
    ShadowCascade FitSphere(const Vector3& center, double radius, const Matrix& basis, float margin) const;
    // Камера каскада по срезу [start, end] глубины вида главной камеры (глаз eye,
    // взгляд forward, tanSq - сумма квадратов тангенсов половин углов обзора)
    ShadowCascade FitSlice(float start, float end, const Matrix& basis, float tanSq, const Vector3& eye, const Vector3& forward, float margin) const;
    // Каскад рисуется в два шага: сбор своего вида, затем рисование в свою цель
    void AddCascadeView(SceneElement* game, uint32 index, const ShadowCascade& fit);
    void DrawCascade(uint32 index);

    std::vector<Offer> mOffers;
    uint32 mOfferSerial {};
    std::vector<Candidate> mCandidates;
    // Вид каскада между сбором и рисованием
    struct CascadeView {
        CollectedView mCollected;
        SceneViewDesc mDesc;
        SceneViewCapture mCapture;
        ShadowCascade mFit;
        Vector3 mLodEye;
    };
    CascadeView mViews[kMaxCascades];
    uint32 mFrame {};
    // Подготовка кадра прошла: какие каскады перерисовать и с чем собрать кадр каскадов
    bool mDrawPending {};
    bool mDue[kMaxCascades] {};
    uint32 mDrawCount {};
    float mDrawNearPlane {};
    ShadowFilter mDrawFilter {};
    float mDrawPcfRadius {};
    uint64 mPrepareTicks {};

    // Источник с каскадами и доля его тени при смене источника
    const BlockLamp* mLamp {};
    bool mHasSource {};
    float mFade {};
    ShadowCascade mCascades[kMaxCascades];

    bool mFrozen {};
    bool mDebugColors {};
    char mSourceName[64] {};
    bool mMoon {};
    float mBrightness {};
    float mElevation {};
    float mAzimuth {};
    float mStrength {};
    float mDistance {};
    uint32 mCount {};
    float mBlobWeight {};

    // Центр сфер: на машине игрока или на камере; переход между ними - смещением
    // от точки начала перехода mCenterFrom
    CenterSource mCenterSource {};
    bool mHasCenter {};
    bool mCenterOnPlayer {};
    Vector3 mCenter {};
    Vector3 mCenterFrom {};
    float mCenterBlend {1.0f};
    Vector3 mLastEye {};
    float mPlayerDistance {-1.0f};
    // Способ выбора каскада, по которому нарисованы карты
    bool mSpheres {};
};

extern CascadeShadows gCascadeShadows;
