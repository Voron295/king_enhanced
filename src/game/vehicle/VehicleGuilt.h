#pragma once

#include "core/common.h"
#include "game/ai/PlayerId.h"
#include "game/ai/Present.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <stddef.h>

class MovingBox;
class Vehicle;

// 0x4CFFB0 - хвост тика машины игрока; зовут OnPhysics у Truck, PassCar и Tractor
void VehicleUpdateGuiltAndPosition(Vehicle* veh, uint32* flags);

// 0x4CFE50. Есть ли рядом с точкой свидетель-полицейский
int32 IsPoliceWitnessNear(float x, float y, float z);

// 0x4875D0 - перестроить маршрут игрока до узла nodeId и заново спроецировать
// игрока на маршрут
void RetracePlayerToNode(PlayerId player, int32 nodeId);
