#include "game/ai/GameplayEvent.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "core/StringHelpers.h"
#include "game/achievements/Achievements.h"
#include "game/ai/AiSchemeLoad.h" // FindAiMessage
#include "game/ai/AiWorldStart.h" // gRaceState, gByte68D188
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/ai/RacePlayerEvents.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/config/GameCnfLoad.h" // gGameMode
#include "game/core/Ran3.h"
#include "game/core/TheGame.h"
#include "game/economy/LoadOrder.h"
#include "game/economy/OrderInfo.h"
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/Service.h"     // GetVehicleSystemsState
#include "game/economy/VehicleOrders.h"
#include "game/effects/AEffects.h"    // gEffectsFrozen
#include "game/items/MovingItem.h"
#include "game/items/VrItems.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/TaskInfo.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/TaskTrafficLight.h"
#include "game/tasks/TaskTrfLights.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/tasks/wipers/TaskWipers.h"
#include "game/vehicle/PassCar.h" // gTicketSpeedLimit, gTicketSpeed
#include "game/vehicle/Pursuit.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGuilt.h" // IsPoliceWitnessNear
#include "game/vehicle/carv/Car_V.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"
#include "net/InetMessage.h"
#include "ui/Locale.h"
#include "ui/hud/HudDraw.h" // gPendingMovieRequest
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameService.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// 0x6F3414 - нажата клавиша действия в этом кадре; гасят потребители.
int32 gActionKeyPressed = 0;
// 0x6F3420 - запрос сцепки с полуприцепом.
int32 gHitchRequest = 0;
// 0x6F3430 - момент (мс, GameTimeMs) открытия панели F3.
double gHudF3OpenTime = 0.0;
// 0x6F34E8 - громкость прибоя.
double gSeaSoundLevel = 0.0;

namespace {

// 0x6F341C - взводит аркадный ремонт (бит 0x8000); читателей в образе нет.
int32 gArcadeRepairFlags = 0;
// 0x6F34F0 - защёлка светофора/свидетеля события 0x1D.
int32 gRedLightLatch = 0;

// Усечение через int64, берётся младший dword.
int32 Ftol(double v) {
    return static_cast<int32>(static_cast<int64>(v));
}

// --- Финиш ----------------------------------------------------------------------

// 0x426D00 - "YOU_CAME_<место>" в пейджер.
void ShowPlayerFinishMessage(int32 place) {
    char text[128];
    sprintf(text, "YOU_CAME_%d", place);
    CopyString(text, FindAiMessage(text));
    ShowSomeMessageToPlayer(text);
}

// 0x426D50 - финиш записи в заезде: отчёт (код 11) с
// временем попытки, в карьере (gGameMode == kGameModeCareer) - приз 5000 и лицензии за
// зачётный финиш соревнования, снятие с гонки, у главного игрока - закрытие
// соревнования. Возврат всегда 0, вызыватель его не читает
void FinishPlayer(PlayerId player) {
    static const char kName[] = "finishPlayer(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsLocalHuman(player)) {
        ShowPlayerFinishMessage(gCompetitionArrivals);
    }

    RaceFinishReport report {};
    report.mResultFraction  = 1.0;
    report.mLicenceDuration = static_cast<double>(static_cast<int32>(gAiRan3.Next() % 360u + 360u));

    AI_Player& ai       = *player;
    ai.mRaceElapsedTime = GetAiGameTime() - ai.mRaceStartTime;
    report.mRaceTime    = ai.mRaceElapsedTime;

