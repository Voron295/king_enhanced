#include "game/ai/AiWorldStart.h"

#include "core/GameHeap.h" // gPoolFreeLists
#include "core/LoadTimer.h"
#include "core/Log.h"
#include "core/StringCompare.h"
#include "core/StringHelpers.h"
#include "core/rsort.h"
#include "game/achievements/Achievements.h"
#include "game/ai/AiMult.h"
#include "game/ai/AiNameIndex.h"
#include "game/ai/AiPick.h"
#include "game/ai/AiSchemeLoad.h"      // gVrIdentityRegistry (реестр "личностей")
#include "game/ai/AiWorldSchemeLoad.h" // LoadAiWorldSchemeFiles
#include "game/ai/EVehicle.h"          // реестр типов техники gEVehicles
#include "game/ai/Player.h"
#include "game/ai/PlayerSwap.h"
#include "game/ai/PresentLife.h"
#include "game/ai/PresentSpawn.h"
#include "game/blocks/BlockRef.h"    // SetActiveList
#include "game/config/GameCnfLoad.h" // LoadGameCnf
#include "game/world/GameModule.h"   // FindBlockByName

#include <vector>
// мир и экономика
#include "game/ai/AiWorldStart.h"
#include "game/ai/RacePlayerEvents.h" // RaceFinishReport::kFlag*
#include "game/core/Ran3.h"
#include "game/core/TheGame.h"        // GameBase::mTimePassed
#include "game/economy/AiCompany.h"   // updateCompanies
#include "game/economy/AiTown.h"
#include "game/economy/Ambush.h"      // markAmbushes / updateAmbushes
#include "game/economy/LoadOrder.h"
#include "game/economy/Merchandise.h"
#include "game/economy/Obstacle.h" // obstaclesTask
#include "game/economy/ObstaclesJob.h"
#include "game/economy/Parking.h"
#include "game/economy/People.h"  // gPeopleGroups
#include "game/economy/PeriodicJob.h"
#include "game/economy/Service.h" // recoverServices
#include "game/economy/VehicleOrders.h"
#include "game/road/NodeEvent.h"
#include "game/road/Road.h"           // ChangeLanes
#include "game/road/RoadGlobals.h"    // gNodes
#include "game/road/RouteTrace.h"
#include "game/road/WayRegistry.h"    // GetWayModule
#include "game/scheme/SchemeSymbol.h" // NameEquals
#include "game/tasks/TaskMess.h"
#include "game/vehicle/TrafficSettings.h"
#include "game/vehicle/VehicleGlobals.h" // gTechData
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/weather/WeatherGlobals.h" // gTaskWeather - условия групп людей
#include "game/world/WorldLoad.h"        // DrawLoadingBarSkip3
#include "net/InetDataRead.h"            // LoadGameStateFromStorage
#include "ui/hud/Map.h"
#include "ui/menu/MenuControls.h"        // gMenuControls
#include "ui/menu/ingame/InGameMenu.h"   // ShowSomeMessageToPlayer
// ui

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>

// 0x66C6E8 - задержка первого предложения гонки: старт мира разыгрывает её
// (ran3 % 600 + 600 с) и закладывает в gRaceEndTime псевдо-прошлое
// now + delay - 300.
static double gRaceOfferDelay = 6e+02;

static uint8 gByte66C68C = 1;

// Глобалы, которые трогает только сброс мира; назначение не установлено.

// 0x68D160 - суммарное число парковочных точек мира. Пишется, но не читается.
static int32 gParkingPointTotal = 0;
static int32 gDword68D154       = 0;

