#include "game/core/TheGame.h"

#include "audio/MidiPlaylist.h" // MidiInitPlaylist
#include "audio/Sound.h"        // SetMidiVolume / MidiResume
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/GameHeap.h"
#include "core/InstallType.h"
#include "core/LoadTimer.h"
#include "core/Log.h" // LogError - переполнение пула сетевых id
#include "core/TruckConfig.h"
#include "game/ai/AiMult.h"
#include "game/ai/AiWorldStart.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/SceneElement.h"
#include "game/core/TheGame.h"
#include "game/economy/Merchandise.h" // GetMerchandiseProperties
#include "game/economy/OrderInfo.h"   // OrderInfo / GetOrderInfo
#include "game/economy/Service.h"     // ApplyPlayerUpgradesToVehicle
#include "game/effects/AEffects.h"
#include "game/effects/TaskEffectAnim.h"
#include "game/effects/WeldingSparkles.h"      // EmitSparks - пакет 0x3BD
#include "game/effects/blasts/TaskBlow.h"
#include "game/effects/blasts/TaskBlowBenzo.h" // CreateTaskBlowBenzo - сообщение реплея 0x3C3
#include "game/effects/particles/CrashDebrisParticle.h"
#include "game/effects/particles/ExhaustSmokeParticle.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/effects/particles/VaporParticle.h"
#include "game/items/ItemNode.h"
#include "game/items/MovingBox.h"
#include "game/items/MovingItem.h"     // ProcessMovingItemNetMessage (H3 слота 53)
#include "game/items/TBCluster.h"      // ReloadTBClusterResources (слот 34)
#include "game/items/TrashFactory.h"   // GetAONumberFromTech
#include "game/items/TreeBox.h"
#include "game/items/VrItems.h"        // ItemMine/ItemBenzo - сообщения реплея
#include "game/marine/MarineGlobals.h" // gMarineNode
#include "game/marine/MarineNode.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/TaskAnmKey.h"
#include "game/tasks/TaskDoXCycle.h"
#include "game/tasks/TaskInfo.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/TaskTrafficLight.h"
#include "game/tasks/TaskTrfLights.h"
#include "game/tasks/TaskTvCameraMonitor.h" // gLastSeaModule 0x6F34D0
#include "game/tasks/viewer/CameraSettings.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/tasks/viewer/ViewerSounds.h" // gViewerSounds 0x6D1CF0 (слот 34/35)
#include "game/tasks/wipers/TaskWipers.h"   // gTaskWipers
#include "game/terrain/Terrain.h"           // gTerrain, GeneratorOfTerrainCB
#include "game/terrain/TerrainDetailChunkLayer.h"
#include "game/terrain/TerrainRoam.h"
#include "game/terrain/TerrainSurface.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/TrafficSettings.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/VehicleSpawn.h"        // CreateVehicle - ModuleRegistry::mLoadCb
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/CopterSpawn.h"  // gHelicopterCount
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataAddCount
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h" // gTaskWeather + ini-параметры EFFECTS
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"       // FindGameModule/AddGameModule
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/GfxSurface.h" // GraphicsPalette, ConvertRGB
#include "graphics/Material.h"   // MATERIAL_HAS_REFLECTION - mat_refl_road
#include "graphics/MirrorObj.h"
#include "graphics/Mirrors.h"
#include "graphics/Renderer.h"
#include "graphics/TreeRender.h"
#include "graphics/scene3d/Scene3D.h"
#include "input/InputManager.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h" // fopen/fseek/ReadIntFromFile
#include "io/Ini.h"
#include "io/Joystick.h"
#include "math/Matrix.h"
#include "net/MpPlayersData.h" // gPlayersMpData - сообщение реплея 0x3B7
#include "net/NetSession.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/hud/HudDraw.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/HudMasks.h"
#include "ui/hud/Map.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuDriver.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/MenuGameStart.h" // gSaveGameToLoad
#include "ui/menu/MenuGraphics.h"
#include "ui/menu/MenuHost.h"
#include "ui/menu/MenuMultiplayer.h"
#include "ui/menu/MenuStart.h"
#include "ui/menu/PlayerProfile.h"     // OpenFileForPlayer
#include "ui/menu/ingame/InGameMenu.h" // ResetInGameKeyStates
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/menu/ingame/MenuInGameSound.h"
#include "ui/menu/ingame/MenuRecordHud.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <new>

class BlockBase;
class BlockContainer;
class Mask;
class Sound;
class Texture;

TheGame* gTheGame    = nullptr; // 0x696CC0
TheGame* gTheGamePtr = nullptr; // 0x696244

// 0x696D28 - смещение таймбейса кадра (mTimePassed - GameTimeMs()*0.001), пишет слот 45; читателей нет
static double gGameTimeBias = 0.0;
// 0x696C98..0x696CAC - шесть счётчиков кадра, обнуляемых слотом 45; читателей нет
static uint32 gDeadFrameCounters[10]      = {};
static const int32 kDeadFrameCounterCount = 6;

// Глобалы InitHudAndSpawnTasks

// 0x6F333C / 0x6F3340 - две опции из потока "stat" сохранённой игры (пишут LoadSavedGameState и PreLoadGame).
// Смысл не установлен
static int32 gSaveStatOpt3 = 0;
static int32 gSaveStatOpt4 = 0;
// 0x6F3424 - только обнуляется, читателей нет
static int32 gRaceFlag6F3424 = 0;
int32 gVrModuleIdToLoad      = -1; // 0x67B734

// Глобалы слота 31 (TheGame::PreLoadGame)

// 0x6F3338 - третья опция из потока "stat" сохранённой игры: стартовый тумблер дворников
// (SpawnWeatherAndSceneTasks кладёт её в gTaskWipers->mWipersOn). PreLoadGame ставит сюда 1,
// LoadSavedGameState - rec[2] % 2
static int32 gSaveStatWipersOn = 0;
int32 gVrModuleSlotBase        = 0; // 0x6F342C
int32 gReplayFrameCount        = 0; // 0x6F34F4

// Запись потока "env" сохранённой игры: 24 байта, читаются одним Read; три double
struct SavedEnvRecord {
    double mTimeStart;     // +0x00 -> gTimeStart
    double mWeatherStart;  // +0x08 -> gWeatherStart
    double mWeatherTarget; // +0x10 -> gWeatherTarget
};

// 0x571CB0 - разбор трёх потоков сохранённой игры: "env" (стартовое время суток и погода), "stat" (набор
// игровых опций, смысл не установлен) и "anm" (реестр модулей и анимобъектов)
static void LoadSavedGameState(CfbStorage* storage) {
    // --- поток "env": время суток и погода ---
    std::unique_ptr<CfbStream> stream = storage->OpenStream("env");
    if (!stream) {
        LogError("can not open env settings for saved game");
    }
    // Пустой stream не проверяется: Read разыменует ноль
    SavedEnvRecord env; // запись не зануляется
    stream->Read(&env, sizeof(env));
    gTimeStart     = env.mTimeStart;
    gWeatherStart  = env.mWeatherStart;
    gWeatherTarget = env.mWeatherTarget;

    // --- поток "stat": набор игровых опций ---
    stream = storage->OpenStream("stat");
    if (stream) {
        int32 rec[10] = {};
        rec[2]        = 1; // умолчание третьей опции, если запись до неё не достаёт
        int32 count   = 0;
        stream->Read(&count, 4);
        // Длина записи приходит из файла: больше буфера не читается
        count = (std::max)(0, (std::min)(count, 10));
        stream->Read(rec, 4 * count);
        gSaveStatOpt0     = rec[0] % 2;
        gSaveStatOpt1     = rec[1] % 3;
        gSaveStatWipersOn = rec[2] % 2;
        gSaveStatOpt3     = rec[3] % 4;
        gSaveStatOpt4     = rec[4] % 3;
        gMenuControls->SetArcarIni(rec[5] % 2);
    }

    // --- поток "anm": реестр модулей ---
    stream = storage->OpenStream("anm");
    if (!stream) {
        LogError("can not open anm param for saved game");
    }
    // Реестр берётся у глобала gTheGame, а не у хранилища
    gTheGame->mModuleRegistry.LoadFromStream(stream.get());
}
// Иконки HUD (все - Mask*, кладёт NamedResourceStorage по имени файла .msk)
static Mask* gIcFlagWhiteMsk           = nullptr; // 0x6F334C
static Mask* gIcFlagRedMsk             = nullptr; // 0x6F3304
Mask* gTruckIconMasks[144]             = {};      // 0x6F2F2C
static Mask** const gTruckIconMasksEnd = gTruckIconMasks + 144;
static const int32 kTruckIconStates    = 6;

Mask* I_tr_myc_msk  = nullptr; // 0x6F3350
Mask* I_tr_opp_msk  = nullptr; // 0x6F2E14
Mask* I_city_msk[4] = {};      // 0x6F2E04
Mask* I_fuel_msk[4] = {};      // 0x6F3278
Mask* I_gazhold_msk = nullptr; // 0x6F33A0
Mask* I_debris_msk  = nullptr; // 0x6F2C70
Mask* I_repair_msk  = nullptr; // 0x6F339C
Mask* I_tank_msk    = nullptr; // 0x6F2D28
Mask* I_race_msk    = nullptr; // 0x6F2D34
Mask* I_box_msk     = nullptr; // 0x6F3398
Mask* I_trailer_msk = nullptr; // 0x6F3288
Mask* I_park_msk    = nullptr; // 0x6F33C8

// Фоны панелей HUD
Texture* gBackOrderTxr = nullptr; // 0x6F33E4
Texture* gBackSaleTxr  = nullptr; // 0x6F33E8
Texture* gBackJobTxr   = nullptr; // 0x6F33EC
Texture* gBackInfoTxr  = nullptr; // 0x6F33F0
// Заезд обнуляет gNetRaceResults целиком (16 dword)
static const int32 kNetRaceResultsSize = 0x40;

// TaskTrfLights (светофоры города) - не путать с TaskTrafficLight (стартовый светофор заезда,
// лежит в gViewerInstance->mTaskTrafficLight)

// Хелперы InitHudAndSpawnTasks

// 0x56F660
void ApplyOrderCargoToVehicle() {
    // Внутри пересадки камера ещё на прежней машине, а заказы и улучшения игрока уже от
    // новой: машина, которая не запись машины своего владельца, не трогается
    Vehicle* const veh = gViewerInstance->mAttachedVehicle;
    if (veh->mPlayerId != gPlayersPool.end() && veh->mPlayerId->mVrId >= 0 && veh->mPlayerId->mVrId != veh->mVrIndex) {
        return;
    }
    float volume = 0.0f;
    float weight = 0.0f;
    OrderInfo order;

    PlayerId player = GetCurrentPlayerId();
    if (player != gPlayersPool.end()) {
        MerchandiseProperties props;
        props.mName = nullptr;
        for (int32 i = 0; GetOrderInfo(player, i, &order) == 0; ++i) {
            GetMerchandiseProperties(order.mMerchId, &props);
            // Суммы округляются до float после каждого слагаемого
            weight = static_cast<float>(props.mUnitWeight * order.mCount + weight);
            volume = static_cast<float>(props.mUnitVolume * order.mCount + volume);
        }
        veh->ApplyTrainCargoTransfer(&volume, &weight);
    }
    ApplyPlayerUpgradesToVehicle(veh);
}

// Стартовая настройка сцены (SpawnWeatherAndSceneTasks)

// 0x6F3428 - гасится при старте сцены; других обращений нет
static int32 gSceneFlag6F3428 = 0;
// 0x67B73C..0x67B75B - восемь опорных цветов в формате экрана; пишет только InitPaletteKeyColors, читателей нет
static uint32 gPaletteKeyColors[8] = {0, 1, 2, 3, 4, 5, 6, 7};

