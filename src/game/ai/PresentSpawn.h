#pragma once
#include "core/common.h"
#include "game/ai/Present.h"

// Наполнение мира презентами: пять фаз, по одной на квоту из game.cnf; каждая
// занимает свободный узел с нужным префиксом имени:
//   узел          квота                       флаг презента  из чего выбирает
//   pos_hidden    gSpawnCountFuel             kFuel          gTrashBoxes kFuel
//   pos_base      gSpawnCountSemitrailers     kSemitrailer   gEVehicles  kSemitrailer
//   pos_road      gSpawnCountMissions         kSemitrailer|  gEVehicles  kSemitrailer
//                                             kCargo         (+ заказ на доставку)
//   pos_hidden    gSpawnCountContainers       kCargo         gTrashBoxes kContainer
//   pos_parking   gSpawnCountParkings         kParked        gTrashBoxes kParked
// Стоянки gParkings наполняются отдельно.

// 0x41BFA0 - зарегистрировать презент в реестре и отдать его хендл.
PresentId RegisterPresent(Present* p);

// 0x41D5A0 - разложить недостающие презенты. minDistance - радиус
// "не ближе этого к главному игроку": 0.0 на загрузке уровня (тогда же
// крутится полоса загрузки), 700.0 у периодического подсева.
void SpawnVehiclesAtPosNodes(double minDistance);

// 0x41EFB0 - тело job'а "updatePresents" (период 7 с): подсев с радиусом 700.
void UpdatePresents();

// 0x41D260 - поставить дорожную технику на заданный узел (узлы ремонта
// "pos_work_dr_33"/"pos_work_dr_37" при старте мира, плюс места работ
// препятствий). Занятый узел -> "Internal error 08321" и выход.
void SpawnRoadworkAtNode(int32 nodeIndex);