// 0x483E10 - сделать v активным подсписком блока-переключателя (диапазон
// [0, GetSubBlocksCount())). Все отказы молчаливые.
void UpdateSwitch(const char* moduleName, const char* switchName, int32 v) {
    static const char* const kName =
        "updateSwitch(char const * moduleName, char const * switchName, int v)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (moduleName && switchName && strlen(moduleName) && strlen(switchName)) {
        GameModule* module = gTheGame->FindGameModule(moduleName);
        if (module) {
            BlockBase* block = module->FindBlockByName(switchName);
            if (block) {
                BlockRef::SetActiveList(block, v);
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4843E0 - день: 8 < часы < 21
static bool IsDayTime() {
    if (!gTaskWeather) {
        return false;
    }
    return gTaskWeather->mDayTime > 8.0 && !(gTaskWeather->mDayTime >= 21.0);
}

// 0x4843B0 - хорошая погода: облачность < 0.2. gTaskWeather не проверяется
static bool IsGoodWeather() {
    // NaN - тоже "хорошая"
    return !(gTaskWeather->GetCloudiness(0.0) >= 0.2);
}

// 0x42ADF0 - применить ключи-триггеры препятствий, групп людей и засад
// загруженного модуля; группам людей перед этим разыгрывается видимость по
// условию и шансу (gAiRan3). Для "dr" - шлагбаум старта по этапу гонки.
void onModuleLoadX(const char* moduleName) {
    static const char* const kName = "onModuleLoadX(char const * moduleName)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    auto isInModule = [moduleName](int32 moduleId) {
        if (moduleId == -1) {
            return false;
        }
        const std::vector<char>& name = GetWayModule(moduleId)->mName;
        return !name.empty() && strcmp(name.data(), moduleName) == 0;
    };
    // Появление при ordered chance * 1e6 > жребий
    auto rollChance = [](const PeopleGroup* group) {
        const double draw = static_cast<double>(gAiRan3.Next() % 1000000u);
        return group->mChance * 1000000.0 > draw;
    };

    for (Obstacle* obstacle : gObstacles) {
        if (isInModule(obstacle->mModuleId)) {
            AiSvldApplyModuleTrigger(obstacle->mModuleId, obstacle->mTriggerKey, obstacle->mActive != 0);
        }
    }

    for (PeopleGroup* group : gPeopleGroups) {
        if (!isInModule(group->mModuleId)) {
            continue;
        }
        switch (group->mCondition) {
            case PeopleGroup::kUnconditional:
                group->mActive = rollChance(group) ? 1 : 0;
                break;
            case PeopleGroup::kDayOnly:
                group->mActive = IsDayTime() && rollChance(group) ? 1 : 0;
                break;
            case PeopleGroup::kGoodWeather:
                group->mActive = IsGoodWeather() && rollChance(group) ? 1 : 0;
                break;
            case PeopleGroup::kDayGoodWeather:
                group->mActive = IsDayTime() && IsGoodWeather() && rollChance(group) ? 1 : 0;
                break;
            default:
                break;
        }
        // Модули стартовой точки грузятся раньше задачи погоды: группы с условием дня в них не появляются
        if (!gTaskWeather && group->mCondition != PeopleGroup::kUnconditional) {
            DebugLogOnce("people: group %s of module %s is off - no weather task at module load", group->mKeyCopy.data(), moduleName);
        }
        AiSvldApplyModuleTrigger(group->mModuleId, group->mKeyCopy, group->mActive != 0);
    }

    for (AI_Ambush* ambush : gAmbushes) {
        if (isInModule(ambush->mModuleId)) {
            AiSvldApplyModuleTrigger(ambush->mModuleId, ambush->mTriggerKey, ambush->mActive != 0);
        }
    }

    if (CompareNoCase(moduleName, "dr") == 0) {
        UpdateSwitch(moduleName, "StartKey", gRaceStage != 1 ? 1 : 0);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
static void GoHireIt(PlayerId player);

// Фатальные ассерты с парой Ai_play.cpp (severity 100 завершает игру).
static void AimsPlayInvalidPlayerId(int line) {
    std::sprintf(gAimsPlayerIdScratch, "()");
    PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid id", "PlayerId", gAimsPlayerIdScratch);
}

static void AimsPlayInvalidPositionId(int line, const PositionId& pos) {
    std::sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
    PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid id", "PositionId", gAimsPositionIdScratch);
}

// mRoadId вне диапазона проверку пропускает.
static void AimsPlayCheckPositionRanges(const PositionId& pos, int line) {
    if (pos.mRoadId < 0 || static_cast<uint32>(pos.mRoadId) >= gRoads.size()) {
        return;
    }
    dRoad* const road = gRoads[static_cast<size_t>(pos.mRoadId)];
    if (pos.mSegmentId < road->SegmentCount() && pos.mVectorId < road->mSegments[pos.mSegmentId]->VectorCount()) {
        return;
    }
    PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
}

// 0x4789F0 - сбросить маршрут, цели и VR-модуль записи и поставить её на pos.
void ResetPlayerRouteAndVr(PlayerId player, PositionId pos) {
    if (IsPlayerIdInvalid(player)) {
        AimsPlayInvalidPlayerId(2022);
    }
    PositionId check = pos;
    if (!check.IsValid()) {
        AimsPlayInvalidPositionId(2023, pos);
    }
    AimsPlayCheckPositionRanges(pos, 2023);

    AI_Player& ai = *player;
    if (ai.mVrId != -1 && AiVrSlotSpawned(ai.mVrId)) {
        UnloadVrModule(ai.mVrId);
    }
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;
    ai.mDests.clear();
    ai.UpdatePosition(&pos);
}

// 0x45E300 - случайная свободная наёмная запись диапазона либо last. Модуль
// размера беззнаковый: от этого зависит последовательность ran3.
static PlayerId PickRandomHireableDriver(PlayerId first, PlayerId last) {
    std::vector<PlayerId> candidates;
    for (PlayerId it = first; it != last; ++it) {
        const int32 vrId = it->mVrId;
        if (vrId != -1 && AiVrSlotSpawned(vrId)) {
            continue;
        }
        const AI_Player& ai = *it;
        if ((ai.mFlags & AI_Player::kFlagVrDriven) != 0) {
            continue;
        }
        if (ai.mRole != kRoleTrucker) {
            continue;
        }
        if (ai.mActivity == AI_Player::kActivityOnSale || ai.mActivity == AI_Player::kActivityForHire) {
            continue;
        }
        if (ai.mIsCompetitor) {
            continue;
        }
        if (!IsUnemployedDriverRec(ai)) {
            continue;
        }
        candidates.push_back(it);
    }
    if (candidates.empty()) {
        return last;
    }
    return candidates[gAiRan3.Next() % static_cast<uint32>(candidates.size())];
}

// 0x423D20 - нанять на старте до gCarsForHireCount водителей, не более 100
// попыток. Запись ставится в координаты своего текущего узла. Счётчик
// gRentedVehicleCount увеличивает сам GoHireIt, поэтому цикл читает его заново.
static void HireInitialDrivers() {
    if (gGameMode != kGameModeCareer) {
        return;
    }
    for (int32 attempt = 0; attempt < 100; ++attempt) {
        if (gRentedVehicleCount >= gCarsForHireCount) {
            break;
        }
        const PlayerId hired =
            PickRandomHireableDriver(gPlayersPool.begin(), gPlayersPool.end());
        if (hired == gPlayersPool.end()) {
            break;
        }
        ResetPlayerRouteAndVr(hired, hired->mPosition);
        GoHireIt(hired);

        const NodeId nodeId = GetPlayerCurrentNodeById(hired);
        SetPlayerPosition(hired, &gNodes[nodeId]->mPos, 0);

        DrawLoadingBarSkip3();
    }
}
// 0x483DC0 - игровое время сессии через gMenuControls -> TheGame ->
// GameBase::mTimePassed; без TheGame - 0.0. Через GetGameTickCount нельзя: тот
// читает другой глобал, и в главном меню пути расходятся.
double FetchGameTimeFromTheGame() {
    if (!gMenuControls) {
        return 0.0;
    }
    TheGame* game = gMenuControls->GetTheGame();
    if (!game) {
        return 0.0;
    }
    return game->mTimePassed;
}
// 0x436780 - не нашёлся узел -> предупреждение (severity 200). Восьмой
// аргумент лога - массив freelist'ов пула: пустой строкой он читается, лишь
// пока бакет 0 пуст.
NodeId SearchForNodeId(const char* name) {
    NodeId id = LookupNodeIdByName(name);
    if (id == -1) {
        PrintAimsLog(3, 200, kAiMainFile, kAiMainId, 14678, "Node not found: ", name, gPoolFreeListsText);
    }
    return id;
}

// 0x4367E0
int32 FindModuleIdByName(const char* name) {
    int32 id;
    LookupModuleIdByName(&id, name);
    if (id == -1) {
        PrintAimsLog(3, 200, kAiMainFile, kAiMainId, 14688, "Module not found: ", name, gPoolFreeListsText);
    }
    return id;
}

// Регистрация одного обычного job'а.
static PeriodicJob* AddJob(void (*fn)(), double period, const char* name) {
    PeriodicJob* job = new PeriodicJob(fn, period, name);
    gJobScheduler.Add(job);
    return job;
}

// Посев мирового ran3. Предзануление mTable[0] мёртвое: первый шаг цикла
// кладёт туда 1.
static void SeedWorldRan3(int32 seed) {
    gWorldRan3.mTable[0] = 0;
    gWorldRan3.SeedCommon(seed);
}

// 0x403940 - сброс всего AI-мира. При старте мира бежит дважды подряд
// (InitGameArrays, затем xAiStartWorld), второй проход безвреден: реестры мира
// ещё пусты, а у gVrIdentityRegistry сбрасываются только рантайм-счётчики.
static void ResetAllGameArrays() {
    // 1. Посев рантаймового ГСЧ фиксированным seed'ом 161803398
    // Таблица предварительно зануляется целиком, поэтому слот 34, которого цикл
    // не касается, у AI-ГСЧ всегда ноль.
    gAiSubsystemInitialized = 0;
    std::memset(gAiRan3.mTable, 0, sizeof(gAiRan3.mTable));
    gAiRan3.SeedCommon(0x9A4EC86);

    // 2. Константы сессии
    gStartMoney    = 40000.0;
    gDifficulty    = 1.0;
    gLiveJeepStart = 0;

    // 3. Лимиты числа записей по роду игрока
    gAiTypeCounts.assign(12, 0);
    gAiTypeCounts[kRoleHuman]   = 1;   // live
    gAiTypeCounts[kRoleTrucker] = 8;   // aitruck
    gAiTypeCounts[kRolePolice]  = 3;   // police
    gAiTypeCounts[kRoleMafia]   = 3;   // mafia
    gAiTypeCounts[kRoleTraffic] = 0;   // dumb
    gAiTypeCounts[kRoleGhost]   = 50;  // ghost
    gAiTypeCounts[kRoleDealer]  = 150; // dealer

    // 4. Скриптовые дескрипторы тех же родов
    const SchemePairPtr kEmptyValue;
    gAiTypeDescriptors.assign(12, kEmptyValue);

    // 5. Скаляры сессии и витрины дилеров
    gGameMode        = kGameModeCareer;
    gNodeNameCounter = 0;
    gByte66C68C      = 1;
    for (int32 kind = 0; kind < 3; ++kind) {
        gDealerStocks[kind].mKind   = kind;
        gDealerStocks[kind].mOnSale = 0;
        gDealerStocks[kind].mLimit  = 0;
        gDealerStocks[kind].mTotal  = 0;
    }
    gRentedVehicleCount = 0;
    gDword68D180        = 3;

    // 6. Два вектора хендлов игроков
    gCompetitionPlayers.clear();
    gCompetitionArrivals = 0;
    gRacePlayers.clear();
    gRaceCountdownStart = DBL_MAX;

    // 7. Снос шести реестров мира
    auto deleteAllAndClear = [](auto& registry) {
        for (auto* item : registry) {
            delete item;
        }
        registry.clear();
    };
    deleteAllAndClear(gTowns);
    deleteAllAndClear(gParkings);
    deleteAllAndClear(gServices);
    deleteAllAndClear(gObstacles);
    deleteAllAndClear(gPeopleGroups);
    deleteAllAndClear(gAmbushes);

    // 8. Пул записей игроков и реестр презентов
    PlayersPool_DeallocAll();
    // Сами объекты Present не удаляются и утекают.
    while (!gPresents.empty()) {
        DestroyPresentSilently(gPresents.begin());
    }
    gPresents.clear();

    // 9. Квоты наполнения мира и счётчики живых презентов
    gSpawnCountSemitrailers   = 5;
    gSpawnCountContainers     = 5;
    gSpawnCountMissions       = 5;
    gSpawnCountParkings       = 5;
    gPresentCountFuel         = 0;
    gSpawnCountFuel           = 2;
    gPresentCountSemitrailers = 0;
    gPresentCountContainers   = 0;
    gPresentCountMissions     = 0;
    gPresentCountParked       = 0;

    // 10. Счётчики и курсоры спавна по роду
    gSpawnCounts.assign(12, 0);
    gSpawnCursors.assign(12, 0);

    // 11. Сетевой режим и флаги занятости слотов личностей
    gMpRestoreFromSave    = 1;
    gIsMultiplayerRunning = 0;
    gDword68D1AC          = 0;
    gCompanyLogoSlots.assign(8, 0);

    // 12. Финальные скаляры и счётчики занятости личностей
    gDouble68D1B0         = 0.0;
    gMaxAiCompanies       = 7;
    gRaceState            = kRaceStateFinished;
    gRaceCountdownSeconds = 300.0;
    gStreamDistanceGate   = 0.0;
    gGhostsEnabled        = 0;
    gByte66C60A           = 1;
    gDword68D154          = 0;
    gTrafficJam           = 0;
    gMarketLeaderBar      = 0.51;
    for (VrIdentityEntry& e : gVrIdentityRegistry) {
        e.mRefCountMain    = 0; // +0x1C
        e.mRefCountService = 0; // +0x20
    }
}

// Инициализаторы мира: публикуют содержимое мира на дорожной сети - узел
// получает биты "тут город/парковка" и пару id для поиска записи.

// 0x436700
const char* GetNodeName(int32 nodeId) {
    dNode* node = gNodes[static_cast<size_t>(nodeId)];
    return node->mName.empty() ? nullptr : node->mName.data();
}

// Компараторы трёх сортировок.
static bool TownIdLess(const AI_Town* a, const AI_Town* b) {
    return a->mTownId < b->mTownId;
}
static bool ParkingIdLess(const ParkingData* a, const ParkingData* b) {
    return a->mId < b->mId;
}
static bool ServiceKindLess(const ServiceNode* a, const ServiceNode* b) {
    return a->mKind < b->mKind;
}

// 0x414570. Именно rsort: порядок равных наблюдаем - индекс в gParkings лежит в
// сохранении.
static void SortTownsAndParkings() {
    rsort(gTowns.data(), gTowns.data() + gTowns.size(), TownIdLess);
    rsort(gParkings.data(), gParkings.data() + gParkings.size(), ParkingIdLess);
    rsort(gServices.data(), gServices.data() + gServices.size(), ServiceKindLess);
}

// 0x487930 - длина маршрута между узлами: прогон в режиме mode и в режиме 1
// (без штрафа за запреты); второй берётся, если он в 10 раз короче.
static void RouteLengthBetweenNodes(int32 mode, int32 fromNodeId, int32 toNodeId, double* out) {
    double unrestricted;
    RouteCostBetweenNodes(mode, fromNodeId, toNodeId, out);
    RouteCostBetweenNodes(kRouteModeUnrestricted, fromNodeId, toNodeId, &unrestricted);
    // NaN перезаписывает
    if (!(unrestricted * 10.0 >= *out)) {
        *out = unrestricted;
    }
}

// 0x4878A0 - то же для позиций.
void RouteLengthBetweenPositions(int32 mode, PositionId from, PositionId to, double* out) {
    double unrestricted;
    RouteCostBetweenPositions(mode, from, to, out);
    RouteCostBetweenPositions(kRouteModeUnrestricted, from, to, &unrestricted);
    // NaN перезаписывает
    if (!(unrestricted * 10.0 >= *out)) {
        *out = unrestricted;
    }
}

// Позиция города и четыре поиска ближайшего. Ассерт "No coordinates defined
// for town" завершает игру. Лучший обновляется только при строгом ordered
// best > dist: NaN уходит в пропуск.

// 0x405040 - мировые координаты опорного узла города.
static dVector3 GetTownPosition(AI_Town* town) {
    const int32 nodeId = town->GetRouteNodeId();
    if (nodeId == -1) {
        // Пустое имя подставляется как NULL.
        const char* name = town->mName.empty() ? nullptr : town->mName.data();
        // Восьмой аргумент - массив freelist'ов пула, а не литерал "".
        AimsFatal(0, 1, kAiMainFile, kAiMainId, 932, "No coordinates defined for town", name, gPoolFreeListsText);
    }
    return GetCoordinatesByPosIdD(PositionId(nodeId));
}

// 0x4050D0 - ближайший город без фильтров; реестр пуст -> TownId(-1).
TownId FindNearestTown(const dVector3* pos) {
    int32 best      = -1;
    double bestDist = DBL_MAX;

    for (size_t i = 0; i < gTowns.size(); ++i) {
        dVector3 townPos  = GetTownPosition(gTowns[i]);
        const double dist = Distance(*pos, townPos);
        if (bestDist > dist) {
            bestDist = dist;
            best     = static_cast<int32>(i);
        }
    }

    return TownId(best);
}

// 0x405180 - то же без городов с kFlagGasStation; если флаг у всех - -1.
TownId FindNearestTownFiltered(const dVector3* pos) {
    int32 best      = -1;
    double bestDist = DBL_MAX;

    for (size_t i = 0; i < gTowns.size(); ++i) {
        if ((gTowns[i]->mFlags & AI_Town::kFlagGasStation) != 0) {
            continue;
        }
        dVector3 townPos  = GetTownPosition(gTowns[i]);
        const double dist = Distance(*pos, townPos);
        if (bestDist > dist) {
            bestDist = dist;
            best     = static_cast<int32>(i);
        }
    }

    return TownId(best);
}

// 0x405240 - то же без городов с kFlagSellsFuel или kFlagGasStation.
TownId FindNearestTownForOrder(const dVector3* pos) {
    int32 best      = -1;
    double bestDist = DBL_MAX;

    for (size_t i = 0; i < gTowns.size(); ++i) {
        if ((gTowns[i]->mFlags & (AI_Town::kFlagSellsFuel | AI_Town::kFlagGasStation)) != 0) {
            continue;
        }
        dVector3 townPos  = GetTownPosition(gTowns[i]);
        const double dist = Distance(*pos, townPos);
        if (bestDist > dist) {
            bestDist = dist;
            best     = static_cast<int32>(i);
        }
    }

    return TownId(best);
}

// 0x405300 - ближайший к городу townIndex другой город (без фильтров). Города
// townIndex нет в реестре - TownId(-1).
TownId FindNearestOtherTown(int32 townIndex) {
    AI_Town* const refTown = FindTownByIndex(townIndex);
    if (!refTown) {
        return TownId(-1);
    }
    dVector3 refPos = GetTownPosition(refTown);

    int32 best      = -1;
    double bestDist = DBL_MAX;

    for (size_t i = 0; i < gTowns.size(); ++i) {
        if (townIndex == static_cast<int32>(i)) {
            continue;
        }
        dVector3 townPos  = GetTownPosition(gTowns[i]);
        const double dist = Distance(refPos, townPos);
        if (bestDist > dist) {
            bestDist = dist;
            best     = static_cast<int32>(i);
        }
    }

    return TownId(best);
}

// 0x414820 - матрица расстояний "город -> город" (N^2 трассировок, тик полосы
// загрузки на каждой). Индекс в кэше - позиция города в gTowns, поэтому фаза
// идёт строго после SortTownsAndParkings.
static void BuildTownRouteDistanceCache() {
    for (AI_Town* from : gTowns) {
        for (AI_Town* to : gTowns) {
            const int32 fromNode = from->GetRouteNodeId();
            const int32 toNode   = to->GetRouteNodeId();
            double dist          = 0.0;
            // Город сам с собой и любой невалидный конец дают 0.0 БЕЗ трассировки
            // (и без тика полосы загрузки).
            if (fromNode != toNode && fromNode != -1 && toNode != -1) {
                RouteLengthBetweenNodes(0, fromNode, toNode, &dist);
                DrawLoadingBarSkip3();
            }
            from->mRouteDistanceCache.push_back(dist);
        }
    }
}

// 0x4341F0 - разложить точки всех городов по узлам дорожной сети: узел
// запоминает позицию города в gTowns, порядковый номер точки внутри города и
// id города, плюс получает dNode::kFlagTownLoad либо kFlagTownUnload.
// Точки с флагом kDummy не получают ни того, ни другого бита.
static void PublishTownNodes() {
    for (size_t townIndex = 0; townIndex < gTowns.size(); ++townIndex) {
        const AI_Town* town = gTowns[townIndex];
        const int32 townId  = town->mTownId;
        for (size_t pointIndex = 0; pointIndex < town->mNodes.size(); ++pointIndex) {
            const TownNode& tn = town->mNodes[pointIndex];
            if (tn.mNodeId == -1) {
                continue;
            }
            dNode* node      = gNodes[static_cast<size_t>(tn.mNodeId)];
            node->mTownIndex = static_cast<int32>(townIndex);
            if ((tn.mFlags & TownNode::kUnload) != 0) {
                node->mFlags |= dNode::kFlagTownUnload;
            } else if ((tn.mFlags & TownNode::kDummy) == 0) {
                node->mFlags |= dNode::kFlagTownLoad;
            }
            node->mDataInternalId = static_cast<int32>(pointIndex);
            node->mDataId         = townId;
        }
    }
}

// 0x427BF0 - стартовый шлагбаум "dr" включается при этапе, отличном от 1.
void SetStartKeySwitch(int32 stage) {
    gRaceStage = stage;
    UpdateSwitch("dr", "StartKey", stage != 1 ? 1 : 0);
}

// 0x409710 - сверить спрос на машины с ёмкостью мира: суммарное число
// парковочных точек против четырёх квот game.cnf. Не сходится - ассерт
// severity 1 (завершает игру).
static void CheckParkingCapacity() {
    int32 points       = 0;
    gParkingPointTotal = 0;
    for (ParkingData* parking : gParkings) {
        points += static_cast<int32>(parking->mPoints.size());
        gParkingPointTotal = points;
    }

    const int32 demand = gCarsForHireCount + gDealerStocks[kDealerStockStolen].mLimit + gDealerStocks[kDealerStockUsed].mLimit + gDealerStocks[kDealerStockNew].mLimit;
    if (demand > points) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 2058, "Too many cars for sale and for hire", "", "");
    }
}

// 0x430850 - разрешить ссылки, оставленные разборщиками конфигов по имени:
//  (1) опорный узел города - mNodeId последней его точки с флагом kUnload;
//  (2) имена соседних засад -> указатели. Не нашлась - фатальный ассерт.
static void ResolveTownAndAmbushLinks() {
    for (AI_Town* town : gTowns) {
        for (TownNode& tn : town->mNodes) {
            if ((tn.mFlags & TownNode::kUnload) != 0) {
                town->mUnloadNodeId = tn.mNodeId;
            }
        }
    }

    for (AI_Ambush* ambush : gAmbushes) {
        for (const std::vector<char>& wanted : ambush->mNeighborNames) {
            const char* const name = wanted.data();

            // Поиск по реестру: пустой ключ до strcmp не доходит.
            AI_Ambush* found = nullptr;
            for (AI_Ambush* candidate : gAmbushes) {
                const std::vector<char>& key = candidate->mKeyText;
                if (!key.empty() && std::strcmp(key.data(), name) == 0) {
                    found = candidate;
                    break;
                }
            }
            if (!found) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 12598, "No such ambush ", name, "");
            } else {
                ambush->mNeighbors.push_back(found);
            }
        }
    }
}

// 0x42FCF0 - четыре очереди спавна техники gSpawnQueues; элемент - позиция
// записи в gEVehicles.

// Тасование Кнута от ВТОРОГО элемента: j-й меняется со случайным из [0, j].
// На пустой и одноэлементной очереди генератор не тянется.
static void ShuffleSpawnQueue(std::vector<int32>& queue) {
    for (size_t j = 1; j < queue.size(); ++j) {
        const uint32 r  = gAiRan3.Next() % static_cast<uint32>(j + 1);
        const int32 tmp = queue[j];
        queue[j]        = queue[r];
        queue[r]        = tmp;
    }
}

// Роль, по которой запись попадает в фоновые очереди.
static bool IsBackgroundRole(const EVehicle* rec) {
    return NodeListContains(rec, EVehicle::kRoleDumb) || NodeListContains(rec, EVehicle::kRoleTrucker);
}

