#include "game/vehicle/Truck.h"

#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/items/ItemNode.h"
#include "game/items/MovingBox.h"
#include "game/vehicle/CarShowOverlay.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleGuilt.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/vehicle/carv/Car_V.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

// 0x4D0EB0 - SetupMassData квалифицирован: виртуальный вызов здесь не нужен
Truck::Truck(TheGame* game, Car_V* cv, PlayerId playerId)
    : Vehicle(game, cv, playerId, 0) {
    VehiclePostConstructRegister(this, cv, playerId);
    Vehicle::SetupMassData();
}

// 0x4D1050
Truck::~Truck() {
    VehiclePreDestructUnregister(this);
}

// 0x4D10C0 - Vehicle::OnPhysics квалифицирован: неквалифицированный вызов ушёл бы через vtable
// обратно сюда - бесконечная рекурсия
void Truck::OnPhysics() {
    // Сперва 0, затем (если машина за игроком) его флаги
    uint32 flags = 0;
    if (mPlayerId != gPlayersPool.end()) {
        flags = GetPlayerFlags(mPlayerId);
    }
    if (Vehicle_Run(this, &flags) == 0) {
        Suspend();
        return;
    }
    RunTrace("_Vehicle::run lorry\n");
    Vehicle::OnPhysics();
    RunTrace("_Vehicle::run end\n");
    VehicleUpdateGuiltAndPosition(this, &flags);
}
// 0x4D0F70 - общее тело Truck/PassCar/Tractor
void Truck::AttachToContainer(void* a1, const char* moduleName) {
    if (gMenuControls->GetMultiplayerMode() != 0 && gMenuHost->GetRaceType() == MenuHost::kRaceTBall) {
        ItemNode::AttachToContainer(a1, moduleName);
        return;
    }

    PlayerData playerData;
    GetPlayerData(mPlayerId, &playerData);

    if (gMenuControls->GetRecordPlayState() > kRecordOn || playerData.mRole == kRoleHuman) {
        ItemNode::AttachToContainer(a1, moduleName);
        return;
    }

    static_cast<BlockBase*>(a1)->PushBlock(static_cast<BlockAnmObj*>(this));
}
// 0x4D11C0 - общее тело Truck/PassCar/Tractor
bool Truck::HasDebugOverlay() const {
    return Vehicle::HasDebugOverlay() || IsCarShowEnabled();
}

void Truck::DrawDebugMarkers(Renderer* renderer) {
    DrawCarShowOverlay(this, renderer);
    Vehicle::DrawDebugMarkers(renderer);
}