// 0x573F70 - цвет (r, g, b) в формате палитры: индекс ближайшего для 8-битной, упакованный 16-битный
// для kDepth16, иначе 0
static uint32 MatchPaletteColor(GraphicsPalette* palette, uint8 r, uint8 g, uint8 b) {
    switch (palette->mDepthMode) {
        case kDepth8:
            return palette->FindNearestColor(r, g, b);
        case kDepth16:
            return ConvertRGB(r, g, b);
        default:
            return 0;
    }
}

// 0x573FC0
static void InitPaletteKeyColors(GraphicsPalette* palette) {
    gPaletteKeyColors[0] = MatchPaletteColor(palette, 0xFF, 0x00, 0xFF);
    gPaletteKeyColors[1] = MatchPaletteColor(palette, 0x00, 0xFF, 0x00);
    gPaletteKeyColors[2] = MatchPaletteColor(palette, 0x00, 0x00, 0xFF);
    gPaletteKeyColors[3] = MatchPaletteColor(palette, 0xFF, 0xFF, 0x00);
    gPaletteKeyColors[4] = MatchPaletteColor(palette, 0x00, 0xFF, 0xFF);
    gPaletteKeyColors[5] = MatchPaletteColor(palette, 0xFF, 0xFF, 0xFF);
    gPaletteKeyColors[6] = MatchPaletteColor(palette, 0xFF, 0x80, 0x00);
    gPaletteKeyColors[7] = MatchPaletteColor(palette, 0x00, 0x80, 0xFF);
}

// 0x597260 - FOV-множители текущей комнаты: X = 2.0 при Viewer::mCameraMode != 0, иначе ini EFFECTS/xpyramid
// (1.6, читается один раз); Y = 3/4 от X; затем X расширяется под форму кадра. Второй вызыватель -
// TaskTvCameraMonitor::OnPostCamera. В кабине те же множители получает комната кабины
void UpdateRoomViewScale(TheGame* game) {
    if (gViewerInstance->mCameraMode != Viewer::kCameraCab) {
        game->mCurrentRoom->SetViewScaleX(2.0f);
    } else {
        // < 0 или NaN
        if (!(gXpyramid >= 0.0)) {
            GetPrivateProfileFloat("EFFECTS", "xpyramid", 1.6, &gXpyramid, gGameApp.mConfigFileName);
        }
        game->mCurrentRoom->SetViewScaleX(static_cast<float>(gXpyramid));
    }
    Room* const room               = game->mCurrentRoom;
    const GfxSurface* const screen = game->pGraphicsData;
    const float scaleY             = room->GetViewScaleX() * 0.75f;
    room->SetViewScaleX(scaleY * static_cast<float>(screen->mWidth) / static_cast<float>(screen->mHeight));
    room->SetViewScaleY(scaleY);
    // Кабина рисуется своей комнатой: при cabZoom её обзор следует за обзором мира,
    // иначе штатный, как в оригинале
    if (gViewerInstance->mCameraMode == Viewer::kCameraCab && gRootRoom && gRootRoom != room) {
        const bool follow = gCameraSettings.cabZoom;
        gRootRoom->SetViewScaleX(follow ? room->GetViewScaleX() : kCabViewScaleX * GetRaceViewWideScreenFactor());
        gRootRoom->SetViewScaleY(follow ? scaleY : kCabViewScaleY);
    }
}

// Имя модуля текущей комнаты. При mCurrentRoom == nullptr блок берётся нулевым и разыменовывается
static const char* CurrentRoomModuleName(TheGame* game) {
    Room* const room       = game->mCurrentRoom;
    BlockRoom* const block = room ? room->GetRoom() : nullptr;
    return block->mModule->mModuleName;
}

// 0x56D7A0 - вторая половина стартовой настройки мира: музыка, задачи погоды, дворников и анимации ключа
// "Faza8Key", фоны по типу местности, дальние плоскости и блок "english"
static void SpawnWeatherAndSceneTasks(TheGame* game) {
    if (gMenuControls->GetEnableMusic()) {
        char musicDir[1024];
        IniReadString("INSTALL", "music", ".", musicDir, sizeof(musicDir), gGameApp.mConfigFileName);
        MidiInitPlaylist(musicDir);
        SetMidiVolume(static_cast<double>(gMenuInGameSound->GetSfxVol() * gMenuInGameSound->GetMidiVol()) * 0.0001);
        if (gMenuInGameSound->GetMidiVol() > 5) {
            MidiResume();
        }
    }

    gSceneFlag6F3428 = 0;
    InitPaletteKeyColors(game->mGameModules->mPaletteTextures[0]);
    ResetCollisionTreeCaches();
    UpdateRoomViewScale(game);
    game->mIniParams->mBackFillColorTop                       = 0;
    game->mIniParams->mBackFillColorBottom                    = 0;
    gMirrorObj.GetMirrors()->mIniParams->mBackFillColorTop    = 0;
    gMirrorObj.GetMirrors()->mIniParams->mBackFillColorBottom = 0;

    TaskWeatherAndTime* const weather =
        new TaskWeatherAndTime(game, "sun_", "moon_", "rain_", "fon_", "sky_");
    gTaskWeather = weather;
    weather->SetTimeAndWeather(gTimeStart, gWeatherStart, gTimeRate, gWeatherRate);
    weather->mWeatherTarget = static_cast<float>(gWeatherTarget);
    if (gMenuControls->GetMultiplayerMode()) {
        weather->mStateFlags |= TaskWeatherAndTime::kStateClockStopped;
    }
    char wdemo[10];
    IniReadString("EFFECTS", "wdemo", "off", wdemo, sizeof(wdemo), game->mConfigFileName);
    weather->mDemoCycle = strcmp(wdemo, "on") == 0 ? 1 : 0;

    if (gMenuGraphics->GetGraphicsQuality() > 90 && gMenuGraphics->GetDetailLevel() > 90) {
        SetRainDetailMode(1);
    }
    gTaskWipers      = new TaskWipers(game);
    weather->mWipers = gTaskWipers;
    gTaskWipers->SetWipersOn(gSaveStatWipersOn);
    if (gTaskWipers) {
        gTaskWipers->Start();
        gTaskWipers->SetFlags(0);
    }

    gFonMainCluster  = NamedResourceStorage::GetByName<OvlBase>("fon_main_cl");
    gFonMountCluster = NamedResourceStorage::GetByName<OvlBase>("fon_mount_cl");
    if (strcmp(CurrentRoomModuleName(game), "tr") == 0 || strcmp(CurrentRoomModuleName(game), "aa") == 0 || strcmp(CurrentRoomModuleName(game), "db") == 0) {
        weather->mBackFileIndex = 1;
        if (gFonMountCluster) {
            gFonMountCluster->Reinit();
        }
        SetWeatherEnvMode(strcmp(CurrentRoomModuleName(game), "db") == 0 ? 5 : 6, 0.0f);
    } else {
        if (strcmp(CurrentRoomModuleName(game), "da") == 0 || strcmp(CurrentRoomModuleName(game), "ab") == 0) {
            SetWeatherEnvMode(7, 0.0f);
        }
        weather->mBackFileIndex = 0;
        if (gFonMainCluster) {
            gFonMainCluster->Reinit();
        }
    }

    TaskAnmKey* const anmKey = new TaskAnmKey(game, "Faza8Key", 8, 1.0);
    anmKey->Start();

    gMirrorObj.GetMirrors()->mIniParams->mFarPlane = 200.0;
    game->mIniParams->mFarPlane                    = 1000.0;
    BlockRef::SetActiveList(BlockContainer::FindBlockByName(nullptr, "english"),
        gGameApp.mLanguage == GameApp::kLangEnglish ? 1 : 0);
    gGameApp.mStateFlags &= ~GameApp::kAppGameKeysLocked;
}

// 0x56D760 - разложить битовую маску по четырём флагам HUD
static void ApplyHudFlagMask(uint32 mask) {
    gHudFlag0    = 0;
    gHudFlagBit6 = (mask >> 6) & 1;
    gHudFlagBit8 = (mask >> 8) & 1;
    gHudFlagBit9 = (mask >> 9) & 1;
}

// Владелец двух параллельных массивов объектов с виртуальным удалением; класс не установлен
struct LevelObjectArrays {
    int32 mCount;
    DoubleLinkedNode** mPrimary;
    BlockBase** mSecondary;

    // 0x5A7150. Счётчик, массивы и элемент mSecondary перечитываются после каждого вызова
    ~LevelObjectArrays() {
        for (int32 i = 0; i < mCount; ++i) {
            if (DoubleLinkedNode* const obj = mPrimary[i]) {
                delete obj;
            }
            if (BlockBase* const obj = mSecondary[i]) {
                obj->Remove();
                if (BlockBase* const again = mSecondary[i]) {
                    delete again;
                }
            }
        }
        if (mPrimary) {
            delete[] mPrimary;
        }
        if (mSecondary) {
            delete[] mSecondary;
        }
    }
};

// 0x6CE398 и 0x6F34BC: писателя нет, значения всегда ноль, обе ветки ниже в игре мертвы
static LevelObjectArrays* gLevelObjectArrays = nullptr;
static int32 gCloseRecordOnEndLevel          = 0;

// 0x56EE30 - сброс глобалов заезда при завершении уровня: хендлы задач HUD/погоды/моря, флаги HUD и терраин
static void EndLevelCleanup() {
    gVrModuleSlotBase = 0;
    if (LevelObjectArrays* const arrays = gLevelObjectArrays) {
        delete arrays;
        gLevelObjectArrays = nullptr;
    }
    if (gCloseRecordOnEndLevel) {
        // игра берётся у gMenuControls
        TheGame* const game = gMenuControls->GetTheGame();
        if (game->mReplayFile) {
            fclose(game->mReplayFile);
            game->mReplayFile      = nullptr;
            game->mReplayRecording = 0;
        }
        gCloseRecordOnEndLevel = 0;
    }
    gHudFlag0    = 0;
    gHudFlagBit8 = 0;
    gHudFlagBit6 = 0;
    gTaskMess    = nullptr;
    gTaskInfo    = nullptr;
    gTaskPager   = nullptr;
    gTaskWipers  = nullptr;
    gTaskWeather = nullptr;
    gMarineNode  = nullptr;
    delete gTerrain;
    gTerrain = nullptr;
}

// Пул локальных сетевых id предметов; шаг между id 10 - запас под под-узлы одного предмета

// 0x5C5B80
int32 TheGame::AllocNetItemId() {
    for (int32 idx = 0; idx < 1000; ++idx) {
        if (mNetItemIdUsed[idx] == 0) {
            mNetItemIdUsed[idx] = 1;
            return mNetItemIdBase + idx * 10;
        }
    }
    LogError("anmindex limit");
    return -1;
}

// 0x5C5BC0
void TheGame::ReleaseNetItemId(int32 netId) {
    // Граница проверяется только сверху: netId меньше mNetItemIdBase даёт отрицательный индекс и запись до начала
    // массива. id выдаёт только AllocNetItemId, гостевые предметы сюда не приходят
    if (netId > 1000000) {
        return;
    }
    // Знаковое деление на 10
    mNetItemIdUsed[(netId - mNetItemIdBase) / 10] = 0;
}

// 0x4E0D60 (слот 53) - пять обработчиков подряд, выход на первом ненулевом. ItemSyncGame::ProcessNetMessage
// зовётся квалифицированно: слот 53 у живого объекта занят этим методом, виртуальный вызов дал бы рекурсию.
// ProcessReplayGameMessage всегда возвращает 0, его проверка недостижима
// 0x672984 - VR-id машины из последнего сообщения реплея 0x3BE/0x3BF; пишет и
// SpawnWorldObjectByName. Назначение не установлено
static int32 gDword672984 = 100000;
// 0x675D3C - VR-id машины последней пересадки в другой модуль; читателей нет
static int32 gDword675D3C = -1;

