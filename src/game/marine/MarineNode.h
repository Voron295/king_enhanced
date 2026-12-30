#pragma once
#include "game/blocks/BlockGenerator.h"
#include "game/blocks/model/EffectVertex.h"
#include "game/tasks/Task.h"
#include "math/BoundSphere.h"
#include "math/Vector3.h"

class GameModule;
class Material;
class MarineMesh;
class Renderer;
class TheGame;
struct MaterialSequence;

// Вершина полосы горизонта - общий для aeffects тип EffectVertex
using MarineHorizonVertex = EffectVertex;

// Блок моря ("MarineNode", тип 24 = Generator), синглтон gMarineNode. Создаётся
// всегда при загрузке уровня и тикает всегда; вода и горизонт включаются по
// сегменту. Обе базы наследуются от DoubleLinkedNode, поэтому mPrev/mNext/Remove/
// InsertAfter неоднозначны и требуют квалификации (BlockBase::Remove и т.п.)
class MarineNode : public BlockGenerator, public Task {
public:
    // Фасад над ROAM-мешем
    MarineMesh* mMesh;
    TheGame* mTheGame;
    // 0 - горизонт затухает и вода не рисуется вовсе, 1 - море активно
    // (ставят OnEnterSea/OnExitSea)
    int32 mMasterMode;
    // Пока 0, Render рисует только горизонт. Взводит Process после 20 тиков
    // прогрева, а при старте уровня сразу в море - OnEnterSea
    int32 mSimGate;
    int32 mWaterArmed;   // взводит ArmWaterDraw (материалы воды пришли)
    int32 mHorizonArmed; // взводит ArmHorizonDraw вместе с mHorizonMaterial
    int32 mWarmup;       // счётчик прогрева 0..20 (ориентация сетки по камере)
    // Сфера видимости моря {-200, 3500, 0, ~3605.55} - гейт Render; отдельна от BlockBase::mPos
    BoundSphere mVisSphere;
    // Материал полосы горизонта ("mat_horizon")
    Material* mHorizonMaterial {};
    // Аккумулятор проявления горизонта: fade = clamp(mHorizonFade / 5, 0, 1)
    float mHorizonFade {};

    // 0x60E080
    MarineNode(TheGame* game);
    ~MarineNode() override;

    // 0x60E6D0. renderFlags не используется
    int Render(int renderFlags, Renderer* renderer) override;
    // Шаг кадра до всех видов (TheGame::PrepareFrame): камера и ветер
    // в меш, симуляция воды и пены за dt секунд игры. Виды рисуют его результат
    void StepFrame(double dt);
    void StepHorizonFade(double rate);
    // Сфера видимости моря ближе range от точки
    bool IsInRange(const Vector3& pos, double range) const;
    // 0x60E5A0
    void Process() override;

    // 0x60EA20 - полоса горизонта
    void DrawHorizonQuad(const Vector3* camPos, const Vector3* flatDir, Renderer* renderer);
    void GetSeaView(Vector3* camPos, Vector3* flatDir) const;

    // Активация моря; всех четверых зовёт TaskTvCameraMonitor::Process

    // 0x60E9E0 - материалы воды пришли: взвести mWaterArmed и передать их мешу
    MaterialSequence* ArmWaterDraw(uint32 count, Material* const* materials);
    // 0x60EA00 - материал горизонта пришёл: взвести mHorizonArmed
    void ArmHorizonDraw(Material* material);

    // Модуль выгружается: горизонт больше не рисуется его материалом
    void ForgetModule(const GameModule* module);
    // 0x60E4F0 - вход в морской сегмент
    void OnEnterSea(int32 flag);
    // 0x60E570 - выход из морского сегмента
    void OnExitSea(int32 flag);

    // Для чужих подсистем: WindDebris (над морем листья не спавнятся) и TaskDrops
    // (капли дождя, бьющие по воде)

    // 0x60E070
    int32 GetMasterMode() const { return mMasterMode; }

    // 0x60EF90 - высота волны в точке
    double SampleWaveHeight(const Vector3* pos);
    // 0x60EFA0 - то же через копию pos
    double SampleWaveHeightCopy(const Vector3* pos);
};
