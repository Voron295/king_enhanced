#include "ui/menu/ingame/MenuInGamePause.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/Log.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "net/InetMessage.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/MenuHost.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameExit.h"
#include "ui/menu/ingame/MenuInGameLoad.h"
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/menu/ingame/MenuInGameService.h"
#include "ui/menu/ingame/MenuInGameSound.h"
#include "ui/sprite/SpriteContainer.h"

#include <new>

// 0x50C180. Закрыть паузу: удалить замороженный скриншот, вернуть игре флаги
// отрисовки и сбросить пейджер. В отличие от CloseFrozenPause весь хвост
// (зануление, bFlags |= kScreenShown, сброс пейджера) выполняется только при
// живом gPauseScreenshot.
void CloseInGamePause() {
    if (!gPauseScreenshot) {
        return;
    }
    delete gPauseScreenshot;
    gPauseScreenshot = nullptr;
    gTheGame->bFlags |= ScreenElement::kScreenShown;
    ResetPagerFlag();
}

void TakePauseScreenshot() {
    if (!gPauseScreenshot) {
        DoScreenshot(&gPauseScreenshot);
    }
}

// 0x5110D0. Подложка BackEscMain + внутренний контейнер с 8 кнопками, выложенными
// по вертикали (ShiftX). restart/loadg/savg серые в мультиплеере.
MenuInGamePause::MenuInGamePause(TheGame* game)
    : Menu(gGameApp.mRootScreen, MakeInGameMenuRect(gGameApp.mRootScreen), 0, gMatrix1Font, nullptr) {
    Font* font = Font::LoadFromFile("menu.fon");
    if (!font) {
        ExitGameWithDebug("menu.fon is absent.");
    }
    // Шрифт привязан к глубине цвета сессии, поэтому перезагружается на каждый заезд
    delete game->mMenuFont;
    game->mMenuFont = font;

    SetCursors(GetCursorMask());
    mTheGame = game;

    // Общая текстура фона для подложки и внутреннего контейнера (все 4 состояния)
    gDefaultStateDataTmp4.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscMain.txr" : "m_16\\BackEscMain.txr");

    SpriteContainer* backdrop           = new SpriteContainer("MENU", Sprite::kDrawTexture);
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    SpriteContainer* buttons           = new SpriteContainer("MENU", 0);
    buttons->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    buttons->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    buttons->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    buttons->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    buttons->AddChild(CreateInGameMenuBtn("exitsys", kBtnQuit));
    Sprite* mainBtn = CreateInGameMenuBtn("main", kBtnMainMenu);
    buttons->AddChild(mainBtn);
    buttons->AddChild(CreateInGameMenuBtn("sound", kBtnSound));
    buttons->AddChild(CreateInGameMenuBtn("control", kBtnControls));
    buttons->AddChild(CreateInGameMenuBtn("911", kBtnTowTruck));

    Sprite* restartBtn = CreateInGameMenuBtn("restart", kBtnRestart);
    buttons->AddChild(restartBtn);
    if (gMenuControls->GetMultiplayerMode()) {
        restartBtn->mIsDisabled = 1;
    }
    Sprite* loadgBtn = CreateInGameMenuBtn("loadg", kBtnLoad);
    buttons->AddChild(loadgBtn);
    if (gMenuControls->GetMultiplayerMode()) {
        loadgBtn->mIsDisabled = 1;
    }
    Sprite* savgBtn = CreateInGameMenuBtn("savg", kBtnSave);
    buttons->AddChild(savgBtn);
    if (gMenuControls->GetMultiplayerMode()) {
        savgBtn->mIsDisabled = 1;
    }

    // Вертикальная раскладка кнопок с шагом (высота кнопки "main" + 45)
    buttons->ShiftX(mainBtn->mRect.top - mainBtn->mRect.bottom + 45);
    backdrop->AddChild(buttons);
    backdrop->UpdateRect();

    // Сдвиг блока кнопок на (18, 454)
    buttons->mRect.left += 18;
    buttons->mRect.right += 18;
    buttons->mRect.top += 454;
    buttons->mRect.bottom += 454;

    // Позиция подложки по gBackF2PosX/Y с сохранением размера
    backdrop->mRect.right  = gBackF2PosX - backdrop->mRect.left + backdrop->mRect.right;
    backdrop->mRect.left   = gBackF2PosX;
    backdrop->mRect.bottom = gBackF2PosY - backdrop->mRect.top + backdrop->mRect.bottom;
    backdrop->mRect.top    = gBackF2PosY;

    // Подложка добавляется в собственный контейнер меню (Exit/Sound цепляют к
    // mParent); TheGame запоминает этот контейнер
    static_cast<SpriteContainerMenu*>(this)->AddChild(backdrop);
    game->mMenuPauseSpriteContainer = static_cast<SpriteContainerMenu*>(this);
}

