#include "ui/menu/ingame/MenuRecordHud.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameHeap.h" // gPoolFreeListsText
#include "core/Log.h"      // GetTime
#include "core/MainWindow.h"
#include "core/StringCompare.h"
#include "core/TruckConfig.h"
#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/MirrorObj.h"
#include "graphics/Texture.h"
#include "input/InputManager.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/MainMenu.h"          // gMenuMain, RestoreGraphicsForMainMenu
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/InGameMenu.h" // GetCursorMask, SetMasterVolumeScaled
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteText.h"

#include <cstdio>

MenuRecordHud* gMenuRecordHud = nullptr; // 0x6CECA4

// gCodeFlags[5] - код режима разработчика: ставится только на машине автора
static const int32 kCodeDevMode = 5;

static void RecenterCursor() {
    if (gMenuControls->GetRecordPlayState() <= kRecordOn) {
        WinSetCursorPosition(gGameApp.mWidth / 2, gGameApp.mHeight / 2);
    }
}

// Мышь-руль: смещение курсора от центра окна, кламп [-1, 1].
static float MouseAxisValue(int16 pos, int32 extent, const AxisEntry& axis) {
    double v = ((double)pos / extent - 0.5) * axis.mScale;
    v += v;
    if (axis.inverted) {
        v = -v;
    }
    if (v > 1.0) {             // NaN не клампится сверху
        v = 1.0;
    } else if (!(v >= -1.0)) { // NaN -> -1
        v = -1.0;
    }
    return (float)v;
}

// 0x532900 - оконные сообщения
// Viewer: клавиши (с метками переключения вниз и сверкой кодов), мышь-руль и
// кнопки мыши (коды 256/258 таблицы клавиш).
void ViewerHandleMessage(Viewer* viewer, ControllerData* ev) {
    switch (ev->id) {
        case platform::kEvKeyDown: {
            const int32 key       = ev->keyPressed;
            KeyEntry* const entry = &gKeyEntries[key];
            entry->pressed        = 1;
            Vehicle* const veh    = viewer->mAttachedVehicle;
            if (veh && veh->mCarData && (entry == gCurrentInputDevice.mKeyBind[kActionGearDown] || entry == gCurrentInputDevice.mKeyBindAlt[kActionGearDown])) {
                TheGame* const game = viewer->mGameInstance;
                gGearDownFrame      = game->mTaskManager.mTickCount;
                gGearDownTime       = (float)game->mTimePassed;
                char timeText[100];
                GetTime(timeText);
                // Строка собирается и никуда не уходит - остаток отладочной печати
                char trace[152];
                sprintf(trace, "\nGEARDOWN frame=%d game_time=%f day_time=%s", game->mTaskManager.mTickCount, game->mTimePassed, timeText);
            }
            for (int32 i = 0; i < 7; ++i) {
                bool match = false;
                if (!gCodeFlags[i] && gCodeLength[i]) {
                    const int32 pos   = gCodeProgress[i];
                    const char symbol = gCodeForward[i] ? gCodeStrings[i][pos] : gCodeStrings[i][gCodeLength[i] - pos - 1];
                    match             = (int8)symbol == key;
                }
                if (!match) {
                    gCodeProgress[i] = 0;
                    continue;
                }
                if (++gCodeProgress[i] != gCodeLength[i]) {
                    continue;
                }
                if (i != kCodeDevMode) {
                    gCodeFlags[i] = 1;
                    continue;
                }
                char source[100];
                IniReadString("INSTALL", "source", "$$$.$$$", source, 100, ".\\truck.ini");
                if (!CompareNoCaseN(source, "\\\\Sl_nt\\develop.gme", 0x13) || !CompareNoCaseN(source, "r:\\king", 7) || !CompareNoCaseN(source, "r:\\rig&roll", 0xB)) {
                    gCodeFlags[i] = 1;
                }
            }
            break;
        }
        case platform::kEvKeyUp: { // отпускается только задействованная клавиша
            KeyEntry& entry = gKeyEntries[ev->keyPressed];
            if (entry.used) {
                entry.pressed = 0;
            }
            break;
        }
        case platform::kEvMouseMove:
            gMouseAxes[0].value = MouseAxisValue(ev->x, gGameApp.mWidth, gMouseAxes[0]);
            gMouseAxes[1].value = MouseAxisValue(ev->y, gGameApp.mHeight, gMouseAxes[1]);
            break;
        case platform::kEvLButtonDown:
            gKeyEntries[256].pressed = 1;
            RecenterCursor();
            break;
        case platform::kEvLButtonUp:
            gKeyEntries[256].pressed = 0;
            break;
        case platform::kEvRButtonDown:
            gKeyEntries[258].pressed = 1;
            RecenterCursor();
            break;
        case platform::kEvRButtonUp:
            gKeyEntries[258].pressed = 0;
            break;
        default:
            break;
    }
}