    if (gGameMode == kGameModeCareer) {
        if (gCompetitionArrivals == 0 && !gCompetitionPlayers.empty()) {
            const int32 wins = ++ai.mWinStreak;
            report.mWinCount = wins;
            report.mFlags |= wins <= 1 ? RaceFinishReport::kFlagWin : RaceFinishReport::kFlagWin | RaceFinishReport::kFlagWinStreak;
            int32 stars   = Ftol(sqrt(static_cast<double>(wins + 1)));
            report.mStars = stars;
            if (stars > 3) {
                stars         = 3;
                report.mStars = 3;
            }
            AddPlayerLicences(player, report.mLicenceDuration, stars);
            report.mPrize        = 5000.0;
            report.mResultIncome = 5000.0;
        } else {
            ai.mWinStreak = 0;
            report.mPrize = 0.0;
        }
        ai.mMoney = report.mPrize + ai.mMoney;

        // NaN-приз считается равным нулю
        if (IsLocalHuman(player) && !(report.mPrize == 0.0 || report.mPrize != report.mPrize)) {
            char text[128];
            FormatDataText(text, FindAiMessage("YOU_MADE"), static_cast<double>(Ftol(report.mPrize * 100.0)) * 0.01);
            ShowSomeMessageToPlayer(text);
        }
        VrPlayerMessage(player, kVrMsgRaceFinish, &report);
        // Ролик победы в гонке показывается только в одиночной игре
        if ((report.mFlags & RaceFinishReport::kFlagWin) && IsLocalHuman(player) && !gMenuControls->GetMultiplayerMode()) {
            achievements::OnRaceWon();
        }
    }
    if (gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
        VrPlayerMessage(player, kVrMsgRaceFinish, &report);
    }