// Сообщение 0x3BB - время и погода у ведомого (16 или 8 байт)
struct ReplayWeatherRecord {
    float mTimeStart;     // 0x00
    float mWeatherStart;  // 0x04
    float mWeatherTarget; // 0x08 - только при size > 8
};
// Сообщения 0x3BC/0x3C1/0x3C2/0x3C3 - значение состояния предмета реестра
struct ReplayItemStateRecord {
    int32 mVrId;  // 0x00
    int32 mValue; // 0x04
};

// 0x56D060 - колбэк взрыва колонки при воспроизведении: у заправки уже есть взорванные колонки
static int32 IsBenzoBlownReplay(int32 /*pump*/, int32 /*mode*/, ItemBenzo* benzo) {
    return benzo->GetBlownMask() != 0 ? 1 : 0;
}

// 0x56F8A0 - пересадка камеры из сообщения реплея 0x3BE. Машина уже порождена - камера садится на неё; иначе
// загружается её модуль с комнатой и матрицей комнаты. Без машины при пустом имени модуля или комнаты strcpy
// получает nullptr
static void ApplyReplayVehicleSwitch(int32 vrId, int32 /*objId*/, char* moduleName, char* roomName, const Matrix& pose) {
    gLastSeaModule = nullptr;
    if (moduleName && !moduleName[0]) {
        moduleName = nullptr;
    }
    if (roomName && !roomName[0]) {
        roomName = nullptr;
    }

    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(vrId);
    if (obj && obj->mSpawned) {
        Vehicle* const attached = gViewerInstance->mAttachedVehicle;
        if (!attached) {
            return;
        }
        if (moduleName) {
            GameModule* const own = static_cast<BlockAnmObj*>(attached)->mModule;
            if (strcmp(moduleName, own->mModuleName) != 0) {
                gLastSeaModule = gTheGame->FindGameModule(own->mModuleName);
            }
        }
        Vehicle* const vehicle = static_cast<Vehicle*>(obj->mSpawned);
        gViewerInstance->AttachVehicle(vehicle);
        gMirrorObj.UpdateVehicleRoom(vehicle);
        return;
    }

    if (gTheGame->mBackgroundLoader) {
        gTheGame->mBackgroundLoader->CompletePending();
    }
    gDword675D3C                 = vrId;
    gEnvRefreshTick              = gTheGame->mTaskManager.mTickCount;
    gTheGame->mCurrentRoomMatrix = pose;
    gTheGame->mCurrentRoom->SetRoomName(roomName);
    gTheGame->mCurrentRoom->SetName(moduleName);
    gMirrorObj.UpdateVehicleRoom(nullptr);
    gTheGame->LoadModuleAndSetRoom(moduleName, roomName);
}

// 0x56D080 - сообщения реплея 951..963. Возврат всегда 0
static int ProcessReplayGameMessage(int msgId, char* data, int size) {
    switch (msgId) {
        case kNetMsgPlayerLoaded:
            gPlayersMpData.mLoadedFlags[static_cast<uint8>(data[0])] = 1;
            return 0;
        case kNetMsgEndGame: {
            const uint8 phase = static_cast<uint8>(data[0]);
            if (phase == MenuEndGame::kNetCmdExitToMenu) {
                gTheGame->mExitToMenuPending = 1;
            } else {
                gMenuEndGame->Open(phase);
            }
            return 0;
        }
        case kNetMsgRaceScore: { // double из невыровненного int32 по индексу байта
            int32 value;
            memcpy(&value, data + 1, sizeof(value));
            gNetRaceResults[static_cast<uint8>(data[0])] = static_cast<double>(value);
            return 0;
        }
        case kNetMsgWeather: {
            if (!gTaskWeather) {
                return 0;
            }
            if (gMenuControls->GetRecordPlayState() <= kRecordOn && gMenuControls->GetMultiplayerMode() != 2) {
                return 0;
            }
            const ReplayWeatherRecord* const rec = reinterpret_cast<const ReplayWeatherRecord*>(data);
            gTaskWeather->SetTimeAndWeather(rec->mTimeStart, rec->mWeatherStart, 24.0, 1.0);
            if (size > 8) {
                gTaskWeather->mWeatherTarget = rec->mWeatherTarget;
            }
            return 0;
        }
        case kNetMsgMineState: {
            const ReplayItemStateRecord* const rec = reinterpret_cast<const ReplayItemStateRecord*>(data);
            const int32 state                      = rec->mValue;
            VrStateObj* const obj                  = gTheGame->GetModuleRegistry()->GetById(rec->mVrId);
            if (!obj) {
                return 0;
            }
            static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = state;
            ItemMine* const mine                                 = static_cast<ItemMine*>(obj->mSpawned);
            if (!mine) {
                return 0;
            }
            mine->SetState(state);
            if (state != ItemTrap::kTrapTriggered) {
                return 0;
            }
            // Позиция из той же развилки, что у GetMatrix
            Matrix pose = mine->ItemBase::GetMatrix();
            // Имя звука - пустая строка
            Task* const blast = new TaskEffectAnim(gMenuControls->GetTheGame(), static_cast<BlockAnmObj*>(mine)->GetRoot(), pose.pos, 2.0, "mineExplose", gPoolFreeListsText, 3, 0.1);
            blast->Start();
            return 0;
        }
        case kNetMsgPinState:
        case kNetMsgRadarState: { // шипам пишется ещё и дескриптор
            const ReplayItemStateRecord* const rec = reinterpret_cast<const ReplayItemStateRecord*>(data);
            VrStateObj* const obj                  = gTheGame->GetModuleRegistry()->GetById(rec->mVrId);
            if (!obj) {
                return 0;
            }
            if (msgId == kNetMsgPinState) {
                static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = rec->mValue;
                ItemPin* const pin                                   = static_cast<ItemPin*>(obj->mSpawned);
                if (pin) {
                    pin->SetState(rec->mValue);
                }
            } else {
                ItemRadar* const radar = static_cast<ItemRadar*>(obj->mSpawned);
                if (radar) {
                    radar->SetState(rec->mValue);
                }
            }
            return 0;
        }
        case kNetMsgBenzoState: {
            const ReplayItemStateRecord* const rec = reinterpret_cast<const ReplayItemStateRecord*>(data);
            const int32 mask                       = rec->mValue;
            VrStateObj* const obj                  = gTheGame->GetModuleRegistry()->GetById(rec->mVrId);
            if (!obj) {
                return 0;
            }
            ItemBenzo* const benzo = static_cast<ItemBenzo*>(obj->mSpawned);
            if (!benzo) {
                return 0;
            }
            if (benzo->GetBlownMask() == 0 && mask != 0) {
                int32 bits = 0;
                for (int32 m = mask; m != 0; m >>= 1) {
                    ++bits;
                }
                // Для бита "сгорела" колонки p выходит p + 1
                const int32 pump = bits / 2;
                Matrix pose      = benzo->ItemBase::GetMatrix();
                CreateTaskBlowBenzo(&pose, pump, IsBenzoBlownReplay, benzo);
            }
            benzo->SetBlownMask(mask);
            return 0;
        }
        case kNetMsgVehicleSwitch: {
            VehicleSwitchRecord* const rec = reinterpret_cast<VehicleSwitchRecord*>(data);
            const int32 objId              = size > 0x44 ? rec->mObjId : 0;
            gDword672984                   = rec->mVrId;
            ApplyReplayVehicleSwitch(rec->mVrId, objId, rec->mModuleName, rec->mRoomName, rec->mPose);
            return 0;
        }
        case kNetMsgPlayerVehicle:
            if (gMenuControls->GetRecordPlayState() > kRecordOn) {
                gDword672984 = *reinterpret_cast<const int32*>(data);
            }
            return 0;
        case kNetMsgWipers:
            gReplayWipersOn = static_cast<uint8>(data[0]);
            return 0;
        default:
            return 0;
    }
}

// Блок kNetMsgEffectAtPos. Смысл полей после позиции зависит от рода
struct EffectAtPositionRecord {
    uint8 mKind;   // 0x00 - kNetEffect*
    Vector3 mPos;  // 0x04
    Vector3 mDir;  // 0x10 - скорость (у пара mDir.x - масштаб)
    Vector3 mDir2; // 0x1C - скорость осколков (у дыма mDir2.x - плотность)
    float mSpeed;  // 0x28
    int32 mCount;  // 0x2C
    float mSize;   // 0x30
};
static_assert(offsetof(EffectAtPositionRecord, mDir2) == 0x1C, "EffectAtPositionRecord::mDir2");
static_assert(offsetof(EffectAtPositionRecord, mSize) == 0x30, "EffectAtPositionRecord::mSize");

// 0x4BC6A0 - принять эффект по позиции: искры двух видов, осколки, дым повреждения, выхлоп, пар, шлейф дыма,
// взрыв. Всё - локально, без повторной рассылки. Роды 7 и 8 приняты без действия
static int ProcessPositionMsgReceived(int msgId, char* data) {
    if (msgId != kNetMsgEffectAtPos) {
        return 0;
    }
    EffectAtPositionRecord* const rec = reinterpret_cast<EffectAtPositionRecord*>(data);
    switch (rec->mKind) {
        case kNetEffectSparks:
            EmitSparks(&rec->mPos, &rec->mDir, 0);
            return 1;
        case kNetEffectSparks2:
            EmitSparksType2(&rec->mPos, &rec->mDir, 0);
            return 1;
        case kNetEffectCrashDebris:
            EmitCrashDebris(&rec->mPos, &rec->mDir, &rec->mDir2, rec->mSpeed, rec->mCount, rec->mSize, 0);
            return 1;
        case kNetEffectDamageSmoke:
            EmitDamageSmoke(&rec->mPos, &rec->mDir, rec->mDir2.x, 0);
            return 1;
        case kNetEffectExhaust:
            // Второй аргумент берётся битами mDir2.x
            EmitExhaustSmoke(&rec->mPos, &rec->mDir, BitsFromFloat(rec->mDir2.x), 0);
            return 1;
        case kNetEffectVapor:
            EmitVapor(&rec->mPos, rec->mDir.x, 0);
            return 1;
        case 7:
        case 8:
            return 1;
        case kNetEffectSmokePlume:
            SpawnSmokePlume(&rec->mPos, &rec->mDir, 0);
            return 1;
        case kNetEffectBlow:
            InitTaskBlow(&rec->mPos, 0);
            return 1;
        default:
            return 0;
    }
}

int TheGame::ProcessNetMessage(int msgId, char* data, int size) {
    // H1 - "предмет родился / жив": msgId 900/903/904
    if (ItemSyncGame::ProcessNetMessage(msgId, data, size)) {
        return 1;
    }
    // H2 - сообщения 951..963, всегда 0
    if (ProcessReplayGameMessage(msgId, data, size)) {
        return 1;
    }
    // H3 - сообщения движущихся предметов
    if (ProcessMovingItemNetMessage(msgId, data)) {
        return 1;
    }
    // H4 - записи игроков сетевой сессии, msgId 991..999
    if (ProcessMpPlayerMessage(msgId, data, size)) {
        return 1;
    }
    // H5 - эффекты по позиции; возвращается результат обработчика
    return ProcessPositionMsgReceived(msgId, data);
}

// OnModuleLoaded (слот 23) и его колбэк обхода

// 0x6F3440 / 0x6F3444 - игра и имя модуля для колбэка регистрации anmobj
// (пишет только OnModuleLoaded, читает только колбэк)
static TheGame* gAnmObjRegGame    = nullptr;
static char* gAnmObjRegModuleName = nullptr;

