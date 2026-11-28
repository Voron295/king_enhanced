#include "ui/menu/ingame/MenuInGameMy.h"

#include "core/GameApp.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/ai/PlayerSwap.h"
#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/economy/AiCompany.h" // FirePlayer
#include "game/road/Road.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/TaskTvCameraMonitor.h" // gEnvRefreshTick, gLastSeaModule
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h" // VehicleEnterNearMode
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h" // ResetCollisionTreeCaches
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/MirrorObj.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/hud/HudMasks.h"
#include "ui/hud/Map.h"                // FirstCrewMember / NextCrewMember
#include "ui/menu/PlayerProfile.h"     // SyncVehiclesToStateObjects
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"

#include <cstdio>
#include <cstring>
#include <new>

// Самоуказатель меню; его читает и меню радио
MenuInGameMy* gMenuInGameMy = nullptr; // 0x6CECDC

// Имена параметров машины для масок апгрейда (up_<name>_<j>.msk)
static const char* const vehParamsNames[21] = {"susp", "vbrake", "ebrake", "shassis", "glass", "hlights", "engine", "oil", "snorkel", "tire", "tire", "ftank", "abs", "radar", "stealth", "scan", "fire", "navig", "signal", "transmiss", "wheel"};             // 0x675C90
static const char* const upgradeNamesB[21]  = {"susp", "vbrakec", "ebrakec", "shassisc", "glassc", "hlightsc", "engine", "oil", "snorkelc", "tirec", "tirec", "ftankc", "abs", "radar", "stealthc", "scan", "fire", "navig", "signal", "transmissc", "wheelc"}; // 0x675CE4

// Right/bottom считаются от старых left/top, затем ставятся left/top.
static void PlaceSprite(Sprite* s, int32 left, int32 top) {
    s->mRect.right += left - s->mRect.left;
    s->mRect.bottom = top - s->mRect.top + s->mRect.bottom;
    s->mRect.left   = left;
    s->mRect.top    = top;
}

