#include "ui/menu/ingame/MenuInGameExit.h"

#include "core/GameApp.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "ui/Font.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/sprite/SpriteContainer.h"

#include <new>

// 0x51E8F0. Подложка BackEscMain + внутренний контейнер с тремя кнопками выхода;
// exsave (170) недоступна в мультиплеере; позиция подложки по gBackF2PosX/Y.
MenuInGameExit::MenuInGameExit(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // внешний контейнер-подложка "MENU"(4) с текстурой BackEscMain во всех 4 состояниях
    SpriteContainer* backdrop     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscMain.txr" : "m_16\\BackEscMain.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    // внутренний контейнер "MENU"(0) с кнопками
    SpriteContainer* buttons = new SpriteContainer("MENU", 0);

    Sprite* cancelBtn = CreateInGameMenuBtn("excanc", kBtnBack);
    buttons->AddChild(cancelBtn);
    cancelBtn->mRect.right += 18 - cancelBtn->mRect.left;
    cancelBtn->mRect.bottom += 664 - cancelBtn->mRect.top;
    cancelBtn->mRect.left = 18;
    cancelBtn->mRect.top  = 664;

    Sprite* exitNoSaveBtn = CreateInGameMenuBtn("exnsave", kBtnExitNoSave);
    buttons->AddChild(exitNoSaveBtn);
    exitNoSaveBtn->mRect.right += 18 - exitNoSaveBtn->mRect.left;
    exitNoSaveBtn->mRect.bottom += 614 - exitNoSaveBtn->mRect.top;
    exitNoSaveBtn->mRect.left = 18;
    exitNoSaveBtn->mRect.top  = 614;

    Sprite* exitSaveBtn = CreateInGameMenuBtn("exsave", kBtnSaveAndExit);
    buttons->AddChild(exitSaveBtn);
    if (gMenuControls->GetMultiplayerMode()) {
        exitSaveBtn->mIsDisabled = 1;
    }
    exitSaveBtn->mRect.right += 18 - exitSaveBtn->mRect.left;
    exitSaveBtn->mRect.bottom += 564 - exitSaveBtn->mRect.top;
    exitSaveBtn->mRect.left = 18;
    exitSaveBtn->mRect.top  = 564;

    buttons->RecalcBoundsFromContent();
    backdrop->AddChild(buttons);
    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y (сдвиг с сохранением размера)
    backdrop->mRect.right += gBackF2PosX - backdrop->mRect.left;
    backdrop->mRect.bottom += gBackF2PosY - backdrop->mRect.top;
    backdrop->mRect.left = gBackF2PosX;
    backdrop->mRect.top  = gBackF2PosY;

    mParent->AddChild(backdrop);
}

// 0x51EC80 - фон-скриншот паузы + отрисовка контейнера.
int MenuInGameExit::RenderMenu(GfxSurface* data) {
    return InGameMenuRenderBackdrop(this, data);
}

// 0x51ECC0
void MenuInGameExit::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnEscape:
        case kBtnBack: // отмена -> вернуться в меню паузы
            SetActive();
            gInGameLeftMenu->ScreenElement::Preload();
            break;

        case kBtnSaveAndExit: // сохранить и выйти -> открыть список сохранёнок
            gMenuInGameSave->PreloadSaveGames(mMode);
            SetActive();
            break;

        case kBtnExitNoSave: // выйти без сохранения
            SetActive();
            if (gPauseScreenshot) {
                delete gPauseScreenshot;
            }
            gPauseScreenshot = nullptr;
            gTheGame->bFlags |= ScreenElement::kScreenShown;
            ResetPagerFlag();
            PutMouseAt320x240();
            joySendFFBCommand(4);
            if (mMode == MenuInGameSave::kAfterSaveMainMenu) {
                ResetGameInterfacesAndVars();
            } else if (mMode == MenuInGameSave::kAfterSaveQuit) {
                gGameApp.mExitRequested = 1;
            }
            break;

        default:
            break;
    }
}