// 0x511620. Переключение паузы: открыть (скриншот кадра) либо, если пауза
// уже показана и открыта панель HUD, закрыть. Гейт: планировщик прогрет (tick>=5)
// и меню сервиса не активно (нет kScreenVisible).
void MenuInGamePause::Preload() {
    TheGame* game = mTheGame;
    if (game->mTaskManager.mTickCount >= 5 && (gMenuInGameService->bFlags & ScreenElement::kScreenVisible) == 0) {
        if (gMenuControls->IsAnyHudPanelOpen() && gPauseScreenshot) {
            gMenuControls->CloseHudPanels();
            CloseInGamePause();
            joySendFFBCommand(8);
            return;
        }
        ResetInGameKeyStates();
        SaveMousePosForPause();
        joySendFFBCommand(4);
        DoScreenshot(&gPauseScreenshot); // захват фона паузы
        ScreenElement::Preload();
        return;
    }
}

// 0x511700 - фон-скриншот паузы + отрисовка контейнера.
int MenuInGamePause::RenderMenu(GfxSurface* data) {
    return InGameMenuRenderBackdrop(this, data);
}

// 0x5116E0 - маршрутизация нажатой кнопки в TheGame::PauseMenuCommand.
void MenuInGamePause::SpriteClicked(int spriteId) {
    mTheGame->PauseMenuCommand(spriteId);
}

// 0x5110D0. Строит меню паузы, регистрирует его в GameApp и активирует.
int TheGame::CreateInGameMenu() {
    MenuInGamePause* pause = new MenuInGamePause(this);
    gInGameLeftMenu        = pause;
    mMenuInGamePause       = pause;
    gGameApp.AddScreenElement(pause);
    pause->SetActive();
    return 0;
}

// ---------------------------------------------------------------------------
//  Роутер команд меню паузы
// ---------------------------------------------------------------------------

// Пакет "хост закончил гонку" (kNetMsgEndGame, 3 байта полезной нагрузки).
static void BroadcastHostEndPacket(const void* payload3) {
    InetMessage msg;
    msg.AddDataBlock(kNetMsgEndGame, payload3, 3);
    SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
    if (gMenuControls->GetEnableMusic()) {
        MidiPlayerDestroy();
    }
}

