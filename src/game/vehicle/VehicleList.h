#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

class Car_V;
class MovingBox;
class MovingItem;
class TheGame;
class Vehicle;

// 0x53F700 - поиск машины в глобальном списке: сама машина, если найдена, иначе nullptr.
// Служит валидацией возможно-протухшего указателя
Vehicle* FindVehicleInList(Vehicle* veh);

// 0x53F730 - машина по её задаче (подобъект MovingBox), если она ещё в списке
Vehicle* FindVehicleByTask(MovingBox* task);

// 0x53F760 - машина по предмету контакта: только бокс машины (тип 2 с mBoxKind == 2),
// иначе nullptr; без проверки по списку машин
Vehicle* VehicleFromContactItem(MovingItem* item);

// 0x5426F0 - класс техники по индексу записи: 0 CARS, 1 LORRIES, 2 TRACTORS,
// 3 SEMI-TRAILERS, 4 TRAILERS, 5 HELICOPTERS (индекс за пределами gTechDataCountCopy -> 0)
int32 TechClassOfRecord(int32 techId);

// 0x4CF3A0 - пост-регистрация машины: зовут все конечные ctor подтипов сразу за записью
// своих vptr. 0x4CF540 - зеркальная дерегистрация в dtor Truck/PassCar/Tractor
void VehiclePostConstructRegister(Vehicle* veh, Car_V* cv, PlayerId playerId);
void VehiclePreDestructUnregister(Vehicle* veh);

// 0x4D0950 - фабрика по классу техники: new конечного подтипа (Truck / PassCar / Tractor)
// поверх готового Car_V; ветвление по знаковому Car_V::mTechId, default - Truck
Vehicle* CreateVehicleByTechClass(TheGame* game, Car_V* cv, PlayerId playerId);

// --- Кластер близости к игроку (ближний режим = детальная коллизия) ---

// 0x4CEFC0 - гейт выхода из ближнего режима (1 = можно выйти). Дистанция до машины камеры
// > 300 - да; от TrafficSettings::LeaveDistance до 300 - только при |carData->mAiLateralOffset| <= 0.5
// и без бита 2 в mAiLaneFlags; ближе - нет
int IsVehicleNearPlayer(Vehicle* veh);
// 0x4CEF20 - гейт входа в ближний режим: дистанция до машины камеры < TrafficSettings::EnterDistance
int IsVehicleVeryNearPlayer(Vehicle* veh);
// 0x4CF0A0 - выход из ближнего режима: понизить детализацию коллизии, mInPose = поза
// с pos = мировой офсет-точкой, снять бит 1 у *flags (и записать флаги игроку)
uint32 VehicleLeaveNearMode(Vehicle* veh, PlayerId playerId, uint32* flags);
// 0x4CF1C0 - вход в ближний режим: придать машине скорость вдоль тангенса дороги
// (кламп 18), поднять детализацию коллизии, бит 1
int VehicleEnterNearMode(Vehicle* veh, PlayerId playerId, uint32* flags, int updatePlayerFlags);

// 0x6962EC - игрок ветки gPlayerRunGate
extern PlayerIdNode* gLocalPlayerId;
