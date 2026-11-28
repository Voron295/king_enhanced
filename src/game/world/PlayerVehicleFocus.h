#pragma once
#include "math/Vector3.h"

class Vehicle;

// Машина, за которой следит камера (в повторе - просматриваемая), если она ещё в
// списке машин; иначе nullptr
Vehicle* FocusedPlayerVehicle();

// Центр габарита кузова в мире, на середине высоты
Vector3 VehicleBoxCenter(Vehicle* vehicle);
