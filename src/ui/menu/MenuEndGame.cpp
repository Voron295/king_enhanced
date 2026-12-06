#include "MenuEndGame.h"

#include "MenuControls.h"
#include "MenuHost.h"
#include "MenuNode.h"
#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "game/core/CabChan.h"
#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "net/DpMessage.h"
#include "net/InetMessage.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudDraw.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/menu/ingame/MenuInGameService.h"
#include "ui/menu/ingame/MenuInGameSound.h"
#include "ui/sprite/SpriteContainer.h"

#include <cstdio>
#include <new>

// Загрузить фон из каталога режима глубины (m_15 32бит / m_16 иначе).
static Texture* LoadBackTexture(const char* file) {
    char path[64];
    sprintf(path, "%s\\%s", GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16", file);
    return NamedResourceStorage::GetByName<Texture>(path);
}

// Right/bottom считаются от старых left/top, затем ставятся left/top.
static void PlaceSprite(Sprite* s, int32 left, int32 top) {
    s->mRect.right += left - s->mRect.left;
    s->mRect.bottom = top - s->mRect.top + s->mRect.bottom;
    s->mRect.left   = left;
    s->mRect.top    = top;
}

// Подсказка (локаль 74) по центру у нижнего края экрана.
static void DrawResultHint(GfxSurface* data) {
    const char* text = GetLocaleString(kStrPleaseWait);
    const int len    = gMatrix1Font->GetProportionalTextLen(text);
    DrawMenuText(data, (data->mWidth - len) / 2, data->mHeight - 30, gMatrix1Font, text, 5, 0);
}

// 0x51EE30. 9 фонов (проигрыш/победа x варианты), контейнеры кнопок "проигрыш" и
// "победа", центровка подложки на экране по размеру опорного фона BackLoose2.
MenuEndGame::MenuEndGame(ScreenElement* screen)
    : Menu(screen, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // подложка "MENU"(4) с BackLoose2 (опорный фон) во всех 4 состояниях
    SpriteContainer* backdrop           = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp4.mTexture      = LoadBackTexture("BackLoose2.txr");
    mBgLoose2                           = gDefaultStateDataTmp4.mTexture;
    mBgLoose1                           = LoadBackTexture("BackLoose1.txr");
    mBgWin                              = LoadBackTexture("BackWin.txr");
    mBgWin1                             = LoadBackTexture("BackWin1.txr");
    mBgLoose3                           = LoadBackTexture("BackLoose3.txr");
    mBgWin2                             = LoadBackTexture("BackWin2.txr");
    mBgLoose4                           = LoadBackTexture("BackLoose4.txr");
    mBgLoose5                           = LoadBackTexture("BackLoose5.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    // контейнер "проигрыш": в главное меню / рестарт
    mLooseContainer   = new SpriteContainer("MENU", Sprite::kDrawTexture);
    mMainMenuBtnLoose = CreateInGameMenuBtn("o_main", kBtnMainMenu);
    mLooseContainer->AddChild(mMainMenuBtnLoose);
    mRestBtnLoose = CreateInGameMenuBtn("o_rest", kBtnRestart);
    mLooseContainer->AddChild(mRestBtnLoose);
    mLooseContainer->ShiftY(mRestBtnLoose->mRect.left - mRestBtnLoose->mRect.right + 290);
    PlaceSprite(mLooseContainer, 589, 687);
    backdrop->AddChild(mLooseContainer);

    // контейнер "победа": в главное меню / продолжить / рестарт
    mWinContainer   = new SpriteContainer("MENU", Sprite::kDrawTexture);
    mMainMenuBtnWin = CreateInGameMenuBtn("ow_main", kBtnMainMenu);
    mWinContainer->AddChild(mMainMenuBtnWin);
    mContinueBtnWin = CreateInGameMenuBtn("ow_cont", kBtnContinue);
    mWinContainer->AddChild(mContinueBtnWin);
    mRestBtnWin = CreateInGameMenuBtn("ow_rest", kBtnRestart);
    mWinContainer->AddChild(mRestBtnWin);
    mWinContainer->ShiftY(mRestBtnWin->mRect.left - mRestBtnWin->mRect.right + 145);
    PlaceSprite(mWinContainer, 589, 687);
    backdrop->AddChild(mWinContainer);

    backdrop->RecalcBoundsFromContent();

    // центровка подложки на текущем экране по размеру опорного фона
    ScreenElement* cur   = gGameApp.mRootScreen;
    const HudSpace space = GetSideHudSpace();
    int cx               = (space.mWidth - mBgLoose2->mWidth) / 2;
    int cy               = (space.mHeight - mBgLoose2->mHeight) / 2;
    PlaceSprite(backdrop, cx, cy);

    mParent->AddChild(backdrop);
}

// 0x51FCC0. Сетевые фазы и мультиплеер блокируют ввод; иначе - базовая обработка.
// Выхода по ESC нет, только кнопки.
int MenuEndGame::ProcessEvents(void* controllerData) {
    if ((mResultState > kResultWon && mResultState < kResultBankrupt) || mResultState == kResultNetQuit || gMenuControls->GetMultiplayerMode()) {
        return 0;
    }
    return ScreenSprite::ProcessEvents(static_cast<ControllerData*>(controllerData));
}

// 0x51F6F0. Одиночная игра - кнопки и таблица мест; сеть - фон
// результата, таблица сетевого заезда и приём команд хоста с авто-кликами по таймауту.
int MenuEndGame::RenderMenu(GfxSurface* data) {
    GfxSurface* const screen = pGraphicsData;
    const int32 halfW        = (mBgLoose2->mWidth - screen->mWidth) / 2;
    const int32 halfH        = (mBgLoose2->mHeight - screen->mHeight) / 2;

    if ((mResultState <= kResultWon || mResultState == kResultBankrupt) && gMenuControls->GetMultiplayerMode() == 0) {
        const int result = DrawContainer(data);
        if (mResultState == kResultLostOnTime || mResultState == kResultWon || mResultState == kResultBankrupt) {
            DrawHudF2(data, 622 - halfW, 440 - halfH, 3);
        }
        return result;
    }

    DpMessage dp;
    dp.SetPlayerFrom(0);
    dp.SetSendTime(GameTimeMs());

    if (mResultState == kResultLost) {
        DrawTexture2(screen, -halfW, -halfH, mBgLoose2);
        if (GameTimeMs() > mStartTime + 20000.0) {
            SpriteClicked(kBtnMainMenu);
        }
        DrawResultHint(data);
        return 0;
    }

    if (gMeWonRaceMp == kNetRaceNoResult) {
        ScreenElement::ClearDevice(0);
        if (gMenuControls->GetMultiplayerMode() == 1) {
            while (ReceiveMessageFromAny(&dp) == 0) {
            }
            if (GameTimeMs() > mStartTime + 5000.0) {
                SpriteClicked(mResultState == kResultNetRestart ? kBtnRestart : kBtnMainMenu);
            }
            return 0;
        }

        InetMessage msg;
        if (ReceiveMessageFromAny(&dp) != 0) {
            return 0;
        }
        do {
            if (dp.GetMsgType() == DpMessage::kMsgGamePacket) {
                msg.Init(dp.GetData(), dp.GetDataSize());
                if (msg.SeekToStart() == 0) {
                    do {
                        int blockType;
                        if (msg.GetBlockType(&blockType) != 0) {
                            break;
                        }
                        int type;
                        char payload[256];
                        int size;
                        if (blockType == InetMessage::kDataBlock && msg.ReadDataBlock(&type, payload, sizeof(payload), &size) == 0) {
                            if (type == kNetMsgRestartRace) {
                                gTheGame->Preload();
                                SetActive();
                                gTheGame->RequestSessionRestart();
                            } else if (type == kNetMsgEndGame) {
                                SetActive();
                                gPendingMovieRequest = 0;
                                ResetGameInterfacesAndVars();
                                gStartMenuNode->InitMultiplayer(MenuNode::kStatusConnectionLost);
                                return 0;
                            }
                        }
                    } while (msg.SeekNext() == 0);
                }
            }
        } while (ReceiveMessageFromAny(&dp) == 0);
        return 0;
    }

    Texture* bg;
    if (gMenuHost->GetRaceType() < MenuHost::kRaceTBall) {
        bg = gMeWonRaceMp == kNetRaceWon ? mBgWin1 : mBgLoose3;
    } else {
        bg = gMeWonRaceMp == kNetRaceWon ? mBgWin2 : mBgLoose4;
    }
    DrawTexture2(screen, -halfW, -halfH, bg);
    DrawHudF2Multiplayer(data, 622 - halfW, 470 - halfH);
    DrawResultHint(data);

    if (gMenuControls->GetMultiplayerMode() == 1) {
        while (ReceiveMessageFromAny(&dp) == 0) {
        }
        if (GameTimeMs() > mStartTime + 20000.0) {
            SpriteClicked(mResultState == kResultNetRestart ? kBtnRestart : kBtnMainMenu);
        }
        return 0;
    }

    InetMessage msg;
    if (ReceiveMessageFromAny(&dp) != 0) {
        return 0;
    }
    do {
        if (dp.GetMsgType() == DpMessage::kMsgGamePacket) {
            msg.Init(dp.GetData(), dp.GetDataSize());
            if (msg.SeekToStart() == 0) {
                do {
                    int blockType;
                    if (msg.GetBlockType(&blockType) != 0) {
                        break;
                    }
                    int type;
                    char payload[256];
                    int size;
                    if (blockType == InetMessage::kDataBlock && msg.ReadDataBlock(&type, payload, sizeof(payload), &size) == 0) {
                        if (type == kNetMsgRestartRace) {
                            gTheGame->Preload();
                            SetActive();
                            gTheGame->RequestSessionRestart();
                        } else if (type == kNetMsgEndGame) {
                            SetActive();
                            gPendingMovieRequest = 0;
                            ResetGameInterfacesAndVars();
                            return 0;
                        }
                    }
                } while (msg.SeekNext() == 0);
            }
            // таймаут проверяется только после игрового пакета
            if (GameTimeMs() > mStartTime + 30000.0) {
                SetActive();
                gPendingMovieRequest = 0;
                ResetGameInterfacesAndVars();
                return 0;
            }
        }
    } while (ReceiveMessageFromAny(&dp) == 0);
    return 0;
}

// 0x51FD00. Кнопки главное меню / рестарт / продолжить. В мультиплеере уходят
// пакеты выхода/рестарта (kNetMsgEndGame/kNetMsgRestartRace).
void MenuEndGame::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnMainMenu:
            if (gMenuControls->GetMultiplayerMode() == 1) {
                InetMessage msg;
                uint8 data[3] = {kNetCmdExitToMenu, 0, 0};
                msg.AddDataBlock(kNetMsgEndGame, data, 3);
                SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
            }
            SetActive();
            gPendingMovieRequest = 0;
            if (mResultState == kResultNetQuit) {
                gGameApp.mExitRequested = 1;
            } else {
                ResetGameInterfacesAndVars();
            }
            break;

        case kBtnRestart:
            if (gMenuControls->GetMultiplayerMode() == 0) {
                // Одиночная игра: сброс записи/реплея + конец сессии + Preload
                gTheGame->ResetRecordAndReplay();
                gTheGame->OnSessionEnd();
                gTheGame->Preload();
                SetActive();
                gPendingMovieRequest = 0;
            } else {
                if (mResultState == kResultLost || mResultState == kResultBankrupt) {
                    SetActive();
                    ResetGameInterfacesAndVars();
                } else if (gMenuControls->GetMultiplayerMode() == 1) {
                    SetActive();
                    gTheGame->Preload();
                    gTheGame->RequestSessionRestart();
                    InetMessage msg;
                    // Payload пакета kNetMsgRestartRace получатель игнорирует
                    char Src[8] = {};
                    msg.AddDataBlock(kNetMsgRestartRace, Src, 5);
                    SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
                }
                gPendingMovieRequest = 0;
            }
            break;

        case kBtnContinue: // только победа
            SetActive();
            gCabChan->bFlags |= ScreenElement::kScreenShown;
            gMirrorObj.Reinstall();
            gTheGame->Preload();
            joySendFFBCommand(8);
            if (gMenuControls->GetEnableMusic() && gMenuInGameSound->GetMidiVol() > 5) {
                MidiResume();
            }
            break;

        default:
            break;
    }
}

