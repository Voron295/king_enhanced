#pragma once
#include "core/common.h"
#include "game/road/WayModule.h"
#include "game/road/dRoom.h"

#include <vector>

// Реестры загрузчика дорожной сети: dRoom / WayModule и их get-or-create поверх
// глобальных векторов. Единственный вызыватель - Way::LoadAllFiles.

// Комната по индексу / число комнат: нужны room-проекции позиции.
dRoom* GetRoom(int index);
int RoomCount();

// То же для реестра модулей - нужно пассу нумерации InitIdsInNodes.
WayModule* GetWayModule(int index);
int WayModuleCount();

// Сброс обоих реестров перед загрузкой уровня.
void DeleteAllRooms();
void DeleteAllWayModules();

// 0x4055F0 - поиск комнаты по имени в gRooms (пустые/нулевые имена
// пропускаются), иначе новая комната в конец реестра. Возврат найденной/новой.
dRoom* GetOrCreateDRoom(const char* name);

// 0x405710 - то же для модулей (gWayModules).
WayModule* GetOrCreateWayModule(const char* name);