    if (ai.mActivity == AI_Player::kActivityRacing) {
        DropPlayerFromRace(player);
    }
    if (IsLocalHuman(player)) {
        CloseCompetition();
        ai.mCompetitionSize  = 0;
        ai.mCompetitionPlace = 0;
        ai.mAnnouncedPlace   = -1;
    }
    EndRaceIfNoRacers();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// --- Листья -------------------------------------------------------------------

// 0x532CA0 - kEventJumpPoints: записи по 6 float (позиция, направление), за
// ними имя комнаты; новая группа перезаписывает таблицу целиком.
void UpdateJumpEventPoints(const ShapeParams* params, const Vector3* vehPos, JumpEventPoints* table) {
    if (!params || params->mFlags != kEventJumpPoints) {
        return;
    }
    const int32 group = params->mParam / 10;
    if (table->mGroup == group) {
        return;
    }
    table->mGroup = group;
    table->mCount = params->mParam - group * 10;
    if (table->mCount == 0) {
        return;
    }

    float bestDistSq = 10000000.0f;
    for (int32 i = 0; i < table->mCount; ++i) {
        table->mPos[i] = params->GetVector(6 * i);
        table->mDir[i] = params->GetVector(6 * i + 3);
        // dx и dy округляются до float, dz остаётся в double
        const float dx      = table->mPos[i].x - vehPos->x;
        const float dy      = table->mPos[i].y - vehPos->y;
        const double dz     = static_cast<double>(table->mPos[i].z) - vehPos->z;
        const double distSq = static_cast<double>(dx) * dx + static_cast<double>(dy) * dy + dz * dz;
        if (!(distSq >= bestDistSq)) {
            bestDistSq         = static_cast<float>(distSq);
            table->mNearestPos = table->mPos[i];
            table->mNearestDir = table->mDir[i];
        }
    }

    const int32 count = table->mCount;
    if ((params->mValueCount - 6 * count) * 4 == 0) {
        return;
    }
    const char* src = reinterpret_cast<const char*>(params->mValues) + count * 24;
    char name[0x3C];
    int32 len = 0;
    while (len < 32) {
        const char c = src[len];
        if (c == ' ' || c == '\0') {
            break;
        }
        name[len] = c;
        ++len;
    }
    name[len] = '\0';

    BlockBase* block = BlockContainer::FindBlockByName(nullptr, name);
    if (!block) {
        Vehicle* const veh = gViewerInstance->mAttachedVehicle;
        block              = veh ? veh->GetTaskBlock() : nullptr;
    }
    if (block) {
        std::strcpy(table->mRoomName, block->mName);
    }
}

// 0x438F90 - в режиме kGameModeTrial первый круг при главном игроке рода 5
// взводит ему kRaceSubstageTrialCheckpoint.
void MarkMainPlayerFirstLap(int32 lap) {
    if (gGameMode != kGameModeTrial || lap != 1) {
        return;
    }
    if (GetMainPlayer()->mActivity != AI_Player::kActivityRacing) {
        return;
    }
    GetMainPlayer()->mRaceSubstage = AI_Player::kRaceSubstageTrialCheckpoint;
}

// 0x5696B0 - строка в пейджер; задача-пейджер не проверяется.
void PushPagerText(const char* text) {
    gTaskPager->PushMessage(text);
}

void PlaySoundByName(const char* name) {
    NamedResourceStorage::GetByName<Sound>(name)->Play(0.5f, 0.5f);
}

// Ветка "пустая заправка/СТО": стоя на месте по клавише - открыть меню,
// иначе подсказка kStrStopForService, если строка сообщений свободна и меню не открыто.
template <typename MenuT>
void OfferServiceMenu(MenuT* menu) {
    if (gActionKeyPressed) {
        if (!(gViewerInstance->mAttachedVehicle->mCarData->mCurrentPlanarSpeed >= 0.5)) {
            menu->Preload();
            gTaskMess->mMessageState = TaskMess::kMessNone;
        }
        return;
    }
    if (gTaskMess && gTaskMess->GetState() == TaskMess::kMessNone && gGameApp.mInputScreen != menu) {
        gTaskMess->ShowMessage(TaskMess::kMessHint, BindKeyHints(GetLocaleString(kStrStopForService)).c_str());
    }
}

// --- case'ы HandleGameplayEvent ------------------------------------------------

// kEventRainShelter / kEventGlassShelter / kEventIndoor: дворники и капли на стекле
void SuppressWipersAndGlass(bool wipers) {
    if (wipers && gTaskWipers) {
        gTaskWipers->SetFlags(gTaskWipers->GetFlags() & ~(TaskWipersBase::kWipersRain | TaskWipersBase::kWipersRainNode));
    }
    if (gTaskWeather && gTaskWeather->mLightOnGlass) {
        gTaskWeather->mStateFlags |= TaskWeatherAndTime::kStateNoGlare;
    }
}

// kEventRaceLap
int32 OnRaceLap(const ShapeParams* pkt) {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    if (gRaceState != kRaceStateRunning) {
        return 1;
    }
    if ((GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagRacing) == 0) {
        return 1;
    }

    const int32 prevLap = gRaceOpt3;
    if (pkt->mParam == prevLap + 1) {
        MarkMainPlayerFirstLap(pkt->mParam);
        const int32 lap = pkt->mParam;
        gRaceOpt3       = lap;
        int32 lastLap   = 4;
        int32 needed    = 3;
        if (gMenuControls->GetMultiplayerMode() && gMenuHost->GetRaceType() == MenuHost::kRaceTrial) {
            needed  = 1;
            lastLap = 2;
        }
        if (lap == lastLap) {
            ++gRaceOpt4;
            if (gRaceOpt4 == needed) {
                gRaceOpt4 = 0;
                FinishPlayer(GetCurrentPlayerId());
            } else {
                ShowTaskMessage(TaskMess::kMessLaps, nullptr, gRaceOpt4, needed);
            }
            gRaceOpt3 = -1;
            return 1;
        }
        if (lap > 0) {
            ShowTaskMessage(TaskMess::kMessCheckpoint, nullptr, 0, 0);
        }
        return 1;
    }
    if (pkt->mParam == 2 && prevLap == 0) {
        ShowTaskMessage(TaskMess::kMessRouteBroken, nullptr, 0, 0);
    }
    return 1;
}

// kEventRefuel / kEventRefuelAlt
int32 OnRefuel() {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    if (!gMenuControls->GetArcarIni()) {
        OfferServiceMenu(gMenuInGameGas);
        return 1;
    }

    ResponseCurve& fuel   = gViewerInstance->mAttachedVehicle->mCarData->mFuelCurve;
    const double capacity = fuel.GetUpperKnot();
    const double missing  = (1.0 - fuel.GetFraction()) * capacity;
    if (!(missing > 5.0)) {
        return 1;
    }
    int32 cost         = Ftol(missing + missing);
    const double money = GetPlayerMoney(GetCurrentPlayerId());
    if (!(money > 1.0)) {
        return 1;
    }
    double unfilled = 0.0;
    if (static_cast<double>(cost) > money) {
        unfilled = missing - money * 0.5;
        cost     = Ftol(money);
    }
    fuel.SetCurveFraction(static_cast<float>(capacity - unfilled));
    SetPlayerMoney(GetCurrentPlayerId(), money - cost);

    char text[0x50];
    FormatDataText(text, GetLocaleString(kStrRefuelFee), cost);
    PushPagerText(text);
    PlaySoundByName("refuelSound");
    return 1;
}

// kEventRepair
int32 OnRepair() {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    OfferServiceMenu(gMenuInGameService);
    if (!gMenuControls->GetArcarIni()) {
        return 1;
    }

    gArcadeRepairFlags |= 0x8000;
    double wear = gViewerInstance->mAttachedVehicle->GetTotalWear();
    if (!(wear > 0.01)) {
        return 1;
    }
    const double money = GetPlayerMoney(GetCurrentPlayerId());
    int32 cost         = Ftol(wear * 5000.0);
    gViewerInstance->mAttachedVehicle->ResetMaterialCurve();
    gViewerInstance->mAttachedVehicle->ResetBrakeDamageCurve();
    double fee = 0.0;
    if (GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagDiscountedTractor) {
        fee = GetUnpaidDiscountFee(GetCurrentPlayerId());
    }
    const double total = fee + cost;

    float repair;
    if (!(money >= total)) {
        cost   = Ftol(money);
        repair = static_cast<float>(wear - money * 0.0002);
    } else {
        wear = wear + 0.1;
        cost = Ftol(total);
        if (GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagDiscountedTractor) {
            ShowSomeMessageToPlayer(GetLocaleString(kStrSoldUsedCar));
            ClearVehicleDiscountFlag(GetCurrentPlayerId());
        }
        repair = static_cast<float>(wear);
    }
    gViewerInstance->RepairAttachedVehicle(repair);

    // В мультиплеере ремонт бесплатный.
    if (!gMenuControls->GetMultiplayerMode()) {
        SetPlayerMoney(GetCurrentPlayerId(), money - cost);
        char text[0x50];
        FormatDataText(text, GetLocaleString(kStrRepairFee), cost);
        PushPagerText(text);
    }
    PlaySoundByName("repairSound");
    return 1;
}

// kEventTownOrder: склад города - разгрузка (mParam % 100 == 0) либо погрузка заказа
int32 OnTownOrder(const ShapeParams* pkt) {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    const int32 townVrIndex = pkt->mParam / 100;
    const int32 orderId     = pkt->mParam % 100;
    if (orderId == 0 && PlayerCanUnload(GetCurrentPlayerId(), townVrIndex)) {
        if (gViewerInstance->mAttachedVehicle->GetTrainCargoWeight() > 0.0f) {
            double quantity     = -10.0;
            int32 playerOrderId = 0;
            LoadTownOrder(GetCurrentPlayerId(), townVrIndex, orderId, &quantity, &playerOrderId);
            ApplyOrderCargoToVehicle();
            OpenHudF3Panel();
        }
        gTaskInfo->mPanelEvent = pkt->mFlags;
        gTaskInfo->mPanelParam = pkt->mParam;
        return 1;
    }

    OrderInfo info;
    GetTownOrderInfo(GetCurrentPlayerId(), townVrIndex, orderId, &info);
    if (info.mMerchId == -1) {
        return 1;
    }
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    if (gActionKeyPressed) {
        const float loaded = veh->GetTrainCargoWeight();
        if (veh->GetCargoPickLoadCur() > loaded) {
            const float volume = veh->GetCargoVolume();
            if (veh->GetCargoVolumeCapacity() > volume) {
                double quantity     = 10.0;
                int32 playerOrderId = 0;
                LoadTownOrder(GetCurrentPlayerId(), townVrIndex, orderId, &quantity, &playerOrderId);
                ApplyOrderCargoToVehicle();
                PlaySoundByName("orderSound");
                OpenHudF3Panel();
                gActionKeyPressed = 0;
            }
        }
    }
    if (gTaskMess && gTaskMess->GetState() == TaskMess::kMessNone) {
        gTaskMess->ShowMessage(TaskMess::kMessHint, BindKeyHints(GetLocaleString(kStrLoadUnloadHint)).c_str());
    }
    gTaskInfo->mPanelEvent = pkt->mFlags;
    gTaskInfo->mPanelParam = pkt->mParam;
    return 1;
}

// kEventPresentCargo: подбор груза-презента (контейнера) в 20 м от машины
int32 OnPresentCargo(const ShapeParams* pkt) {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    PresentId it = gPresents.begin();
    if (it == gPresents.end()) {
        return 1;
    }
    for (;;) {
        const int32 flags = PresentIdGetFlags(it);
        if ((flags & Present::kCargo) && !(flags & Present::kSemitrailer)) {
            VrStateObj* const obj = gMenuControls->GetTheGame()->mModuleRegistry.GetById((*it)->mVrId);
            if (!obj) {
                WriteDebugWarning("present absent, in my opinion", (*it)->mVrId);
            } else if (obj->mSpawned) {
                const Vector3 itemPos = static_cast<MovingItem*>(obj->mSpawned)->GetPosMatrix().pos;
                const Vector3 delta   = itemPos - gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
                if (!(delta.Length() >= 20.0)) {
                    break;
                }
            }
        }
        ++it;
        if (it == gPresents.end()) {
            return 1;
        }
    }

    PresentData pd;
    GetPresentData(GetCurrentPlayerId(), it, &pd);
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    PresentId shown    = it;
    bool loaded        = false;
    if (gActionKeyPressed) {
        const float load = veh->GetTrainCargoWeight();
        if (veh->GetCargoPickLoadCur() > load) {
            const float volume = veh->GetCargoVolume();
            loaded             = veh->GetCargoVolumeCapacity() > volume;
        }
    }
    if (loaded) {
        int32 playerOrderId = 0;
        LoadPresentOrder(GetCurrentPlayerId(), it, &playerOrderId);
        ApplyOrderCargoToVehicle();
        PlaySoundByName("orderSound");
        OpenHudF3Panel();
        gActionKeyPressed = 0;

        ModuleRegistry& registry = gTheGame->mModuleRegistry;
        VrStateObj* const obj    = registry.GetById((*it)->mVrId);
        SchedulePickPresent(GetCurrentPlayerId(), it);
        if (!obj) {
            LogError("Incorrect vrPresentId", nullptr);
        }
        if (obj && obj->mSpawned) {
            static_cast<MovingItem*>(obj->mSpawned)->DestroyNow();
            registry.BindAndSyncObj(nullptr, obj, 0);
            registry.RemoveById(obj->mId);
        }
        shown = gPresents.end();
    } else {
        if (gTaskMess && gTaskMess->GetState() == TaskMess::kMessNone) {
            gTaskMess->ShowMessage(TaskMess::kMessHint, BindKeyHints(GetLocaleString(kStrLoadUnloadHint)).c_str());
        }
        gTaskInfo->mPanelEvent = pkt->mFlags;
    }
    gHudPresent = shown;
    return 1;
}

// kEventSemitrailer: полуприцеп-презент в 30 м от тягача без прицепа; по запросу сцепки -
// сцепить и подобрать
int32 OnSemitrailerPresent(const ShapeParams* pkt) {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    gHudPresent        = gPresents.end();
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    if (veh->GetTowRole() != Vehicle::kTowTractor) {
        return 1;
    }
    if (static_cast<Tractor*>(veh)->mTrailer) {
        return 1;
    }

    PresentId best  = gPresents.end();
    double bestDist = 1000.0;
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        if (!(PresentIdGetFlags(it) & Present::kSemitrailer)) {
            continue;
        }
        VrStateObj* const obj  = gMenuControls->GetTheGame()->mModuleRegistry.GetById((*it)->mVrId);
        Vehicle* const trailer = obj ? static_cast<Vehicle*>(obj->mSpawned) : nullptr;
        if (!trailer) {
            continue;
        }
        const Vector3 trailerPos = trailer->GetTaskPosMatrix().pos;
        const Vector3 delta      = trailerPos - gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
        const double dist        = delta.Length();
        if (!(dist >= 30.0) && !(dist >= bestDist)) {
            bestDist = dist;
            best     = it;
        }
    }
    if (best == gPresents.end()) {
        return 1;
    }

