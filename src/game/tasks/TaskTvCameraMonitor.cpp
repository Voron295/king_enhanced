#include "game/tasks/TaskTvCameraMonitor.h"

#include "audio/AudioSettings.h"
#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "game/achievements/Achievements.h"
#include "game/ai/GameplayEvent.h"
#include "game/ai/Player.h"
#include "game/ai/PlayerSwap.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/economy/AiCompany.h"                       // HirePlayer
#include "game/economy/OrderInfo.h"
#include "game/economy/Parking.h"                         // gParkingInfo
#include "game/effects/particles/ParticleSystemElement.h" // gParticleBrightness
#include "game/marine/MarineGlobals.h"                    // gMarineNode
#include "game/marine/MarineNode.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/TaskInfo.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/viewer/CabViewSettings.h"
#include "game/tasks/viewer/CameraSettings.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h" // ResetCollisionTreeCaches
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/Material.h"
#include "graphics/MirrorObj.h"
#include "graphics/Mirrors.h" // gTopMirrorOn
#include "input/InputManager.h"
#include "io/Ini.h"
#include "io/Joystick.h"
#include "math/Matrix.h"
#include "net/InetMessage.h"
#include "ui/Locale.h"
#include "ui/hud/HudDraw.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"
#include "ui/menu/PlayerProfile.h"            // SyncVehiclesToStateObjects
#include "ui/menu/ingame/InGameMenu.h"        // PutMouseAt320x240
#include "ui/menu/ingame/MenuInGameLoad.h"    // QuickLoadGame
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGamePause.h"   // CloseInGamePause, TakePauseScreenshot
#include "ui/menu/ingame/MenuInGameRadioSearch.h"
#include "ui/menu/ingame/MenuInGameSave.h"    // QuickSaveGame
#include "ui/menu/ingame/MenuInGameService.h"
#include "ui/menu/movie/ScreenElementMovie.h" // PlayMovie

#include <algorithm>
#include <cstdio>
#include <cstring>

// 0x6F6A70 - звук прибоя "seaSound".
static Sound* gSeaSound = nullptr;

// --- листья ---

// 0x603C80 - записать double в ini форматом "%g".
static void WritePrivateProfileDouble(const char* section, const char* key, double value, const char* fileName) {
    char text[0x60];
    sprintf(text, "%g", value);
    IniWriteString(section, key, text, fileName);
}

// Имя модуля комнаты. При room == nullptr блок берётся нулевым и разыменовывается.
static const char* RoomModuleName(Room* room) {
    BlockRoom* const block = room ? room->GetRoom() : nullptr;
    return block->mModule->mModuleName;
}

// Запись уходит наружу целиком, поэтому обнулена.
void SendVehicleSwitchRecord(int32 vrId, int32 objId, const char* moduleName, const char* roomName, const Matrix& pose) {
    if (gMenuControls->GetRecordPlayState() != kRecordOn) {
        return;
    }
    InetMessage msg;
    VehicleSwitchRecord rec {};
    rec.mVrId = vrId;
    if (moduleName) {
        strcpy(rec.mModuleName, moduleName);
    } else {
        rec.mModuleName[0] = 0;
    }
    if (roomName) {
        strcpy(rec.mRoomName, roomName);
    } else {
        rec.mRoomName[0] = 0;
    }
    rec.mPose  = pose;
    rec.mObjId = objId;
    msg.AddDataBlock(kNetMsgVehicleSwitch, &rec, sizeof(rec));
    gTheGame->SendMsgToAllPlayers(&msg);
}