// 0x56DFF0 - колбэк GameModule::TraverseTree: блок "anmobjNNNNNNN" регистрируется в реестре VR-модулей под
// id = atol(имя + 6): id / 100000 == 2 - придорожный объект (TrashVrRecord), id / 100000 == 0 - предмет,
// подтип (id / 1000) % 100 = 1..4. Блоку ставится Hidden: объект порождает реестр. Возврат всегда -1.
// Записи зануляются: strncpy(31) оставляет хвост мусором
static int RegisterModuleAnmObj(BlockBase* block, void* /*data*/) {
    char* const name = block->mName;
    if (!name || strncmp(name, "anmobj", 6) != 0) {
        return -1;
    }
    for (int32 i = 6; i < 13; ++i) {
        if (name[i] < '0' || name[i] > '9') {
            LogError("incorrect anmobject name");
        }
    }
    const int32 id  = atol(name + 6);
    const int32 sub = (id / VrStateObj::kIdClassStride) % 100;

    const int32 kind = id / VrStateObj::kIdGroupStride;
    if (kind == VrStateObj::kGroupTrash) {
        if (block->mType != BlockType::AnmObj) {
            LogError("incorrect anmobject type");
        }
        if (gMenuControls->GetRecordPlayState() == kReplayPlayback) {
            block->SetFlag(BlockFlag::Hidden);
            return -1;
        }
        if (gNetSession.mIsOn) {
            if ((id % VrStateObj::kIdClassStride) % static_cast<int32>(gNetSession.mPlayersCount) != gNetSession.mLocalPlayerIndex) {
                block->SetFlag(BlockFlag::Hidden);
                return -1;
            }
        }
        const int created     = gAnmObjRegGame->mModuleRegistry.CreateById(id, gAnmObjRegModuleName);
        VrStateObj* const obj = gAnmObjRegGame->mModuleRegistry.GetById(id);
        OvlBase* const res    = gTBClusterRows[GetNumberTechFromAO(sub)].mObj[0];
        if (res) {
            obj->mMemSize = res->GetCpuSize();
        }
        if (created != 0) {
            if (created == -2) {
                block->SetFlag(BlockFlag::Hidden);
            }
            return -1;
        }

        BlockAnmObj* const anm = static_cast<BlockAnmObj*>(block);
        Matrix pose;
        anm->mSpace->GetMatrix(pose);
        const char* const modelName = anm->mModel->mName;
        const char* const rootName  = block->GetRoot()->mName;

        TrashVrRecord rec {};
        rec.mAoNumberTech    = sub;
        rec.mSubNum          = id % VrStateObj::kIdClassStride;
        rec.mGuest           = 0;
        rec.mActivate        = 0;
        rec.mNetId           = 0;
        rec.mVelocity        = gZeroVector;
        rec.mAngularVelocity = gZeroVector;
        rec.mPose            = pose;
        strncpy(rec.mRoomName, rootName, 31);
        strncpy(rec.mNodeName, modelName, 31);
        block->SetFlag(BlockFlag::Hidden);
        gTheGame->mModuleRegistry.SetObjData(id, block->mModule->mModuleName, sizeof(rec), &rec);
        obj->StreamByBudget(&gTheGame->mModuleRegistry);
        return -1;
    }
    if (kind != 0) {
        return -1;
    }

    if (block->mType != BlockType::AnmObj) {
        LogError("incorrect anmobject type");
    }
    const int created = gAnmObjRegGame->mModuleRegistry.CreateById(id, gAnmObjRegModuleName);
    if (created != 0) {
        if (created == -2) {
            block->SetFlag(BlockFlag::Hidden);
        }
        return -1;
    }
    VrStateObj* const obj = gAnmObjRegGame->mModuleRegistry.GetById(id);

    if (sub == 1 || sub == 2 || sub == 4) {
        ItemSpawnRecord rec {};
        rec.mId    = id;
        rec.mState = 0;
        strncpy(rec.mBlockName, block->GetRoot()->mName, 31);
        strncpy(rec.mKeyName, name, 31);
        rec.mIsOutsidePlayback = gMenuControls->GetRecordPlayState() <= kRecordOn ? 1 : 0;
        gAnmObjRegGame->mModuleRegistry.SetObjData(id, block->mModule->mModuleName, sizeof(rec), &rec);
    } else if (sub == 3) {
        RadarSpawnRecord rec {};
        rec.mId = id;
        strncpy(rec.mBlockName, block->GetRoot()->mName, 31);
        strncpy(rec.mKeyName, name, 31);
        rec.mIsOutsidePlayback = gMenuControls->GetRecordPlayState() <= kRecordOn ? 1 : 0;
        gAnmObjRegGame->mModuleRegistry.SetObjData(id, block->mModule->mModuleName, sizeof(rec), &rec);
    } else {
        char text[192];
        sprintf(text, "SubType(=%d) of anmobj(s=%s) is incorrect. (max=%d)", sub, name, 1);
        LogError(text);
    }
    block->SetFlag(BlockFlag::Hidden);
    obj->StreamByBudget(&gTheGame->mModuleRegistry);
    return -1;
}

// 0x616700 - метод Terrain: материалы деталей поверхности "ter000/050/100" (ровно три, крайние обязательны)
// и сброс ленивого кэша материала у пяти слоёв растительности
static void TerrainSetDetailMaterials(Terrain* terrain, Material** materials, int32 count) {
    TerrainSurface* const surface = terrain->mMesh->mSurface;
    if (count == 3 && materials[0] && materials[2]) {
        surface->mMaterialA                       = materials[0];
        surface->mMaterialMid                     = materials[1];
        surface->mMaterialB                       = materials[2];
        surface->mMaterialA->mInternalTexCoordsId = 1;
        surface->mMaterialB->mInternalTexCoordsId = 0;
    } else {
        KingReportError(static_cast<int32>(0x88762712), " File = %s, Line = #%ld, Date = %s ", "C:\\Nek\\VRAPPLVS\\terrain\\TMesh.inl", 308, "Dec  4 2007");
        surface->mMaterialA = nullptr;
        surface->mMaterialB = nullptr;
    }

    TerrainDetailChunkLayer** const layers = terrain->mChunkLayers;
    if (layers[0] && layers[1] && layers[2] && layers[3] && layers[4]) {
        for (int32 i = 0; i < 5; ++i) {
            layers[i]->mMaterial = nullptr;
        }
    }
}

void TheGame::OnModuleLoaded(GameModule* module) {
    gAnmObjRegGame       = this;
    gAnmObjRegModuleName = module->mModuleName;
    module->TraverseTree(RegisterModuleAnmObj, nullptr);

    BlockBase* const sky = module->FindBlockByName("skyMirrorKey");
    gDword7025DC         = 0;
    if (sky && sky->mType == BlockType::Ref && gTaskWeather) {
        const double count = static_cast<double>(sky->GetSubBlocksCount());
        BlockRef::SetActiveList(sky, static_cast<int32>(gTaskWeather->GetCloudiness(0.0) * count));
    }

    const char* const name = module->mModuleName;
    if (strcmp(name, "aa") == 0 || strcmp(name, "tr") == 0) {
        Material* materials[3];
        materials[0] = NamedResourceStorage::GetByName<Material>("ter000");
        materials[1] = NamedResourceStorage::GetByName<Material>("ter050");
        materials[2] = NamedResourceStorage::GetByName<Material>("ter100");
        TerrainSetDetailMaterials(gTerrain, materials, 3);

        const Matrix view = gMenuControls->GetTheGame()->GetViewMatrix();
        Vector3 fwd;
        fwd.x = view.up.x * gWorldFront.z + view.front.x * gWorldFront.y + view.right.x * gWorldFront.x;
        fwd.y = view.up.y * gWorldFront.z + view.front.y * gWorldFront.y + view.right.y * gWorldFront.x;
        fwd.z = view.up.z * gWorldFront.z + view.front.z * gWorldFront.y + view.right.z * gWorldFront.x;
        gTerrain->SetViewBBox(&view.pos, &fwd, &gWorldUp);
    }

    onModuleLoadX(module->mModuleName);

    for (int32 i = 0; i < module->mMaterialCount; ++i) {
        Material& mat = module->mMaterials[i];
        if (strncmp(mat.mName, "mat_refl_road", 13) == 0) {
            mat.mFlags |= MATERIAL_HAS_REFLECTION;
            mat.mReflection = 0.65f;
        }
    }
    gScene3D.InvalidateMaterials();
    TreeRender::BuildModuleTrees(module);
}

// 0x4E0250
TheGame::TheGame(Rect* rect)
    : ItemSyncGame(rect) {
    gGameApp.mMidiEnabled = 0;
}

// Виртуалы L4

// 0x4E0980 (слот 25) - сбрасывает 2 глобала кадра и уходит в тело L1
void* TheGame::RenderRoom() {
    DrawStatCell(0x6F6600)[0] = 0;
    DrawStatCell(0x6F6600)[1] = 0;
    *DrawStatCell(0x6F663C)   = 0;
    return GameBase::RenderRoom();
}

// Логика слота 27 (0x4E09D0)
bool TheGame::UpdateForegroundStage() {
    const ClockTrackScope clock(platform::ClockTrack::Logic);
    PumpMessagesAndReplay();

    for (ListItem* link = gMovingBoxRegistry; link;) {
        SelfListItem* const node = static_cast<SelfListItem*>(link);
        if (!node) {
            break;
        }
        MovingItem* const item = static_cast<MovingItem*>(node);
        if (item->mIsGuest) {
            item->RunAfterSRMIEvents();
        }
        // Гнущиеся придорожные объекты, ушедшие от игрока дальше sqrt(100000)
        // либо от точки спавна дальше 500, удаляются на следующем кадре.
        if (item->mShapeKind == MovingItem::kShapeBox && static_cast<MovingBox*>(item)->mBoxKind == MovingBox::kBoxKindTree) {
            TreeBox* const tree = static_cast<TreeBox*>(item);
            // NaN не снимает
            if ((GetPlayerReferencePos() - tree->GetPosMatrix().pos).LengthSq() > 100000.0f || (tree->mSpawnPose.pos - tree->GetPosMatrix().pos).LengthSq() > 250000.0f) {
                tree->Destroy();
                break;
            }
        }
        link = node->mNext;
    }
    return true;
}

void TheGame::DrawForegroundOverlay() {
    gViewerInstance->DrawSoftwareHud();
}

void TheGame::SyncViewRects() {
    const Rect view = {0, GetTopBarBottom(), gGameApp.mWidth, gGameApp.mHeight};
    for (ScreenElement* const e : std::initializer_list<ScreenElement*> {this, gCabChan}) {
        if (!e) {
            continue;
        }
        const Rect rect = e->GetWinRect();
        if (rect.left != view.left || rect.top != view.top || rect.right != view.right || rect.bottom != view.bottom) {
            e->InitGraphicsRect(view);
        }
    }
}

void TheGame::PrepareScene() {
    GameBase::PrepareScene();
    if (gViewerInstance) {
        SyncViewRects();
    }
    if (mRenderer) {
        const Vehicle* const own = gViewerInstance ? gViewerInstance->mAttachedVehicle : nullptr;
        mRenderer->EditView().SetCaps(kViewHidesOwnVehicle, own && own->mCargo.mIsCabView != 0);
    }
    if (gTaskWeather) {
        gTaskWeather->ApplyToScene();
    }
    if (gTaskTrafficLights) {
        gTaskTrafficLights->ApplyToScene();
    }
    if (gViewerInstance && gViewerInstance->mTaskTrafficLight) {
        gViewerInstance->mTaskTrafficLight->ApplyToScene();
    }
    Vehicle::UpdateGuestWheels();
    MovingItem::UpdateModelStates();
    if (mCurrentRoom) {
        Vehicle::UpdateFrameVisibility();
    }
}

void TheGame::StepScene() {
    if (!mCurrentRoom) {
        return;
    }
    // Терраин и море шагают, только пока могут попасть в кадр: вдали шаг не нужен,
    // а скачок камеры к ним перестраивает сетку целиком
    const Vector3 viewPos = GetViewMatrix().pos;
    const double range    = mIniParams->mFarPlane;
    if (gTerrain && gTerrain->IsInRange(viewPos, range)) {
        gTerrain->StepFrame();
    }
    if (gMarineNode && gMarineNode->IsInRange(viewPos, range)) {
        gMarineNode->StepFrame(mGlobalRate);
    }
    TreeRender::PrepareFrame(static_cast<float>(mGlobalRate));
    Vehicle::BuildVisibleShadowsAndFlares();
    Vehicle::UpdateAllHeadlightLamps();
    MovingItem::BuildContactShadows(viewPos);
    StepWeldingSparkles();
}