    const int32 cargo = PresentIdGetFlags(best) & Present::kCargo;
    if (cargo) {
        gTaskInfo->mPanelEvent = pkt->mFlags;
        gHudPresent            = best;
    }
    if (!gHitchRequest) {
        return 1;
    }
    gHitchRequest = 0;
    if (Tractor::AttachSemiTrailer(gViewerInstance->mAttachedVehicle, 0)) {
        return 1;
    }
    if (cargo) {
        int32 playerOrderId = 0;
        LoadPresentOrder(GetCurrentPlayerId(), best, &playerOrderId);
        ApplyOrderCargoToVehicle();
        OpenHudF3Panel();
    }
    SchedulePickPresent(GetCurrentPlayerId(), best);
    gHudPresent = gPresents.end();
    return 1;
}

// kEventWeatherZone: погодная зона - вес режима по расстоянию до плоскости mValues[0..3]
int32 OnWeatherZone(const ShapeParams* pkt) {
    if (!gTaskWeather) {
        return 1;
    }
    if (!pkt->mValues) {
        return 1;
    }
    const Plane plane {pkt->GetVector(0), pkt->GetFloat(3)};
    const Vector3 pos = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
    double weight     = (static_cast<double>(pos.z) * plane.normal.z + static_cast<double>(pos.y) * plane.normal.y + static_cast<double>(pos.x) * plane.normal.x + plane.dist) * 0.02f;
    if (!(weight >= 0.0f)) {
        weight = 0.0f;
    } else if (weight > 1.0f) {
        weight = 1.0f;
    }
    SetWeatherEnvMode(pkt->mParam - 1, static_cast<float>(1.0f - weight));
    return 1;
}