// 0x50F5C0. Кнопка панели: текстуры "vtr<имя>_a/_p/_ap.txr" из каталога
// режима глубины, нажатое и активное состояние делят одну текстуру _ap.
static Sprite* CreateSpriteTextWithTexture(const char* texture, int id, int x, int y) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;
    SpriteData active;

    const bool m15 = GetDepthModeForRes() == kResDepth15;

    sprintf(name, m15 ? "m15\\vtr%s_a.txr" : "m16\\vtr%s_a.txr", texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, m15 ? "m15\\vtr%s_p.txr" : "m16\\vtr%s_p.txr", texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, m15 ? "m15\\vtr%s_ap.txr" : "m16\\vtr%s_ap.txr", texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = pressed.mTexture;

    SpriteText* btn                        = new SpriteText(gPoolFreeListsText, Sprite::kDrawTexture, id);
    btn->mSpriteData[Sprite::StateDefault] = normal;
    btn->mSpriteData[Sprite::StateHover]   = hover;
    btn->mSpriteData[Sprite::StateActive]  = active;
    btn->mSpriteData[Sprite::StatePressed] = pressed;
    btn->UpdateRect();

    btn->mRect.right += x - btn->mRect.left;
    btn->mRect.left = x;
    btn->mRect.bottom += y - btn->mRect.top;
    btn->mRect.top = y;
    return btn;
}

// Панель у нижнего края кадра, правым краем на ширине 400. Меню рисуется в пространстве
// боковых панелей, поэтому край берётся у него: до загрузки заезда оно ещё равно кадру.
static void PlacePanel(Sprite* panel) {
    const HudSpace space = GetSideHudSpace();
    int32 x              = space.mWidth - 400;
    if (x < 0) {
        x = 0;
    }
    const int32 y = GetSideHudVisibleBottom() - 70;
    panel->mRect.right += x - panel->mRect.left;
    panel->mRect.left = x;
    panel->mRect.bottom += y - panel->mRect.top;
    panel->mRect.top = y;
}

MenuRecordHud::MenuRecordHud()
    : Menu(gGameApp.mRootScreen, ScreenElement::DefaultPos, 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // подложка "MENU"(8) с маской vtrpanel во всех четырёх состояниях
    SpriteContainer* panel = new SpriteContainer("MENU", Sprite::kDrawMask);
    const char* panelMask;
    if (GetDepthModeForRes() == kResDepth8) {
        panelMask = "msk\\vtrpanel.msk";
    } else if (GetDepthModeForRes() == kResDepth15) {
        panelMask = "m15\\vtrpanel.msk";
    } else {
        panelMask = "m16\\vtrpanel.msk";
    }
    SpriteData panelData             = gDefaultStateDataTmp2;
    panelData.mMask                  = NamedResourceStorage::GetByName<Mask>(panelMask);
    panel->mSpriteData[StateDefault] = panelData;
    panel->mSpriteData[StateHover]   = panelData;
    panel->mSpriteData[StateActive]  = panelData;
    panel->mSpriteData[StatePressed] = panelData;

    SpriteContainer* buttons = new SpriteContainer("MENU", 0);
    buttons->AddChild(CreateSpriteTextWithTexture("res", kBtnRestart, 36, 13));
    buttons->AddChild(CreateSpriteTextWithTexture("off", kBtnOff, 6, 13));
    buttons->AddChild(CreateSpriteTextWithTexture("jsr", kBtnJumpRight, 294, 3));
    buttons->AddChild(CreateSpriteTextWithTexture("jsl", kBtnJumpLeft, 271, 3));
    buttons->AddChild(CreateSpriteTextWithTexture("ffr", kBtnFastForward, 231, 8));
    buttons->AddChild(CreateSpriteTextWithTexture("frw", kBtnForward, 187, 8));
    buttons->AddChild(CreateSpriteTextWithTexture("stp", kBtnStop, 162, 8));
    buttons->AddChild(CreateSpriteTextWithTexture("bck", kBtnBack, 118, 8));
    buttons->AddChild(CreateSpriteTextWithTexture("fbc", kBtnFastBack, 80, 8));
    panel->AddChild(buttons);

    PlacePanel(panel);
    mParent->AddChild(panel);

    bFlags |= kScreenCursor;
    mLedMask = NamedResourceStorage::GetByName<Mask>("msk\\vtrled1.msk");
    if (GetDepthModeForRes() == kResDepth15) {
        static const char* const kDigits15[10] = {"m15\\big0.msk", "m15\\big1.msk", "m15\\big2.msk", "m15\\big3.msk", "m15\\big4.msk", "m15\\big5.msk", "m15\\big6.msk", "m15\\big7.msk", "m15\\big8.msk", "m15\\big9.msk"};
        for (int32 i = 0; i < 10; ++i) {
            mDigitMasks[i] = NamedResourceStorage::GetByName<Mask>(kDigits15[i]);
        }
        mColonMask = NamedResourceStorage::GetByName<Mask>("m15\\colon.msk");
    } else {
        static const char* const kDigits16[10] = {"m16\\big0.msk", "m16\\big1.msk", "m16\\big2.msk", "m16\\big3.msk", "m16\\big4.msk", "m16\\big5.msk", "m16\\big6.msk", "m16\\big7.msk", "m16\\big8.msk", "m16\\big9.msk"};
        for (int32 i = 0; i < 10; ++i) {
            mDigitMasks[i] = NamedResourceStorage::GetByName<Mask>(kDigits16[i]);
        }
        mColonMask = NamedResourceStorage::GetByName<Mask>("m16\\colon.msk");
    }
}