static void BuildSpawnQueues() {
    std::vector<int32>& queueTrucker = gSpawnQueues[EVehicle::kRoleTrucker];
    std::vector<int32>& queueDumb    = gSpawnQueues[EVehicle::kRoleDumb];
    std::vector<int32>& queueGhost   = gSpawnQueues[EVehicle::kRoleGhost]; // 8
    std::vector<int32>& queueDealer  = gSpawnQueues[EVehicle::kRoleDealer];

    // erase(begin,end) - ёмкость сохраняется.
    queueTrucker.clear();
    queueDumb.clear();
    queueGhost.clear();
    queueDealer.clear();

    // Очередь гостов: четыре прохода по реестру. Легковушка кладётся трижды за
    // проход - вес 3:1 в её пользу.
    for (int32 pass = 0; pass < 4; ++pass) {
        for (uint32 i = 0; i < gEVehicles.size(); ++i) {
            EVehicle* rec = gEVehicles[i];
            if (NodeListContains(rec, EVehicle::kRoleDumb) || NodeListContains(rec, EVehicle::kRoleGhost) || NodeListContains(rec, EVehicle::kRoleTrucker)) {
                queueGhost.push_back(static_cast<int32>(i));
                if (gEVehicles[i]->mKind == EVehicle::kCar) {
                    queueGhost.push_back(static_cast<int32>(i));
                    queueGhost.push_back(static_cast<int32>(i));
                }
            }
        }
    }
    ShuffleSpawnQueue(queueGhost);

    // Очередь дальнобойщиков: сперва чётные позиции, потом нечётные (в гонках и
    // trial - только тягачи).
    for (uint32 i = 0; i < gEVehicles.size(); i += 2) {
        EVehicle* rec = gEVehicles[i];
        if ((!gGameMode || rec->mKind == EVehicle::kTractor) && NodeListContains(rec, EVehicle::kRoleTrucker)) {
            queueTrucker.push_back(static_cast<int32>(i));
        }
    }
    for (uint32 i = 1; i < gEVehicles.size(); i += 2) {
        EVehicle* rec = gEVehicles[i];
        if ((!gGameMode || rec->mKind == EVehicle::kTractor) && NodeListContains(rec, EVehicle::kRoleTrucker)) {
            queueTrucker.push_back(static_cast<int32>(i));
        }
    }

    // Временные списки под очередь фонового трафика: cars - легковушки (все
    // позиции), rest - остальные (сперва нечётные, потом чётные).
    std::vector<int32> rest;
    std::vector<int32> cars;
    for (uint32 i = 0; i < gEVehicles.size(); ++i) {
        EVehicle* rec = gEVehicles[i];
        if (IsBackgroundRole(rec) && gEVehicles[i]->mKind == EVehicle::kCar) {
            cars.push_back(static_cast<int32>(i));
        }
    }
    for (uint32 i = 1; i < gEVehicles.size(); i += 2) {
        EVehicle* rec = gEVehicles[i];
        if (IsBackgroundRole(rec) && gEVehicles[i]->mKind != EVehicle::kCar) {
            rest.push_back(static_cast<int32>(i));
        }
    }
    for (uint32 i = 0; i < gEVehicles.size(); i += 2) {
        EVehicle* rec = gEVehicles[i];
        if (IsBackgroundRole(rec) && gEVehicles[i]->mKind != EVehicle::kCar) {
            rest.push_back(static_cast<int32>(i));
        }
    }

    // Смешать их в очередь фонового трафика по сложности (n_rest * n_cars
    // элементов). NaN уходит в ветку rest.
    const double ratio = gDifficulty * 0.9523809523809523;
    double takenRest   = 0.0;
    double takenCars   = 0.0;
    uint32 cursorRest  = 0;
    uint32 cursorCars  = 0;
    for (uint32 i = 0; i < cars.size() * rest.size(); ++i) {
        if (takenRest * ratio > takenCars) {
            queueDumb.push_back(cars[cursorCars % cars.size()]);
            ++cursorCars;
            takenCars = takenCars + 1.0;
        } else {
            queueDumb.push_back(rest[cursorRest % rest.size()]);
            ++cursorRest;
            takenRest = takenRest + 1.0;
        }
    }

    // Очередь дилеров - копия предыдущей, перемешанная
    queueDealer = queueDumb;
    ShuffleSpawnQueue(queueDealer);
}

// 0x423CE0
void SpawnInitialPlayers() {
    if (gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
        createPlayersRaces();
    } else {
        createPlayersRegular();
    }
}

// 0x423D00 - долить витрины дилеров только в карьере.
static void RefillDealerStocksAtStart() {
    if (gGameMode == kGameModeCareer) {
        refillDealerStocks(0.0);
    }
}

// 0x423E50 - завершение наполнения мира: создать записи игроков, долить
// дилеров, нанять водителей и проверить позицию каждой записи (все проверки
// фатальные). gMpSyncEnabled снят на всё время наполнения.
static void FinishWorldPopulation() {
    SpawnInitialPlayers();
    gMpSyncEnabled = 0;
    gByte66C68C    = 0;
    RefillDealerStocksAtStart();
    HireInitialDrivers();
    gMpSyncEnabled = 1;

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }
        PositionId pos = ai->mPosition;
        if (!pos.IsValid()) {
            AimsInvalidId(8386, pos);
        }
        AssertPositionRanges(pos, 8386);

        if (ai->mHops.empty() && !ai->mDests.empty()) {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 8392, "Internal error 325700", "", "");
        }
    }
}

// 0x42CFD0 - пересчитать комнату и модуль у всех записей без уведомления.
static void ResetPlayerRooms() {
    static const char* const kName = "resetPlayerRooms()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (AI_Player& ai : gPlayersPool) {
        LocalRoadParameters rp;
        GetRoomAndModuleByPosition(ai.mPosition, &rp);
        ai.mModuleId = rp.mModuleId;
        ai.mRoomId   = rp.mRoomId;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x42CD80 - то же с уведомлением: при смене модуля либо комнаты игроку
// уходит сообщение 5.
static void UpdatePlayerRooms() {
    static const char* const kName = "updatePlayerRooms()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player& ai = *p;
        LocalRoadParameters rp;
        GetRoomAndModuleByPosition(ai.mPosition, &rp);
        if (rp.mModuleId != ai.mModuleId || rp.mRoomId != ai.mRoomId) {
            VrPlayerMessage(p, kVrMsgRelocate, nullptr);
        }
        ai.mModuleId = rp.mModuleId;
        ai.mRoomId   = rp.mRoomId;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4342D0 - взвести kFlagSellsFuel у городов, среди грузов которых есть топливо.
static void MarkTownsSellingFuel() {
    for (AI_Town* town : gTowns) {
        for (const int32 merchId : town->mMerchIds) {
            if ((gMerchandises[static_cast<size_t>(merchId)].mFlags & Merchandise::kFuel) != 0) {
                town->mFlags |= AI_Town::kFlagSellsFuel;
                break;
            }
        }
    }
}

// 0x434350 - разложить точки всех парковок по узлам дорожной сети (бит 4).
// Узел, назначенный двум парковкам сразу, - фатальный ассерт.
static void PublishParkingNodes() {
    for (dNode* n : gNodes) {
        n->mParkingId = -1;
    }
    for (size_t parkingIndex = 0; parkingIndex < gParkings.size(); ++parkingIndex) {
        const ParkingData* parking = gParkings[parkingIndex];
        for (size_t i = 0; i < parking->mPoints.size(); ++i) {
            const int32 nodeId = parking->mPoints[i].mNodeId;
            dNode* node        = gNodes[static_cast<size_t>(nodeId)];
            if (node->mParkingId != -1) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 13766, "Node used for parking, twice:", GetNodeName(nodeId), "");
            }
            node->mParkingId = static_cast<int32>(parkingIndex);
            node->mFlags |= dNode::kFlagParking;
            node->mDataInternalId = static_cast<int32>(i);
            node->mDataId         = parking->mId;
        }
    }
}

// Кандидат - адрес слота реестра gEVehicles, отсюда двойное разыменование.
typedef EVehicle** VehicleSlot;

// Слоты реестра, пригодные к выкладке: роль kRoleTrucker либо одно из этих
// имён (сравнение без учёта регистра).
static const char* const kSpawnableNames[4] = {
    "BMW_M5_1", "BMW_M5_2", "BMW_M5_3", "BMW_M5_4"};

// 0x457AD0. Ёмкость результата равна размеру: сперва reserve на точное число.
static void CollectSpawnableVehicleSlots(std::vector<VehicleSlot>* out,
    EVehicle** first,
    EVehicle** last) {
    std::vector<VehicleSlot> picked;
    for (EVehicle** it = first; it != last; ++it) {
        EVehicle* rec = *it;
        bool ok       = NodeListContains(rec, EVehicle::kRoleTrucker);
        for (int32 i = 0; !ok && i < 4; ++i) {
            ok = SchemeSymbol_NameEquals(&rec->mSchemeName, kSpawnableNames[i]);
        }
        if (ok) {
            picked.push_back(it);
        }
    }

    out->reserve(picked.size());
    for (VehicleSlot slot : picked) {
        out->push_back(slot);
    }
}

// 0x434960 - вес выбора модели: чем ближе её цена к целевой, тем больше.
static double ParkingVehicleWeight(const double* budget, VehicleSlot* slot) {
    const EVehicle* type = **slot;
    return 1.0 / (std::fabs(type->mPrice - *budget) + 1000.0);
}

// Первый слот с заданным именем узла техники; не нашлось - pool.end().
static std::vector<VehicleSlot>::iterator FindSlotByTechName(std::vector<VehicleSlot>& pool, const char* name) {
    auto it = pool.begin();
    for (; it != pool.end(); ++it) {
        if (std::strcmp(name, (**it)->mTechName.data()) == 0) {
            break;
        }
    }
    return it;
}

// 0x4344D0 - для каждой точки каждой парковки выбрать mCarCount моделей
// рулеткой по ParkingVehicleWeight и выложить их на точку. Выбранная модель
// забирается из пула вместе со всеми цветовыми вариантами (общий mTechName).
static void FillParkingsWithVehicles() {
    std::vector<VehicleSlot> candidates;
    CollectSpawnableVehicleSlots(&candidates, gEVehicles.data(), gEVehicles.data() + gEVehicles.size());
    if (candidates.empty()) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 13809, "No cars available for order", "", "");
    }

    for (ParkingData* parking : gParkings) {
        const double carCount = parking->mCarCount;

        for (ParkingPoint& point : parking->mPoints) {
            // Свой пул на каждую точку, чтобы одна модель не легла дважды.
            std::vector<VehicleSlot> pool = candidates;

            // NaN проходит.
            if (0.0 >= carCount) {
                continue;
            }

            int32 spawned = 0;
            while (!pool.empty()) {
                // Целевая цена модели: класс парковки x 50000/11.
                const double budget = carCount * 4545.454545454546;

                std::vector<VehicleSlot*> chosen;
                std::vector<double> weights;
                double total = 0.0;
                for (VehicleSlot& slot : pool) {
                    const double w = ParkingVehicleWeight(&budget, &slot);
                    // NaN отбрасывается.
                    if (w > 0.0) {
                        total = w + total;
                        chosen.push_back(&slot);
                        weights.push_back(w);
                    }
                }

                VehicleSlot* sel = nullptr;
                if (chosen.empty()) {
                    // ничего не подошло - точка закончена
                } else if (chosen.size() == 1) {
                    // Единственный кандидат берётся без броска ГСЧ: поток gAiRan3
                    // не сдвигается.
                    sel = chosen[0];
                } else {
                    const double roll =
                        static_cast<double>(gAiRan3.Next() % 1000000u) * total * 0.000001;
                    double acc = 0.0;
                    for (size_t i = 0; i < chosen.size(); ++i) {
                        const double w = weights[i];
                        // NaN уводит в следующий сектор.
                        if (roll >= acc && acc + w >= roll) {
                            sel = chosen[i];
                            break;
                        }
                        acc += w;
                    }
                }
                if (!sel) {
                    break;
                }

                // Имя модели копируется: слот сейчас уйдёт из пула, а искать по
                // нему надо после удаления.
                const EVehicle* picked           = **sel;
                const std::vector<char> techName = picked->mTechName;

                for (;;) {
                    const auto found = FindSlotByTechName(pool, techName.data());
                    if (found == pool.end()) {
                        break;
                    }
                    point.mCars.push_back(VehicleId((**found)->mIndex));
                    pool.erase(found);
                }

                ++spawned;
                // NaN уводит в продолжение.
                if (static_cast<double>(spawned) >= carCount) {
                    break;
                }
            }
        }
    }
}

// 0x434980 - снять у всех живых записей биты 0x40 и 0x400, кроме записей с
// битом 4.
static void ClearPlayerTransientFlags() {
    // Только по ссылке: копия записи разрушила бы её векторы повторно.
    for (AI_Player& rec : gPlayersPool) {
        AI_Player* const ai = &rec;
        if (!ai) {
            continue;
        }
        if ((ai->mFlags & AI_Player::kFlagHeld) != 0) {
            continue;
        }
        ai->mFlags &= ~(AI_Player::kFlagForSale | AI_Player::kFlagForHire);
    }
}

// 0x42DDF0
void InitGameArrays() {
    ResetAllGameArrays();
    gJobScheduler.DeleteAllJobs();
}

