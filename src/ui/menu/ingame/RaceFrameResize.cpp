#include "ui/menu/ingame/RaceFrameResize.h"

#include "core/GameApp.h"
#include "game/core/CabChan.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "net/NetSession.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/MenuGameStart.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameExit.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameLoad.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/menu/ingame/MenuInGameRadio.h"
#include "ui/menu/ingame/MenuInGameRadioSearch.h"
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/menu/ingame/MenuInGameService.h"
#include "ui/menu/ingame/MenuInGameSound.h"
#include "ui/menu/ingame/MenuRecordHud.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainerMenu.h"

#include <initializer_list>

namespace {

// Снимок под паузой - кадр со старой раскладкой HUD: один кадр мир и HUD рисуются
// без паузы и без шага мира, после него пауза возвращается со снимком нового кадра
bool sRetakePauseShot = false;

// Экраны, доходившие до правого и нижнего края кадра, идут за краем. Корень и
// экраны с привязкой к краям AdjustWin уже подогнал
void FitScreensToFrame(int32 oldWidth, int32 oldHeight) {
    ScreenElement* const root = gGameApp.mRootScreen;
    const int32 width         = root->GetWidth();
    const int32 height        = root->GetHeight();
    for (ScreenElement* e = gGameApp.mScreenListHead; e; e = static_cast<ScreenElement*>(e->mNext)) {
        if (e == root) {
            continue;
        }
        const Rect rect = e->GetWinRect();
        if (rect.right == oldWidth && rect.bottom == oldHeight) {
            e->InitGraphicsRect(Rect {rect.left, rect.top, width, height});
        }
    }
}

// 3D-вид заезда и кабины - под полосой приборов, не дожидаясь задач заезда: по первому
// кадру после смены снимается снимок паузы
void FitRaceView() {
    const Rect view = {0, GetTopBarBottom(), gGameApp.mWidth, gGameApp.mHeight};
    for (ScreenElement* const e : std::initializer_list<ScreenElement*> {gTheGame, gCabChan}) {
        if (!e) {
            continue;
        }
        const Rect rect = e->GetWinRect();
        if (rect.left != view.left || rect.top != view.top || rect.right != view.right || rect.bottom != view.bottom) {
            e->InitGraphicsRect(view);
        }
    }
}

// Корневой контейнер меню покрывает поверхность меню: по нему ловится мышь
void FitMenuContainer(Menu* menu) {
    SpriteContainerMenu* const container = menu;
    ScreenElement* const screen          = menu;
    container->mRect                     = Rect {0, 0, screen->GetWidth(), screen->GetHeight()};
}

void ShiftMenu(Menu* menu, int32 dx, int32 dy) {
    SpriteContainerMenu* const container = menu;
    for (Sprite* child = container->GetChildren(); child; child = static_cast<Sprite*>(child->mNext)) {
        child->mRect.left += dx;
        child->mRect.right += dx;
        child->mRect.top += dy;
        child->mRect.bottom += dy;
    }
}

// Подложка стоит по центру пространства боковых панелей
void CenterMenu(Menu* menu, const HudSpace& before, const HudSpace& after) {
    SpriteContainerMenu* const container = menu;
    for (Sprite* child = container->GetChildren(); child; child = static_cast<Sprite*>(child->mNext)) {
        const int32 width  = child->mRect.right - child->mRect.left;
        const int32 height = child->mRect.bottom - child->mRect.top;
        const int32 dx     = (after.mWidth - width) / 2 - (before.mWidth - width) / 2;
        const int32 dy     = (after.mHeight - height) / 2 - (before.mHeight - height) / 2;
        child->mRect.left += dx;
        child->mRect.right += dx;
        child->mRect.top += dy;
        child->mRect.bottom += dy;
    }
}

} // namespace

RaceLayout CaptureRaceLayout() {
    RaceLayout layout;
    layout.mSpace       = GetSideHudSpace();
    layout.mBackX       = gBackF2PosX;
    layout.mBackY       = gBackF2PosY;
    layout.mSideX       = gSideBarOffsetX;
    layout.mSideY       = gSideBarOffsetY;
    layout.mFrameWidth  = gGameApp.mWidth;
    layout.mFrameHeight = gGameApp.mHeight;
    layout.mWideScreen  = GetRaceViewWideScreenFactor();
    return layout;
}