// kEventRaceStart: старт светофора (mParam == 0) либо дисквалификация
int32 OnDisqualify(const ShapeParams* pkt) {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return 0;
    }
    if (pkt->mParam == 0) {
        if (gByte68D188) {
            gViewerInstance->mTaskTrafficLight->StartSequence();
        }
        return 1;
    }
    if (GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagRacing) {
        disqualifyPlayer();
    }
    return 1;
}

// kEventTrafficLight: светофор (mParam % 10 - инверсия, mParam / 10 - род перекрёстка);
// род 4 - проезд на глазах у полицейского
int32 OnTrafficLight(const ShapeParams* pkt) {
    const int32 code = pkt->mParam;
    int32 state      = gTaskTrafficLights->mLightsState;
    if (code % 10 != 0) {
        state ^= 1;
    }
    switch (code / 10) {
        case 1:
        case 3:
            state ^= 1;
            break;
        case 4:
            if (!gRedLightLatch) {
                const Vector3 pos = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
                if (IsPoliceWitnessNear(pos.x, pos.y, pos.z)) {
                    AI_Player& ai           = *GetCurrentPlayerId();
                    ai.mGuilt.mRedLightFine = ai.mGuilt.mRedLightFine + 830.0;
                }
            }
            gRedLightLatch = 1;
            return 1;
        default:
            break;
    }
    gRedLightLatch = state ? 1 : 0;
    return 1;
}