// При воспроизведении реплея гасит скорость, упёршуюся в конец (вперёд) или начало (назад)
// файла записи.
static void ClampReplaySpeed() {
    if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
        return;
    }
    if (gTheGame->mReplaySpeed > 0.0) {
        const int32 pos = gTheGame->mReplayFrameNumber;
        if (gReplayFrameCount <= pos + 4 || !(gReplayFrameCount >= static_cast<double>(pos) + gTheGame->mReplaySpeed + 4.0)) {
            gTheGame->mReplaySpeed       = 0.0;
            gTheGame->mSessionEndPending = 1;
        }
    }
    if (!(gTheGame->mReplaySpeed >= 0.0)) {
        const int32 pos = gTheGame->mReplayFrameNumber;
        if (static_cast<double>(4 - pos) > gTheGame->mReplaySpeed || pos <= 4) {
            gTheGame->mReplaySpeed = 0.0;
        }
    }
}

// Пределы обзора кабины в оригинале
static constexpr double kOriginalXpyramidMin = 1.2;
static constexpr double kOriginalXpyramidMax = 2.0;

// kActionCamNear/kActionCamFar в кабине: обзор xpyramid с записью в ini. Клампы
// несимметричны: нижний ловит и NaN, верхний - нет.
static void ProcessXpyramidKeys() {
    const CabViewSettings& s = gCabViewSettings;
    const bool cabZoom       = gCameraSettings.cabZoom;
    const double zoomMin     = cabZoom ? s.zoomMin : kOriginalXpyramidMin;
    const double zoomMax     = cabZoom ? s.zoomMax : kOriginalXpyramidMax;
    // Смена настройки или пределов возвращает обзор в пределы без записи в ini
    if (gXpyramid >= 0.0 && (gXpyramid < zoomMin || gXpyramid > zoomMax)) {
        gXpyramid = std::clamp(gXpyramid, zoomMin, zoomMax);
    }
    if (GetActionKeyState(kActionCamNear) && gViewerInstance->mCameraMode == Viewer::kCameraCab) {
        gXpyramid = gXpyramid - gTheGame->mGlobalRate * s.zoomSpeed;
        if (!(gXpyramid >= zoomMin)) {
            gXpyramid = zoomMin;
        }
        WritePrivateProfileDouble("EFFECTS", "xpyramid", gXpyramid, gGameApp.mConfigFileName);
    }
    if (GetActionKeyState(kActionCamFar) && gViewerInstance->mCameraMode == Viewer::kCameraCab) {
        gXpyramid = gTheGame->mGlobalRate * s.zoomSpeed + gXpyramid;
        if (gXpyramid > zoomMax) {
            gXpyramid = zoomMax;
        }
        WritePrivateProfileDouble("EFFECTS", "xpyramid", gXpyramid, gGameApp.mConfigFileName);
    }
}

// kActionBeams (с kActionAccel2 и без) - режим фар. Машина на null не проверяется.
static void ProcessLightKeys() {
    if (GetActionKeyState(kActionBeams) && GetActionKeyState(kActionAccel2)) {
        Vehicle* const veh = gViewerInstance->mAttachedVehicle;
        const int32 mode   = veh->mHeadlightMode;
        if (mode == Vehicle::kHeadlightsOff) {
            veh->mHeadlightMode = Vehicle::kHeadlightsHigh;
        } else if (mode == Vehicle::kHeadlightsLow) {
            veh->mHeadlightMode = Vehicle::kHeadlightsHigh;
        } else if (mode == Vehicle::kHeadlightsHigh) {
            veh->mHeadlightMode = Vehicle::kHeadlightsLow;
        }
    }
    if (GetActionKeyState(kActionBeams) && !GetActionKeyState(kActionAccel2)) {
        Vehicle* const veh  = gViewerInstance->mAttachedVehicle;
        veh->mHeadlightMode = veh->mHeadlightMode == Vehicle::kHeadlightsOff ? Vehicle::kHeadlightsLow : Vehicle::kHeadlightsOff;
    }
}

// kActionSell: отказ от заказа 0 текущего игрока.
static void ProcessDropOrderKey() {
    if (!GetActionKeyState(kActionSell) || gMenuControls->GetRecordPlayState() >= kReplayPlayback) {
        return;
    }
    OrderInfo order;
    if (GetOrderInfo(GetCurrentPlayerId(), 0, &order) == 0) {
        DropOrders(GetCurrentPlayerId());
        ApplyOrderCargoToVehicle();
        NamedResourceStorage::GetByName<Sound>("order1Sound")->Play(0.5f, 0.5f);
    }
}