void ResizeRaceFrame(const RaceLayout& before, int32 width, int32 height) {
    if (width != gGameApp.mWidth || height != gGameApp.mHeight) {
        gGameApp.AdjustWin(width, height, gGameApp.mDepth, gGameApp.mDrawFlags);
        FitScreensToFrame(before.mFrameWidth, before.mFrameHeight);
    }
    LayoutSideBars();
    FitRaceView();
    const RaceLayout after = CaptureRaceLayout();

    // Меню собраны при входе в заезд по раскладке того кадра
    MenuInGamePause* const pause = gTheGame ? gTheGame->mMenuInGamePause : nullptr;
    for (Menu* menu : std::initializer_list<Menu*> {pause, gMenuInGameLoad, gMenuInGameSave, gMenuInGameExit, gMenuInGameMy, gMenuInGameSound, gMenuInGameCtrl}) {
        if (menu) {
            ShiftMenu(menu, after.mBackX - before.mBackX, after.mBackY - before.mBackY);
        }
    }
    for (Menu* menu : std::initializer_list<Menu*> {gMenuInGameGas, gMenuInGameConnect}) {
        if (menu) {
            ShiftMenu(menu, after.mSideX - before.mSideX, after.mSideY - before.mSideY);
        }
    }
    for (Menu* menu : std::initializer_list<Menu*> {gMenuInGameRadioSearch, gMenuInGameRadioPolice, gMenuInGameRadioMafia, gMenuInGameRadioOpponent, gMenuInGameRadioNeighbor, gMenuEndGame}) {
        if (menu) {
            CenterMenu(menu, before.mSpace, after.mSpace);
        }
    }
    // Подложку сервиса ставит открытие меню
    for (Menu* menu : std::initializer_list<Menu*> {pause, gMenuInGameLoad, gMenuInGameSave, gMenuInGameExit, gMenuInGameMy, gMenuInGameSound, gMenuInGameCtrl, gMenuInGameGas, gMenuInGameConnect, gMenuInGameRadioSearch, gMenuInGameRadioPolice, gMenuInGameRadioMafia, gMenuInGameRadioOpponent, gMenuInGameRadioNeighbor, gMenuEndGame, gMenuInGameService, gMenuRecordHud}) {
        if (menu) {
            FitMenuContainer(menu);
        }
    }

    gMirrorObj.ApplyHudLayout();
    if (gCabChan) {
        gCabChan->UpdateWideScreen(before.mWideScreen);
    }
    if (gTheGame && gTheGame->mCurrentRoom && gViewerInstance) {
        UpdateRoomViewScale(gTheGame);
    }
    // Под клавишной паузой 3D-вида в кадре нет, снимать нечего
    if (pause && gPauseScreenshot && !gNetSession.mIsOn && gGameApp.mGamePause == 0 && (pause->bFlags & ScreenElement::kScreenVisible)) {
        delete gPauseScreenshot;
        gPauseScreenshot = nullptr;
        pause->SetActive();
        gTheGame->bFlags |= ScreenElement::kScreenShown;
        gTheGame->mRedrawOnly = true;
        // Карта и верхнее зеркало рисуются, только пока ввод принадлежит игре
        gGameApp.SetInputScreen(gTheGame);
        sRetakePauseShot = true;
    }
    if (before.mFrameWidth > 0 && before.mFrameHeight > 0) {
        gMouseX_320 = gMouseX_320 * after.mFrameWidth / before.mFrameWidth;
        gMouseY_240 = gMouseY_240 * after.mFrameHeight / before.mFrameHeight;
    }
}

void CompleteRaceFrameResize() {
    if (!sRetakePauseShot) {
        return;
    }
    sRetakePauseShot = false;
    if (!gTheGame) {
        return;
    }
    gTheGame->mRedrawOnly = false;
    if (MenuInGamePause* const pause = gTheGame->mMenuInGamePause) {
        DoScreenshot(&gPauseScreenshot);
        pause->ScreenElement::Preload();
        // Экраны этого кадра уже нарисованы без меню: без него кадр мелькнул бы при показе
        pause->SetupViewport();
        pause->ProcessRender();
    }
}
