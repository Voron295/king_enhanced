#pragma once
#include "game/vehicle/Vehicle.h"

// Машина без Car_V: CreateVehicle строит её для классов 100 и 101 альтернативным
// ctor'ом Vehicle (по узлу техники, без физики). Это основной путь загрузки
// мира: полную машину получают только записи, снятые деструктором машины.
// Собственных полей и виртуалов у подтипа нет, кроме деструктора.
class VehX : public Vehicle {
public:
    VehX(TheGame* game, int32 techId, BlockBase* room, const Matrix* rawPose, const Matrix* massPose, int32 netId, int32 mode, BlockBase* carNodeOverride);

    // 0x573CA0 - записать состояние машины в реестр модулей.
    ~VehX() override;
};