// Общая часть открытия панелей F1-F3: меню "моё" активируется, игре зовётся Preload.
static void OpenHudPanelMenus() {
    gMenuInGameMy->SetActive();
    gTheGame->Preload();
}

// Меню "моё", карта и панели F1/F2/F3.
static void ProcessMenuKeys() {
    if (GetActionKeyState(kActionMyCompany) && gMenuControls->GetMultiplayerMode() == 0 && gMenuControls->GetRecordPlayState() < kReplayPlayback) {
        gMenuControls->CloseHudPanels();
        if (gMenuInGameMy->bFlags & ScreenElement::kScreenVisible) {
            OpenHudPanelMenus();
            PutMouseAt320x240();
        } else if (!(gMenuInGameService->bFlags & ScreenElement::kScreenVisible)) {
            gMenuInGameMy->Preload();
        }
    }

    if (GetActionKeyState(kActionMap) && gMenuControls->GetRecordPlayState() < kReplayPlayback && (gMenuControls->GetMultiplayerMode() == 0 || gMenuHost->GetRaceType() != MenuHost::kRaceTBall)) {
        const int32 state = gMenuControls->GetMapShowState();
        if (state == 2) {
            gMenuControls->SetMapShowState(0);
        } else if (state == 1) {
            gMenuControls->SetMapShowState(2);
        } else {
            gMenuControls->SetMapShowState(1);
            gMenuControls->CloseHudPanels();
        }
    }

    if (GetActionKeyState(kActionScore)) {
        const int32 mp = gMenuControls->GetMultiplayerMode();
        if ((mp == 0 || gMenuHost->GetRaceType() == MenuHost::kRaceTBall) && gMenuControls->GetRecordPlayState() < kReplayPlayback) {
            if (gMenuControls->IsHudRatingPanelOpen()) {
                gMenuControls->SetHudRatingPanelOpen(false);
                CloseInGamePause();
            } else {
                if (mp) {
                    BuildNetRaceResults();
                }
                OpenHudPanelMenus();
                if (gMenuControls->GetMultiplayerMode() == 0) {
                    TakePauseScreenshot();
                }
                gMenuControls->SetHudRatingPanelOpen(true);
                gMenuControls->SetHudStatusPanelOpen(false);
                gMenuControls->SetHudControlsPanelOpen(false);
                joySendFFBCommand(4);
            }
        }
    }

    if (GetActionKeyState(kActionState) && gMenuControls->GetMultiplayerMode() == 0 && gMenuControls->GetRecordPlayState() < kReplayPlayback) {
        if (gMenuControls->IsHudStatusPanelOpen()) {
            gMenuControls->SetHudStatusPanelOpen(false);
            CloseInGamePause();
        } else {
            OpenHudPanelMenus();
            TakePauseScreenshot();
            OpenHudF3Panel();
            joySendFFBCommand(4);
        }
    }

    if (GetActionKeyState(kActionHelp) && gMenuControls->GetRecordPlayState() < kReplayPlayback) {
        if (gMenuControls->IsHudControlsPanelOpen()) {
            gMenuControls->SetHudControlsPanelOpen(false);
            CloseInGamePause();
        } else {
            OpenHudPanelMenus();
            TakePauseScreenshot();
            gMenuControls->SetHudRatingPanelOpen(false);
            gMenuControls->SetHudStatusPanelOpen(false);
            gMenuControls->SetHudControlsPanelOpen(true);
            joySendFFBCommand(4);
        }
    }
}

