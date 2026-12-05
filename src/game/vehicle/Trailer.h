#pragma once
#include "game/vehicle/Vehicle.h"

class Tractor;

// Полуприцеп: держит сцепленный тягач и снимок скоростей на момент сцепки.
class Trailer : public Vehicle {
public:
    // 0x5578 - сцепленный тягач; ссылки тягача и прицепа друг на друга взаимны.
    Tractor* mTractor {};
    // 0x55A4 / 0x55B0 - снимок скоростей полуприцепа в момент сцепки; пишет их
    // Tractor::RunTractorTick, он же возвращает их прицепу при расцепке.
    Vector3 mSavedVelocity;
    Vector3 mSavedAngVelocity;

    // 0x55EA70 - конструктор: mIsUncoupled = 1, КПП в нейтраль, тормоз, Vehicle::SetupMassData,
    // затем Task::Start.
    Trailer(TheGame* game, CarVBase* cv, PlayerId playerId);

    // 0x4D0C40 - деструктор: запись состояния полуприцепа в реестр модулей, затем расцепка тягача.
    ~Trailer() override;

    // Собрать запись 0x12C о состоянии полуприцепа и положить её в реестр модулей (без модуля
    // сцены - ничего).
    void StoreStateRecord();

    // 0x55ED20 - снять сцепку со стороны полуприцепа: mIsUncoupled = 1, обнуление mHitchPartner,
    // mCabState.mExtForces[0] = gZeroVector, тормоз Car_V (mBrakeInput 1.0f, mBrakeKey 1),
    // Car_V::ResetHitchState, mTractor = 0 и, при непустом gVehicleNodes[mTechId].mSupportKey,
    // SetCaseSwitch(key, 0).
    void ReleaseTractor();

    // 0x55EC40 - сцепить со стороны полуприцепа: взаимная ссылка, седельное колесо в Car_V
    // (режим 2), сброс газа и руления, кейс опоры в 0. Зеркало Tractor::AttachTrailer.
    void AttachTractor(Tractor* tractor);

    // 0x4914E0 - роль в сцепке: прицеп - 2 (голый Vehicle - 0, тягач - 1).
    int GetTowRole() override;

    // 0x55EF20 - только когда сцеплен тягач игрока: длина a2 делится на массу бокса полуприцепа,
    // частное уходит ущербом игроку тягача. a1 не читается.
    void ApplyHitDamage(Vector3* a1, Vector3* a2) override;

    // 0x55EDC0 - перед общим тиком машины взводит два поля Car_V, затем Vehicle::OnPhysics.
    void OnPhysics() override;
    Vehicle* GetCoupledVehicle() override;
    // Те же тела, что у тягача: чистые форвардеры в базовые.
    void SetV(const Vector3* v, const char* context) override;
    void SetIW(const Vector3* w, const char* context) override;
    void SetWMP(const Vector3* w, const char* context) override;

    // 0x55EE10 - логотип компании владельца сцепленного тягача, кейс опоры, ключ зеркальной
    // текстуры (mCarClassSlot == 2), затем Vehicle::Render.
    int Render(int renderFlags, Renderer* renderer) override;
};
