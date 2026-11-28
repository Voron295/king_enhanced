#include "game/world/WorldLoad.h"

#include "core/GameHeap.h"
#include "core/LoadTimer.h"
#include "core/StringHelpers.h"
#include "game/ai/AiNameIndex.h"
#include "game/ai/AiSchemeLoad.h"
#include "game/ai/AiWorldStart.h"
#include "game/ai/EVehicle.h"
#include "game/ai/Player.h"
#include "game/ai/TrashBoxRecord.h"
#include "game/economy/Merchandise.h"
#include "game/economy/PeriodicJob.h"
#include "game/economy/Restable.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/road/Way.h"
#include "game/road/WayRegistry.h"
#include "game/scheme/SchemeError.h"

#include <filesystem>
#include <string.h>
#include <system_error>
#include <vector>

// 0x4359A0 - загрузка всех ресурсов каталога уровня

// Лог-файл сообщений Scheme на время загрузки (stdout)

// 0x401310 - приёмник сообщений ридера Scheme на время загрузки: всё, кроме кода 5,
// уходит в aims-лог
static void SchemeLoadTimeSink(int32 code, int32 severity, const char* text) {
    if (code == 5) {
        return;
    }
    PrintAimsLog(code, severity, kAiMainFile, kAiMainId, 130, text, gPoolFreeListsText, gPoolFreeListsText);
}

// 0x4031E0 - полный сброс AI-мира перед загрузкой уровня: таблица родов игрока,
// имя главного игрока по умолчанию и снос всех реестров
static void InitAiNames() {
    gAiSubsystemInitialized = 0;

    // Двенадцать слотов, индекс = код роли; заполняются только семь
    gPlayerTypeNames.assign(12, (const char*)nullptr);
    gPlayerTypeNames[kRoleHuman]   = "LIVE";
    gPlayerTypeNames[kRoleTrucker] = "AI";
    gPlayerTypeNames[kRolePolice]  = "POLICE";
    gPlayerTypeNames[kRoleMafia]   = "MAFIA";
    gPlayerTypeNames[kRoleTraffic] = "DUMB";
    gPlayerTypeNames[kRoleGhost]   = "GHOST";
    gPlayerTypeNames[kRoleDealer]  = "DEALER";

    // Имя главного игрока по умолчанию - вместе с NUL
    AssignCString(gNameStart, "DRIVER");

    // Реестр типов техники (evehicles.sch)
    for (EVehicle* vehicleType : gEVehicles) {
        if (vehicleType) {
            delete vehicleType;
        }
    }
    gEVehicles.clear();

    // Узлы сети и индекс их имён
    for (dNode* node : gNodes) {
        if (node) {
            delete node;
        }
    }
    gNodes.clear();
    gNodeNameIndex.clear();

    // Комнаты и модули вместе со своими индексами
    DeleteAllRooms();
    gRoomNameIndex.clear();
    DeleteAllWayModules();
    gModuleNameIndex.clear();

    // Дороги
    for (dRoad* road : gRoads) {
        if (road) {
            delete road;
        }
    }
    gRoads.clear();

    // Таблицы грузов (merchandise.sch) и прайса СТО (restable.sch)
    gMerchandises.clear();
    gRestable.clear();
}
// 0x435CF0
int ResetAiWorld() {
    InitGameArrays();
    InitAiNames();
    return 0;
}

// 0x4012C0
void DrawLoadingBarSkip3() {
    for (int32 i = 3; i != 0; --i) {
        DrawLoadingBar();
    }
}

// 0x403110 - сквозная нумерация сети: узлы, дороги, комнаты и модули получают свой индекс
// в соответствующем реестре; дальше по загрузке всё адресуется этими номерами
static void InitIdsInNodes() {
    for (uint32 i = 0; i < gNodes.size(); ++i) {
        gNodes[i]->mId = (int)i;
    }
    for (uint32 i = 0; i < gRoads.size(); ++i) {
        gRoads[i]->mId = (int)i;
    }
    for (int i = 0; i < RoomCount(); ++i) {
        GetRoom(i)->mId = i;
    }
    for (int i = 0; i < WayModuleCount(); ++i) {
        GetWayModule(i)->mId = i;
    }
}

// Полный путь каталога dir с завершающим '\'. Ошибка - пустой путь
static void BuildFullPath(std::vector<char>& path, const char* dir) {
    std::error_code error;
    const std::string full = std::filesystem::absolute(dir, error).string();
    path.assign(full.begin(), full.end());
    if (!path.empty() && path.back() != '\\') {
        path.push_back('\\');
    }
}

// 0x4359A0
int TheGame_LoadResourcesFromPath(const char* path, RacePlayerEventFn eventHandler, RacePlayerCallback callback) {
    const LoadTimer timer("TheGame_LoadResourcesFromPath");
    // Диагностика Scheme на время загрузки уходит в игровой stdout и в aims-лог
    gSchemeLogFile     = stdout;
    gSchemeMessageSink = SchemeLoadTimeSink;

    gRacePlayerCallback     = callback;
    gRacePlayerEventHandler = eventHandler;

    {
        std::vector<char> dirPath;
        BuildFullPath(dirPath, path);
        gWayDirPrefix = dirPath;
    }

    gPrevTickTime = GetAiGameTime();

    // Дорожная сеть и AI-идентификаторы
    InitAiNames();
    {
        const LoadTimer phase("Way_LoadAllFiles");
        Way_LoadAllFiles();
    }
    InitIdsInNodes();
    InitAiNameIndexes();
    dRoad_InitNames();

    // Пустая сеть - ассерт severity 100 с кодом 0, он завершает игру
    if (gNodes.empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 14311, "No nodes were defined", "", "");
    }
    if (gRoads.empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 14315, "No roads were defined", "", "");
    }

    {
        const LoadTimer phase("ResetAiRouteTables");
        ResetAiRouteTables();
    }
    {
        const LoadTimer phase("BuildRoomAdjacentRoads");
        BuildRoomAdjacentRoads();
    }

    // evehicles.sch (типы техники) и etrashboxes.sch (припаркованные машины, контейнеры,
    // дорожная техника); города грузит LoadAiWorldSchemeFile
    {
        const LoadTimer phase("LoadAiSchemeFiles");
        LoadAiSchemeFiles();
    }
    {
        const LoadTimer phase("LoadMerchandiseTable");
        LoadMerchandiseTable();
    }
    LoadRestable();
    {
        const LoadTimer phase("LoadEVehiclesFromScheme");
        LoadEVehiclesFromScheme();
    }
    {
        const LoadTimer phase("LoadTrashBoxesFromScheme");
        LoadTrashBoxesFromScheme();
    }

    // Пост-обработка реестра техники: список совместимых полуприцепов в индексы
    // и средняя удельная грузоподъёмность парка
    EVehicle_ResolveTrailerIds();
    EVehicle_ComputeAverageLoadPerVolume();

    return 0; // результат вызыватель игнорирует
}
