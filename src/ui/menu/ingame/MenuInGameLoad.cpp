#include "ui/menu/ingame/MenuInGameLoad.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/Log.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/menu/MenuControls.h"      // gMenuControls - гейт мультиплеера у кнопки "load"
#include "ui/menu/MenuDriver.h"        // gMenuDriver - имя последнего водителя
#include "ui/menu/MenuGameStart.h"     // gSaveGameToLoad
#include "ui/menu/PlayerProfile.h"     // DeleteSaveGame / LoadSaveGamesToSpriteList
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"

#include <cstdio>
#include <cstring>
#include <new>

// 0x51E2D0. Подложка BackEscLoad + кнопки nsave/delgame/load + список сохранёнок.
// load недоступна, пока не выбрана строка списка.
MenuInGameLoad::MenuInGameLoad(ScreenElement* screen, int /*flag*/)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, gMatrix2Font) {
    SetCursors(GetCursorMask());

    // Внешний контейнер-подложка "MENU"(4) с текстурой BackEscLoad во всех состояниях
    SpriteContainer* backdrop     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscLoad.txr" : "m_16\\BackEscLoad.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    // кнопки nsave / delgame / load (добавляются прямо в подложку)
    Sprite* nsaveBtn = CreateInGameMenuBtn("nsave", kBtnBack);
    backdrop->AddChild(nsaveBtn);
    {
        int32 oldTop    = nsaveBtn->mRect.top;
        int32 oldBottom = nsaveBtn->mRect.bottom;
        nsaveBtn->mRect.right += 24 - nsaveBtn->mRect.left;
        nsaveBtn->mRect.left   = 24;
        nsaveBtn->mRect.top    = 769;
        nsaveBtn->mRect.bottom = 769 - oldTop + oldBottom;
    }

    Sprite* delgameBtn = CreateInGameMenuBtn("delgame", kBtnDeleteSave);
    backdrop->AddChild(delgameBtn);
    {
        int32 oldTop    = delgameBtn->mRect.top;
        int32 oldBottom = delgameBtn->mRect.bottom;
        delgameBtn->mRect.right += 24 - delgameBtn->mRect.left;
        delgameBtn->mRect.left   = 24;
        delgameBtn->mRect.bottom = 724 - oldTop + oldBottom;
        delgameBtn->mRect.top    = 724;
    }

    mLoadButton = CreateInGameMenuBtn("load", kBtnLoad);
    backdrop->AddChild(mLoadButton);
    mLoadButton->mIsDisabled = 1;
    {
        int32 oldTop    = mLoadButton->mRect.top;
        int32 oldBottom = mLoadButton->mRect.bottom;
        mLoadButton->mRect.right += 24 - mLoadButton->mRect.left;
        mLoadButton->mRect.left   = 24;
        mLoadButton->mRect.top    = 679;
        mLoadButton->mRect.bottom = 679 - oldTop + oldBottom;
    }

    // список сохранёнок
    mSaveGameList                            = new SpriteList("***********", Sprite::kDrawTexture, 190);
    mSaveGameList->mSpriteData[StateDefault] = gDefaultStateDataTmp2;
    mSaveGameList->mSpriteData[StateHover]   = gDefaultStateDataTmp3;
    mSaveGameList->mSpriteData[StateActive]  = gDefaultStateDataTmp6;
    mSaveGameList->mSpriteData[StatePressed] = gDefaultStateDataTmp7;
    SpriteScroll* scroller                   = mSaveGameList->GetScroller();
    scroller->SetSpriteId(kListSaves);
    mSaveGameList->SetSpriteId(kListSaves);
    mSaveGameList->UpdateScroller(10);
    SetupScrollerArrowMasks(scroller, "mup", "mdown");
    {
        int32 oldRight         = scroller->mRect.right;
        int32 oldTop           = scroller->mRect.top;
        int32 oldBottom        = scroller->mRect.bottom;
        int32 oldLeft          = scroller->mRect.left;
        scroller->mRect.left   = -28;
        scroller->mRect.right  = oldRight + (-28 - oldLeft);
        scroller->mRect.bottom = 11 - oldTop + oldBottom;
        scroller->mRect.top    = 11;
    }
    scroller->SetTrackLength(195);
    {
        int32 oldTop    = mSaveGameList->mRect.top;
        int32 oldBottom = mSaveGameList->mRect.bottom;
        mSaveGameList->mRect.right += 44 - mSaveGameList->mRect.left;
        mSaveGameList->mRect.left   = 44;
        mSaveGameList->mRect.bottom = 457 - oldTop + oldBottom;
        mSaveGameList->mRect.top    = 457;
    }
    backdrop->AddChild(mSaveGameList);

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y
    {
        int32 oldTop    = backdrop->mRect.top;
        int32 oldBottom = backdrop->mRect.bottom;
        backdrop->mRect.right += gBackF2PosX - backdrop->mRect.left;
        backdrop->mRect.left   = gBackF2PosX;
        backdrop->mRect.top    = gBackF2PosY;
        backdrop->mRect.bottom = gBackF2PosY - oldTop + oldBottom;
    }
    mParent->AddChild(backdrop);
}

