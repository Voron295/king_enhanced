#include "ui/menu/ingame/MenuInGameConnect.h"

#include "core/GameApp.h"
#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "net/InetMessage.h"
#include "net/MpPlayersData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/sprite/SpriteContainer.h"

#include <cstdio>
#include <new>

// 0x522870. Подложка BackConnect + две кнопки (в главное меню / старт), добавленные
// прямо в подложку. Позиция - по левому сайдбару.
MenuInGameConnect::MenuInGameConnect(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // внешний контейнер-подложка "MENU"(4) с текстурой BackConnect во всех состояниях
    SpriteContainer* backdrop      = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp4.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackConnect.txr" : "m_16\\BackConnect.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    Sprite* mmenuBtn = CreateInGameMenuBtn("mmenu", kBtnMainMenu);
    backdrop->AddChild(mmenuBtn);
    mmenuBtn->mRect.right += 56 - mmenuBtn->mRect.left;
    mmenuBtn->mRect.bottom = 729 - mmenuBtn->mRect.top + mmenuBtn->mRect.bottom;
    mmenuBtn->mRect.left   = 56;
    mmenuBtn->mRect.top    = 729;

    Sprite* startBtn = CreateInGameMenuBtn("start", kBtnStart);
    backdrop->AddChild(startBtn);
    startBtn->mRect.right += 56 - startBtn->mRect.left;
    startBtn->mRect.bottom = 689 - startBtn->mRect.top + startBtn->mRect.bottom;
    startBtn->mRect.left   = 56;
    startBtn->mRect.top    = 689;

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по левому сайдбару
    backdrop->mRect.right += gSideBarOffsetX - backdrop->mRect.left;
    backdrop->mRect.bottom += gSideBarOffsetY - backdrop->mRect.top;
    backdrop->mRect.left = gSideBarOffsetX;
    backdrop->mRect.top  = gSideBarOffsetY;

    mParent->AddChild(backdrop);
}

// 0x522A80. Контейнер меню, затем построчно ники подключённых игроков и статус
// готовности каждого по флагу загрузки. Шаг строки 13 px, отсчёт от левого
// сайдбара. Рисует в переданную поверхность, а не в pGraphicsData. Возврат -
// playersMpData.mCount.
int MenuInGameConnect::RenderMenu(GfxSurface* data) {
    DrawContainer(data);

    int rowY = 0;
    for (int i = 0; i < gPlayersMpData.mCount; ++i) {
        char text[32];
        snprintf(text, sizeof(text), "%s", GetLocaleString(gPlayersMpData.mLoadedFlags[i] != 0 ? kStrReady : kStrNotReady));

        if (gMatrix1Font) {
            DrawMenuTextClipped(data, gSideBarOffsetX + 60, rowY + gSideBarOffsetY + 538, 0x43, gMatrix1Font, gPlayersMpData.mNicknames[i], 4, 0);
            DrawMenuText(data, gSideBarOffsetX + 131, rowY + gSideBarOffsetY + 538, gMatrix1Font, text, 4, 0);
        }
        rowY += 13;
    }
    return gPlayersMpData.mCount;
}

// 0x522B70. start(162) -> старт гонки (Preload + светофор + центр мыши + FFB);
// mmenu(163) -> пакет выхода всем игрокам + переход в экран конца гонки.
void MenuInGameConnect::SpriteClicked(int spriteId) {
    if (spriteId == kBtnStart) {
        SetActive();
        gTheGame->Preload();
        gViewerInstance->mTaskTrafficLight->StartSequence();
        gMouseX_320 = gGameApp.mWidth / 2;
        gMouseY_240 = gGameApp.mHeight / 2;
        PutMouseAt320x240();
        joySendFFBCommand(8);
    } else if (spriteId == kBtnMainMenu) { // в главное меню (в сети - выход всем)
        SetActive();
        InetMessage msg;
        uint8 data[3] = {4, 0, 0};
        msg.AddDataBlock(kNetMsgEndGame, data, 3);
        SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
        // Экран конца гонки; msg разрушается на выходе из scope
        gMenuEndGame->Open(MenuEndGame::kResultNetToMainMenu);
    }
}