// Логика слота 26 (0x4E0BD0)
void TheGame::UpdateBackgroundStage() {
    const ClockTrackScope clock(platform::ClockTrack::Logic);
    GameBase::UpdateBackgroundStage();
}

// 0x50C1D0 - при открытой панели F1..F3, остановившей мир, снять панели, отпустить мир и вернуть руль
// из FFB-паузы; 1 - клавиша поглощена
static int32 CloseGamePauseOverlay() {
    if (!gMenuControls->IsAnyHudPanelOpen() || !gTheGame->IsWorldStopRequested()) {
        return 0;
    }
    gMenuControls->CloseHudPanels();
    CloseInGamePause();
    joySendFFBCommand(8); // возобновить FFB
    return 1;
}

// 0x4E0C60 (слот 37) - свитч по коду клавиши kEvKeyDown
int TheGame::ProcessKeyEvent(ControllerData* event) {
    if (event->id == platform::kEvKeyDown) {
        switch (event->keyPressed) {
            case platform::kKeyPause:
            case platform::kKeyEscape:
                return GameBase::ProcessKeyEvent(event);
            case platform::kKeyF1:
            case platform::kKeyF2:
            case platform::kKeyF3: {
                const int32 closed = CloseGamePauseOverlay();
                if (closed) {
                    return closed;
                }
                ViewerHandleMessage(gViewerInstance, event);
                return 0;
            }
            case platform::kKeyF5:
            case platform::kKeyF6:
            case platform::kKeyF7:
                if (gConfF5F6F7) {
                    GameBase::ProcessKeyEvent(event);
                }
                break;
            default:
                break;
        }
    }
    ViewerHandleMessage(gViewerInstance, event);
    return 0;
}

// 0x4DF5C0 - VR-запись объекта по классу id / 100000: 2 - придорожный объект (гость), 3 - вертолёт.
// taskId и nodeRadius не читаются. Возврат всегда 0
static int SpawnWorldObjectByIdClass(TheGame* game, char* moduleName, char* containerName, char* nodeName, int32 /*taskId*/, float /*nodeRadius*/, int32 id, Matrix pose, int32 netId) {
    const int32 kind = id / VrStateObj::kIdGroupStride;
    if (kind == VrStateObj::kGroupTrash) {
        TrashVrRecord rec {};
        rec.mAoNumberTech    = id % VrStateObj::kIdGroupStride / VrStateObj::kIdClassStride;
        rec.mSubNum          = id % VrStateObj::kIdClassStride;
        rec.mGuest           = 1;
        rec.mActivate        = 0;
        rec.mNetId           = netId;
        rec.mVelocity        = gZeroVector;
        rec.mAngularVelocity = gZeroVector;
        rec.mPose            = pose;
        strncpy(rec.mRoomName, containerName, 0x1F);
        strncpy(rec.mNodeName, nodeName, 0x1F);
        game->mModuleRegistry.SetObjData(id, moduleName, sizeof(rec), &rec);
        return 0;
    }
    if (kind != VrStateObj::kGroupCopter) {
        return 0;
    }

    const int32 copterId = id % VrStateObj::kIdClassStride + VrStateObj::kClassCopter * VrStateObj::kIdClassStride;
    int32 techId         = 0;
    if (gTechClassFirst[5] < gTechDataCount) {
        techId = gTechClassFirst[5];
    }

    CopterStateRecord rec {};
    rec.mTechId          = techId;
    rec.mVelocity        = gZeroVector;
    rec.mAngularVelocity = gZeroVector;
    rec.mBehaviourState  = 11;
    rec.mTargetOwnerId   = 0;
    rec.mPose            = pose;
    rec.mStreamRadius    = 600.0f;
    rec.mNetControlled   = 1;
    rec.mNetId           = netId;
    strncpy(rec.mBlockName, containerName, 0x1F);
    strncpy(rec.mBlockName2, "k50", 0x1F);

    // Код модуля - два символа имени контейнера после "room_"
    char copterModule[12];
    strncpy(copterModule, containerName + 5, 2);
    copterModule[2] = 0;

    game->mModuleRegistry.SetObjData(copterId, copterModule, sizeof(rec), &rec);
    VrStateObj* const obj = game->mModuleRegistry.GetById(copterId);
    if (!gK50CarClassRes) {
        WriteLogError("add_helicopter():copterCluster==NULL");
        return 0;
    }
    // Результат GetById не проверяется
    obj->mMemSize = gK50CarClassRes->GetCpuSize();
    return 0;
}

// Индекс записи gTechData по имени узла машины; не найдено - gTechDataCount
static int32 FindTechIndexByCarNode(const char* nodeName) {
    int32 index = 0;
    while (index < gTechDataCount && strcmp(nodeName, gTechData[index].mCarNode) != 0) {
        ++index;
    }
    return index;
}

// 0x4D83D0 - породить объект мира по имени модуля: стартовый светофор ("Traffic_Light") либо VR-запись реестра
// (грузовик 100xxx, полуприцеп 101xxx, класс 2/3 через SpawnWorldObjectByIdClass). taskId и nodeRadius уходят
// только туда. Возврат - светофор либо 0
static TaskTrafficLight* SpawnWorldObjectByName(TheGame* game, char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) {
    if (strcmp(moduleName, "Traffic_Light") == 0) {
        if (!gViewerInstance || gViewerInstance->mTaskTrafficLight) {
            return nullptr;
        }
        gViewerInstance->mTaskTrafficLight = new TaskTrafficLight(game, netId);
        game->mTaskManager.Add(gViewerInstance->mTaskTrafficLight);
        if (game == gTheGame) {
            gViewerInstance->mTaskTrafficLight->mStartsRace = 1;
        }
        gViewerInstance->mTaskTrafficLight->StartSequence();
        return gViewerInstance->mTaskTrafficLight;
    }

    ModuleRegistry* const reg = &game->mModuleRegistry;
    reg->FindByName(moduleName);
    VrStateObj* const old = reg->GetById(vrIndex);
    if (old) {
        if (old->mSpawned) {
            old->Unload(reg);
        }
        reg->BindAndSyncObj(nullptr, old, 0);
        reg->RemoveById(vrIndex);
    }
    reg->CreateById(vrIndex, moduleName);
    VrStateObj* const obj = reg->GetById(vrIndex);
    if (!obj) {
        return nullptr;
    }
    obj->mFlags |= VrStateObj::kFlagPinned;

    if (obj->mModule->mLoadState & 2) {
        if (gTheGame->mBackgroundLoader) {
            gTheGame->mBackgroundLoader->CompletePending();
        }
    }

    const int32 objClass = obj->mId / VrStateObj::kIdClassStride;
    if (objClass == VrStateObj::kClassVehicle) {
        int32 spawnKind = 0;
        if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
            spawnKind = 2;
        } else if (vrIndex == gDword672984) {
            spawnKind = 1;
            obj->mFlags &= ~1;
            if (obj->mModule->mLoadState == VrStateMod::kLoadStateInactive) {
                game->mCurrentRoomMatrix = pose;
                game->mCurrentRoom->SetRoomName(containerName);
                game->mCurrentRoom->SetName(moduleName);
                gTheGame->LoadModuleAndSetRoom(moduleName, containerName);
                gEnvRefreshTick = gTheGame->mTaskManager.mTickCount;
            }
        }

        const int32 techIndex = FindTechIndexByCarNode(nodeName);
        VehicleStateRecord data(techIndex, 0, containerName, &pose, gPlayersPool.end(), nullptr, 0.0f, netId, spawnKind);
        reg->SetObjData(vrIndex, moduleName, sizeof(data), &data);
        // При ненайденном узле индекс = gTechDataCount: чтение за концом таблицы
        OvlBase* const cluster = gVehicleNodes[techIndex].mCarClassRes[0];
        if (cluster) {
            obj->mMemSize = cluster->GetCpuSize();
        } else {
            LogError("Not found cluster for truck");
        }
        obj->StreamByBudget(reg);

        if (gMenuControls->GetRecordPlayState() <= kRecordOn || spawnKind != 1) {
            return nullptr;
        }
        if (!obj->mSpawned) {
            Vehicle* const firstVehicle = gVehicleListHead ? VehicleFromLink(gVehicleListHead) : nullptr;
            if (firstVehicle) {
                UnloadVrModule(firstVehicle->mVrIndex);
            }
            LoadVrModuleByBudget(obj->mId);
        }
        Vehicle* const vehicle = static_cast<Vehicle*>(obj->mSpawned);
        if (!vehicle) {
            return nullptr;
        }
        gPlayerVehicle = vehicle;
        if (gViewerInstance) {
            gViewerInstance->AttachVehicle(vehicle);
            gMirrorObj.UpdateVehicleRoom(vehicle);
        }
        return nullptr;
    }

    if (objClass == VrStateObj::kClassSemitrailer) {
        const int32 techIndex = FindTechIndexByCarNode(nodeName);
        VehicleStateRecord data(techIndex, 0, containerName, &pose, gPlayersPool.end(), nullptr, 0.0f, netId, 0);
        reg->SetObjData(vrIndex, moduleName, sizeof(data), &data);
        OvlBase* const cluster = gVehicleNodes[techIndex].mCarClassRes[0];
        if (cluster) {
            obj->mMemSize = cluster->GetCpuSize();
        } else {
            LogError("Not found cluster for semitrailer");
        }
        obj->StreamByBudget(reg);
        return nullptr;
    }

    const int32 kind = obj->mId / VrStateObj::kIdGroupStride;
    if (kind == VrStateObj::kGroupTrash) {
        SpawnWorldObjectByIdClass(game, moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
        OvlBase* const res = gTBClusterRows[GetNumberTechFromAO(obj->mId / VrStateObj::kIdClassStride % 100)].mObj[0];
        if (res) {
            obj->mMemSize = res->GetCpuSize();
        }
        if (gMenuControls->GetRecordPlayState() > kRecordOn) {
            obj->mState = VrStateObj::kStateDeferred;
        }
        obj->StreamByBudget(reg);
        return nullptr;
    }
    if (kind != VrStateObj::kGroupCopter) {
        return nullptr;
    }
    SpawnWorldObjectByIdClass(game, moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        obj->mState = VrStateObj::kStateDeferred;
    }
    obj->StreamByBudget(reg);
    return nullptr;
}

