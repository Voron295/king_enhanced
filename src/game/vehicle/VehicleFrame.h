#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

class Vehicle;

// 0x4CFD50 - у игрока слоты траектории различаются (field_18 != field_1C; равенство = траектория потеряна)
int PlayerTrajectorySlotsDiffer(PlayerId playerId);

// 0x4CF760 - покадровая логика машины, не прикреплённой к камере: синхронизация флагов игрока, день/ночь,
// коллизия при близости к игроку, теневая матрица вдоль дороги, регистрация позиции в дереве блоков. Возврат всегда 1
int Vehicle_Run(Vehicle* veh, uint32* flags);