// kEventSpeedRadar: радар скорости (mParam - vr-id радара, -1 - только лампа антирадара;
// mValues[0] - лимит км/ч, [1..3] - направление контроля)
int32 OnSpeedRadar(const ShapeParams* pkt) {
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    if (!veh->mCarData) {
        return 1;
    }
    if (pkt->mParam == -1) {
        const Vector3 controlDir = pkt->GetVector(1);
        const Vector3 front      = veh->GetTaskPosMatrix().TransformDir(gWorldFront);
        if (static_cast<double>(controlDir.z) * front.z + static_cast<double>(controlDir.y) * front.y + static_cast<double>(controlDir.x) * front.x > 0.0) {
            gViewerInstance->mAttachedVehicle->mRadarSignal = 0.5f;
        }
        return 1;
    }

    const double speed  = veh->mCarData->mCurrentPlanarSpeed;
    const Vector3 front = veh->GetTaskPosMatrix().TransformDir(gWorldFront);
    VehCoeff systems[19];
    for (int32 i = 0; i < 19; ++i) {
        systems[i].mId    = 0;
        systems[i].mCoeff = 1.0;
    }
    GetVehicleSystemsState(GetCurrentPlayerId(), systems);
    // Стелс-покраска - радар не срабатывает
    if (systems[kSystemStealthBodyPaint].mId != 0) {
        return 1;
    }
    const Vector3 controlDir = pkt->GetVector(1);
    if (!(static_cast<double>(controlDir.x) * front.x + static_cast<double>(controlDir.z) * front.z + static_cast<double>(controlDir.y) * front.y > 0.0)) {
        return 1;
    }
    gViewerInstance->mAttachedVehicle->mRadarSignal = 0.5f;

    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(pkt->mParam);
    const double kmh      = speed * 3.6;
    const float limit     = pkt->GetFloat(0);
    if (limit >= kmh) {
        return 1;
    }
    if (!obj) {
        return 1;
    }
    ItemRadar* const radar = static_cast<ItemRadar*>(obj->mSpawned);
    if (!radar || static_cast<BlockAnmObj*>(radar)->IsFlagSet(BlockFlag::Hidden) || radar->GetState() != ItemRadar::kRadarIdle) {
        return 1;
    }
    radar->SetState(ItemRadar::kRadarAlarm);
    radar->mAlarmTime = gTheGame->mTimePassed;
    radar->mSentState = ItemRadar::kRadarAlarm;
    SendItemStateMessage(radar->mVrIndex, ItemRadar::kRadarIdle);
    SendItemStateMessage(radar->mVrIndex, radar->GetState());

    gTicketSpeedLimit       = Ftol(limit) - 5;
    gTicketSpeed            = Ftol(kmh);
    int32 degree            = 1;
    const double limitShown = limit - 5.0f;
    const double kKmhToMs   = 0.2777777777777778;
    if (!((limitShown + 40.0f) * kKmhToMs >= speed)) {
        degree = 3;
    } else if (!((limitShown + 20.0f) * kKmhToMs >= speed)) {
        degree = 2;
    }
    FineForSpeeding(GetCurrentPlayerId(), degree * 250.0);
    return 1;
}

} // namespace

