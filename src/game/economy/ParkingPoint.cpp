#include "game/economy/ParkingPoint.h"

#include "game/ai/Player.h" // gPlayersPool

ParkingPoint::ParkingPoint()
    : mPlayer(gPlayersPool.end()) // end() = "на точке никого"
{
}
