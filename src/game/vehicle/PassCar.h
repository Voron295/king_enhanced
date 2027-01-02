#pragma once
#include "game/vehicle/Vehicle.h"

// Суммы экрана штрафа за превышение (пишет PassCar, читает TaskMessDraw)
inline int32 gTicketSpeedLimit = 0; // 0x6F34A8
inline int32 gTicketSpeed      = 0; // 0x6F34AC

// Легковая машина
class PassCar : public Vehicle {
public:
    // Роль из записи GetPlayerData: 5 - полиция, 6 - мафия
    int32 mRole;
    BlockBase* mCopLightKey; // блок "coplightkey"
    BlockBase* mCopSirenKey; // блок "copsirenkey"
    BlockBase* mRedSpace;    // блок "clredspace", ищется от нулевого корня
    // Идёт погоня полицейской машины
    int32 mPursuitActive {};
    // Время погони: OnPhysics копит mGlobalRate
    double mPursuitTime {};

    // 0x4D11F0
    PassCar(TheGame* game, Car_V* cv, PlayerId playerId);
    // 0x4D13A0
    ~PassCar() override;

    // 0x4D1410 - per-frame тик легковушки: штраф за превышение, погоня полиции
    // (mRole == 5) и мафии (== 6)
    void OnPhysics() override;
    // 0x4D0F70 - общее тело с Truck и Tractor
    void AttachToContainer(void* a1, const char* moduleName) override;

    // 0x4D11C0 - общее тело Truck/PassCar/Tractor: оверлей carshow, затем метки машины
    bool HasDebugOverlay() const override;
    void DrawDebugMarkers(Renderer* renderer) override;
    bool WantsSiren() const override;
};