// 0x4DF840 (слот 56)
void TheGame::SpawnWorldObject(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) {
    SpawnWorldObjectByName(this, moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
}

// 0x4DF8D0 (слот 57)
void TheGame::SpawnWorldObjectById(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) {
    SpawnWorldObjectByIdClass(this, moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
}

// 0x512510 (слот 22)
int TheGame::GetPathsForModuleName(const char* moduleName, std::string& outPath, std::string& outB3dName, std::string& outResName) {
    outPath                = mGamePath;
    const char* modeFolder = "ENV\\";
    if (gMenuControls->GetMultiplayerMode() != 0) {
        const int32 raceType = gMenuHost->GetRaceType();
        if (raceType == MenuHost::kRaceCircuit) {
            modeFolder = "MENV\\";
        } else if (raceType == MenuHost::kRaceTrial) {
            modeFolder = "MTR\\";
        } else {
            modeFolder = "MTB\\";
        }
    }
    outPath += modeFolder;
    outB3dName = std::string(moduleName) + ".b3d";
    outResName = std::string(moduleName) + ".res";
    return 0;
}

// Вспышки мигалок живут один кадр: расчёт создаёт их заново
static void RemoveSirenGlows() {
    if (!gThatSortNode) {
        return;
    }
    for (BlockBase* block = gThatSortNode->GetSubBlockAt(0); block;) {
        BlockBase* const next = static_cast<BlockBase*>(block->mNext);
        if (block->mName && std::strcmp(block->mName, "winkerGlow") == 0) {
            block->Remove();
            BlockAnmObj* const glow = static_cast<BlockAnmObj*>(block);
            delete glow->mSpace;
            delete glow;
        }
        block = next;
    }
}

// 0x4E0660 (слот 17) - завершение уровня
int TheGame::EndLevel() {
    RemoveSirenGlows();
    AEffectsShutdown();   // teardown кластера aeffects
    GameBase::EndLevel(); // реализация слота 17 уровня L1
    EndLevelCleanup();
    gViewerInstance   = nullptr;
    gCurrentRoomBlock = nullptr;
    strcpy(gCurrentRoomName, "None_Room");
    // Виртуальный слот 17 кабины; gCabChan не проверяется на null
    gCabChan->EndLevel();
    return joySetAutoCenter(0);
}

// 0x4E05E0 (слот 34) - старт игровой сессии; смысл слота - вызвать AEffectsInit
void TheGame::OnSessionStart() {
    joySetAutoCenter(0);
    // Отладочный резолвер символов из линкерной карты htruck.exe; в поставке этих файлов нет
    IsHardTruckExe();
    // Хэндлы звуков вида по именам ресурсов
    gViewerSounds.Init();
    // Сетевые id (база 980), sin-таблицы, CabChan и узлы машин
    InitGameSessionVehicles(this, kNetMsgItemBase);
    gInetMsgIdTrafficLight = static_cast<uint16>(gInetMsgIdBase + 1);
    // Перезагрузка ресурсов классов мусорных контейнеров
    ReloadTBClusterResources();

    // Пирамида проекции хранится double, а рабочая копия - float
    mXPyramidF = static_cast<float>(mXPyramid);
    mYPyramidF = static_cast<float>(mYPyramid);

    // Слот 34 уровня ItemSyncGame - база L1: главные объекты сцены и блок "viewer_object"; прямой вызов
    GameBase::OnSessionStart();

    AEffectsInit(this);
    for (GameModule* module = mGameModules; module; module = static_cast<GameModule*>(module->mNext)) {
        TreeRender::BuildModuleTrees(module);
    }
}

// 0x4E0770 (слот 35) - конец игровой сессии
void TheGame::OnSessionEnd() {
    gViewerInstance = nullptr;
    // Сброс списка машин и рантайм-состояния CabChan
    ShutdownGameSessionVehicles();

    // Прямой невиртуальный вызов слота 11 L1
    Rect hudRect {0, 40, 640, 300};
    GameBase::InitGraphicsRect(hudRect);

    gFixedStepTime                = 0.0f;
    gViewerSounds.mStopFadeFrames = 1;
    gHelicopterCount              = 0;
    // Сброс девяти глобалов кэша "последнего найденного дерева/блока"
    ResetCollisionTreeCaches();
    // Хвост уровня L3: пул сетевых id -> слив очереди пакетов -> сброс полей L1 и перезапуск сессии слотами 31/30;
    // прямой вызов
    ItemSyncGame::OnSessionEnd();

    AEffectsRestart(this);

    mIsViewCollisionEnabled = 0;
    gGameApp.SetMousePos(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
    // Сброс состояния ввода; вторую его половину (ReleaseUnboundKeys) GameApp::PollDeviceInput зовёт отдельно
    ResetInGameKeyStates();

    memset(gPadButtonHeld, 0, sizeof(gPadButtonHeld));
    memset(gPadButtonPressTime, 0, sizeof(gPadButtonPressTime));
}

// 0x573DD0 - ModuleRegistry::mUnloadCb: снести объект, порождённый CreateVehicle. Классы 1..4 и 101 - удаление
// виртуальным деструктором; у грузовика (100) ещё снимается флаг игрока. mSpawned зануляется только у 100/101.
// 1 - запись обработана
static int DestroyVehicle(VrStateObj* obj, int flags) {
    if (gPrevModuleUnloadCb && gPrevModuleUnloadCb(obj, flags)) {
        return 1;
    }

    switch (obj->mId / VrStateObj::kIdClassStride) {
        case VrStateObj::kClassVehicle: {
            Vehicle* const vehicle = static_cast<Vehicle*>(obj->mSpawned);
            if (!vehicle) {
                const PlayerId owner = static_cast<VehicleStateRecord*>(obj->mPayload)->mPlayerId;
                if (owner != gPlayersPool.end()) {
                    SetPlayerFlags(owner, GetPlayerFlags(owner) & ~0x10u);
                }
                return 1;
            }
            if (gMenuControls->GetRecordPlayState() < kReplayPlayback && (!gMenuControls->GetMultiplayerMode() || gMenuHost->GetRaceType() < MenuHost::kRaceTBall) && vehicle->mPlayerId != gPlayersPool.end()) {
                SetPlayerFlags(vehicle->mPlayerId, GetPlayerFlags(vehicle->mPlayerId) & ~AI_Player::kFlagVrDriven);
            }
            delete vehicle;
            --gLiveVehicleCount;
            obj->mSpawned = nullptr;
            return 1;
        }
        case VrStateObj::kClassSemitrailer: {
            Vehicle* const trailer = static_cast<Vehicle*>(obj->mSpawned);
            if (trailer) {
                delete trailer;
                obj->mSpawned = nullptr;
            }
            return 1;
        }
        case 1:
        case 2:
        case 3:
        case 4:
            // Указатель на удалённый предмет остаётся в записи
            delete static_cast<ItemNode*>(obj->mSpawned);
            return 1;
        default:
            return 0;
    }
}

namespace {

// Бюджет видеопамяти модулей на сессию, байт (верхний уровень оригинала)
constexpr int32 kModuleMemBudget = 0x5DC000;

} // namespace

// 0x571EB0 (слот 31) - загрузчик игровой сессии. Вход один - GameBase::OnSessionEnd, то есть тело бежит при
// каждом входе в заезд
void TheGame::PreLoadGame() {
    const LoadTimer timer("TheGame::PreLoadGame");
    // --- P1: задачи кадра, бюджет видеопамяти, блоки классов ---
    gTaskWeather = nullptr;
    gTaskWipers  = nullptr;
    gTaskPager   = nullptr;
    // Сюда кладётся глобал gTheGame, а не this
    gMenuControls->SetTheGame(gTheGame);

    // Бюджет растёт с плотностью трафика: при нехватке бюджета призраки появляются вдвое реже. Он общий для всей
    // техники сессии, поэтому плотность меньше 1 его не урезает. Режим берётся из меню: gIsMultiplayerRunning
    // выставит только xAiStartWorld
    const double densityScale  = gTrafficSettings.DensityScale(gMenuControls->GetMultiplayerMode() != 0);
    mModuleRegistry.mMemBudget = static_cast<int32>(kModuleMemBudget * std::max(1.0, densityScale));

    // Придорожные объекты: индекс gTechDataAdd -> "класс+номер" + 200. Счётчик перечитывается на каждой итерации
    {
        const LoadTimer phase("AllocClassBlocks");
        for (int32 i = 0; i < gTechDataAddCount; ++i) {
            mModuleRegistry.AllocClassBlock(GetAONumberFromTech(i) + 200);
        }
        mModuleRegistry.AllocClassBlock(300); // вертолёты
        mModuleRegistry.AllocClassBlock(100); // грузовики
        mModuleRegistry.AllocClassBlock(101); // полуприцепы
        mModuleRegistry.AllocClassBlock(1);
        mModuleRegistry.AllocClassBlock(2);
        mModuleRegistry.AllocClassBlock(3);
        mModuleRegistry.AllocClassBlock(4);
    }

    gPrevModuleLoadCb         = mModuleRegistry.mLoadCb;
    gPrevModuleUnloadCb       = mModuleRegistry.mUnloadCb;
    mModuleRegistry.mLoadCb   = &CreateVehicle;
    mModuleRegistry.mUnloadCb = &DestroyVehicle;

    gPlayerVehicle    = nullptr;
    gVrModuleSlotBase = 8 * gNetSession.mLocalPlayerIndex;

    // --- P2: ini-группа EFFECTS, стартовые время суток и погода ---
    GetPrivateProfileFloat("EFFECTS", "timestart", 10.0, &gTimeStart, gGameApp.mConfigFileName);
    GetPrivateProfileFloat("EFFECTS", "timetemp", 0.3, &gTimeRate, gGameApp.mConfigFileName);
    GetPrivateProfileFloat("EFFECTS", "wstart", 0.7, &gWeatherStart, gGameApp.mConfigFileName);
    GetPrivateProfileFloat("EFFECTS", "wtemp", 0.1, &gWeatherRate, gGameApp.mConfigFileName);

    // Ползунки меню - знаковые int16
    const int32 weather = gMenuControls->GetMultiplayerMode()
                              ? gMenuHost->GetWeather()
                              : gMenuStart->GetWeather();
    gWeatherTarget      = static_cast<double>(weather) * 0.01;

    const int32 daySize = gMenuControls->GetMultiplayerMode()
                              ? gMenuHost->GetDaySize()
                              : gMenuStart->GetDaySize();
    // Группировка ((d*0.01)*0.5)+0.02
    const double dayRate = static_cast<double>(daySize) * 0.01;

    gSaveStatOpt0     = 0;
    gSaveStatOpt1     = 0;
    gSaveStatWipersOn = 1;
    gSaveStatOpt3     = -1;
    gSaveStatOpt4     = 0;

    // Две ini-настройки, прочитанные выше - wstart (в gWeatherStart) и timetemp (в gTimeRate) - тут же затираются:
    // до задачи погоды доезжают только timestart и wtemp
    gWeatherStart = gWeatherTarget * 0.25;
    gTimeRate     = dayRate * 0.5 + 0.02;

    if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
        // Гейт типа гонки шире "== tball": сюда попадает 2 и всё, что больше
        if (gMenuControls->GetMultiplayerMode() && gMenuHost->GetRaceType() >= MenuHost::kRaceTBall) {
            // --- P3: сетевой матч "tball" - машина игрока ставится на поле записью в реестр модулей, мир не поднимается ---
            gVrModuleSlotBase      = gNetSession.mLocalPlayerIndex;
            gTheGame->mSyncEnabled = 1;

            const int32 slot   = gVrModuleSlotBase;
            const int32 parity = slot % 2;
            // Ровно 1.5707963, а не M_PI/2
            const double angle = (parity != 0) ? 1.5707963 : -1.5707963;

            // В X ложится 40*parity - 20, в Y - 2*(5*slot - 20)
            const Matrix translation = Matrix::Translation(
                static_cast<float>(40 * parity - 20),
                static_cast<float>(2 * (5 * slot - 20)),
                0.0f);
            const Matrix pose = Matrix::RotationZ(static_cast<float>(angle)) * translation;

            mCurrentRoom->SetRoomName("room_tb_000");
            mCurrentRoom->SetName("tb");

            const int32 vrId      = slot + VrStateObj::kClassVehicle * VrStateObj::kIdClassStride;
            gVrModuleIdToLoad     = vrId;
            const int32 techIndex = FindTechIndexByMpCarPrefix();
            const int32 color     = gMenuMultiplayer->GetSelectedColor();

            // Создание записи идёт через реестр глобала gTheGame...
            gTheGame->mModuleRegistry.CreateById(vrId, const_cast<char*>("tb"));
            VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(vrId);

            OvlBase* const carClassRes = gVehicleNodes[techIndex].mCarClassRes[color];
            if (carClassRes) {
                obj->mMemSize = carClassRes->GetCpuSize();
            } else {
                LogError("Not found cluster for truck");
            }

            // Хендл "ничей игрок" - gPlayersPool.end()
            const PlayerId playerId = gPlayersPool.end();

            // Запись состояния машины игрока
            VehicleStateRecord record(techIndex + 1000 * color, slot, "room_tb_000", &pose, playerId, nullptr, 0.0f, 0, 0);
            // ...а данные кладутся в собственный реестр (this), не в глобал
            mModuleRegistry.SetObjData(vrId, const_cast<char*>("tb"), sizeof(record), &record);
        } else {
            // --- P4: обычный старт (одиночный либо сетевой не-tball) ---
            char returnedString[32];
            IniReadString("EFFECTS", "live_absent", "off", returnedString, sizeof(returnedString), gGameApp.mConfigFileName);
            if (!strcmp(returnedString, "on")) {
                gPlayerRunGate = 1;
            }
            IniReadString("EFFECTS", "roadview", "off", returnedString, sizeof(returnedString), gGameApp.mConfigFileName);
            if (!strcmp(returnedString, "on")) {
                gRoadViewEnabled = 1;
            }

            gTheGame->mSyncEnabled = 1;
            {
                const LoadTimer phase("InitGameArrays");
                InitGameArrays();
            }

            // Флаги xAiStartWorld: бит 0 "мультиплеер", бит 1 "мы хост, мир поднимается из сейва". Хост (mode 1) получает
            // оба, клиент (2) - один
            int32 startFlags   = 0;
            const int32 mpMode = gMenuControls->GetMultiplayerMode();
            if (mpMode == 1) {
                startFlags = 3;
            } else if (mpMode == 2) {
                startFlags = 1;
            }

            // Стартовый пакет мира: mDifficulty пишется дважды (1.0, затем ползунок)
            AiWorldStartInfo info;
            info.mDifficulty      = 1.0;
            info.mLiveVehicleName = nullptr;
            info.mPlayerName      = "DRIVER";
            info.mRaceStage       = 1;
            info.mLiveJeepStart   = 0;

            const int32 trafficSize = gMenuControls->GetMultiplayerMode()
                                          ? gMenuHost->GetTrafficSize()
                                          : gMenuStart->GetTrafficSize();
            info.mDifficulty        = static_cast<double>(trafficSize) * 0.01;

            if (gMenuControls->GetMultiplayerMode()) {
                info.mLiveVehicleName = BuildMpCarResourceName();
            }
            info.mPlayerName    = gMenuDriver->GetLastDriverName();
            info.mLiveJeepStart = static_cast<uint8>(gMenuControls->GetCartruckIni() != 0);

            std::unique_ptr<CfbStorage> saveStorage; // выбранная сохранёнка
            if (gSaveGameToLoad[0]) {
                // LogError завершает игру
                std::unique_ptr<CfbStorage> profile = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileRead);
                if (!profile) {
                    LogError("Unable open file for player.");
                    return;
                }
                std::unique_ptr<CfbStorage> listOfGames = profile->OpenStorage("listofgames");
                if (!listOfGames) {
                    LogError("old version of format *.pl1");
                    return;
                }
                saveStorage = listOfGames->OpenStorage(gSaveGameToLoad);
                if (!saveStorage) {
                    LogError("can not open saved game");
                    return;
                }
                const LoadTimer phase("LoadSavedGameState");
                LoadSavedGameState(saveStorage.get());
            }

            {
                const LoadTimer phase("xAiStartWorld");
                xAiStartWorld(saveStorage.get(), startFlags, &info);
            }
            saveStorage.reset();
            {
                const LoadTimer phase("gMap.Build");
                gMap.Build();
            }
        }
    }

    // --- P5: вертолётные колбэки, генераторы терраина, море ---
    {
        const LoadTimer phase("InitCopterCallbacks");
        InitCopterCallbacks(this);
    }
    gNamedResourceStorage.AddResource("$$GeneratorOfTerrain",
        reinterpret_cast<void*>(&GeneratorOfTerrainCB));
    gNamedResourceStorage.AddResource("$$CollisionOfTerrain",
        reinterpret_cast<void*>(&CollisionOfTerrainCB));
    {
        const LoadTimer phase("MarineNode");
        gMarineNode = new MarineNode(gTheGame);
    }

    // --- P6: три хайтмапа terrainN.raw и пересоздание терраина ---
    // Путь строит gMenuControls->m_pTheGame, а не this
    const char* const envFolder = gMenuControls->GetMultiplayerMode() ? "MTR\\" : "ENV\\";
    FILE* tileFiles[3];
    // GetFullPathToFile отдаёт общий статический буфер: путь живёт до следующего вызова, поэтому fopen и LogError
    // идут вплотную за ним
    char* path   = gMenuControls->GetTheGame()->GetFullPathToFile(envFolder, "terrain0.raw");
    tileFiles[0] = FilePath::OpenFile(path, "rb");
    if (!tileFiles[0]) {
        // Путь идёт первым аргументом, то есть форматной строкой лога; так у всех трёх файлов
        LogError(path, "not found");
    }
    path         = gMenuControls->GetTheGame()->GetFullPathToFile(envFolder, "terrain1.raw");
    tileFiles[1] = FilePath::OpenFile(path, "rb");
    if (!tileFiles[1]) {
        LogError(path, "not found");
    }
    path         = gMenuControls->GetTheGame()->GetFullPathToFile(envFolder, "terrain2.raw");
    tileFiles[2] = FilePath::OpenFile(path, "rb");
    if (!tileFiles[2]) {
        LogError(path, "not found");
    }

    {
        const LoadTimer phase("delete gTerrain");
        delete gTerrain;
    }
    // `new Terrain` без скобок: поля не зануляются
    Terrain* const terrain = new Terrain;
    {
        const LoadTimer phase("LoadTerrainData");
        gTerrain = terrain
                       ? terrain->LoadTerrainData(3550.0f, -4500.0f, 0.0f, 3000.0f, 3000.0f, tileFiles)
                       : nullptr;
    }
    for (FILE* const file : tileFiles) {
        if (file) {
            fclose(file);
        }
    }

    // Прямой вызов базы
    {
        const LoadTimer phase("SyncGame::PreLoadGame");
        SyncGame::PreLoadGame();
    }

    // --- P7: воспроизведение реплея - перемотка файла записи ---
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        const LoadTimer phase("ReplayRewind");
        mReplaySpeed       = 1.0;
        mReplayPlaying     = 1;
        mReplayFrameNumber = 0;
        // Хвост файла реплея: последние 8 байт - {число кадров, 4}
        fseek(mReplayFile, -8, SEEK_END);
        gReplayFrameCount = ReadIntFromFile(mReplayFile);
        fseek(mReplayFile, 0, SEEK_SET);
        PumpMessagesAndReplay(); // слот 54
        AdvanceReplay();
    }
    gLiveVehicleCount = 0;
}