// 0x526400. Подложка BackMy + кнопки chan/fire + список игроков + загрузка всех
// иконок статуса (фото/мафия/полиция/апгрейды/сервис). Позиция по gBackF2Pos.
MenuInGameMy::MenuInGameMy(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, gMatrix2Font) {
    SetCursors(GetCursorMask());

    // внешний контейнер-подложка "MENU"(4) с текстурой BackMy во всех состояниях
    SpriteContainer* backdrop      = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp4.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackMy.txr" : "m_16\\BackMy.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    // контейнер кнопок "MENU"(0): chan / fire
    SpriteContainer* buttons = new SpriteContainer("MENU", 0);
    mBtnChan                 = CreateInGameMenuBtn("chan", kBtnChangeVehicle);
    buttons->AddChild(mBtnChan);
    PlaceSprite(mBtnChan, 186, 774);
    Sprite* fireBtn = CreateInGameMenuBtn("fire", kBtnFire);
    buttons->AddChild(fireBtn);
    PlaceSprite(fireBtn, 85, 774);
    backdrop->AddChild(buttons);

    // контейнер списка "MENU"(0): список игроков + скроллер
    SpriteContainer* listContainer         = new SpriteContainer("MENU", 0);
    mPlayerList                            = new SpriteList("********", Sprite::kDrawTexture, 201);
    mPlayerList->mSpriteData[StateDefault] = gDefaultStateDataTmp2;
    mPlayerList->mSpriteData[StateHover]   = gDefaultStateDataTmp3;
    mPlayerList->mSpriteData[StateActive]  = gDefaultStateDataTmp6;
    mPlayerList->mSpriteData[StatePressed] = gDefaultStateDataTmp7;
    mPlayerList->UpdateScroller(10);
    SpriteScroll* scroller = mPlayerList->GetScroller();
    SetupScrollerArrowMasks(scroller, "mup", "mdown");
    PlaceSprite(scroller, 319, -12);
    scroller->SetTrackLength(219);
    PlaceSprite(mPlayerList, 20, 537);
    mPlayerList->SetRowSpacing(8);
    scroller->SetSpriteId(kListPlayers);
    mPlayerList->SetSpriteId(kListPlayers);
    listContainer->AddChild(mPlayerList);
    backdrop->AddChild(listContainer);

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y
    PlaceSprite(backdrop, gBackF2PosX, gBackF2PosY);
    mParent->AddChild(backdrop);

    // Иконки статуса (escphoto/mafia/police - каталог "m15"/"m16" без подчёркивания)
    char name[64];
    const char* photoDir = GetDepthModeForRes() == kResDepth15 ? "m15" : "m16";
    Texture** dst        = mEscPhoto;
    for (int n = 1; n <= 51; ++n) {
        sprintf(name, "%s\\escphoto%02d.txr", photoDir, n);
        *dst++ = NamedResourceStorage::GetByName<Texture>(name);
    }
    sprintf(name, "%s\\escphoto52.txr", photoDir);
    mEscPhoto52 = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s\\escphoto53.txr", photoDir);
    mEscPhoto53 = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s\\escphoto54.txr", photoDir);
    mEscPhoto54 = NamedResourceStorage::GetByName<Texture>(name);

    dst = mEscMafia;
    for (int n = 1; n <= 8; ++n) {
        sprintf(name, "%s\\escmafia%02d.txr", photoDir, n);
        *dst++ = NamedResourceStorage::GetByName<Texture>(name);
    }
    dst = mEscPolice;
    for (int n = 1; n <= 15; ++n) {
        sprintf(name, "%s\\escpolice%02d.txr", photoDir, n);
        *dst++ = NamedResourceStorage::GetByName<Texture>(name);
    }

    // Апгрейд/сервис (каталог "m_15"/"m_16" с подчёркиванием)
    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";
    sprintf(name, "%s\\upgradet.txr", dir);
    mUpgradeT = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s\\upgradec.txr", dir);
    mUpgradeC = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s\\servtruck.txr", dir);
    mServTruck = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s\\servcar.txr", dir);
    mServCar = NamedResourceStorage::GetByName<Texture>(name);

    // маски апгрейда: 21 параметр x 2 варианта, две таблицы имён (A/B)
    for (int i = 0; i < 21; ++i) {
        for (int j = 0; j < 2; ++j) {
            const char* d = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";
            sprintf(name, "%s\\up_%s_%d.msk", d, vehParamsNames[i], j);
            mUpgradeMaskA[i * 2 + j] = NamedResourceStorage::GetByName<Mask>(name);
            d                        = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";
            sprintf(name, "%s\\up_%s_%d.msk", d, upgradeNamesB[i], j);
            mUpgradeMaskB[i * 2 + j] = NamedResourceStorage::GetByName<Mask>(name);
        }
    }
}

// 0x526B50. Скриншот паузы, сброс ввода, пауза руля, базовый Preload, затем
// список наёмников фирмы игрока (имена VR-личностей) и восстановление активной
// строки. Курсор обхода наёмников - у босса, поэтому каждый шаг заново берёт
// текущего игрока.
void MenuInGameMy::Preload() {
    DoScreenshot(&gPauseScreenshot);
    ResetInGameKeyStates();
    SaveMousePosForPause();
    joySendFFBCommand(4);
    ScreenElement::Preload();
    mPlayerList->Reset();
    for (PlayerId it = FirstCrewMember(GetCurrentPlayerId()); it != gPlayersPool.end(); it = NextCrewMember(GetCurrentPlayerId())) {
        PlayerData data;
        GetPlayerData(it, &data);
        mPlayerList->AddRow(data.mVrName);
    }
    mPlayerList->SetActiveRow(mSavedActiveRow);
}