// 0x569150
void SendItemStateMessage(int32 vrId, int32 value) {
    if (gMenuControls->GetRecordPlayState() != kRecordOn) {
        return;
    }
    InetMessage msg;
    const int32 record[2] = {vrId, value};
    msg.AddDataBlock(kNetMsgRadarState, record, sizeof(record));
    gTheGame->SendMsgToAllPlayers(&msg);
}

// 0x568F20
void OpenHudF3Panel() {
    gMenuControls->SetHudStatusPanelOpen(true);
    gMenuControls->SetHudRatingPanelOpen(false);
    gMenuControls->SetHudControlsPanelOpen(false);
    gHudF3OpenTime = GameTimeMs();
}

// 0x56FF60
int32 HandleGameplayEvent(ShapeParams* pkt) {
    const uint32 code = static_cast<uint32>(pkt->mFlags);
    if (code > kEventMovie) {
        return 0;
    }
    if (code == kEventMovie) {
        if (gMenuControls->GetRecordPlayState() > kRecordOn) {
            return 0;
        }
        gPendingMovieRequest = 1;
        return 1;
    }

    switch (code) {
        case 3:
            return 1;
        case kEventRainShelter:
            SuppressWipersAndGlass(true);
            return 1;
        case kEventGlassShelter:
            SuppressWipersAndGlass(false);
            return 1;
        case kEventBackground:
            gTaskWeather->mBackFileIndex = pkt->mParam;
            if (pkt->mParam == 0) {
                if (gFonMainCluster) {
                    gFonMainCluster->Reinit();
                }
            } else if (gFonMountCluster) {
                gFonMountCluster->Reinit();
            }
            return 1;
        case kEventRaceLap:
            return OnRaceLap(pkt);
        case kEventRefuel:
        case kEventRefuelAlt:
            return OnRefuel();
        case kEventRepair:
            return OnRepair();
        case kEventFallThreshold: {
            if (gMenuControls->GetRecordPlayState() > kRecordOn) {
                return 0;
            }
            const float threshold = pkt->GetFloat(0);
            if (!(gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos.z >= threshold)) {
                gPendingMovieRequest = 1;
            }
            return 1;
        }
        case kEventTownOrder:
            return OnTownOrder(pkt);
        case kEventInfoPanel:
            if (gMenuControls->GetRecordPlayState() > kRecordOn) {
                return 0;
            }
            if (gViewerInstance->mAttachedVehicle->mCarData->mCurrentPlanarSpeed > 2.0f) {
                return 0;
            }
            gTaskInfo->mPanelEvent = pkt->mFlags;
            gTaskInfo->mPanelParam = pkt->mParam;
            return 1;
        case kEventPresentCargo:
            return OnPresentCargo(pkt);
        case kEventIndoor:
            SuppressWipersAndGlass(true);
            if (gTaskWeather) {
                gTaskWeather->mStateFlags |= TaskWeatherAndTime::kStateNoSun;
            }
            gEffectsFrozen = 1;
            return 1;
        case kEventWeatherZone:
            return OnWeatherZone(pkt);
        case kEventSemitrailer:
            return OnSemitrailerPresent(pkt);
        case kEventRaceStart:
            return OnDisqualify(pkt);
        case kEventSeaSound:
            gSeaSoundLevel = 0.4;
            return 1;
        case kEventTrafficLight:
            return OnTrafficLight(pkt);
        case kEventSpeedRadar:
            return OnSpeedRadar(pkt);
        default:
            return 0;
    }
}

