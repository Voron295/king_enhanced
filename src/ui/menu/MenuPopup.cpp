#include "MenuPopup.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuGameStart.h"
#include "MenuGraphics.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/StringHelpers.h"
#include "game/core/SceneElement.h"
#include "game/core/ScreenElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/sprite/SpriteContainer.h"

#include <cstdio>

MenuPopup* gMenuPopup = nullptr; // 0x6CECD8

// 0x522C80. Рамка-маска "m15\\MenuPopupA5.msk" (без подчёркивания, в отличие
// от "m_15\\cursor.msk" у курсора и кнопок) кладётся в глобальный
// gDefaultStateDataTmp4 и оттуда - во все четыре состояния контейнера "MENU".
MenuPopup::MenuPopup(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    SpriteContainer* container = new SpriteContainer("MENU", Sprite::kDrawMask);

    Mask* frame = NamedResourceStorage::GetByName<Mask>(
        GetDepthModeForRes() == kResDepth15 ? "m15\\MenuPopupA5.msk" : "m16\\MenuPopupA5.msk");
    gDefaultStateDataTmp4.mMask = frame;
    mFrameWidth                 = static_cast<uint16>(frame->mWidth);

    container->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    container->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    container->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    container->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    // "оставить" в (128, 96)
    Sprite* yesBtn = CreateInGameMenuBtn("5yes", kBtnYes);
    container->AddChild(yesBtn);
    yesBtn->mRect.right += 128 - yesBtn->mRect.left;
    yesBtn->mRect.bottom += 96 - yesBtn->mRect.top;
    yesBtn->mRect.left = 128;
    yesBtn->mRect.top  = 96;

    // "вернуть" в (266, 96)
    Sprite* noBtn = CreateInGameMenuBtn("5no", kBtnNo);
    container->AddChild(noBtn);
    noBtn->mRect.right += 266 - noBtn->mRect.left;
    noBtn->mRect.bottom += 96 - noBtn->mRect.top;
    noBtn->mRect.left = 266;
    noBtn->mRect.top  = 96;

    // Невиртуальный пересчёт границ
    container->RecalcBoundsFromContent();

    // Центрирование рамки по экрану, деления знаковые
    const HudSpace space = GetSideHudSpace();
    int x                = space.mWidth / 2 - static_cast<uint16>(frame->mWidth) / 2;
    int y                = space.mHeight / 2 - static_cast<uint16>(frame->mHeight) / 2;
    container->mRect.right += x - container->mRect.left;
    container->mRect.bottom += y - container->mRect.top;
    container->mRect.left = x;
    container->mRect.top  = y;

    mParent->AddChild(container);
}

// 0x5230E0
void MenuPopup::Preload() {
    ScreenElement::Preload();
    mShowTime = GameTimeMs();
}

// 0x522EF0. Строки меряются gLargeFont, а рисуются gMatrix1Font.
int MenuPopup::RenderMenu(GfxSurface* data) {
    ScreenElement* screen = gGameApp.mRootScreen;
    const HudSpace space  = GetSideHudSpace();
    const int x           = (space.mWidth - loadpixTxr->mWidth) / 2;
    const int y           = (space.mHeight - loadpixTxr->mHeight) / 2;
    DrawTexture2(screen->pGraphicsData, x, y, loadpixTxr);
    DrawContainer(data);

    char text[64];
    snprintf(text, sizeof(text), "%s", GetLocaleString(kStrVideoModeSet));
    int textLen = gLargeFont->GetProportionalTextLen(text);
    DrawMenuText(pGraphicsData, static_cast<int>((mFrameWidth - textLen) * 0.5 + 550.0), 0x230, gMatrix1Font, text, 4, 0);

    snprintf(text, sizeof(text), "%s", GetLocaleString(kStrSaveQuestion));
    textLen = gLargeFont->GetProportionalTextLen(text);
    DrawMenuText(pGraphicsData, static_cast<int>((mFrameWidth - textLen) * 0.5 + 550.0), 0x23F, gMatrix1Font, text, 4, 0);

    const int secondsLeft = static_cast<int>(15.0 - (GameTimeMs() - mShowTime) * 0.001);
    FormatDataText(text, GetLocaleString(kStrRestoreIn), secondsLeft);
    textLen = gLargeFont->GetProportionalTextLen(text);
    DrawMenuText(pGraphicsData, static_cast<int>((mFrameWidth - textLen) * 0.5 + 550.0), 0x24E, gMatrix1Font, text, 4, 0);
    return 0;
}

// Часть 0x522EF0. 15 секунд без ответа - отказ
void MenuPopup::UpdateMenu() {
    SpriteContainerMenu::UpdateMenu();
    if (GameTimeMs() - mShowTime > 15000.0) {
        SpriteClicked(kBtnNo);
    }
}

// 0x523100. 160 "оставить" - запомнить выбор в ini и разложить
// боковую панель; 161 "вернуть" - откатить разрешение и перезапустить игру.
void MenuPopup::SpriteClicked(int spriteId) {
    if (spriteId == kBtnYes) {
        WritePrivateProfileInt("EFFECTS", "slarge", 0, gGameApp.mConfigFileName);
        SetActive();
        SetupSideBarOffsets(0);
    } else if (spriteId == kBtnNo) {
        SetActive();

        // Маскируется только младший байт, старшие три сохраняются; OR идёт по всему dword
        int videoIni = gMenuGraphics->GetVideoIni();
        videoIni     = (videoIni & ~0xFF) | (videoIni & 0x3F);
        gMenuGraphics->SetVideoIni(videoIni | MenuGraphics::kVideoResLarge);

        // состояние воспроизведения реплея переживает сброс графики
        int recordPlayState = gMenuControls->GetRecordPlayState();
        RestoreGraphicsForMainMenu();
        gMenuControls->SetRecordPlayState(recordPlayState);

        StartGameFromMenu(gSaveGameToLoad, 0);
    }
}
