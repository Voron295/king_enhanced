#pragma once
#include "game/vehicle/Vehicle.h"

// Грузовик: собственных полей не добавляет.
class Truck : public Vehicle {
public:
    // 0x4D0EB0
    Truck(TheGame* game, Car_V* cv, PlayerId playerId);

    // 0x4D1050
    ~Truck() override;

    // 0x4D10C0 - сверяет mPlayerId с концом gPlayersPool и уходит в Vehicle_Run.
    void OnPhysics() override;
    // 0x4D0F70 - сверяет режим сессии (мультиплеер, гонка типа 2), режим реплея и род водителя и
    // либо уходит в базовое тело, либо вписывает блок машины в блок-приёмник. Тело общее с
    // PassCar и Tractor.
    void AttachToContainer(void* a1, const char* moduleName) override;
    // 0x4D11C0 - общее тело Truck/PassCar/Tractor: оверлей carshow, затем метки машины
    bool HasDebugOverlay() const override;
    void DrawDebugMarkers(Renderer* renderer) override;
};