void MenuRecordHud::ProcessRender() {
    PlacePanel(mParent->GetChildren());
    ScreenSprite::ProcessRender();

    const HudSpace space = GetSideHudSpace();
    const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);
    const Rect panel = mParent->GetChildren()->mRect;
    if (gViewerInstance->mCameraMode == Viewer::kCameraCab) {
        mLedFrame = 1;
    } else {
        const int32 cameraMode = gMirrorObj.GetCameraMode();
        if (cameraMode == 0) {
            mLedFrame = 0;
        } else if (cameraMode == 2) {
            mLedFrame = 3;
        } else if (cameraMode == 1) {
            mLedFrame = 2;
        }
    }
    DrawMask2(pGraphicsData, panel.left + 52 * mLedFrame + 12, panel.top + 31, mLedMask, -1);

    // Время реплея в мс -> mm:ss; секунды и минуты - беззнаковые, минуты по модулю 99.
    const uint32 total   = static_cast<uint32>(static_cast<int32>(gTheGame->mReplayTimeMs * 0.001));
    const int32 seconds  = static_cast<int32>(total % 60);
    const int32 minutes  = static_cast<int32>(total / 60) % 99;
    const int32 digitTop = panel.top + 53;
    DrawMask2(pGraphicsData, panel.left + 260, digitTop, mDigitMasks[minutes / 10], -1);
    DrawMask2(pGraphicsData, panel.left + 268, digitTop, mDigitMasks[minutes % 10], -1);
    DrawMask2(pGraphicsData, panel.left + 276, digitTop, mColonMask, -1);
    DrawMask2(pGraphicsData, panel.left + 284, digitTop, mDigitMasks[seconds / 10], -1);
    DrawMask2(pGraphicsData, panel.left + 292, digitTop, mDigitMasks[seconds % 10], -1);
}

int MenuRecordHud::ProcessEvents(void* controllerData) {
    ControllerData* ev = static_cast<ControllerData*>(controllerData);
    if (gConfF5F6F7 && ev->id == platform::kEvKeyDown && (ev->keyPressed == platform::kKeyF5 || ev->keyPressed == platform::kKeyF6 || ev->keyPressed == platform::kKeyF7)) {
        gMenuControls->GetTheGame()->ProcessKeyEvent(ev);
        return 1;
    }
    if (ev->id != platform::kEvLButtonDown && ev->id != platform::kEvLButtonUp && ev->id != platform::kEvMouseMove) {
        ViewerHandleMessage(gViewerInstance, ev);
    }
    ScreenSprite::ProcessEvents(controllerData);
    return 1;
}

void MenuRecordHud::SpriteClicked(int spriteId) {
    double& speed = gTheGame->mReplaySpeed;
    switch (spriteId) {
        case kBtnEscape:
        case kBtnOff: // выход из реплея в главное меню
            SetMasterVolumeScaled(0.0f);
            gTheGame->TeardownLevel();
            // FILE* закрывается, но поле не обнуляется
            if (gTheGame->mReplayFile) {
                fclose(gTheGame->mReplayFile);
            }
            gTheGame->mReplayPlaying = 0;
            SetActive();
            gTheGame->SetActive();
            gMenuMain->Preload();
            gGameApp.RemoveSprite(gMenuRecordHud);
            gMenuRecordHud = nullptr;
            RestoreGraphicsForMainMenu();
            gMirrorObj.Disable(2);
            if (gMenuControls->GetEnableMusic()) {
                MidiPlayerDestroy();
            }
            break;
        case kBtnRestart:
            gTheGame->mSessionEndPending = 1;
            break;
        case kBtnJumpLeft: // медленнее
            if (!(speed >= -2.0)) {
                break;
            }
            if (!(speed > -1.0)) {
                speed -= 0.3;
            } else if (!(speed > -0.3)) {
                speed -= 0.2;
            } else if (!(speed > 0.3)) {
                speed -= 0.1;
            } else if (!(speed > 1.0)) {
                speed -= 0.2;
            } else {
                speed -= 0.3;
            }
            break;
        case kBtnJumpRight: // быстрее
            if (speed > 2.0) {
                break;
            }
            if (speed >= 1.0) {
                speed += 0.3;
            } else if (speed >= 0.3) {
                speed += 0.2;
            } else if (speed >= -0.3) {
                speed += 0.1;
            } else if (speed >= -1.0) {
                speed += 0.2;
            } else {
                speed += 0.3;
            }
            break;
        case kBtnForward:
            speed = 1.0;
            break;
        case kBtnBack:
            speed = -1.0;
            break;
        case kBtnStop:
            speed = 0.0;
            break;
        case kBtnFastForward: // кадр вперёд
            speed                        = 0.0;
            gTheGame->mReplayStepRequest = 1;
            break;
        case kBtnFastBack: // кадр назад
            speed                        = 0.0;
            gTheGame->mReplayStepRequest = -1;
            break;
    }
}