// Верхнее зеркало, быстрые сейв/лоад, поиск радио.
static void ProcessServiceKeys() {
    if (GetActionKeyState(kActionTv) && gMirrorObj.GetVehicle()) {
        gTopMirrorOn ^= 1;
    }
    if (GetActionKeyState(kActionQuickSave) && gMenuControls->GetRecordPlayState() < kReplayPlayback && gMenuControls->GetMultiplayerMode() == 0) {
        QuickSaveGame();
    }
    if (GetActionKeyState(kActionQuickLoad) && gMenuControls->GetRecordPlayState() < kReplayPlayback && gMenuControls->GetMultiplayerMode() == 0) {
        QuickLoadGame();
    }
    GetActionKeyState(kActionTvNextCar); // результат не читается
    if (GetActionKeyState(kActionRadio) && gMenuControls->GetMultiplayerMode() == 0 && gMenuControls->GetRecordPlayState() < kReplayPlayback) {
        gMenuInGameRadioSearch->Preload();
    }
}

// kActionAttachTrailer у тягача: без прицепа - запрос сцепки, с прицепом - команда автомату
// сцепки.
static void ProcessHitchKey() {
    if (GetActionKeyState(kActionAttachTrailer) && gViewerInstance->mAttachedVehicle->GetTowRole() == Vehicle::kTowTractor) {
        Tractor* const tractor = static_cast<Tractor*>(gViewerInstance->mAttachedVehicle);
        if (!tractor->mTrailer) {
            gHitchRequest = 1;
            return;
        }
        tractor->mHitchState = Tractor::kHitchReleaseRequested;
    }
    gHitchRequest = 0;
}

// Пейджер и подсказки топлива и двигателя.
static void ProcessMessageKeys() {
    if (GetActionKeyState(kActionPagerNext)) {
        gTaskPager->RecallLastMessage(); // gTaskPager на null не проверяется
    }
    if (GetActionKeyState(kActionStartEngine)) {
        CarVBase* const car = gViewerInstance->mAttachedVehicle->mCarData;
        if (car && !(car->mFuelCurve.Interp() > 0.0f)) {
            ShowTaskMessage(TaskMess::kMessHint, GetLocaleString(kStrOutOfFuel), 0, 0);
        }
    }
    if (GetTaskMessageState() != TaskMess::kMessHint) {
        Vehicle* const veh = gViewerInstance->mAttachedVehicle;
        if (veh && veh->mCarData && veh->mCarData->mCurrentEngineState == CarVBase::kEngineOff) {
            ShowTaskMessage(TaskMess::kMessHint, BindKeyHints(GetLocaleString(kStrPressSpaceIgnition)).c_str(), 0, 0);
        }
    }
}

// Раз в игровую минуту (каждый кадр секунды, кратной 60) чужие машины получают полный бак,
// полное ТО и пересчёт кошелька владельца.
static void ServiceAiVehicles() {
    TheGame* const game = gMirrorObj.GetTheGame();
    // Остаток от младших 32 бит усечённого времени.
    if (game != gTheGame || static_cast<int32>(static_cast<int64>(game->mTimePassed)) % 60 != 0) {
        return;
    }
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        VrStateObj* const record = gMirrorObj.GetTheGame()->mModuleRegistry.GetById(p->mVrId);
        if (!record) {
            continue;
        }
        Vehicle* const veh = static_cast<Vehicle*>(record->mSpawned);
        if (!veh || veh == gViewerInstance->mAttachedVehicle) {
            continue;
        }
        veh->ResetMaterialCurve();
        veh->ResetBrakeDamageCurve();
        ResponseCurve& fuel = veh->mCarData->mFuelCurve;
        fuel.SetCurveFraction(static_cast<float>(fuel.GetUpperKnot()));
        veh->RestoreAllWear(1.0f);
        SetPlayerMoney(p, GetPlayerMoney(p));
    }
}