// 0x527760. 's' или ESC -> выход из меню обратно в игру.
int MenuInGameMy::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);
    if (data->id == platform::kEvKeyDown && (data->keyPressed == platform::kKeyF4 || data->keyPressed == platform::kKeyEscape)) {
        SetActive();
        gTheGame->Preload();
        PutMouseAt320x240();
        joySendFFBCommand(8);
        if (gPauseScreenshot) {
            delete gPauseScreenshot;
        }
        gPauseScreenshot = nullptr;
        gTheGame->bFlags |= ScreenElement::kScreenShown;
        ResetPagerFlag();
        return 1;
    }
    return ScreenSprite::ProcessEvents(data) != 0;
}

// 0x526C20. Панель "Мои машины": капитал/наличные/число сроков, полоса капитала,
// строки бригады (полоса загрузки, доход, тягач), иконка игрока, доступность
// кнопки chan и зеркальное фото выбранного водителя.
int MenuInGameMy::RenderMenu(GfxSurface* data) {
    DrawPauseScreenshot();
    DrawContainer(data);
    mSavedActiveRow = mPlayerList->GetActiveRowIndex();

    char text[32];
    PlayerData pd;
    GetPlayerData(GetCurrentPlayerId(), &pd);
    sprintf(text, "$%d", static_cast<int32>(pd.mCapital));
    DrawMenuText(pGraphicsData, 0xD0, gBackF2PosY + 0x1F0, gMatrix1Font, text, 4, 0);
    sprintf(text, "%d", pd.mDeadlineCount);
    DrawMenuText(pGraphicsData, 0x124, gBackF2PosY + 0x1F0, gMatrix1Font, text, 4, 0);

    // Полоса капитала шириной 172: слева наличные (цвет 5), справа остальное (6).
    // Правая и нижняя границы включаются, поэтому у полос на столбец и строку больше
    const int32 cashLen   = static_cast<int32>(GetPlayerMoney(GetCurrentPlayerId()) * 172.0 / pd.mVirtualCapital);
    const int32 assetLen  = static_cast<int32>((pd.mCapital - GetPlayerMoney(GetCurrentPlayerId())) * 172.0 / pd.mVirtualCapital);
    const int32 assetLast = 0x20 + 0xAC;
    Rect bar;
    bar.left   = 0x20;
    bar.top    = gBackF2PosY + 0x1DF;
    bar.right  = cashLen + 0x20 + 1;
    bar.bottom = bar.top + 0x14;
    DrawFillRect(data, bar, SurfaceColor::Index(5));
    bar.left  = assetLast - assetLen;
    bar.right = assetLast + 1;
    DrawFillRect(data, bar, SurfaceColor::Index(6));

    sprintf(text, "$%d", static_cast<int32>(GetPlayerMoney(GetCurrentPlayerId())));
    DrawMenuText(pGraphicsData, 0x23, gBackF2PosY + 0x1F0, gTaskPager->mMatrixFont, text, 5, 0);
    sprintf(text, "$%d", static_cast<int32>(pd.mCapital - GetPlayerMoney(GetCurrentPlayerId())));
    const int32 textWidth = gMatrix1Font->GetProportionalTextLen(text);
    DrawMenuText(pGraphicsData, assetLast - textWidth - 5, gBackF2PosY + 0x1F0, gTaskPager->mMatrixFont, text, 5, 0);

    // Бригада с первой видимой строки списка; выбранный - по тексту активной строки
    int32 skip      = mPlayerList->GetFirstVisibleRowIndex();
    PlayerId member = FirstCrewMember(GetCurrentPlayerId());
    while (member != gPlayersPool.end() && skip > 0) {
        --skip;
        member = NextCrewMember(GetCurrentPlayerId());
    }
    // Пустая активная строка при непустой бригаде даёт strcmp с nullptr
    const char* const activeText = mPlayerList->GetActiveRowText();
    PlayerId selected            = gPlayersPool.end();
    for (int32 rowY = 0; member != gPlayersPool.end(); rowY += 0x14) {
        GetPlayerData(member, &pd);
        if (strcmp(pd.mVrName, activeText) == 0) {
            selected = member;
        }
        if (rowY < 200) {
            Rect gauge;
            gauge.left   = 0x59;
            gauge.top    = rowY + gBackF2PosY + 0x221;
            gauge.bottom = gauge.top + 0x13;
            gauge.right  = static_cast<int32>(pd.mGauge * 71.0 + 89.0) + 1;
            DrawFillRect(pGraphicsData, gauge, SurfaceColor::Index(5));
            sprintf(text, "$%d", static_cast<int32>(pd.mEmployeeProfit));
            DrawMenuText(pGraphicsData, 0xA3, rowY + gBackF2PosY + 0x233, gMatrix1Font, text, 4, 0);
            DrawMenuText(pGraphicsData, 0xE4, rowY + gBackF2PosY + 0x233, gMatrix1Font, pd.mTractorName, 4, 0);
        }
        member = NextCrewMember(GetCurrentPlayerId());
    }

    mBtnChan->mIsDisabled = 1;
    GetPlayerData(GetCurrentPlayerId(), &pd);
    if (GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagHasCrew) {
        DrawMask2(data, 0x1F, gBackF2PosY + 0x1A4, I_icon[pd.mSlotIndex], 0);
    }

    // chan доступна, только если ни своя машина, ни машина выбранного не тягач и ни
    // у одного из двоих нет флага 0x4000
    const auto isTractor = [](int32 techIndex) {
        return techIndex >= gTechClassFirstTractors && techIndex < gTechClassFirstSemiTrailers;
    };
    if (!isTractor(pd.mTractorTechIndex)) {
        if (selected == gPlayersPool.end()) {
            return 0;
        }
        GetPlayerData(selected, &pd);
        if (!isTractor(pd.mTractorTechIndex) && !(GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagRacing) && !(GetPlayerFlags(selected) & AI_Player::kFlagRacing)) {
            mBtnChan->mIsDisabled = 0;
        }
    }
    if (selected == gPlayersPool.end()) {
        return 0;
    }
    gSurfaces.CopySurface16(mEscPhoto54->mDDSurface, GetEscPhotoByPhotoId(GetPlayerPhotoId(selected))->mDDSurface, COPY_STEP2 | COPY_MIRROR);
    DrawTexture2(pGraphicsData, 0x21, gBackF2PosY + 0x2F9, mEscPhoto54);
    return 0;
}

