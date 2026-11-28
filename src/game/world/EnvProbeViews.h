#pragma once
#include "game/world/RoomRenderParams.h"
#include "game/world/SceneView.h"
#include "graphics/frame/EnvProbe.h"

class Renderer;
class SceneElement;

// Грани куба окружения gEnvProbe: проба в точке камеры главного вида. Грани
// рисуются по кругу (число граней за кадр - из настроек отражений) видами EnvFace
// без побочных эффектов: фон (купол неба), затем обход от комнаты камеры по
// порталам или по комнатам модулей; без эффектов у камеры, своей машины, травы.
// Все грани круга снимаются из точки начала круга, куб чтения меняется по
// окончании круга; на ходу граней за кадр столько, чтобы куб чтения не отставал
// от камеры. Скачок камеры или смена стороны куба - круг заново, все грани в
// одном кадре. Огни грани (gEnvProbeLights) ложатся на неё при переносе в куб
class BlockRoom;

class EnvProbeViews {
public:
    // До G-фазы главного вида: куб, который освободит этот кадр (отражения
    // выключены, сменилась сторона), освобождается до того, как G-фаза решит,
    // есть ли у мокрой дороги отражение
    void BeginFrame();
    // После теней в G-фазе главного вида
    void Render(SceneElement* game);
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
    bool PrepareRenderer(SceneElement* game);
    void BeginCycle(SceneElement* game, const Vector3& position);
    // Камера грани: глубину грани перенос переводит в расстояние по её проекции
    SceneViewCapture RenderFace(SceneElement* game, uint32 face);
    float FaceFarPlane() const;

    Renderer* mRenderer {};
    // Параметры главного вида с детализацией пробы
    RoomRenderParams mParams;
    EnvProbeCapture mPending;
    // Камера прошлого кадра с пробой
    Vector3 mLastCamera {};
    bool mHasLastCamera {};
    // Комната точки съёмки: у пробы на машине игрока - комната машины, иначе - камеры.
    // От неё идут обход граней по порталам и проба земли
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