// 0x56FBA0 - пересадка в машину своего наёмника (флаг 0x40) или найм водителя (флаг 0x400)
// рядом с машиной камеры: ближайший подходящий сосед ближе 20 даёт подсказку на правой
// панели, клавиша kActionBuy - выполняет.
static void TakeOverNearbyVehicle() {
    if (gMenuControls->GetRecordPlayState() > kRecordOn || gMenuControls->GetMultiplayerMode() != 0) {
        return;
    }
    PlayerId owner = gPlayersPool.end();
    // Голова списка машин берётся у машины камеры.
    Vehicle* veh = VehicleFromLink(*VehicleToLink(gViewerInstance->mAttachedVehicle)->mHeadPtr);
    if (!veh) {
        return;
    }
    VrStateObj* record = nullptr;
    while (true) {
        if (veh != gViewerInstance->mAttachedVehicle) {
            owner = veh->mPlayerId;
            if (owner != gPlayersPool.end() && !(GetPlayerFlags(owner) & AI_Player::kFlagRemoteOwned)) {
                record = gMenuControls->GetTheGame()->mModuleRegistry.GetById(owner->mVrId);
                if ((GetPlayerFlags(owner) & AI_Player::kFlagForSale) || (GetPlayerFlags(owner) & AI_Player::kFlagForHire)) {
                    const Vector3 otherPos = veh->GetTaskPosMatrix().pos;
                    const Vector3 selfPos  = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
                    if (!((selfPos - otherPos).Length() >= 20.0f)) {
                        break;
                    }
                }
            }
        }
        ListItem* const next = VehicleToLink(veh)->mNext;
        if (!next) {
            return;
        }
        veh = VehicleFromLink(next);
    }

    gTaskInfo->mPanelParam = -1;
    if (GetPlayerParkingInfo(owner, &gParkingInfo) != 0) {
        return;
    }
    gTaskInfo->mPanelEvent = (GetPlayerFlags(owner) & AI_Player::kFlagForHire) ? TaskInfo::kPanelHireDriver : TaskInfo::kPanelVehicleSale;
    gTaskInfo->mPanelParam = 0;
    if (!gActionKeyPressed) {
        return;
    }
    gActionKeyPressed = 0;

    Vehicle* const previous = gViewerInstance->mAttachedVehicle;
    const PlayerId self     = GetCurrentPlayerId();
    PlayerData pd;
    GetPlayerData(owner, &pd);
    if (owner == gPlayersPool.end()) {
        return;
    }
    if (GetPlayerFlags(owner) & AI_Player::kFlagForSale) {
        SyncVehiclesToStateObjects();
        ResetCollisionTreeCaches();
        if (SwapPlayerVehicles(self, owner, 0) != 0) {
            return;
        }
        Vehicle* const current = gViewerInstance->mAttachedVehicle;
        if (current->GetTowRole() == Vehicle::kTowTractor && static_cast<Tractor*>(current)->mTrailer) {
            Tractor::AttachSemiTrailer(current, 0);
        }
        SendVehicleSwitchRecord(pd.mVrId, record->mId, nullptr, nullptr, gIdentityMatrix);
        gViewerInstance->AttachVehicle(veh);
        achievements::OnVehiclePurchased(veh);
        veh->mCarData->mCabState.mIsPlayerDriven = 1;
        veh->mCarData->mCabState.mConsumesFuel   = 1;
        veh->mPlayerId                           = self;
        gMirrorObj.UpdateVehicleRoom(veh);
        ApplyOrderCargoToVehicle();
        CarVCabState& prevCab = previous->mCarData->mCabState;
        prevCab.SetInputFlags(1, 1);
        prevCab.mShiftCommand   = CarVCabState::kShiftDrive;
        prevCab.mIsPlayerDriven = 0;
        prevCab.mConsumesFuel   = 0;
        previous->mPlayerId     = gParkingInfo.mOwner;
    } else if (GetPlayerFlags(owner) & AI_Player::kFlagForHire) {
        HirePlayer(self, owner);
    }
}