// 0x51EC80 - фон-скриншот паузы + отрисовка контейнера.
int MenuInGameLoad::RenderMenu(GfxSurface* data) {
    return InGameMenuRenderBackdrop(this, data);
}

// 0x51E7D0
void MenuInGameLoad::SpriteClicked(int spriteId) {
    if (spriteId > kBtnBack) {
        if (spriteId == kBtnDeleteSave) { // delgame -> удалить выбранную сохранёнку
            const char* text = mSaveGameList->GetActiveRowText();
            DeleteSaveGame(text);
            mSaveGameList->RemoveRow(text);
        }
    } else if (spriteId == kBtnBack || spriteId == kBtnEscape) { // вернуться в меню паузы
        SetActive();
        gInGameLeftMenu->ScreenElement::Preload();
    } else if (spriteId == kBtnLoad) { // запросить загрузку выбранной сохранёнки
        // Имя уходит в глобал, загрузку делает обработчик конца сессии
        // (RequestSessionRestart). При пустом списке strcpy получает nullptr.
        strcpy(gSaveGameToLoad, mSaveGameList->GetActiveRowText());
        SetActive();
        PutMouseAt320x240();
        joySendFFBCommand(8);
        if (gPauseScreenshot) {
            delete gPauseScreenshot;
        }
        gPauseScreenshot = nullptr;
        gTheGame->bFlags |= ScreenElement::kScreenShown;
        ResetPagerFlag();
        gTheGame->RequestSessionRestart();
        gTheGame->Preload();
    }
}

// 0x5123C0. Неоткрытый профиль завершает игру (LogError).
void QuickLoadGame() {
    if (gMenuControls->GetMultiplayerMode() != 0) {
        return;
    }
    {
        std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileRead);
        if (!file) {
            LogError("Unable open file for player.", nullptr);
        }
        std::unique_ptr<CfbStorage> listOfGames = file->OpenStorage("listofgames");
        if (!listOfGames || !listOfGames->OpenStorage(GetLocaleString(kStrQuickSaveName))) {
            return;
        }
    }
    snprintf(gSaveGameToLoad, sizeof(gSaveGameToLoad), "%s", GetLocaleString(kStrQuickSaveName));
    gTheGame->ResetRecordAndReplay();
    // Быструю загрузку зовёт расчёт: файл реплея не открывается заново
    gTheGame->mSessionEndPending = 1;
    if (gMenuControls->GetEnableMusic()) {
        MidiPlayerDestroy();
    }
}

// 0x51E730. Перечитать список сохранёнок водителя, включить/выключить кнопку
// "load" и открыться. Кнопка гасится в мультиплеере и когда в списке нет
// выбранной строки с текстом. Preload зовётся невиртуально.
void MenuInGameLoad::Open() {
    mSaveGameList->Reset();
    LoadSaveGamesToSpriteList(gMenuDriver->GetLastDriverName(), mSaveGameList);

    if (gMenuControls->GetMultiplayerMode()) {
        mLoadButton->mIsDisabled = 1;
        ScreenElement::Preload();
        return;
    }

    mLoadButton->mIsDisabled = mSaveGameList->GetActiveRowText() ? 0 : 1;
    ScreenElement::Preload();
}