// 0x5271D0. Выбранный водитель - член бригады, чьё имя совпало с активной строкой
// списка. 186 (fire) - уволить его; 185 (chan) - пересесть в его машину: обмен
// машинами, реплей-запись, перенос VR-записей, посадка (при невыгруженной машине -
// переход в модуль её позиции и подгрузка), выход из меню в игру
void MenuInGameMy::SpriteClicked(int spriteId) {
    const char* const activeText = mPlayerList->GetActiveRowText();
    PlayerId selected            = gPlayersPool.end();
    PlayerData pd;
    for (PlayerId member = FirstCrewMember(GetCurrentPlayerId()); member != gPlayersPool.end();
         member          = NextCrewMember(GetCurrentPlayerId())) {
        GetPlayerData(member, &pd);
        if (strcmp(pd.mVrName, activeText) == 0) {
            selected = member;
            break;
        }
    }
    if (selected == gPlayersPool.end()) {
        return;
    }

    if (spriteId == kBtnFire) {
        FirePlayer(GetCurrentPlayerId(), selected, 0);
        mPlayerList->RemoveRow(activeText);
        return;
    }
    if (spriteId != kBtnChangeVehicle) {
        return;
    }

    // Недогруженный фоновый модуль доводится до конца; пустой контекст загрузки не
    // проверяется
    if (gTheGame->mBackgroundLoader) {
        gTheGame->mBackgroundLoader->CompletePending();
    }
    gEnvRefreshTick = gTheGame->mTaskManager.mTickCount;

    Vehicle* const previous = gViewerInstance->mAttachedVehicle;
    const PlayerId self     = GetCurrentPlayerId();
    PlayerData target;
    GetPlayerData(selected, &target);
    if (selected == gPlayersPool.end()) {
        return;
    }
    VrStateObj* const targetObj  = gTheGame->mModuleRegistry.GetById(target.mVrId);
    VrStateObj* const currentObj = gTheGame->mModuleRegistry.GetById(previous->mVrIndex);
    SyncVehiclesToStateObjects();
    ResetCollisionTreeCaches();
    if (SwapPlayerVehicles(self, selected, 1) != 0) {
        return;
    }
    VehicleStateRecord* const targetDesc = static_cast<VehicleStateRecord*>(targetObj->mPayload);
    SendVehicleSwitchRecord(targetObj->mId, currentObj->mId, targetObj->mModule->mName, targetDesc->mRoomName, targetDesc->mPose);

    CarVCabState& prevCab = previous->mCarData->mCabState;
    prevCab.SetInputFlags(1, 1);
    prevCab.mShiftCommand   = CarVCabState::kShiftDrive;
    prevCab.mIsPlayerDriven = 0;
    prevCab.mConsumesFuel   = 0;
    prevCab.mHandbrakeFsm   = CarVCabState::kHandbrakeOff;
    previous->mPlayerId     = selected;
    const int savedNight    = previous->mHeadlightMode;
    gViewerInstance->DetachVehicle();

    targetDesc->mPlayerId                                             = self;
    static_cast<VehicleStateRecord*>(currentObj->mPayload)->mPlayerId = selected;
    targetObj->mFlags |= 1;
    currentObj->mFlags &= ~1;

    Vehicle* veh = static_cast<Vehicle*>(targetObj->mSpawned);
    if (veh) {
        CarVCabState& cab   = veh->mCarData->mCabState;
        cab.mIsPlayerDriven = 1;
        cab.mConsumesFuel   = 1;
        veh->mPlayerId      = self;
        uint32 flags        = GetPlayerFlags(self);
        VehicleEnterNearMode(veh, self, &flags, 1);
        if (strcmp(targetObj->mModule->mName, currentObj->mModule->mName) != 0) {
            gLastSeaModule = gTheGame->FindGameModule(currentObj->mModule->mName);
        }
    } else {
        // Машина выбранного не порождена: перейти в модуль её позиции, освободить
        // бюджет выгрузкой машин с головы списка и подгрузить её запись
        LocalRoadParameters rp;
        GetRoadParameters(GetPlayerPositionId(self), &rp);
        gTheGame->LoadModuleAndSetRoom(rp.mModuleName, rp.mRoomName);
        if (!targetObj->mSpawned) {
            // Сравнение беззнаковое
            while (static_cast<uint32>(gTheGame->mModuleRegistry.mMemBudget) < static_cast<uint32>(targetObj->mMemSize)) {
                Vehicle* const first = gVehicleListHead ? VehicleFromLink(gVehicleListHead) : nullptr;
                if (!first) {
                    break;
                }
                UnloadVrModule(first->mVrIndex);
            }
            LoadVrModuleByBudget(targetObj->mId);
            if (!targetObj->mSpawned) {
                char text[256];
                sprintf(text, " %s/%s", rp.mModuleName, targetObj->mModule->mName);
                LogError("Vehicle after change plases not found", text);
            }
        }
        veh            = static_cast<Vehicle*>(targetObj->mSpawned);
        gLastSeaModule = nullptr;
    }

    // Пустая машина не проверяется
    gViewerInstance->AttachVehicle(veh);
    gMirrorObj.UpdateVehicleRoom(veh);
    veh->mHeadlightMode = savedNight;
    ApplyOrderCargoToVehicle();

    SetActive();
    gTheGame->Preload();
    if (gPauseScreenshot) {
        delete gPauseScreenshot;
    }
    gPauseScreenshot = nullptr;
    gTheGame->bFlags |= ScreenElement::kScreenShown;
    ResetPagerFlag();
    PutMouseAt320x240();
    joySendFFBCommand(8);
}