// 0x4349E0
int xAiStartWorld(CfbStorage* saveStorage, int flags, AiWorldStartInfo* info) {
    ResetAllGameArrays();
    SeedWorldRan3(static_cast<int>(GetAiGameTime()) ^ 0x9A4EC86);

    gIsMultiplayerRunning = static_cast<uint8>(flags & 1);
    if ((flags & 1) != 0) {
        gMpRestoreFromSave = static_cast<uint8>((flags >> 1) & 1);
    }
    if (info) {
        gDifficulty    = info->mDifficulty;
        gLiveJeepStart = info->mLiveJeepStart;
    }

    {
        const LoadTimer phase("LoadGameCnf");
        LoadGameCnf();
    }
    {
        const LoadTimer phase("LoadAiWorldSchemeFiles");
        LoadAiWorldSchemeFiles();
    }
    ResolveTownAndAmbushLinks();
    SortTownsAndParkings();
    {
        const LoadTimer phase("BuildTownRouteDistanceCache");
        BuildTownRouteDistanceCache();
    }
    PublishTownNodes();
    PublishParkingNodes();
    {
        const LoadTimer phase("FillParkingsWithVehicles");
        FillParkingsWithVehicles();
    }
    MarkTownsSellingFuel();
    CheckParkingCapacity();

    if (gGameMode == kGameModeCareer || gGameMode == kGameModeRaces) {
        SetStartKeySwitch((!info || gGameMode == kGameModeCareer) ? 1 : info->mRaceStage);
    }
    {
        const LoadTimer phase("BuildSpawnQueues");
        BuildSpawnQueues();
    }

    double t           = FetchGameTimeFromTheGame();
    gObstaclesNextTime = 0.0;
    gAiTimeCache       = t;
    gPrevTickTime      = t;

    if (saveStorage && gMpRestoreFromSave) {
        // Может поднять gObstaclesNextTime из сохранения
        const LoadTimer phase("LoadGameStateFromStorage");
        LoadGameStateFromStorage(saveStorage);
    } else {
        gSessionStartTime = GetAiGameTime();
    }
    if (gObstaclesNextTime == 0.0) {
        gObstaclesNextTime = GetAiGameTime() + 600.0;
    }

    if (gIsMultiplayerRunning) {
        InitMpParticipants();
    }

    t             = FetchGameTimeFromTheGame();
    gAiTimeCache  = t;
    gPrevTickTime = t;

    gLiveVehicleName = nullptr;
    if (info) {
        gLiveVehicleName = info->mLiveVehicleName;
        AssignCString(gNameStart, info->mPlayerName);
    }

    if (saveStorage && gMpRestoreFromSave) {
        gByte66C68C = 0;
        ResetPlayerRooms();
    } else {
        {
            const LoadTimer phase("FinishWorldPopulation");
            FinishWorldPopulation();
        }
        {
            const LoadTimer phase("SpawnVehiclesAtPosNodes");
            SpawnVehiclesAtPosNodes(0.0);
        }
        if (gGameMode == kGameModeRaces || gGameMode == kGameModeCareer) {
            SpawnRoadworkAtNode(SearchForNodeId("pos_work_dr_33"));
            SpawnRoadworkAtNode(SearchForNodeId("pos_work_dr_37"));
        }
    }

    if (gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
        gByte68D188 = 1;
    }

    gLastOrderLoadTime = -2000.0;
    gRaceOfferDelay    = static_cast<double>(gWorldRan3.Next() % 600u + 600);
    if (saveStorage) {
        gRaceEndTime = GetAiGameTime() + gRaceOfferDelay - 300.0;
    }

    {
        const LoadTimer phase("UpdatePlayerRooms");
        UpdatePlayerRooms();
    }

    // Главный игрок уже держит больше половины рынка -> лидер объявлен до
    // первого прохода updateRating.
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end() && mainPlayer->mRatingShare > 0.51) {
        gMarketLeaderAppeared = 1;
    }

    // Пометить занятые слоты реестра.
    for (AI_Player& rec : gPlayersPool) {
        AI_Player* const ai = &rec;
        if (ai && ai->mSlotIndex != -1 && static_cast<uint32>(ai->mSlotIndex) < gCompanyLogoSlots.size()) {
            gCompanyLogoSlots[static_cast<size_t>(ai->mSlotIndex)] |= kLogoSlotTaken;
        }
    }

    // При подъёме из сохранения - восстановить счётчики нанимателей.
    if (saveStorage) {
        for (AI_Player& rec : gPlayersPool) {
            AI_Player* const ai = &rec;
            if (ai && ai->mActivity == AI_Player::kActivityOnSale && (ai->mFlags & AI_Player::kFlagHeld) != 0) {
                ++ai->mOwnerRecord->mTotal;
            }
        }
    }
    for (AI_Player& rec : gPlayersPool) {
        AI_Player* const ai = &rec;
        if (ai && ai->mActivity == AI_Player::kActivityForHire && (ai->mFlags & AI_Player::kFlagHeld) != 0) {
            ++gRacerCount;
        }
    }

    ClearPlayerTransientFlags();

    // Снести job'ы прошлой сессии и очистить список.
    gJobScheduler.DeleteAllJobs();

    // Регистрация - только в карьере; в гонках мир job'ов пуст.
    if (gGameMode == kGameModeCareer) {
        AddJob(formOrders, 10.0, "formOrders");
        AddJob(updateRating, 8.0, "updateRating");
        AddJob(UpdatePresents, 7.0, "updatePresents");
        // Период призраков зависит от сложности: pow(15, 1 - difficulty*0.7) * 2.66666666666
        AddJob(updateGhosts,
            std::pow(15.0, 1.0 - gDifficulty * 0.7) * 2.66666666666 / gTrafficSettings.DensityScale(gIsMultiplayerRunning != 0),
            "updateGhosts");
        AddJob(updateDealers, 27.5, "updateDealers");

        // Единственный job другого класса: сам себе перевыбирает период, а время
        // следующего запуска берёт из глобала (переживает сохранение).
        ObstaclesJob* obstacles = new ObstaclesJob(
            obstaclesTask,
            static_cast<double>(gAiRan3.Next() % 300u + 600),
            "ObstaclesTask");
        obstacles->mNextTime = gObstaclesNextTime;
        gJobScheduler.Add(obstacles);

        AddJob(updateAmbushes, 1.0, "updateAmbushes");
        AddJob(provideRacesRegular, 30.0, "provideRacesRegular");
        gCompetitionJob =
            AddJob(provideCompetitionRegular, 30.0, "provideCompetitionRegular");
        AddJob(updateCompanies, 30.0, "updateCompanies");
        AddJob(expirePlayerOrders, 1.0, "expirePlayerOrders");
        AddJob(ExpirePresentOrders, 1.0, "expirePresentOrders");
        AddJob(DestroyStraySemitrailers, 10.0, "destroyStraySemitrailers");
        AddJob(ExpireParkedCars, 19.0, "expireParkedCars");
        AddJob(updateChasedCars, 3.0, "updateChasedCars");
        AddJob(markAmbushes, 300.0, "markAmbushes");
        AddJob(detectJams, 9.2, "detectJams");
        AddJob(recoverServices, 27.1, "recoverServices");
        AddJob(ChangeLanes, 7.3, "changeLanes");
        AddJob(damageCargo, 5.1, "damageCargo");
    }

    gAiSubsystemInitialized = 1;
    return 0;
}

// updateWorld - один тик AI-мира. Особенности, которые сохраняются:
//  - следующая запись читается после тела итерации: удаление текущей записи
//    внутри ActOnArrival/ActOnSemiArrival даёт чтение освобождённой памяти;
//  - xLoadEntities зовётся дважды за тик при взведённом gByte66C60A;
//  - gAiActivityCenter без главного игрока не обновляется и остаётся прошлым;
//  - гейт kFlagRemoteOwned работает только в сетевой игре.

// 0x42D8A0 - строка state-dump'а с позицией главного игрока. Главного игрока
// нет - координаты читаются из головы пула.
static void DumpMainPlayerPos() {
    char text[1024];
    const dVector3 pos = GetPlayerPos(GetMainPlayer());
    std::sprintf(text, "\nLPP: %g %g %g\n", pos.x, pos.y, pos.z);
    gStateDumpFile.WriteString(text);
}

// 0x42D5F0 - валидатор записей игроков: "Internal error 99xx" в aimsg.log -
// нарушенный инвариант записей, три из четырёх проверок фатальны.

static void ValidatePlayerRecords() {
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }

        for (const DeliveryOrder& order : PlayerOrders(*ai)) {
            // В ассерт уводят !(q >= 0.0) (и NaN) и ordered q > 1e6.
            const double q = order.mQuantity;
            if (!(q >= 0.0) || !(q <= 1000000.0)) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 11684, "Internal error 9903", gPoolFreeListsText, gPoolFreeListsText);
            }
        }

        if (ai->mRole == kRoleDealer) {
            if ((ai->mFlags & AI_Player::kFlagHeld) == 0) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 11691, "Internal error 9967", gPoolFreeListsText, gPoolFreeListsText);
            }
            if ((ai->mFlags & AI_Player::kFlagForSale) == 0) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 11693, "Internal error 9969", gPoolFreeListsText, gPoolFreeListsText);
            }
            if (ai->mActivity != AI_Player::kActivityOnSale) {
                PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 11695, "Internal error 9971", gPoolFreeListsText, gPoolFreeListsText);
            }
        }
        // Обратная импликация: род 0x100 обязан идти в паре с типом тягача 9.
        if (ai->mActivity == AI_Player::kActivityOnSale && ai->mRole != kRoleDealer) {
            PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 11700, "Internal error 9972", gPoolFreeListsText, gPoolFreeListsText);
        }
    }
}

static int32 MainPlayerAheadOf(PlayerId other, double* outDelta);
static void RetraceCompetitorRegular(PlayerId p);