// Пересадка, ролик износа и таймаут панели F3.
static void ProcessWearAndHudTimeout() {
    TakeOverNearbyVehicle();

    // Вызов не через слот 21: у тягача там своя сумма с прицепом.
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    if (veh && veh->Vehicle::GetTotalWear() > 0.9) {
        PlayMovie("\\trirr.bne", MoviePlayer::kModeGameOver);
    }

    if (gMenuControls->IsHudStatusPanelOpen()) {
        const double deadline = gHudF3OpenTime + 10000.0;
        if (GameTimeMs() > deadline) {
            gMenuControls->SetHudStatusPanelOpen(false);
        }
    }
}

// Порядок сравнения: "bd", "be", "bf", "bg".
static bool IsSeaModuleName(const char* name) {
    return strcmp(name, "bd") == 0 || strcmp(name, "be") == 0 || strcmp(name, "bf") == 0 || strcmp(name, "bg") == 0;
}

// Поиск материала по имени, но при промахе ячейка не обнуляется: в ней остаётся значение
// от предыдущего поиска. На этом построена раздача материалов воды и горизонта ниже.
static void FindMaterialInto(GameModule* module, const char* name, Material*& cell) {
    const int32 count = module->mMaterialCount;
    if (count <= 0) {
        return;
    }
    for (int32 i = 0; i < count; ++i) {
        if (strcmp(module->mMaterials[i].mName, name) == 0) {
            cell = &module->mMaterials[i];
            return;
        }
    }
}

// Морской сегмент: въезд и выезд на модули "bd".."bg".
static void ProcessSeaSegment() {
    // gTheGame -> mCurrentRoom -> Room::mRoom -> BlockBase::mModule без проверок на null.
    GameModule* const prevModule = gLastSeaModule;
    GameModule* const curModule  = gTheGame->mCurrentRoom->GetRoom()->mModule;

    // Самогашение: модуль комнаты с прошлого кадра не сменился.
    if (curModule == prevModule) {
        return;
    }
    // Моря на уровне нет вовсе.
    if (!gMarineNode) {
        return;
    }

    if (!IsSeaModuleName(curModule->mModuleName)) {
        // Уехали из морского сегмента.
        gMarineNode->OnExitSea(prevModule == nullptr ? 1 : 0);
        gLastSeaModule = curModule;
        return;
    }

    // Ячейка обнуляется один раз - только перед поиском воды.
    Material* cell = nullptr;
    FindMaterialInto(curModule, "mat_sea0", cell);
    // "mat_sea0" не нашёлся - вода всё равно армится массивом из одного нулевого указателя.
    gMarineNode->ArmWaterDraw(1, &cell); // возврат отбрасывается

    // Горизонт ищется в ту же необнулённую ячейку: если "mat_horizon" не нашёлся, в
    // ArmHorizonDraw уходит материал воды, найденный шагом выше.
    FindMaterialInto(curModule, "mat_horizon", cell);
    gMarineNode->ArmHorizonDraw(cell);

    GameModule* const prevAgain = gLastSeaModule;
    if (!prevAgain || !IsSeaModuleName(prevAgain->mModuleName)) {
        // Предыдущий модуль морским не был - это въезд.
        gMarineNode->OnEnterSea(prevAgain == nullptr ? 1 : 0);
    }
    gLastSeaModule = curModule;
}

// Тело сообщения 0x3BB (12 байт) - время суток и погода для клиентов и реплея.
struct WeatherSyncRecord {
    float mDayTime;       // TaskWeatherAndTime::mDayTime
    float mWeatherCycle;  // mWeatherAngle / 2pi
    float mWeatherTarget; // битовая копия
};

// Рассылка погоды при записи реплея или на хосте.
static void SendWeatherSync() {
    if (gMenuControls->GetRecordPlayState() != kRecordOn && gMenuControls->GetMultiplayerMode() != 1) {
        return;
    }
    if (!gTheGame->IsNetSendDue()) {
        return;
    }
    InetMessage msg;
    WeatherSyncRecord rec;
    rec.mDayTime       = static_cast<float>(gTaskWeather->mDayTime);
    rec.mWeatherCycle  = static_cast<float>(gTaskWeather->mWeatherAngle * 0.15915494580678602);
    rec.mWeatherTarget = gTaskWeather->mWeatherTarget;
    msg.AddDataBlock(kNetMsgWeather, &rec, sizeof(rec));
    gTheGame->SendMsgToAllPlayers(&msg);
}