// Стадии кадра (слоты 45/46) и четыре сброса счётчиков статистики: их читают отладочные оверлеи, без сброса
// числа растут безостановочно

// 0x4EB2D0: два соседних массива по 20 dword и профилировочная пара gProbeAccumTime/gProbeIterCount
static uint32 sProbeStatsA[20]; // 0x6975D8
static uint32 sProbeStatsB[20]; // 0x697628

static void ResetProbeStats() {
    memset(sProbeStatsB, 0, sizeof(sProbeStatsB));
    memset(sProbeStatsA, 0, sizeof(sProbeStatsA));
    gProbeAccumTime = 0.0;
    gProbeIterCount = 0;
}

// 0x57CA30: сброс счётчиков отрисовки; блоки пересекаются. Перенос "прошлого кадра" dbl_6F65E0 = dbl_6F65D8 идёт
// первым, но следующий сброс 12 dword накрывает оба double: значение прошлого кадра затирается нулём в том же
// вызове, и читатель всегда видит 0
static uint32 sDrawStatsHead[8]; // 0x6F6538

static void ResetDrawStats() {
    gFrameDrawTimePrev = gFrameDrawTime;
    memset(DrawStatCell(0x6F6618), 0, 6 * sizeof(uint32));
    memset(DrawStatCell(0x6F660C), 0, 6 * sizeof(uint32));
    memset(DrawStatCell(0x6F6590), 0, 12 * sizeof(uint32));
    memset(DrawStatCell(0x6F65C0), 0, 12 * sizeof(uint32));
    memset(DrawStatCell(0x6F65E8), 0, 6 * sizeof(uint32));
    *DrawStatCell(0x6F6630) = 0;
    *DrawStatCell(0x6F6634) = 0;
    gFrameDrawTime          = 0.0;
    memset(sDrawStatsHead, 0, sizeof(sDrawStatsHead));
    *DrawStatCell(0x6F6608) = 0;
    *DrawStatCell(0x6F6638) = 0;
}

// 0x53FD10: блок счётчиков кадра машин; в нём три дыры, которые не пишутся - схлопывать сброс в один memset
// диапазона нельзя
static uint32 sVehicleFrameStats[15]; // 0x6EF230

static void ResetVehicleFrameStats() {
    sVehicleFrameStats[0]  = 0;
    sVehicleFrameStats[1]  = 0;
    sVehicleFrameStats[2]  = 0;
    sVehicleFrameStats[4]  = 0;
    sVehicleFrameStats[5]  = 0;
    sVehicleFrameStats[6]  = 0;
    sVehicleFrameStats[8]  = 0;
    sVehicleFrameStats[9]  = 0;
    sVehicleFrameStats[10] = 0;
    sVehicleFrameStats[12] = 0;
    sVehicleFrameStats[13] = 0;
    sVehicleFrameStats[14] = 0;
}

// 0x5574A0: dbl_6EF2D8 = 0.0 и dword_6EF2E0 = 0
static uint32 sSharpFrameStats[3]; // 0x6EF2D8

static void ResetSharpFrameStats() {
    memset(sSharpFrameStats, 0, sizeof(sSharpFrameStats));
}

// 0x4E0C00 (слот 45) - начало кадра. gGameTimeBias = mTimePassed - GameTimeMs()*0.001; результат никто не читает
int TheGame::BeginFrame() {
    GameBase::BeginFrame();
    RemoveSirenGlows();
    AdvanceReplay();
    UpdateNetSendDue();

    double nowSec = GameTimeMs() * 0.001;
    gGameTimeBias = mTimePassed - nowSec;

    ResetProbeStats();
    ResetDrawStats();
    ResetVehicleFrameStats();
    ResetSharpFrameStats();
    AEffectsBeginFrame();

    // Шесть write-only счётчиков кадра - после вызовов
    memset(gDeadFrameCounters, 0, kDeadFrameCounterCount * sizeof(uint32));
    return 0;
}

// 0x4E0BF0 (слот 46) - своей работы у уровня нет
void TheGame::EndFrame() {
    GameBase::EndFrame();
}

// Слот 30 (InitInternalTasks)

// 0x4E0830 (слот 30) - база L1 (внутренние render-задачи) -> Viewer сессии -> светофоры -> HUD и задачи заезда
void TheGame::InitInternalTasks() {
    // Невиртуальный вызов базы
    GameBase::InitInternalTasks();

    Viewer* viewer  = new Viewer(this, &gGameApp);
    gViewerInstance = viewer;
    viewer->mFlags |= 0x80;

    // Задача камеры - в список владения менеджера
    mTaskManager.Add(gViewerInstance);
    gViewerInstance->mFlags |= Viewer::kViewerHudFont;
    gViewerInstance->mFlags |= Viewer::kViewerHostRaceSeat;
    gViewerInstance->Init();

    // Гейт светофоров - два сравнения, а не знаковое "<= 1": при отрицательном режиме в блок не входит
    const int mpMode = gMenuControls->GetMultiplayerMode();
    if (mpMode == 1 || mpMode == 0) {
        gViewerInstance->mTaskTrafficLight = new TaskTrafficLight(this);

        mTaskManager.Add(gViewerInstance->mTaskTrafficLight);
        // Светофор главного инстанса игры - тот, который реально запускает заезд
        gViewerInstance->mTaskTrafficLight->mStartsRace = 1;
    }

    // Второй аргумент тело игнорирует
    InitHudAndSpawnTasks(this, ".\\truck.ini");
}