// 0x41AC40 - путь записи за тик: целевая скорость заспавненной машины, а без
// неё абстрактная модель от сглаженной скорости главного игрока (износ,
// отставание/опережение, фильтр, кламп по mVelocity), умноженная на dt тика.
static double PrescribeAdvance(PlayerId p) {
    static const char* const kName = "prescribeAdvance(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *p;
    double dt     = SpawnedVehicleDesiredSpeed(ai.mVrId);
    // Отрицательная скорость и NaN уходят в абстрактную модель
    if (dt >= 0.0) {
        const double result = (GetAiGameTime() - gPrevTickTime) * dt;
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return result;
    }

    double speed = 13.88888888888889; // 50 км/ч
    if (!(speed >= gMainPlayerSmoothedSpeed)) {
        speed = gMainPlayerSmoothedSpeed;
    }
    const double wear = ai.mVrId == -1 ? 0.0 : GetVrModuleTotalWear(ai.mVrId);
    speed             = (1.0 - wear * 0.5) * speed;

    if (IsCompetitor(p) && (ai.mFlags & AI_Player::kFlagBribedToSlow) == 0) {
        const uint8 ahead = static_cast<uint8>(MainPlayerAheadOf(p, &dt));
        double gap        = std::fabs(dt) / 300.0;
        if (!(gap >= 0.0)) {
            gap = 0.0;
        } else if (gap > 1.0) {
            gap = 1.0;
        }
        if (ahead) {
            speed = (0.4 * gap + 1.0) * gMainPlayerSmoothedSpeed;
            if (gGameMode == kGameModeCareer && ai.mIsMainPlayerAhead == 0) {
                RetraceCompetitorRegular(p);
            }
        } else {
            speed = (1.0 - 0.4 * gap) * gMainPlayerSmoothedSpeed;
            if (gGameMode == kGameModeCareer && ai.mIsMainPlayerAhead != 0) {
                RetraceCompetitorRegular(p);
            }
        }
        if (!(speed >= 9.722222222222221)) { // 35 км/ч
            speed = 9.722222222222221;
        }
        ai.mIsMainPlayerAhead = ahead;
    }

    if (ai.mRole == kRolePolice) {
        speed = 1.3 * speed;
    }

    if (ai.mVrId != -1 && AiVrSlotSpawned(ai.mVrId)) {
        dt = GetAiGameTime() - gPrevTickTime;
        if (dt > 1e-06) {
            double x = 1.0;
            if (ai.mHasNoStopAhead == 0) {
                const double s = ai.mStopDistance + 5.0;
                if (s > 0.0 && s < 35.0) {
                    x = ai.mStopDistance * (1.0 / 35.0);
                }
            }
            const int32 steps = static_cast<int32>(dt * 100.0);
            for (int32 i = steps - 1; i > 0; --i) {
                ai.mSpeedFactorFilter.Step(x);
            }
            speed = ai.mSpeedFactorFilter.Step(x) * speed;
            if (ai.mStopDistance > 0.0) {
                const double len   = ai.mVelocity.Length();
                const double limit = len + len * len * -0.5 / (ai.mStopDistance + 0.1) * dt;
                if (speed > limit) {
                    speed = limit;
                }
            }
        }
    }

    const double result = (GetAiGameTime() - gPrevTickTime) * speed;
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

// Ближе этого записи одной полосы и направления расталкиваются
// (ProvideNoncontradictoryPositions)
constexpr double kLaneSpacing = 20.0;

// Одна полоса одной дороги в одном направлении. Номер полосы и направление отсчитываются
// от своей дороги: на перекрёстке записи разных дорог с одним номером иначе считались бы
// соседями по полосе и расталкивали бы друг друга вдоль своих дорог, не давая проехать
static bool SharesLane(const AI_Player& a, const AI_Player& b) {
    return a.mLaneSlot == b.mLaneSlot && a.mPosition.mRoadId >= 0 && a.mPosition.mRoadId == b.mPosition.mRoadId &&
           ((a.mPosition.mDirFlags ^ b.mPosition.mDirFlags) & kPositionReversed) == 0;
}

// Путь тика записи без полной физики, не заходящий в зону расталкивания с записью впереди
// на той же полосе. Без ограничения запись за стоящей машиной каждый кадр шагает вперёд, а
// расталкивание откатывает её на 1 м назад: машина трясётся на месте
static double LimitAdvanceByLeader(const AI_Player& ai, double advance) {
    if (!(advance > 0.0) || ai.mLaneSlot == AI_Player::kLaneSlotNone) {
        return advance;
    }
    dVector3 tangent = GetRoadTangentD(ai.mPosition);
    const double len = tangent.Length();
    if (!(len > 0.000001)) {
        return advance;
    }
    tangent.x /= len;
    tangent.y /= len;
    tangent.z /= len;
    const dVector3& from = ai.mPositionCoords;
    for (PlayerId q = gPlayersPool.begin(); q != gPlayersPool.end(); ++q) {
        AI_Player& other = *q;
        if (&other == &ai || !SharesLane(ai, other) || IsRouteFinished(&other)) {
            continue;
        }
        const dVector3& to = (other.mFlags & AI_Player::kFlagVrDriven) ? other.mCabPos : other.mPositionCoords;
        dVector3 d;
        d.x = to.x - from.x;
        d.y = to.y - from.y;
        d.z = to.z - from.z;
        if (!(d.x * tangent.x + d.y * tangent.y + d.z * tangent.z > 0.0)) {
            continue;
        }
        const double room = d.Length() - kLaneSpacing;
        if (room < advance) {
            advance = room > 0.0 ? room : 0.0;
        }
    }
    return advance;
}

// 0x41B0D0 - шаг записи: снять с учёта выставленные, наёмные и протухшие
// записи, затем продвинуть запись вдоль маршрута на путь тика.
static void ProcessMove(PlayerId p) {
    static const char* const kName = "processMove(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai    = *p;
    auto speedHidden = [&ai] { return (ai.mFlags & AI_Player::kFlagHeld) != 0; };
    auto expired     = [&ai] { return GetAiGameTime() >= ai.mHoldUntilTime; };

    if (ai.mActivity == AI_Player::kActivityOnSale && speedHidden() && expired()) {
        // mOwnerRecord - витрина DealerStock
        if (!(ai.mOwnerRecord->mTotal < ai.mOwnerRecord->mLimit)) {
            CancelSellingOrHiring(p);
        }
    }
    if (ai.mActivity == AI_Player::kActivityForHire && speedHidden() && expired() && gRacerCount >= gCarsForHireCount) {
        CancelSellingOrHiring(p);
    }
    if (speedHidden() && ai.mActivity != AI_Player::kActivityForHire && ai.mActivity != AI_Player::kActivityOnSale) {
        if (gByte66C68C != 0 || (speedHidden() && expired())) {
            ReleaseRaceRecordByNode(p);
        }
    }
    if ((ai.mFlags & AI_Player::kFlagTimedStop) != 0 && expired()) {
        ReleaseRaceRecordByNode(p);
    }
    if ((ai.mFlags & AI_Player::kFlagVrDriven) == 0 && !speedHidden()) {
        double d = LimitAdvanceByLeader(ai, PrescribeAdvance(p));
        AdvancePlayer(p, &d);
        VrPlayerMessage(p, kVrMsgResetPose, nullptr);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void updateAdvancementRegular(AI_Player* ai, PositionId pos) {
    static const char* const kName = "updateAdvancementRegular(AI_Player * p, PositionId position)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    double dist = 0.0;
    // Заказ без города назначения либо город без узла разгрузки - как "заказа нет".
    const DeliveryOrder* const order = GetAiPlayerVehData(ai);
    const AI_Town* const destTown    = order ? FindTownByIndex(order->mDestTownId) : nullptr;
    const int32 nodeId               = destTown ? destTown->mUnloadNodeId : -1;
    if (static_cast<uint32>(nodeId) < gNodes.size()) {
        const dVector3& from = (ai->mFlags & AI_Player::kFlagVrDriven) ? ai->mCabPos : ai->mPositionCoords;
        dist                 = Distance(gNodes[nodeId]->mPos, from);
        if (dist > 100.0) {
            dist = 0.0;
            RouteCostBetweenPositions(kRouteModeRestricted, pos, PositionId(nodeId), &dist);
        }
    }
    ai->mAdvancement = -dist;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

void LooseSemitrailer(PlayerId player) {
    static const char* const kName = "looseSemitrailer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(6989);
    }
    AI_Player& ai             = *player;
    VehicleOrders* const sveh = ai.mTrailerOrders;
    if (sveh && sveh->mId != VehicleId()) {
        if (IsLocalHuman(player)) {
            SnapshotOrderCompetitors(player);
        }
        Present* const present = new Present();
        present->mNodeId       = -1;
        present->mOrders       = ai.mTrailerOrders;
        ai.mTrailerOrders      = nullptr;
        present->mFlags |= Present::kSemitrailer;
        present->mPos             = ai.mCabPos;
        present->mPosId           = GetPositionIdFromV(&present->mPos);
        present->mDroppedByPlayer = 1;
        if (present->mOrders->mOrders.empty()) {
            present->mSpawnTime = GetAiGameTime();
            ++gPresentCountSemitrailers;
        } else {
            ++gPresentCountMissions;
            present->mFlags |= Present::kCargo;
        }
        // VR-слот полуприцепа хранится в блоке заказов
        present->mVrId         = present->mOrders->mVrId;
        const PresentId handle = RegisterPresent(present);
        gRacePlayerCallback(handle.node(), kPresentEventSpawn);
        ResetPlayerCurrentTask(player);
        RefreshTownAAOrderFlag(player);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x477770 - выбросить истёкшие лицензии записи; главному игроку - сообщение
// LICENCES_EXPIRED с их числом.
static void ExpirePlayerLicences(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mLicenceExpiries.empty()) {
        return;
    }
    SortLicenceExpiriesDescending(ai.mLicenceExpiries);
    int32 expired = 0;
    while (!ai.mLicenceExpiries.empty()) {
        const double expiry = ai.mLicenceExpiries.back().mExpiryTime;
        // Равенство и NaN останавливают
        if (!(GetAiGameTime() > expiry)) {
            break;
        }
        ++expired;
        ai.mLicenceExpiries.pop_back();
    }
    if (expired > 0 && ai.mRole == kRoleHuman) {
        char text[128];
        FormatDataText(text, FindAiMessage("LICENCES_EXPIRED"), expired);
        ShowSomeMessageToPlayer(text);
    }
}

// 0x4167A0. Веса 0..8 - длины отрезков трёх кругов по
// чекпоинтам (направление обхода - по gRaceStage), 9..11 обнуляются, затем
// суффиксные суммы снизу вверх: w[i] = w[i + 1] + w[i], i = 10..0.
// При gRaceStage вне 1/2 веса 0..8 остаются прежними.
void calculateWeigthsPerSubstate() {
    static const char* const kName = "calculateWeigthsPerSubstate()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const NodeId cp1 = SearchForNodeId("check_point1");
    const NodeId cp2 = SearchForNodeId("check_point2");
    const NodeId cp3 = SearchForNodeId("check_point3");

    auto routeCost = [](NodeId from, NodeId to) {
        double cost = 0.0;
        RouteCostBetweenNodes(kRouteModeRestricted, from, to, &cost);
        return cost;
    };

    if (gRaceStage == 1 || gRaceStage == 2) {
        const NodeId a = cp1;
        const NodeId b = gRaceStage == 1 ? cp2 : cp3;
        const NodeId c = gRaceStage == 1 ? cp3 : cp2;
        for (int32 lap = 0; lap < 3; ++lap) {
            gRaceSubstateWeights[lap * 3 + 0] = routeCost(a, b);
            gRaceSubstateWeights[lap * 3 + 1] = routeCost(b, c);
            gRaceSubstateWeights[lap * 3 + 2] = routeCost(c, a);
        }
    }
    gRaceSubstateWeights[9]  = 0.0;
    gRaceSubstateWeights[10] = 0.0;
    gRaceSubstateWeights[11] = 0.0;
    for (int32 i = 10; i >= 0; --i) {
        gRaceSubstateWeights[i] = gRaceSubstateWeights[i + 1] + gRaceSubstateWeights[i];
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Длина маршрута от позиции записи до её текущего узла.
static double RouteLengthToCurrentNode(PlayerId p) {
    const NodeId node = GetPlayerCurrentNodeById(p);
    double len        = 0.0;
    RouteCostBetweenPositions(kRouteModeRestricted, p->mPosition, PositionId(node), &len);
    return len;
}

// 0x416D30 - продвижение гонщика (gGameMode 1; в карьере - род 5):
// mAdvancement = -(длина маршрута до текущего узла) - вес подэтапа mRaceSubstage.
// До 9-го подэтапа цель переключается по кругу check_point1..3 (порядок
// обхода зависит от этапа и типа тягача 7), на 9-м - finish<этап>_<n>;
// при смене цели маршрут строится заново и подэтап растёт.
static void UpdateAdvancementRace(PlayerId p) {
    AI_Player& ai = *p;
    double len;
    if (ai.mRaceSubstage > AI_Player::kRaceSubstageToFinish) {
        len = RouteLengthToCurrentNode(p);
    } else {
        const NodeId cp1   = SearchForNodeId("check_point1");
        const NodeId cp2   = SearchForNodeId("check_point2");
        const NodeId cp3   = SearchForNodeId("check_point3");
        const dVector3 pos = GetCoordinatesByPosIdD(ai.mPosition);
        // Ненайденный чекпоинт бесконечно далёк.
        auto dist = [&](NodeId n) { return n == -1 ? DBL_MAX : Distance(pos, gNodes[n]->mPos); };

        bool forward = true;
        if (gRaceStage == 1) {
            forward = ai.mRole != kRoleTraffic;
        } else if (gRaceStage == 2) {
            forward = ai.mRole == kRoleTraffic;
        }

        // "Ближе 100 м" - только ordered <
        int32 target    = -1;
        bool haveTarget = true;
        if (forward) {
            if (dist(cp1) < 100.0) {
                target = cp2;
            } else if (dist(cp2) < 100.0) {
                target = cp3;
            } else if (dist(cp3) < 100.0) {
                target = cp1;
            } else {
                haveTarget = false;
            }
        } else {
            if (dist(cp1) < 100.0) {
                target = cp3;
            } else if (dist(cp2) < 100.0) {
                target = cp1;
            } else if (dist(cp3) < 100.0) {
                target = cp2;
            } else {
                haveTarget = false;
            }
        }

        if (!haveTarget) {
            len = RouteLengthToCurrentNode(p);
        } else {
            if (ai.mRaceSubstage == AI_Player::kRaceSubstageToFinish) {
                char name[32];
                std::sprintf(name, "finish%d_%d", gRaceStage, ai.mGridIndex + 1);
                target = SearchForNodeId(name);
            }
            if (!ai.mHops.empty() && ai.mHops.back().mNodeId == target) {
                len = RouteLengthToCurrentNode(p);
            } else {
                ai.mHops.clear();
                ai.mNeedsFullMpState = 1;
                TraceToPosition(p, PositionId(target), DsstData::kDestTravel);
                len = RouteLengthToCurrentNode(p);
                ++ai.mRaceSubstage;
            }
        }
    }
    ai.mAdvancement = -len - gRaceSubstateWeights[ai.mRaceSubstage];
}

// 0x417350 - продвижение записи в режиме trial: оставшаяся длина трассы со
// знаком минус. После чекпоинта - расстояние до "finish1_1", до него - сумма
// "игрок -> check1_1" и "check1_1 -> finish1_1". Без любого из узлов
// продвижение не пересчитывается.
static void UpdateAdvancementTrial(PlayerId p) {
    const NodeId finishNodeId = SearchForNodeId("finish1_1");
    if (finishNodeId == -1) {
        return;
    }

    if (p->mRaceSubstage == AI_Player::kRaceSubstageTrialCheckpoint) {
        dVector3 playerPos = GetPlayerPos(p);
        p->mAdvancement    = -Distance(gNodes[finishNodeId]->mPos, playerPos);
        return;
    }

    const NodeId checkNodeId = SearchForNodeId("check1_1");
    if (checkNodeId == -1) {
        return;
    }

    dVector3 playerPos = GetPlayerPos(p);

    const dVector3& check  = gNodes[checkNodeId]->mPos;
    const dVector3& finish = gNodes[finishNodeId]->mPos;
    p->mAdvancement        = -(Distance(check, playerPos) + Distance(check, finish));
}

// 0x478210 - убрать цели с флагом flag; 1 - что-то убрано.
static uint8 RemoveDestsByFlag(std::vector<DsstData>& dests, int32 flag) {
    const auto newEnd = std::remove_if(dests.begin(), dests.end(), [flag](const DsstData& d) { return d.mFlag == flag; });
    if (newEnd == dests.end()) {
        return 0;
    }
    dests.resize(static_cast<size_t>(newEnd - dests.begin()));
    return 1;
}

// 0x4782F0 - то же по узлу цели.
static uint8 RemoveDestsByNode(std::vector<DsstData>& dests, int32 nodeId) {
    const auto newEnd = std::remove_if(dests.begin(), dests.end(), [nodeId](const DsstData& d) { return d.mPosition.mNodeId == nodeId; });
    if (newEnd == dests.end()) {
        return 0;
    }
    dests.resize(static_cast<size_t>(newEnd - dests.begin()));
    return 1;
}

// 0x478450 - если маршрут не ведёт к верхней цели mDests (пуст либо
// кончается не в её узле, либо цель - не узел), перестроить его к ней (до
// двух попыток; не вышло - три строки в варн-лог).
static void RetraceToTopDest(PlayerId p) {
    AI_Player& ai = *p;
    if (ai.mDests.empty()) {
        return;
    }
    const int32 topNode = ai.mDests.back().mPosition.mNodeId;
    if (!ai.mHops.empty() && topNode != -1 && topNode == ai.mHops.back().mNodeId) {
        return;
    }
    RetracePlayerToPosition(p, ai.mDests.back().mPosition);
    if (ai.mHops.empty()) {
        RetracePlayerToPosition(p, ai.mDests.back().mPosition);
    }
    if (!ai.mHops.empty()) {
        return;
    }
    WriteDebugWarning(ai.mName.empty() ? nullptr : ai.mName.data(), 0);
    const PositionId& dest = ai.mDests.back().mPosition;
    std::sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", dest.mRoadId, dest.mT, dest.mVectorId, dest.mSegmentId, dest.mDirFlags);
    WriteDebugWarning(gAimsPositionIdScratch, 0);
    const PositionId pos = ai.mPosition;
    std::sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
    WriteDebugWarning(gAimsPositionIdScratch, 0);
}

// 0x4780C0 - добавить цель,
// устойчиво упорядочить по mFlag и схлопнуть соседние цели на одном месте.
static void InsertDest(std::vector<DsstData>& dests, const DsstData& dest) {
    dests.push_back(dest);
    std::stable_sort(dests.begin(), dests.end(), [](const DsstData& a, const DsstData& b) { return a.mFlag < b.mFlag; });
    auto samePlace = [](const DsstData& a, const DsstData& b) {
        const PositionId& p = a.mPosition;
        const PositionId& q = b.mPosition;
        if (p.mNodeId == q.mNodeId && p.mNodeId != -1) {
            return true;
        }
        // NaN в mT считается равным
        return p.mRoadId == q.mRoadId && p.mNodeId == q.mNodeId && !(p.mT < q.mT) && !(p.mT > q.mT) &&
               p.mVectorId == q.mVectorId && p.mSegmentId == q.mSegmentId;
    };
    const auto newEnd = std::unique(dests.begin(), dests.end(), samePlace);
    dests.resize(static_cast<size_t>(newEnd - dests.begin()));
}

// 0x4781E0 - заменить цель
// того же флага.
static void ReplaceDest(std::vector<DsstData>& dests, const DsstData& dest) {
    RemoveDestsByFlag(dests, dest.mFlag);
    InsertDest(dests, dest);
}

// 0x4785B0
void TraceToPosition(PlayerId player, PositionId dest, int32 flag) {
    auto checkPosition = [](const PositionId& pos, int32 line) {
        PositionId check = pos;
        if (!check.IsValid()) {
            std::sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", pos.mRoadId, pos.mT, pos.mVectorId, pos.mSegmentId, pos.mDirFlags);
            PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid id", "PositionId", gAimsPositionIdScratch);
        }
        if (pos.mRoadId >= 0 && static_cast<uint32>(pos.mRoadId) < gRoads.size()) {
            dRoad* road = gRoads[pos.mRoadId];
            if (pos.mSegmentId >= road->SegmentCount() ||
                pos.mVectorId >= road->mSegments[pos.mSegmentId]->VectorCount()) {
                PrintAimsLog(33, 100, kAiPlayFile, kAiPlayId, line, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
            }
        }
    };

    checkPosition(dest, 1971);
    AI_Player& ai         = *player;
    const PositionId& pos = ai.mPosition;
    // NaN считается нулём
    if (pos.mRoadId == -1 && pos.mNodeId == -1 && !(pos.mT < 0.0 || pos.mT > 0.0) && pos.mVectorId == 0 &&
        pos.mSegmentId == 0 && pos.mDirFlags == 0) {
        PrintAimsLog(0, 100, kAiPlayFile, kAiPlayId, 1973, "Internal error 92667", gPoolFreeListsText, gPoolFreeListsText);
    }
    checkPosition(ai.mPosition, 1974);

    DsstData target;
    target.mPosition = dest;
    target.mFlag     = flag;
    ReplaceDest(ai.mDests, target);
    RetraceToTopDest(player);
    if (ai.mHops.empty()) {
        std::sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", dest.mRoadId, dest.mT, dest.mVectorId, dest.mSegmentId, dest.mDirFlags);
        char text[128];
        std::strcpy(text, gAimsPositionIdScratch);
        PrintAimsLog(0, 100, kAiPlayFile, kAiPlayId, 1998, "Internal error 5676", text, gPoolFreeListsText);
    }
}

// 0x478980 - убрать цели с флагом flag и, если убраны, перестроить маршрут к
// верхней оставшейся.
static uint8 RetraceByFlag(PlayerId p, int32 flag) {
    AI_Player& ai       = *p;
    const uint8 removed = RemoveDestsByFlag(ai.mDests, flag);
    if (removed) {
        RetraceToTopDest(p);
    }
    if (ai.mHops.empty() && !ai.mDests.empty()) {
        PrintAimsLog(0, 1, kAiPlayFile, kAiPlayId, 2012, "Internal error 325697", gPoolFreeListsText, gPoolFreeListsText);
    }
    return removed;
}

// 0x40A0C0 - главный игрок впереди other: разность продвижений mAdvancement в
// *outDelta, возврат - ordered `> 0` (NaN -> 0).
static int32 MainPlayerAheadOf(PlayerId other, double* outDelta) {
    PlayerId mainPlayer = GetMainPlayer();
    const double d      = mainPlayer->mAdvancement - other->mAdvancement;
    *outDelta           = d;
    return d > 0.0 ? 1 : 0;
}

// 0x40A110 - гонщик карьеры с незавершённой работой (не род 5): если
// игрок впереди и включена погоня mChasesMainPlayer - вести к позиции игрока, иначе
// снять цели kDestChase и перестроить маршрут.
static void RetraceCompetitorRegular(PlayerId p) {
    static const char* const kName = "retraceCompetitorRegular(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsCompetitor(p) && p->mActivity != AI_Player::kActivityRacing) {
        double delta;
        if (MainPlayerAheadOf(p, &delta) && p->mChasesMainPlayer) {
            PlayerId mainPlayer = GetMainPlayer();
            TraceToPosition(p, mainPlayer->mPosition, DsstData::kDestChase);
        } else {
            RetraceByFlag(p, DsstData::kDestChase);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x4174B0 - запись дошла до конца маршрута при непустых целях: снять
// цель этого узла (не нашлась - снять верхнюю), перестроить маршрут к
// следующей, в карьере - ещё и перепланировать гонщика.
static void ActOnSemiArrival(PlayerId p) {
    static const char* const kName = "actOnSemiArrival(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *p;
    if (ai.mHops.empty() && !ai.mDests.empty()) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 4260, "Internal error 325696", gPoolFreeListsText, gPoolFreeListsText);
    }
    if (ai.mDests.size() > 2) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 4271, "Internal error 2562", gPoolFreeListsText, gPoolFreeListsText);
    }
    if (!ai.mHops.empty() && !ai.mDests.empty()) {
        const int32 nodeId = ai.mPosition.mNodeId;
        if (nodeId == ai.mHops.back().mNodeId) {
            if (!RemoveDestsByNode(ai.mDests, nodeId)) {
                if (ai.mDests.empty()) {
                    PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 4279, "Internal error 23464", gPoolFreeListsText, gPoolFreeListsText);
                } else {
                    ai.mDests.pop_back();
                }
            }
            RetraceToTopDest(p);
            if (gGameMode == kGameModeCareer) {
                RetraceCompetitorRegular(p);
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Проход записи через узел: погони копов и мафии за игроком, подсказка узла,
// финиш гонщиков.

// 0x478000 - запись протухнет через seconds. DBL_MAX (и NaN) - срок пишется
// как есть.
static void SetPlayerExpiry(AI_Player& ai, double seconds) {
    if (!(seconds < DBL_MAX || seconds > DBL_MAX)) {
        ai.mHoldUntilTime = seconds;
        ai.mFlags |= AI_Player::kFlagTimedStop;
    } else {
        const double now = GetAiGameTime();
        ai.mFlags |= AI_Player::kFlagTimedStop;
        ai.mHoldUntilTime = now + seconds;
    }
}

// 0x4176E0
static void DropFromCompetition(PlayerId p) {
    for (size_t i = 0; i < gCompetitionPlayers.size(); ++i) {
        if (gCompetitionPlayers[i] == p.node()) {
            gCompetitionPlayers.erase(gCompetitionPlayers.begin() + i);
            break;
        }
    }
    AI_Player& ai        = *p;
    ai.mIsCompetitor     = 0;
    ai.mCompetitionSize  = 0;
    ai.mCompetitionPlace = 0;
    ai.mAnnouncedPlace   = -1;
    RefreshPlayerFlags(p);
    ai.mNeedsFullMpState = 1;
}

// 0x40AE30 - гонщик на финише: снять бит 0x4000, время заезда в
// mRaceElapsedTime (без бита 0x100); с незавершённой работой - снять с соревнования
// и показать "COMPETITOR_ARRIVED".
void FinishRacingPlayer(PlayerId p) {
    static const char* const kName = "finishRacingPlayer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *p;
    if ((ai.mFlags & AI_Player::kFlagRacing) != 0) {
        ai.mFlags &= ~AI_Player::kFlagRacing;
        if ((ai.mFlags & AI_Player::kFlagRemoteOwned) == 0) {
            ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
        }
        if (IsCompetitor(p)) {
            ++gCompetitionArrivals;
            DropFromCompetition(p);
            DisplayScreenMessage(FindAiMessage("COMPETITOR_ARRIVED"));
            achievements::OnCompetitorArrived();
        }
        ai.mNeedsFullMpState = 1;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x40A780 - на маршруте нет узла с событием-границей.
static uint8 RouteHasNoBorderNode(PlayerId p) {
    for (const Hop& hop : p->mHops) {
        const NodeEvent* ev = gNodes[hop.mNodeId]->mNodeEvent;
        if (ev && (ev->mType & NodeEvent::kStateBorder) != 0) {
            return 0;
        }
    }
    return 1;
}

// 0x40A3F0 - вести запись к случайному узлу (жребий gAiRan3 до непустого
// маршрута): без kFlagIsolated и не сам nodeId; тягач (тип 2) - узлы другого
// города с kFlagTownUnload (если у nodeId kFlagTownLoad) либо с kFlagTownLoad,
// прочие - узлы с kFlagRoamTarget.
void RetraceToRandomNode(PlayerId p, int32 nodeId) {
    AI_Player& ai = *p;
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;
    while (ai.mHops.empty()) {
        const auto found = PickRandomIf(
            gNodes.begin(), gNodes.end(), [nodeId, p](const dNode* node) {
                const int32 flags = node->mFlags;
                if ((flags & dNode::kFlagIsolated) != 0) {
                    return false;
                }
                const dNode* src = gNodes[nodeId];
                if (src == node) {
                    return false;
                }
                if (p->mRole != kRoleTrucker) {
                    return (flags & dNode::kFlagRoamTarget) != 0;
                }
                if ((src->mFlags & dNode::kFlagTownLoad) != 0) {
                    return (flags & dNode::kFlagTownUnload) != 0 && src->mTownIndex != node->mTownIndex;
                }
                return (flags & dNode::kFlagTownLoad) != 0 && src->mTownIndex != node->mTownIndex;
            },
            gAiRan3);
        const int32 target = (found == gNodes.end()) ? -1 : static_cast<int32>(found - gNodes.begin());
        if (target == -1) {
            PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 2283, "Can not find node to trace to", gPoolFreeListsText, gPoolFreeListsText);
        }
        TraceToPosition(p, PositionId(target), DsstData::kDestTravel);
    }
    PositionId check = ai.mPosition;
    if (!check.IsValid()) {
        AimsInvalidId(2286, ai.mPosition);
    }
    AssertPositionRanges(ai.mPosition, 2286);
}

// Расстояние от center до позиции записи (ключ сортировки погони).
static double DistanceToPlayerPosition(const dVector3& center, PlayerId q) {
    return Distance(center, GetCoordinatesByPosIdD(q->mPosition));
}

// Свободные преследователи типа tractorType (без битов 4 и 0x80000) от
// ближних к p.
static void CollectChasers(std::vector<PlayerId>& out, int32 tractorType, PlayerId p) {
    for (PlayerId q = gPlayersPool.begin(); q != gPlayersPool.end(); ++q) {
        const AI_Player& a = *q;
        if (a.mRole == tractorType && (a.mFlags & AI_Player::kFlagHeld) == 0 && (a.mFlags & AI_Player::kFlagInAmbush) == 0) {
            out.push_back(q);
        }
    }
    const dVector3 center = GetCoordinatesByPosIdD(p->mPosition);
    rsort(out.data(), out.data() + out.size(), [&center](PlayerId a, PlayerId b) {
        return DistanceToPlayerPosition(center, b) > DistanceToPlayerPosition(center, a);
    });
}

// 0x40A7C0 - два ближайших копа (тип 5) идут к игроку (цель флага 2);
// коп без узла-границы на маршруте начинает погоню, иначе уходит к
// случайному узлу.
void CopsOnHim(PlayerId p) {
    static const char* const kName = "copsOnHim(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (p->mActivity == AI_Player::kActivityRacing) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    std::vector<PlayerId> cops;
    CollectChasers(cops, kRolePolice, p);
    for (size_t k = 0; k < 2 && k < cops.size(); ++k) {
        const PlayerId cop = cops[k];
        TraceToPosition(cop, p->mPosition, DsstData::kDestChase);
        if (RouteHasNoBorderNode(cop)) {
            cop->mChaseTarget = p;
        } else {
            RetraceToRandomNode(cop, GetPlayerCurrentNodeById(cop));
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x40AB30 - два ближайших мафиози (тип 6) идут к игроку и начинают
// погоню.
void MafiaOnHim(PlayerId p) {
    static const char* const kName = "mafiaOnHim(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (p->mActivity == AI_Player::kActivityRacing) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    std::vector<PlayerId> mafia;
    CollectChasers(mafia, kRoleMafia, p);
    for (size_t k = 0; k < 2 && k < mafia.size(); ++k) {
        const PlayerId chaser = mafia[k];
        TraceToPosition(chaser, p->mPosition, DsstData::kDestChase);
        chaser->mChaseTarget = p;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x40A2D0 - перепланировать всех гонщиков пула.
static void RetraceAllCompetitors() {
    for (PlayerId q = gPlayersPool.begin(); q != gPlayersPool.end(); ++q) {
        RetraceCompetitorRegular(q);
    }
}

// 0x40AFB0 - запись пересекла границу региона: в карьере обнулить
// полицейское обвинение и штрафы за скорость, светофор и подкуп (контрабанда и
// угнанный тягач остаются) и, если полицейских обвинений больше нет, отпустить её
// преследователей-копов (ближе 300 м к центру активности AI - срок 120 с);
// затем kVrMsgRegionCrossed.
static void ReleaseChasers(PlayerId p) {
    if (gGameMode != kGameModeCareer) {
        return;
    }
    AI_Player& ai                          = *p;
    ai.mGuilt.mRedLightFine                = 0.0;
    ai.mGuilt.mPoliceCharge.mAmount        = 0.0;
    ai.mGuilt.mPoliceCharge.mViolationMask = 0;
    ai.mGuilt.mBriberyFine                 = 0.0;
    ai.mGuilt.mSpeedingFine                = 0.0;
    RefreshPlayerFlags(p);
    // "Есть розыск" - ordered > 0
    if (!(ai.mGuilt.mPoliceCharge.mAmount > 0.0) && ai.mGuilt.mHasContraband == 0 && !(ai.mGuilt.mSpeedingFine > 0.0) &&
        !(ai.mGuilt.mRedLightFine > 0.0) && !(ai.mGuilt.mBriberyFine > 0.0) && ai.mGuilt.mIsTractorStolen == 0) {
        for (PlayerId q = gPlayersPool.begin(); q != gPlayersPool.end(); ++q) {
            if (q->mRole != kRolePolice || q->mChaseTarget != p) {
                continue;
            }
            q->mChaseTarget = gPlayersPool.end();
            // NaN тоже "близко"
            if (!(Distance(GetPlayerPos(q), gAiActivityCenter) >= 300.0)) {
                SetPlayerExpiry(*q, 120.0);
            }
        }
    }
    VrPlayerMessage(p, kVrMsgRegionCrossed, nullptr);
}

void OnNodePass(PlayerId player, NodeId node, dVector3 direction) {
    static const char* const kName =
        "onNodePass(PlayerId player, NodeId node, dvector3 direction)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (node == -1) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }

    AI_Player& ai       = *player;
    NodeEvent* const ev = gNodes[node]->mNodeEvent;
    achievements::OnNodePass(player, node);
    if (ev && (ev->mType & NodeEvent::kStateBorder) != 0) {
        ReleaseChasers(player);
    }
    if (ai.mRole == kRoleHuman) {
        if (gGameMode == kGameModeCareer) {
            // Уровни розыска - ordered > 0
            if (ai.mGuilt.mPoliceCharge.mAmount > 0.0 || ai.mGuilt.mHasContraband != 0 || ai.mGuilt.mSpeedingFine > 0.0 ||
                ai.mGuilt.mRedLightFine > 0.0 || ai.mGuilt.mBriberyFine > 0.0 || ai.mGuilt.mIsTractorStolen != 0) {
                CopsOnHim(player);
            }
            if (ai.mGuilt.mMafiaDebt.mAmount > 0.0 || ai.mGuilt.mHasMafiaCargo != 0) {
                MafiaOnHim(player);
            }
        }
        if (ev && (ev->mType & NodeEvent::kStateBorder) == 0) {
            const double dot = (ev->mDir.z * direction.z + ev->mDir.y * direction.y) + ev->mDir.x * direction.x;
            if (dot > 0.0 && std::fabs(ev->mLastShownTime - GetAiGameTime()) > 8.0) {
                ShowSomeMessageToPlayer(ev->mMessage.data());
                ev->mLastShownTime = GetAiGameTime();
            }
        }
        if (gGameMode == kGameModeCareer) {
            RetraceAllCompetitors();
        }
    }

    if (gGameMode == kGameModeCareer || gGameMode == kGameModeRaces) {
        if (ai.mActivity == AI_Player::kActivityRacing && ai.mRole != kRoleHuman && ai.mRaceSubstage >= AI_Player::kRaceSubstageToFinish) {
            char name[32];
            std::sprintf(name, "finish%d_all", gRaceStage);
            if (std::strcmp(name, GetNodeName(node)) == 0) {
                FinishRacingPlayer(player);
            }
        }
    }
    if (gGameMode == kGameModeTrial && ai.mActivity == AI_Player::kActivityRacing) {
        if (std::strncmp("fline1", GetNodeName(node), 6) == 0) {
            if (ai.mRole != kRoleHuman) {
                FinishRacingPlayer(player);
            }
        } else if (std::strncmp("check1", GetNodeName(node), 6) == 0 && ai.mRole != kRoleHuman) {
            ai.mRaceSubstage = AI_Player::kRaceSubstageTrialCheckpoint;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Наём водителя в парковку.

// 0x418B00 - удалённость точки ref от занятых точек парковки: минимум
// расстояний между их узлами, старт 1e6.
static double ParkingPointClearance(const ParkingPoint* ref, const std::vector<ParkingPoint>& points) {
    double best       = 1000000.0;
    const dVector3& r = gNodes[ref->mNodeId]->mPos;
    for (const ParkingPoint& pt : points) {
        if (pt.mPlayer == gPlayersPool.end()) {
            continue;
        }
        const double d = Distance(r, gNodes[pt.mNodeId]->mPos);
        if (best > d) {
            best = d;
        }
    }
    return best;
}

// По возрастанию удалённости от занятых.
static void SortByClearance(std::vector<ParkingPoint*>& points, const std::vector<ParkingPoint>& all) {
    std::stable_sort(points.begin(), points.end(), [&all](const ParkingPoint* a, const ParkingPoint* b) {
        return ParkingPointClearance(b, all) > ParkingPointClearance(a, all);
    });
}

// 0x4566F0 - свободные точки парковки не ближе distance к центру активности
// AI, подходящие роду витрины kind (kDealerStockNew - без kFlagShop,
// kFlagStolenLot и kFlagUsedLot, kDealerStockUsed - с kFlagUsedLot,
// kDealerStockStolen - с kFlagStolenLot).
static void CollectFreeParkingPoints(std::vector<ParkingPoint*>& out, ParkingData* park, int32 kind, double distance) {
    for (ParkingPoint& pt : park->mPoints) {
        // Ближе distance и NaN отсекаются
        if (!(Distance(gNodes[pt.mNodeId]->mPos, gAiActivityCenter) >= distance)) {
            continue;
        }
        bool take = false;
        if (kind == kDealerStockNew) {
            take = (pt.mFlags & (ParkingPoint::kFlagShop | ParkingPoint::kFlagStolenLot | ParkingPoint::kFlagUsedLot)) == 0 && pt.mPlayer == gPlayersPool.end();
        } else if (kind == kDealerStockUsed) {
            take = (pt.mFlags & ParkingPoint::kFlagUsedLot) != 0 && pt.mPlayer == gPlayersPool.end();
        } else if (kind == kDealerStockStolen) {
            take = (pt.mFlags & ParkingPoint::kFlagStolenLot) != 0 && pt.mPlayer == gPlayersPool.end();
        } else {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 4661, "Internal error 3019", gPoolFreeListsText, gPoolFreeListsText);
        }
        if (take) {
            out.push_back(&pt);
        }
    }
}

// 0x418BA0 - случайная парковка (жребий gAiRan3) со свободной
// точкой, до 1000 попыток; точка - самая удалённая от занятых.
static ParkingId PickRandomFreeParkingPoint(int32* pointIndex) {
    for (int32 attempt = 0; attempt < 1000; ++attempt) {
        const uint32 count = static_cast<uint32>(gParkings.size());
        const uint32 index = gAiRan3.Next() % count;
        ParkingData* park  = gParkings[index];
        std::vector<ParkingPoint*> freePoints;
        for (ParkingPoint& pt : park->mPoints) {
            if (pt.mPlayer == gPlayersPool.end()) {
                freePoints.push_back(&pt);
            }
        }
        if (!freePoints.empty()) {
            SortByClearance(freePoints, park->mPoints);
            *pointIndex = static_cast<int32>(freePoints.back() - park->mPoints.data());
            return ParkingId(static_cast<int32>(index));
        }
    }
    AimsFatal(0, 100, kAiMainFile, kAiMainId, 4618, "AI_Parking place limit exhausted", gPoolFreeListsText, gPoolFreeListsText);
}

// 0x418E80 - парковка с наименьшей занятостью среди тех, где есть подходящая
// свободная точка (самая удалённая от занятых); если в выбранной точки не
// нашлось - случайная, нет вовсе - фатальный ассерт.
ParkingId FindAppropriateParkingPlace(int32* pointIndex, const DealerStock* stock, double distance) {
    static const char* const kName =
        "findAppropriateParkingPlace(int & index, ParkingData & parkingData, double distance)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    int32 best        = -1;
    int32 minOccupied = 1000;
    for (size_t i = 0; i < gParkings.size(); ++i) {
        ParkingData* park = gParkings[i];
        std::vector<ParkingPoint*> candidates;
        CollectFreeParkingPoints(candidates, park, stock->mKind, distance);
        if (!candidates.empty()) {
            const int32 occupied = park->mOccupiedCount;
            if (minOccupied > occupied && static_cast<uint32>(occupied) < park->mPoints.size()) {
                minOccupied = occupied;
                best        = static_cast<int32>(i);
            }
        }
    }

    if (best == -1) {
        char text[128];
        std::sprintf(text, "(%d %d %d %d)", stock->mKind, stock->mLimit, stock->mOnSale, stock->mTotal);
        AimsFatal(0, 1, kAiMainFile, kAiMainId, 4724, "Internal error 07467", text, gPoolFreeListsText);
    }

    ParkingId result;
    {
        ParkingData* park = gParkings[static_cast<size_t>(best)];
        std::vector<ParkingPoint*> candidates;
        CollectFreeParkingPoints(candidates, park, stock->mKind, distance);
        if (candidates.empty()) {
            result = PickRandomFreeParkingPoint(pointIndex);
        } else {
            SortByClearance(candidates, park->mPoints);
            *pointIndex = static_cast<int32>(candidates.back() - park->mPoints.data());
            result      = ParkingId(best);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}

// 0x4192A0 - перевести запись в наёмные водители (род 0x101,
// ++gRentedVehicleCount) и провести её к свободной точке парковки (витрина новых).
static void GoHireIt(PlayerId player) {
    static const char* const kName = "goHireIt(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *player;
    if (!PlayerOrders(ai).empty()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 4914, "Internal error 742", gPoolFreeListsText, gPoolFreeListsText);
    }
    ai.mHops.clear();
    ai.mNeedsFullMpState = 1;
    ReleaseRaceRecordByNode(player);
    ai.mActivity = AI_Player::kActivityForHire;
    ++gRentedVehicleCount;

    ParkingId parkId(-1);
    int32 pointIndex = -1;
    while (ai.mHops.empty()) {
        parkId             = FindAppropriateParkingPlace(&pointIndex, &gDealerStocks[kDealerStockNew], 0.0);
        const int32 nodeId = gParkings[parkId]->mPoints[pointIndex].mNodeId;
        TraceToPosition(player, PositionId(nodeId), DsstData::kDestTravel);
    }

    PositionId check = ai.mPosition;
    if (!check.IsValid()) {
        AimsInvalidId(4934, ai.mPosition);
    }
    AssertPositionRanges(ai.mPosition, 4934);

    ai.mParkingId      = parkId;
    ai.mParkingPointId = pointIndex;
    if (gParkings[parkId]->mPoints[pointIndex].mPlayer != gPlayersPool.end()) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 4940, "Internal error 97726", gPoolFreeListsText, gPoolFreeListsText);
    }
    gParkings[parkId]->mPoints[pointIndex].mPlayer = player;
    gParkings[parkId]->mPoints[pointIndex].mFlags |= ParkingPoint::kFlagForHire;
    ++gParkings[parkId]->mOccupiedCount;

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x416750 - гейт перед ActOnArrival: не главный игрок, скорость не скрыта и
// вектор целей маршрута пуст.
static uint8 ShouldActOnArrival(PlayerId p) {
    if (p->mRole == kRoleHuman) {
        return 0;
    }
    if ((p->mFlags & AI_Player::kFlagHeld) != 0) {
        return 0;
    }
    return p->mDests.empty() ? 1 : 0;
}

// 0x477830 - выдать записи count лицензий сроком duration секунд;
// отметки упорядочиваются по убыванию даже при count <= 0.
void AddPlayerLicences(PlayerId p, double duration, int32 count) {
    AI_Player& ai = *p;
    for (int32 i = 0; i < count; ++i) {
        ai.mLicenceExpiries.push_back(AiRec08 {GetAiGameTime() + duration});
    }
    SortLicenceExpiriesDescending(ai.mLicenceExpiries);
}

// 0x404F80 - случайный город без kFlagSellsFuel и kFlagGasStation; такого нет
// - TownId(-1).
static TownId PickRandomOrderTown(Ran3State& gen) {
    const auto found = PickRandomIf(
        gTowns.begin(), gTowns.end(), [](const AI_Town* town) { return (town->mFlags & (AI_Town::kFlagSellsFuel | AI_Town::kFlagGasStation)) == 0; }, gen);
    if (found == gTowns.end()) {
        return TownId(-1);
    }
    return TownId(static_cast<int32>(found - gTowns.begin()));
}

// 0x419750 - куда отправить освободившуюся запись (только карьера):
// свободный дальнобойщик без заказов уходит в наёмные водители, пока есть
// места; иначе с шансом личности mOrderSeekChance - за ближайшим заказом, либо
// в случайную точку сети.
static void SendForSomething(PlayerId p) {
    static const char* const kName = "sendForSomething(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (gGameMode == kGameModeCareer) {
        AI_Player& ai = *p;
        bool hire     = false;
        if (gRentedVehicleCount < gCarsForHireCount && ai.mRole == kRoleTrucker && ai.mActivity == AI_Player::kActivityIdle &&
            IsUnemployedDriverRec(ai)) {
            hire = PlayerOrders(ai).empty();
        }
        if (hire) {
            GoHireIt(p);
        } else {
            // GetVrIdentity не проверяется на null
            const double chance = ai.GetVrIdentity()->mOrderSeekChance;
            const double draw   = static_cast<double>(gAiRan3.Next() % 1000000u);
            if (chance * 1000000.0 > draw) {
                SendForClosestOrder(p);
            } else {
                TraceToArbitraryDest(p, ai.mPosition);
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x419F20 - запись дошла до конца маршрута при пустых целях:
// финиш гонщика (подэтап 10 - сообщение 11, лицензии, снятие с гонки), затем
// по роду записи - уход наёмной машины на стоянку, погрузка/сдача заказа
// дальнобойщика с выдачей новой работы либо маршрут к случайному узлу.
static void ActOnArrival(PlayerId p) {
    static const char* const kName = "actOnArrival(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    auto complete = [] {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
    };

    if (IsPlayerIdInvalid(p)) {
        AimsPlayerAssert(5135);
    }
    AI_Player& ai = *p;
    if (ai.mRole == kRoleHuman) {
        complete();
        return;
    }
    if (ai.mRole == kRoleGhost) {
        TraceToArbitraryDest(p, ai.mPosition);
        complete();
        return;
    }

    if (gGameMode == kGameModeRaces || (gGameMode == kGameModeCareer && ai.mActivity == AI_Player::kActivityRacing)) {
        if (ai.mRaceSubstage > AI_Player::kRaceSubstageFinished) {
            complete();
            return;
        }
        if (ai.mRaceSubstage == AI_Player::kRaceSubstageFinished) {
            RaceResultMessage msg {};
            msg.mIntegrity = 1.0;
            msg.mPrize     = static_cast<double>(gAiRan3.Next() % 360u + 360u);
            if ((ai.mFlags & AI_Player::kFlagRacing) != 0) {
                ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
            }
            msg.mRaceTime = ai.mRaceElapsedTime;
            if (gCompetitionArrivals != 0 || gCompetitionPlayers.empty()) {
                ai.mWinStreak = 0;
            } else {
                ++ai.mWinStreak;
                const int32 n = ai.mWinStreak;
                msg.mFlags |= n <= 1 ? RaceFinishReport::kFlagWin : RaceFinishReport::kFlagWin | RaceFinishReport::kFlagWinStreak;
                msg.mArrivalCount = n;
                int32 bonus       = static_cast<int32>(std::sqrt(static_cast<double>(n + 1)));
                if (bonus > 3) {
                    bonus = 3;
                }
                msg.mBonus = bonus;
                AddPlayerLicences(p, msg.mPrize, bonus);
            }
            if (ai.mRole != kRoleHuman) {
                VrPlayerMessage(p, kVrMsgRaceFinish, &msg);
            }
            ++ai.mRaceSubstage;
            if (IsCompetitor(p)) {
                ++gCompetitionArrivals;
                DropFromCompetition(p);
                DisplayScreenMessage(FindAiMessage("COMPETITOR_ARRIVED"));
                achievements::OnCompetitorArrived();
            }
            if (!IsLocalHuman(p)) {
                DropPlayerFromRace(p);
            }
            if (gGameMode != kGameModeCareer && !IsLocalHuman(p)) {
                SetPlayerNoExpiry(&ai);
            }
            if (gGameMode == kGameModeCareer && !IsLocalHuman(p)) {
                DropPlayerFromRace(p);
                ai.mActivity = AI_Player::kActivityIdle;
                StopPlayerFor(p, 20.0);
                TraceToArbitraryDest(p, ai.mPosition);
                ai.mRaceSubstage = 0;
                RefreshPlayerFlags(p);
                EndRaceIfNoRacers();
                complete();
                return;
            }
        }
    }

    if (gGameMode == kGameModeTrial && ai.mRaceSubstage < AI_Player::kRaceSubstageReported) {
        if (ai.mRole != kRoleHuman) {
            VrPlayerMessage(p, kVrMsgRaceFinish, nullptr);
        }
        ai.mRaceSubstage = AI_Player::kRaceSubstageReported;
        if (!IsLocalHuman(p)) {
            if (IsCompetitor(p)) {
                ++gCompetitionArrivals;
                DropFromCompetition(p);
                DisplayScreenMessage(FindAiMessage("COMPETITOR_ARRIVED"));
                achievements::OnCompetitorArrived();
            }
            DropPlayerFromRace(p);
            SetPlayerNoExpiry(&ai);
        }
    }

    VrPlayerMessage(p, kVrMsgNodePassed, nullptr);
    if (VrPlayerMessage(p, kVrMsgRetraceToCheckpoint, nullptr) == 0) {
        complete();
        return;
    }
    if (gGameMode == kGameModeRaces || (gGameMode == kGameModeCareer && ai.mActivity == AI_Player::kActivityRacing)) {
        UpdateAdvancementRace(p);
        complete();
        return;
    }
    if (gGameMode == kGameModeTrial) {
        complete();
        return;
    }

    const int32 kind = ai.mActivity;
    if (kind == AI_Player::kActivityOnSale) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 5270, "Internal error 073415", gPoolFreeListsText, gPoolFreeListsText);
    } else if (kind == AI_Player::kActivityForHire) {
        ai.mFlags |= AI_Player::kFlagForHire;
        StopPlayerFor(p, static_cast<double>(gAiRan3.Next() % 1500u + 1200u));
        if (static_cast<uint32>(ai.mParkingId) < gParkings.size()) {
            ParkingData* const parking = gParkings[static_cast<size_t>(ai.mParkingId)];
            if (static_cast<uint32>(ai.mParkingPointId) < parking->mPoints.size()) {
                parking->mPoints[static_cast<size_t>(ai.mParkingPointId)].mFlags |= ParkingPoint::kFlagForHire;
            }
        }
        ++gRacerCount;
        if (gRacerCount > gCarsForHireCount - 2) {
            // Случайная наёмная машина, чей простой истёк
            const PlayerId expired = PickRandomIf(
                gPlayersPool.begin(), gPlayersPool.end(), [](const AI_Player& rec) {
                    // Истёк при ordered now >= mHoldUntilTime
                    return rec.mActivity == AI_Player::kActivityForHire && (rec.mFlags & AI_Player::kFlagHeld) != 0 && GetAiGameTime() >= rec.mHoldUntilTime;
                },
                gAiRan3);
            if (expired != gPlayersPool.end()) {
                CancelSellingOrHiring(expired);
            }
        }
    } else if (ai.mRole == kRoleTrucker) {
        if (kind == AI_Player::kActivityDelivering) {
            if (!GetAiPlayerVehData(&ai)) {
                ai.mActivity = AI_Player::kActivityIdle;
                SendForSomething(p);
            } else {
                double quantity = -1000000.0;
                int32 orderId   = -1;
                // Заказ с городом назначения вне реестра не разгружается.
                if (const AI_Town* const destTown = FindTownByIndex(GetAiPlayerVehData(&ai)->mDestTownId)) {
                    LoadTownOrder(p, destTown->mTownId, 0, &quantity, &orderId);
                }
                ai.mActivity = AI_Player::kActivityIdle;
                StopPlayerFor(p, 1.0);
                SendForSomething(p);
                RefreshPlayerFlags(p);
            }
        } else if (kind == AI_Player::kActivityToOrder) {
            double quantity = 1000000.0;
            int32 orderId   = -1;
            LoadTownOrder(p, ai.mTargetTownId, ai.mTargetTownNodeIdx, &quantity, &orderId);
            if (!GetAiPlayerVehData(&ai)) {
                SendForClosestOrder(p);
            } else {
                TraceToOwnOrderTown(p);
                ai.mActivity = AI_Player::kActivityDelivering;
            }
            StopPlayerFor(p, 1.0);
        } else {
            // Города не нашлось - как "в городе нет заказа".
            const AI_Town* const town = FindTownByIndex(PickRandomOrderTown(gAiRan3));
            ai.mTargetTownNodeIdx     = -1;
            if (town) {
                ai.mTargetTownId      = town->mTownId;
                ai.mTargetTownNodeIdx = PickOrderInTown(p, ai.mTargetTownId);
            }
            if (ai.mTargetTownNodeIdx == -1) {
                RetraceToRandomNode(p, GetPlayerCurrentNodeById(p));
            } else {
                TraceToOrderNumber(p, ai.mTargetTownId, static_cast<uint32>(ai.mTargetTownNodeIdx));
                ai.mActivity = AI_Player::kActivityToOrder;
            }
            StopPlayerFor(p, 1.0);
        }
    } else {
        RetraceToRandomNode(p, GetPlayerCurrentNodeById(p));
    }

    complete();
}

// 0x42A700 - развести записи одной полосы (mLaneSlot и бит 0 направления
// позиции совпадают), стоящие ближе 20 м: попарный толчок с джиттером gAiRan3,
// затем сдвиг каждой на 1 м вдоль дороги по знаку проекции толчка на касательную.
// Стековые массивы на 512 записей: переполнение не проверяется.
static void ProvideNoncontradictoryPositions() {
    static const char* const kName = "provideNoncontradictoryPositions()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player* players[512];
    dVector3 push[512];
    dVector3 pos[512];
    int32 count = 0;

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player* const ai = &*p;
        if (!ai) {
            continue;
        }
        if ((ai->mLaneSlot != AI_Player::kLaneSlotNone || ai->mRole == kRoleHuman) && !IsRouteFinished(ai)) {
            players[count++] = ai;
        }
    }

    for (int32 i = 0; i < count; ++i) {
        const AI_Player* const ai = players[i];
        pos[i]                    = (ai->mFlags & AI_Player::kFlagVrDriven) ? ai->mCabPos : ai->mPositionCoords;
        push[i].x                 = 0.0;
        push[i].y                 = 0.0;
        push[i].z                 = 0.0;
    }

    for (int32 i = 0; i < count; ++i) {
        for (int32 j = 0; j < i; ++j) {
            const AI_Player* const a = players[i];
            const AI_Player* const b = players[j];
            if (!SharesLane(*a, *b)) {
                continue;
            }
            dVector3 d;
            d.x              = pos[i].x - pos[j].x;
            d.y              = pos[i].y - pos[j].y;
            d.z              = pos[i].z - pos[j].z;
            const double len = d.Length();
            // Ближе kLaneSpacing (и NaN)
            if (!(len >= kLaneSpacing)) {
                // Нормировка только при len > 1e-6
                if (len > 0.000001) {
                    const double inv = 1.0 / len;
                    d.x              = inv * d.x;
                    d.y              = d.y * inv;
                    d.z              = d.z * inv;
                }
                gAiRan3.Next();
                gAiRan3.Next();
                const double jitter = static_cast<double>(gAiRan3.Next() % 100u) * 0.00001;
                d.x                 = jitter + d.x;
                d.y                 = jitter + d.y;
                d.z                 = jitter + d.z;
                push[i].x           = d.x + push[i].x;
                push[i].y           = d.y + push[i].y;
                push[i].z           = d.z + push[i].z;
                push[j].x           = push[j].x - d.x;
                push[j].y           = push[j].y - d.y;
                push[j].z           = push[j].z - d.z;
            }
        }
    }

    for (int32 k = 0; k < count; ++k) {
        AI_Player* const ai = players[k];
        if ((ai->mFlags & AI_Player::kFlagVrDriven) != 0 || IsRouteFinished(ai)) {
            continue;
        }
        dVector3 t       = GetRoadTangentD(ai->mPosition);
        const double inv = 1.0 / t.Length();
        t.x              = inv * t.x;
        t.y              = t.y * inv;
        t.z              = t.z * inv;
        double shift     = (push[k].z * t.z + push[k].x * t.x) + push[k].y * t.y;
        // Отрицательный и NaN -> -1, положительный -> +1, ровно ноль - без сдвига
        if (!(shift >= 0.0)) {
            shift = -1.0;
        } else if (shift > 0.0) {
            shift = 1.0;
        } else if (!(shift < 0.0 || shift > 0.0)) {
            continue;
        }
        AdvancePlayer(ai->mThePool, &shift);
        pos[k] = GetCoordinatesByPosIdD(ai->mPosition);
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// Уволить водителя, которому фирма не может заплатить; главному
// игроку-нанимателю - сообщение.
static void DismissUnpaidDriver(PlayerId driver) {
    const PlayerId employer = driver->mEmployer;
    FirePlayer(employer, driver, 0);
    if (employer->mRole == kRoleHuman && (employer->mFlags & AI_Player::kFlagRemoteOwned) == 0) {
        ShowSomeMessageToPlayer(FindAiMessage("NO_MONEY_FOR_ADVANCE"));
    }
}

// 0x424190 - за шаг dt: путь каждой записи, аванс наёмного водителя и
// его доплата из кассы фирмы, путевые расходы тягача, сглаженная скорость.
static void CalculatePlayerSpeedsAndFares() {
    static const char* const kName = "calculatePlayerSpeedsAndFares()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    const double dt = GetAiGameTime() - gPrevTickTime;
    // Шаг меньше 1e-6 и NaN - выход
    if (!(dt >= 0.000001)) {
        StateDumpMark("\r\nCOMPL:");
        gStateDumpFile.WriteString(kName);
        return;
    }
    const int32 ticks = static_cast<int32>(dt * 100.0);

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        AI_Player& ai      = *p;
        const dVector3 pos = GetCoordinatesByPosIdD(ai.mPosition);
        dVector3 step;
        step.x       = pos.x - ai.mPrevPosX;
        step.y       = pos.y - ai.mPrevPosY;
        step.z       = pos.z - ai.mPrevPosZ;
        ai.mPrevPosX = pos.x;
        ai.mPrevPosY = pos.y;
        ai.mPrevPosZ = pos.z;

        if (gGameMode == kGameModeCareer && (ai.mFlags & AI_Player::kFlagEmployed) != 0) {
            const double dist  = step.Length();
            ai.mAdvanceBalance = ai.mAdvanceBalance - GetPlayerPayRate(ai) * dist * 0.001;
            // Аванс исчерпан (и NaN)
            if (!(ai.mAdvanceBalance >= 0.0)) {
                AI_Player& employer = *ai.mEmployer;
                // Равенство и NaN - доплата
                if (GetPlayerPayRate(ai) * 10.0 > employer.mMoney) {
                    DismissUnpaidDriver(p);
                } else {
                    const double rate    = GetPlayerPayRate(ai);
                    ai.mPayRate          = rate;
                    employer.mMoney      = employer.mMoney - rate * 10.0;
                    const double advance = ai.mPayRate * 10.0;
                    ai.mAdvanceBalance   = advance + ai.mAdvanceBalance;
                    ai.mMoney            = advance + ai.mMoney;
                    ai.mEmployeeProfit   = ai.mEmployeeProfit - advance;
                }
            }
        }

        const int32 tractorId = ai.mRole == kRoleTrucker ? ai.mTractorOrders->mId.mId : -1;
        if (static_cast<uint32>(tractorId) < gEVehicles.size()) {
            const EVehicle* const type = gEVehicles[static_cast<size_t>(tractorId)];
            const double fuelRate      = gTechData[type->mTechIndex].mTopSpeedFuelConsumption;
            const double dist          = step.Length();
            if (ai.mEmployer == gPlayersPool.end()) {
                ai.mMoney = ai.mMoney - dist * fuelRate * 0.002;
            } else {
                AI_Player& employer = *ai.mEmployer;
                const double cost   = fuelRate * dist * 0.00002;
                employer.mMoney     = employer.mMoney - cost;
                ai.mEmployeeProfit  = ai.mEmployeeProfit - cost;
                // Касса ушла в минус (и NaN)
                if (!(employer.mMoney >= 0.0)) {
                    DismissUnpaidDriver(p);
                }
            }
        }

        const double speed = step.Length() / dt;
        // Скорость ниже 100 и NaN идут в фильтры
        if (!(speed >= 100.0)) {
            for (int32 n = ticks - 1; n > 0; --n) {
                ai.mSmoothedSpeedFilter.Step(speed);
                ai.mSpeedFilter.Step(speed);
            }
            ai.mSmoothedSpeed = ai.mSmoothedSpeedFilter.Step(speed);
            ai.mSpeed         = ai.mSpeedFilter.Step(speed);
            const double inv  = 1.0 / dt;
            ai.mVelocity.x    = inv * step.x;
            ai.mVelocity.y    = step.y * inv;
            ai.mVelocity.z    = step.z * inv;
        }
        if (ai.mRole == kRoleHuman) {
            gMainPlayerSmoothedSpeed = ai.mSmoothedSpeed;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x42D1B0 - игрок (mRole 1) копит AABB пройденного по текущей
// дороге (mRoadBoxMinX..mRoadBoxMaxZ, дорога - mRoadBoxRoadId); дорога без бита 0x200,
// чья диагональ AABB меньше 1.2 диагонали пройденного, открывается
// (mFlags |= 0x200, отметка на карте).
static void UpdatePlayerBoxes() {
    static const char* const kName = "updatePlayerBoxes()";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if (p->mRole != kRoleHuman) {
            continue;
        }
        const PositionId pos = p->mPosition;
        const int32 roadId   = pos.mRoadId;
        if (roadId == -1) {
            continue;
        }
        AI_Player& ai      = *p;
        const dVector3 cab = GetPlayerPos(p);
        if (ai.mRoadBoxRoadId != roadId) {
            ai.mRoadBoxRoadId = roadId;
            ai.mRoadBoxMinX   = cab.x;
            ai.mRoadBoxMinY   = cab.y;
            ai.mRoadBoxMinZ   = cab.z;
            ai.mRoadBoxMaxX   = cab.x;
            ai.mRoadBoxMaxY   = cab.y;
            ai.mRoadBoxMaxZ   = cab.z;
            continue;
        }
        // NaN в min пишется, в max - нет
        if (!(cab.x >= ai.mRoadBoxMinX)) {
            ai.mRoadBoxMinX = cab.x;
        }
        if (!(cab.y >= ai.mRoadBoxMinY)) {
            ai.mRoadBoxMinY = cab.y;
        }
        if (!(cab.z >= ai.mRoadBoxMinZ)) {
            ai.mRoadBoxMinZ = cab.z;
        }
        if (cab.x > ai.mRoadBoxMaxX) {
            ai.mRoadBoxMaxX = cab.x;
        }
        if (cab.y > ai.mRoadBoxMaxY) {
            ai.mRoadBoxMaxY = cab.y;
        }
        if (cab.z > ai.mRoadBoxMaxZ) {
            ai.mRoadBoxMaxZ = cab.z;
        }
        if (gRoads[ai.mRoadBoxRoadId]->mFlags & dRoad::kFlagDiscovered) {
            continue;
        }
        const double bx             = ai.mRoadBoxMinX - ai.mRoadBoxMaxX;
        const double by             = ai.mRoadBoxMinY - ai.mRoadBoxMaxY;
        const double bz             = ai.mRoadBoxMinZ - ai.mRoadBoxMaxZ;
        const double boxDiag        = std::sqrt((bx * bx + by * by) + bz * bz);
        const dRoad* road           = gRoads[ai.mRoadBoxRoadId];
        const double roadDiag       = Distance(road->mBBoxMin, road->mBBoxMax);
        const dRoadSegmentBase* seg = gRoads[roadId]->mSegments[pos.mSegmentId];
        if ((seg->mFlags & dRoadSegmentBase::kFlagHighway) == 0 && boxDiag * 1.2 > roadDiag) {
            gRoads[ai.mRoadBoxRoadId]->mFlags |= dRoad::kFlagDiscovered;
            gMap.MarkRoadDiscovered(ai.mRoadBoxRoadId);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x42D940

void updateWorld() {
    DumpMainPlayerPos();

    // Кэш времени сессии обновляется первым, флаг планировщика - до чтения
    // времени AI.
    gAiTimeCache           = FetchGameTimeFromTheGame();
    gJobScheduler.mPending = 1;

    const double now = GetAiGameTime();
    gCurTickTime     = now;
    gDouble68D1B0    = now - gSessionStartTime;

    ValidatePlayerRecords();

    // Опорная точка активности AI едет за кабиной главного игрока; без него
    // остаётся прошлой.
    PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end()) {
        const AI_Player& ai = *mainPlayer;
        gAiActivityCenter.x = ai.mCabPos.x;
        gAiActivityCenter.y = ai.mCabPos.y;
        gAiActivityCenter.z = ai.mCabPos.z;
    }

    ++gDword68D154;                  // читателей нет
    if (gByte66C60A) {
        gLoadEntitiesThrottle = 200; // ближайший проход полный
        xLoadEntities();
        gByte66C60A = 0;
    }

    gJobScheduler.RunDueJob();
    killDelayedPlayers();
    if (!gIsMultiplayerRunning) {
        SpawnInitialPlayers();
    }

    // ++p строго после тела: удаление текущей записи в теле даёт чтение
    // освобождённой памяти.
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if (gIsMultiplayerRunning) {
            if ((p->mFlags & AI_Player::kFlagRemoteOwned) != 0) {
                continue;
            }
        }

        ProcessMove(p);

        if (gGameMode == kGameModeCareer) {
            ExpirePlayerLicences(p);
        }
        if (gGameMode == kGameModeRaces || (gGameMode == kGameModeCareer && p->mActivity == AI_Player::kActivityRacing)) {
            UpdateAdvancementRace(p);
        }
        if (gGameMode == kGameModeTrial) {
            UpdateAdvancementTrial(p);
        }

        ActOnSemiArrival(p);
        if (ShouldActOnArrival(p)) {
            ActOnArrival(p);
        }
    }

    ProvideNoncontradictoryPositions();
    if (gGameMode == kGameModeCareer) {
        checkRaceTimeLimit();
    }
    CalculatePlayerSpeedsAndFares();
    xLoadEntities();
    if (gGameMode == kGameModeCareer) {
        updateAdvancementsRegular();
    }
    reportCompetitionState();
    UpdatePlayerRooms();
    UpdatePlayerBoxes();
    SyncMultiplayerData();

    // Копия побитовая.
    gPrevTickTime = gCurTickTime;
}
