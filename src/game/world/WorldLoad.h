#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

// Загрузчик мира: прочитать всё содержимое каталога уровня - дорожную сеть, AI-имена
// и идентификаторы и scheme-загрузчики (LoadAiSchemeFiles, LoadRestable, LoadMerchandiseTable,
// LoadEVehiclesFromScheme, LoadTrashBoxesFromScheme)

// 0x4359A0 - собрать полный путь каталога, положить в gWayDirPrefix, запомнить два callback,
// засечь время и прогнать 13 загрузчиков. Возврат всегда 0
// 0x5105F0 - один тик полосы загрузки
void DrawLoadingBar();

// 0x4012C0 - тройной тик полосы загрузки уровня: его зовут и загрузчик .way, и спавн презентов
void DrawLoadingBarSkip3();

// 0x435CF0 - полный сброс AI-мира при выходе в меню: InitGameArrays, затем InitAiNames; возврат всегда 0
int ResetAiWorld();

// 0x68D10C - AI-подсистема готова. Снимают флаг InitAiNames (перед сбросом мира)
// и ResetAllGameArrays, взводит хвост xAiStartWorld
inline uint8 gAiSubsystemInitialized = 0;

// Два callback сессии, которые загрузчик запоминает для AI-подсистемы. Второй зовётся без проверки
// на null каждый раз, когда AI создаёт объект мира: хендл записи в реестре и флаг 1 ("создан")
typedef int (*RacePlayerCallback)(void* handle, int flag);
typedef int (*RacePlayerEventFn)(PlayerIdNode* player, int32 code, void* arg);

inline RacePlayerEventFn gRacePlayerEventHandler = nullptr; // 0x68D138
inline RacePlayerCallback gRacePlayerCallback    = nullptr; // 0x68D13C

int TheGame_LoadResourcesFromPath(const char* path, RacePlayerEventFn eventHandler, RacePlayerCallback callback);