// Звук прибоя (затухает на 3% за кадр) и громкость дождя по высоте машины: выше 470 - тише,
// с 475 - ноль.
static void UpdateSeaSoundAndRain() {
    const double volume = (gTaskWeather->GetCloudiness(0.0) * 0.5 + 0.4) * gSeaSoundLevel;
    if (gSeaSoundLevel > 0.01 && gSeaSound) {
        const float v = static_cast<float>(volume * gAudioSettings.ambience);
        gSeaSound->UpdateSoundVoice(v, v, 10);
    }
    gSeaSoundLevel = gSeaSoundLevel * 0.97;

    if (!gViewerInstance->mAttachedVehicle) {
        return;
    }
    const double z = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos.z;
    if (470.0f > z) {
        gTaskWeather->mRainVolumeScale = 1.0f;
    } else if (475.0f > z) {
        gTaskWeather->mRainVolumeScale = static_cast<float>(1.0 - (z - 470.0f) / (475.0f - 470.0f));
    } else {
        gTaskWeather->mRainVolumeScale = 0.0f;
    }
}

// Через два тика после переноса машины: дождаться фоновой загрузки модуля, вернуть окружение
// и выбрать фон по типу местности.
static void RefreshEnvironmentAfterMove() {
    if (gEnvRefreshTick < 0 || gEnvRefreshTick + 2 != gTheGame->mTaskManager.mTickCount) {
        return;
    }
    if (gTheGame->mBackgroundLoader) {
        gTheGame->mBackgroundLoader->CompletePending();
    }
    gEnvRefreshTick = -1;
    SetWeatherEnvMode(0, 1.0f);

    Room* const room = gTheGame->mCurrentRoom;
    if (strcmp(RoomModuleName(room), "aa") == 0 || strcmp(RoomModuleName(room), "db") == 0) {
        gTaskWeather->mBackFileIndex = 1;
        if (gFonMountCluster) {
            gFonMountCluster->Reinit();
        }
        SetWeatherEnvMode(strcmp(RoomModuleName(gTheGame->mCurrentRoom), "db") == 0 ? 5 : 6, 0.0f);
    } else {
        if (strcmp(RoomModuleName(room), "da") == 0 || strcmp(RoomModuleName(room), "ab") == 0) {
            SetWeatherEnvMode(7, 0.0f);
        }
        gTaskWeather->mBackFileIndex = 0;
        if (gFonMainCluster) {
            gFonMainCluster->Reinit();
        }
    }
}

TaskTvCameraMonitor::TaskTvCameraMonitor()
    : Task(0x62, "tvcameramonitor") {}

void TaskTvCameraMonitor::Process() {
    ClampReplaySpeed();
    if (mRunCount <= 3) {
        gSeaSound = NamedResourceStorage::GetByName<Sound>("seaSound");
    }
    ProcessXpyramidKeys();
    ProcessLightKeys();
    ProcessDropOrderKey();
    gActionKeyPressed = GetActionKeyState(kActionBuy) != 0 ? 1 : 0;
    ProcessMenuKeys();
    ProcessServiceKeys();
    ProcessHitchKey();
    ProcessMessageKeys();
    ServiceAiVehicles();
    ProcessWearAndHudTimeout();
    ProcessSeaSegment();

    SendWeatherSync();
    UpdateRoomViewScale(gMenuControls->GetTheGame());
    gParticleBrightness = gTaskWeather->mDayBrightness;
    if (gTheGame->mIniParams->mBackFile == -1) {
        gTheGame->ClearDevice(8);
    }
    UpdateSeaSoundAndRain();
    RefreshEnvironmentAfterMove();

    AddNodeToManager(1);
}