// 0x51F310. Фаза выбирает фон и контейнер кнопок; фазы 3/4 оставляют подложке
// прежние данные gDefaultStateDataTmp4. Гасит внутриигровые экраны, звуки и FFB.
void MenuEndGame::Open(int phase) {
    gTheGame->ResumeWorld();
    if (mResultBg) {
        mResultBg->ReleaseSurface();
        mResultBg->mFlags &= ~1;
    }

    Texture* bg = nullptr;
    switch (phase) {
        case kResultLost:
            bg = mBgLoose2;
            break;
        case kResultLostOnTime:
            bg = mBgLoose1;
            break;
        case kResultWon:
            bg = mBgWin;
            break;
        case kResultBankrupt:
            bg = mBgLoose5;
            break;
        default:
            break;
    }
    if (bg) {
        const int win                  = phase == kResultWon;
        gDefaultStateDataTmp4.mTexture = bg;
        mResultBg                      = bg;
        mRestBtnWin->mIsDisabled       = !win;
        mContinueBtnWin->mIsDisabled   = !win;
        mMainMenuBtnWin->mIsDisabled   = !win;
        mWinContainer->mIsDisabled     = !win;
        mRestBtnLoose->mIsDisabled     = win;
        mMainMenuBtnLoose->mIsDisabled = win;
        mLooseContainer->mIsDisabled   = win;
        static_cast<SpriteContainer*>(mChildren)->SetChildActive(win ? mWinContainer : mLooseContainer);
    }
    mResultState = phase;

    Sprite* backdrop                    = mChildren;
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;
    mLooseContainer->SetChildActive(mRestBtnLoose);
    mWinContainer->SetChildActive(mRestBtnWin);
    ScreenElement::Preload();

    gTheGame->mMenuInGamePause->SetActive();
    gMenuInGameSound->SetActive();
    gMenuInGameCtrl->SetActive();
    gMenuInGameSave->SetActive();
    gTheGame->SetActive();
    gMenuInGameMy->SetActive();
    gMenuInGameService->SetActive();
    gMenuInGameGas->SetActive();
    gMenuInGameConnect->SetActive();
    gMirrorObj.Init2();
    gCabChan->SetActive();
    gGameApp.ReapStaleVoices();
    StopAllResourceSounds();
    joySendFFBCommand(4);
    if (gMenuControls->GetEnableMusic()) {
        MidiPlayerDestroy();
    }
    mStartTime = GameTimeMs();

    if (gMenuControls->GetMultiplayerMode() && mResultState != kResultLost && mResultState != kResultBankrupt) {
        BuildNetRaceResults();
        if (gMeWonRaceMp == kNetRaceWon) {
            NamedResourceStorage::GetByName<Sound>("youwinSound")->Play(1.0f, 1.0f);
            mResultBg = gMenuHost->GetRaceType() < MenuHost::kRaceTBall ? mBgWin1 : mBgWin2;
        } else if (gMeWonRaceMp == kNetRaceLost) {
            NamedResourceStorage::GetByName<Sound>("youlostSound")->Play(1.0f, 1.0f);
            mResultBg = gMenuHost->GetRaceType() < MenuHost::kRaceTBall ? mBgLoose3 : mBgLoose4;
        }
    } else {
        NamedResourceStorage::GetByName<Sound>(mResultState == kResultWon ? "youwinSound" : "youlostSound")->Play(1.0f, 1.0f);
    }

    if (mResultBg) {
        mResultBg->AllocSurface(kTextureAllocFromStream | kTextureAllocPlainSurface);
        mResultBg->mFlags |= 1;
    }
}