// 0x532EB0
int GameplayEventCallback(ShapeParams* params, void* /*arg*/) {
    if (!params || !gViewerInstance || !gViewerInstance->mAttachedVehicle) {
        return 0;
    }
    if (params->mFlags == kEventJumpPoints) {
        const Vector3 vehPos = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
        UpdateJumpEventPoints(params, &vehPos, &gJumpEventPoints);
        return 0;
    }
    if (params->mFlags != kEventCameraZone) {
        if (gMenuControls->GetTheGame() != gTheGame) {
            return 0;
        }
        return HandleGameplayEvent(params);
    }

    // Зона камеры - текущая и две предыдущие
    Viewer* const viewer = gViewerInstance;
    if (viewer->mEventZone != params->mParam) {
        viewer->mPrevPrevEventZone = viewer->mPrevEventZone;
        viewer->mPrevEventZone     = viewer->mEventZone;
        viewer->mEventZone         = params->mParam;
    }
    if (params->mParam == Viewer::kZoneBorder) {
        viewer->mAttachedVehicle->mWantedState = Vehicle::kWantedNone;
    }
    if (params->mParam == Viewer::kZoneForbidden) {
        viewer->mIsZoneWarningShown = 0;
        if (!(GetPlayerFlags(viewer->mAttachedVehicle->mPlayerId) & AI_Player::kFlagHasTownAAOrder) && viewer->mPrevPrevEventZone == Viewer::kZoneOutside) {
            viewer->mAttachedVehicle->mWantedState = Vehicle::kWantedForbiddenZone;
        }
    }
    if (params->mParam == Viewer::kZoneBorder && viewer->mPrevEventZone == Viewer::kZoneOutside && viewer->mIsZoneWarningShown == 0 && !(GetPlayerFlags(viewer->mAttachedVehicle->mPlayerId) & AI_Player::kFlagHasTownAAOrder)) {
        ShowSomeMessageToPlayer(GetLocaleString(kStrForbiddenZone));
        viewer->mIsZoneWarningShown = 1;
    }
    return 0;
}