// 0x56E530 - HUD и задачи заезда
void InitHudAndSpawnTasks(TheGame* game, const char* iniPath) {
    // Путь к INI берётся из gGameApp
    (void)iniPath;
    const char* const configFile = gGameApp.mConfigFileName;

    char dest[80]; // буфер и для sprintf имён, и для INI

    gRaceOpt3 = gSaveStatOpt3;
    gRaceOpt4 = gSaveStatOpt4;

    gMenuControls->SetMapShowState(0);
    gMenuControls->CloseHudPanels();
    gRaceFlag6F3424 = 0;
    gLastSeaModule  = nullptr;

    if (!gPlayerVehicle) {
        // Null-гейт стоит на голове списка, но результат разыменовывается безусловно: при пустом списке машин -
        // разыменование нуля
        Vehicle* const firstVehicle =
            gVehicleListHead ? VehicleFromLink(gVehicleListHead) : nullptr;
        UnloadVrModule(firstVehicle->mVrIndex);
        LoadVrModuleByBudget(gVrModuleIdToLoad);
    }

    gViewerInstance->AttachVehicle(gPlayerVehicle);

    // Если у текущей машины есть водитель - и в его снимке записан полуприцеп,
    // прицепить его к тягачу
    PlayerId current = GetCurrentPlayerId();
    if (current != gPlayersPool.end()) {
        PlayerId driver = GetCurrentPlayerId();
        PlayerData pd;
        GetPlayerData(driver, &pd);
        if (pd.mTrailerTechIndex >= 0) {
            Tractor::AttachSemiTrailer(gViewerInstance->mAttachedVehicle, 0);
        }
    }

    ApplyOrderCargoToVehicle();

    // mhor (зеркало горизонта в настройках управления) -> бит 0x100 флагов Viewer
    if (gMenuInGameCtrl->GetMhor() != 0) {
        gViewerInstance->mFlags |= Viewer::kViewerFollowHorizon;
    } else {
        gViewerInstance->mFlags &= ~Viewer::kViewerFollowHorizon;
    }

    if (gPlayerRunGate) {
        // Ни одной null-проверки на пути viewer -> машина -> Car_V
        gViewerInstance->mAttachedVehicle->mCarData->mCabState.SetInputFlags(1, 1);
    }

    // --- Маски иконок HUD. Ветка выбирается глубиной цвета: 2 -> набор m_15, иначе m_16. У двух первых имён
    // каждой ветки каталог без подчёркивания ("m15\\ic_flagw.msk" / "m16\\ic_flagw.msk"), у остальных - "m_15\\" / "m_16\\"
    if (GetDepthModeForRes() == kResDepth15) {
        gIcFlagWhiteMsk = NamedResourceStorage::GetByName<Mask>("m15\\ic_flagw.msk");
        gIcFlagRedMsk   = NamedResourceStorage::GetByName<Mask>("m15\\ic_flagr.msk");

        int32 truck = 0;
        for (Mask** slot = gTruckIconMasks; slot < gTruckIconMasksEnd; ++truck) {
            for (int32 state = 0; state < kTruckIconStates; ++state) {
                sprintf(dest, "m_15\\I_tr_my%02d_%d.msk", truck, state);
                *slot++ = NamedResourceStorage::GetByName<Mask>(dest);
            }
        }

        I_tr_myc_msk  = NamedResourceStorage::GetByName<Mask>("m_15\\I_tr_myc.msk");
        I_tr_opp_msk  = NamedResourceStorage::GetByName<Mask>("m_15\\I_tr_opp.msk");
        I_city_msk[0] = NamedResourceStorage::GetByName<Mask>("m_15\\I_city0.msk");
        I_city_msk[1] = NamedResourceStorage::GetByName<Mask>("m_15\\I_city1.msk");
        I_city_msk[2] = NamedResourceStorage::GetByName<Mask>("m_15\\I_city2.msk");
        I_city_msk[3] = NamedResourceStorage::GetByName<Mask>("m_15\\I_city3.msk");
        I_fuel_msk[0] = NamedResourceStorage::GetByName<Mask>("m_15\\I_fuel0.msk");
        I_fuel_msk[1] = NamedResourceStorage::GetByName<Mask>("m_15\\I_fuel1.msk");
        I_fuel_msk[2] = NamedResourceStorage::GetByName<Mask>("m_15\\I_fuel2.msk");
        I_fuel_msk[3] = NamedResourceStorage::GetByName<Mask>("m_15\\I_fuel3.msk");
        I_gazhold_msk = NamedResourceStorage::GetByName<Mask>("m_15\\I_gazhold.msk");
        I_debris_msk  = NamedResourceStorage::GetByName<Mask>("m_15\\I_debris.msk");
        I_repair_msk  = NamedResourceStorage::GetByName<Mask>("m_15\\I_repair.msk");
        I_tank_msk    = NamedResourceStorage::GetByName<Mask>("m_15\\I_tank.msk");
        I_race_msk    = NamedResourceStorage::GetByName<Mask>("m_15\\I_race.msk");
        I_box_msk     = NamedResourceStorage::GetByName<Mask>("m_15\\I_box.msk");
        I_trailer_msk = NamedResourceStorage::GetByName<Mask>("m_15\\I_trailer.msk");
        I_park_msk    = NamedResourceStorage::GetByName<Mask>("m_15\\I_park.msk");
        I_icon[0]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon1.msk");
        I_icon[1]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon2.msk");
        I_icon[2]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon3.msk");
        I_icon[3]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon4.msk");
        I_icon[4]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon5.msk");
        I_icon[5]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon6.msk");
        I_icon[6]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon7.msk");
        I_icon[7]     = NamedResourceStorage::GetByName<Mask>("m_15\\icon8.msk");
    } else {
        gIcFlagWhiteMsk = NamedResourceStorage::GetByName<Mask>("m16\\ic_flagw.msk");
        gIcFlagRedMsk   = NamedResourceStorage::GetByName<Mask>("m16\\ic_flagr.msk");

        int32 truck = 0;
        for (Mask** slot = gTruckIconMasks; slot < gTruckIconMasksEnd; ++truck) {
            for (int32 state = 0; state < kTruckIconStates; ++state) {
                sprintf(dest, "m_16\\I_tr_my%02d_%d.msk", truck, state);
                *slot++ = NamedResourceStorage::GetByName<Mask>(dest);
            }
        }

        I_tr_myc_msk  = NamedResourceStorage::GetByName<Mask>("m_16\\I_tr_myc.msk");
        I_tr_opp_msk  = NamedResourceStorage::GetByName<Mask>("m_16\\I_tr_opp.msk");
        I_city_msk[0] = NamedResourceStorage::GetByName<Mask>("m_16\\I_city0.msk");
        I_city_msk[1] = NamedResourceStorage::GetByName<Mask>("m_16\\I_city1.msk");
        I_city_msk[2] = NamedResourceStorage::GetByName<Mask>("m_16\\I_city2.msk");
        I_city_msk[3] = NamedResourceStorage::GetByName<Mask>("m_16\\I_city3.msk");
        I_fuel_msk[0] = NamedResourceStorage::GetByName<Mask>("m_16\\I_fuel0.msk");
        I_fuel_msk[1] = NamedResourceStorage::GetByName<Mask>("m_16\\I_fuel1.msk");
        I_fuel_msk[2] = NamedResourceStorage::GetByName<Mask>("m_16\\I_fuel2.msk");
        I_fuel_msk[3] = NamedResourceStorage::GetByName<Mask>("m_16\\I_fuel3.msk");
        I_gazhold_msk = NamedResourceStorage::GetByName<Mask>("m_16\\I_gazhold.msk");
        I_debris_msk  = NamedResourceStorage::GetByName<Mask>("m_16\\I_debris.msk");
        I_repair_msk  = NamedResourceStorage::GetByName<Mask>("m_16\\I_repair.msk");
        I_tank_msk    = NamedResourceStorage::GetByName<Mask>("m_16\\I_tank.msk");
        I_race_msk    = NamedResourceStorage::GetByName<Mask>("m_16\\I_race.msk");
        I_box_msk     = NamedResourceStorage::GetByName<Mask>("m_16\\I_box.msk");
        I_trailer_msk = NamedResourceStorage::GetByName<Mask>("m_16\\I_trailer.msk");
        I_park_msk    = NamedResourceStorage::GetByName<Mask>("m_16\\I_park.msk");
        I_icon[0]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon1.msk");
        I_icon[1]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon2.msk");
        I_icon[2]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon3.msk");
        I_icon[3]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon4.msk");
        I_icon[4]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon5.msk");
        I_icon[5]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon6.msk");
        I_icon[6]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon7.msk");
        I_icon[7]     = NamedResourceStorage::GetByName<Mask>("m_16\\icon8.msk");
    }

    // --- Зеркало заднего вида ---
    // Ближняя плоскость и у зеркала, и у основного вида = 0.2
    gMirrorObj.GetMirrors()->mIniParams->mNearPlane = 0.2;
    game->mIniParams->mNearPlane                    = 0.2;

    // Результат чтения никто не использует
    IniReadString("EFFECTS", "fire", "off", dest, 0x3C, configFile);

    gMirrorObj.UpdateVehicleRoom(gPlayerVehicle);

    Room* const currentRoom    = game->mCurrentRoom;
    BlockRoom* const blockRoom = currentRoom ? currentRoom->GetRoom() : nullptr;
    Matrix viewMatrix          = game->GetViewMatrix();
    gMirrorObj.SetupView(blockRoom, &viewMatrix, 0);
    gMirrorObj.Rebuild();
    gMirrorObj.SetEnabled(1);

    if (gMenuControls->GetRecordPlayState() > kRecordOn && gViewerInstance->mCameraMode != Viewer::kCameraCab) {
        // Основная привязка kActionOutsideView текущего устройства: клавиша помечается нажатой
        gCurrentInputDevice.mKeyBind[kActionOutsideView]->pressed = 1;
    }

    // --- Задачи HUD ---

    TaskMess* const taskMess = new TaskMess(game);
    gTaskMess                = taskMess;
    if (gMenuControls->GetMultiplayerMode() == 2) {
        taskMess->ShowMessage(TaskMess::kMessWaitServer, nullptr);
    }

    TaskInfo* const taskInfo = new TaskInfo();
    game->mTaskManager.Add(taskInfo);
    taskInfo->Task::Start();
    gTaskInfo = taskInfo;

    TaskPager* const taskPager = new TaskPager(game);
    gTaskPager                 = taskPager;

    // Конструктор: (TheGame*, key0, key1), key0 = "TrafficLightKey0"
    TaskTrfLights* const taskTrfLights =
        new TaskTrfLights(game, "TrafficLightKey0", "TrafficLightKey1");
    gTaskTrafficLights = taskTrfLights;
    taskTrfLights->Start();

    SpawnWeatherAndSceneTasks(game);
    ApplyHudFlagMask(0x372);

    // Задача X-цикла: не создаётся при воспроизведении реплея; в сетевой игре - только если тип гонки не 2.
    // Сравнение знаковое
    if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
        if (gMenuControls->GetMultiplayerMode() == 0 || gMenuHost->GetRaceType() != MenuHost::kRaceTBall) {
            CreateXCycleTask();
        }
    }

    // Фоны панелей: GetDepthModeForRes() перевычисляется перед каждым именем
    gBackOrderTxr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackOrder.txr" : "m_16\\BackOrder.txr");
    gBackSaleTxr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackSale.txr" : "m_16\\BackSale.txr");
    gBackJobTxr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackJob.txr" : "m_16\\BackJob.txr");
    gBackInfoTxr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackInfo.txr" : "m_16\\BackInfo.txr");
    gBackF1Txr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackF1.txr" : "m_16\\BackF1.txr");
    gBackF2Txr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackF2.txr" : "m_16\\BackF2.txr");
    gBackF2TballTxr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackF2Tball.txr" : "m_16\\BackF2Tball.txr");
    gBackF3Txr = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackF3.txr" : "m_16\\BackF3.txr");

    gSplashSound = NamedResourceStorage::GetByName<Sound>("splashSound");
    memset(gNetRaceResults, 0, kNetRaceResultsSize);

    if (gMenuControls->GetMultiplayerMode() == 1) {
        gMenuInGameConnect->Preload();
    }
}