// 0x511BB0. Возврат 1 у любой известной команды, 0 - у остальных.
int TheGame::PauseMenuCommand(int subtype) {
    switch (subtype) {
        case MenuInGamePause::kBtnEscape: // просто закрыть паузу
            if (mMenuInGamePause) {
                CloseFrozenPause();
                gTheGame->Preload();
                mMenuInGamePause->SetActive();
                PutMouseAt320x240();
                joySendFFBCommand(8);
            }
            break;

        case MenuInGamePause::kBtnLoad: // список сохранёнок (в сети недоступен)
            mMenuInGamePause->SetActive();
            if (!gMenuControls->GetMultiplayerMode()) {
                gMenuInGameLoad->Open();
                break;
            }
            CloseFrozenPause();
            gTheGame->Preload();
            PutMouseAt320x240();
            joySendFFBCommand(8);
            break;

        case MenuInGamePause::kBtnMainMenu: // выход в главное меню
            mMenuInGamePause->SetActive();
            if (!gMenuControls->GetMultiplayerMode()) {
                gMenuInGameExit->Open(MenuInGameSave::kAfterSaveMainMenu);
                break;
            }
            CloseFrozenPause();
            if (gMenuControls->GetMultiplayerMode() == 1) {
                // Хост: показать экран результата и разослать команду всем клиентам
                gMenuEndGame->Open(MenuEndGame::kResultNetToMainMenu);
                // В младший байт аргумента пишется 4, и три байта уходят в пакет:
                // у команд 163/169 старшие байты нулевые -> {4,0,0}.
                subtype = (subtype & ~0xFF) | 4;
                BroadcastHostEndPacket(&subtype);
            } else {
                // Клиент: локальный teardown
                ResetGameInterfacesAndVars();
                if (gMenuControls->GetEnableMusic()) {
                    MidiPlayerDestroy();
                }
            }
            break;

        case MenuInGamePause::kBtnSound: // настройки звука
            mMenuInGamePause->SetActive();
            gMenuInGameSound->Open(this);
            break;

        case MenuInGamePause::kBtnControls: // настройки управления
            mMenuInGamePause->SetActive();
            gMenuInGameCtrl->Open(this);
            break;

        case MenuInGamePause::kBtnTowTruck: // платная техпомощь
            CloseFrozenPause();
            gTheGame->Preload();
            // У сетевого клиента в режиме tball обслуживание бесплатное: машину
            // чинят и заливают полный бак без счёта.
            if (gMenuControls->GetMultiplayerMode() && gMenuHost->GetRaceType() == MenuHost::kRaceTBall) {
                Vehicle* veh = gViewerInstance->mAttachedVehicle;
                gViewerInstance->JumpToEvent(0);
                gViewerInstance->RepairAttachedVehicle(1.0f);
                veh->ResetMaterialCurve();
                veh->ResetBrakeDamageCurve();
                ResponseCurve& fuel = veh->mCarData->mFuelCurve;
                fuel.SetCurveFraction((float)fuel.GetUpperKnot());
                mMenuInGamePause->SetActive();
                gGameApp.SetInputScreen(this);
                PutMouseAt320x240();
                joySendFFBCommand(8);
                break;
            }
            PayRoadAssist(CalcRoadAssistCost(1000.0), kStrCallFee);
            mMenuInGamePause->SetActive();
            PutMouseAt320x240();
            joySendFFBCommand(8);
            break;

        case MenuInGamePause::kBtnSave: // список сохранёнок (в сети недоступен)
            mMenuInGamePause->SetActive();
            if (!gMenuControls->GetMultiplayerMode()) {
                gMenuInGameSave->PreloadSaveGames(MenuInGameSave::kAfterSaveResume);
                break;
            }
            CloseFrozenPause();
            gTheGame->Preload();
            PutMouseAt320x240();
            joySendFFBCommand(8);
            break;

        case MenuInGamePause::kBtnRestart: // рестарт гонки
            if (!gMenuControls->GetMultiplayerMode()) {
                CloseFrozenPause();
                gTheGame->Preload();
                ResetRecordAndReplay();
                RequestSessionRestart();
                PutMouseAt320x240();
                joySendFFBCommand(8);
                if (gMenuControls->GetEnableMusic()) {
                    MidiPlayerDestroy();
                }
            } else if (gMenuControls->GetMultiplayerMode() == 1) {
                CloseFrozenPause();
                gMenuEndGame->Open(MenuEndGame::kResultNetRestart);
                // Получатель байты полезной нагрузки после первого игнорирует
                char payload[4] = {};
                payload[0]      = 3;
                BroadcastHostEndPacket(payload);
            }
            // Клиент (режим 2) не делает ничего, но общий хвост выполняется всегда
            mMenuInGamePause->SetActive();
            gGameApp.SetInputScreen(this);
            break;

        case MenuInGamePause::kBtnQuit: // выход из игры
            mMenuInGamePause->SetActive();
            if (!gMenuControls->GetMultiplayerMode()) {
                gMenuInGameExit->Open(MenuInGameSave::kAfterSaveQuit);
                break;
            }
            CloseFrozenPause();
            if (gMenuControls->GetMultiplayerMode() == 1) {
                gMenuEndGame->Open(MenuEndGame::kResultNetQuit);
                subtype = (subtype & ~0xFF) | 4;
                BroadcastHostEndPacket(&subtype);
            } else {
                if (gMenuControls->GetEnableMusic()) {
                    MidiPlayerDestroy();
                }
                gGameApp.mExitRequested = 1;
            }
            break;

        default:
            return 0;
    }
    return 1;
}
