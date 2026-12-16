#pragma once
#include "game/blocks/ModelInstanceState.h"
#include "game/world/RoomRenderParams.h"
#include "game/world/SceneView.h"
#include "graphics/CollectedView.h"
#include "graphics/frame/EnvProbe.h"

class Renderer;
class SceneElement;

// Грани куба окружения gEnvProbe: проба в центре машины игрока, при далёкой от неё
// камере - в точке камеры главного вида. Грани
// рисуются по кругу (число граней за кадр - из настроек отражений) видами EnvFace
// без побочных эффектов: фон (купол неба), затем обход от комнаты точки съёмки по
// порталам или по комнатам модулей; без эффектов у камеры, своей машины, травы.
// Все грани круга снимаются из точки начала круга, куб чтения меняется по
// окончании круга; на ходу граней за кадр столько, чтобы куб чтения не отставал
// от точки съёмки. Скачок точки или смена стороны куба - круг заново, все грани в
// одном кадре. Грани кадра собираются все до отрисовки первой. Отрисовка граней
// собирает огни (gEnvProbeLights), в куб они не рисуются
class BlockRoom;

class EnvProbeViews {
public:
    // До G-фазы главного вида: куб, который освободит этот кадр (отражения
    // выключены, сменилась сторона), освобождается до того, как G-фаза решит,
    // есть ли у мокрой дороги отражение
    void BeginFrame();
    // Подготовка кадра после света главного вида: точка съёмки, грани кадра и их сбор
    void Prepare(SceneElement* game);
    // После теней в G-фазе главного вида: префильтр дальнего куба, грани и их огни, обмен кубов
    void Draw();
    void Shutdown();

    // Отладка: точка съёмки круга в работе, грань в работе, кадров с обмена кубов,
    // обход последней грани
    const EnvProbeCapture& GetPending() const { return mPending; }
    uint32 GetNextFace() const { return mNextFace; }
    uint32 GetAge() const { return mAge; }
    uint32 GetResets() const { return mResets; }
    uint32 GetLastDraws() const { return mLastDraws; }
    uint32 GetLastRooms() const { return mLastRooms; }

private:
    // Грань кадра: точка съёмки её круга, вид, фон и состояние экземпляра фона - купол
    // неба над точкой съёмки
    struct FaceSlot {
        uint32 mFace {};
        EnvProbeCapture mProbe;
        SceneViewDesc mDesc;
        SceneViewCapture mCapture;
        CollectedView mView;
        CollectedView mBackground;
        ModelInstanceState mSky;
        BlockBase* mSea {};
    };

    void BeginCycle(SceneElement* game, const Vector3& position);
    void CollectFace(SceneElement* game, FaceSlot& slot);
    // Камера грани (mCapture): глубину грани перенос переводит в расстояние по её проекции
    void DrawFace(FaceSlot& slot);
    float FaceFarPlane() const;

    FaceSlot mSlots[EnvProbe::kFaces];
    // Подготовка кадра прошла: собранных граней ждут отрисовки mFaceCount
    bool mDrawPending {};
    uint32 mFaceCount {};
    uint64 mPrepareTicks {};
    // Параметры главного вида с детализацией пробы; у фона - с туманом и светом неба
    RoomRenderParams mParams;
    RoomRenderParams mBackgroundParams;
    EnvProbeCapture mPending;
    // Точка съёмки прошлого кадра с пробой
    Vector3 mLastCamera {};
    bool mHasLastCamera {};
    // Комната точки съёмки: у пробы на машине игрока - комната машины, иначе - камеры.
    // От неё идут обход граней по порталам и проба земли: от комнаты ТВ-камеры порталы
    // не доводят до части видимого из машины, и в кубе остаются пустые места
    BlockRoom* mProbeRoom {};
    uint32 mNextFace {};
    float mFaceBudget {};
    uint32 mWarmupFrames {};
    uint32 mSize {};
    uint32 mAge {};
    uint32 mResets {};
    uint32 mLastDraws {};
    uint32 mLastRooms {};
};

extern EnvProbeViews gEnvProbeViews;
