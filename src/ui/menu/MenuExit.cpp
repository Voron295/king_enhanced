#include "MenuExit.h"

#include "MainMenu.h"
#include "core/GameApp.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "ui/Font.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"

// 0x518350
MenuExit::MenuExit(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(new MenuMouse("cursor.msk"));

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("e\\backExit.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* pageContainer = new SpriteContainer("MENU", 0);

    SpriteContainer* dialogBox    = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("e\\backExitDoit.txr");
    dialogBox->mSpriteData[0]     = gDefaultStateDataTmp;
    dialogBox->mSpriteData[1]     = gDefaultStateDataTmp;
    dialogBox->mSpriteData[2]     = gDefaultStateDataTmp;
    dialogBox->mSpriteData[3]     = gDefaultStateDataTmp;

    dialogBox->AddChild(Sprite::CreateButtonAtPos("e\\ok", kBtnConfirmExit, 290, 304));
    dialogBox->AddChild(Sprite::CreateButtonAtPos("e\\canc", kBtnCancelExit, 381, 304));

    dialogBox->mRect.right += 155 - dialogBox->mRect.left;
    dialogBox->mRect.left = 155;
    dialogBox->mRect.bottom += 229 - dialogBox->mRect.top;
    dialogBox->mRect.top = 229;
    dialogBox->RecalculatePos();

    pageContainer->AddChild(dialogBox);
    mParent->AddChild(pageContainer);
}

// 0x518340 - только контейнер, своей отрисовки нет.
int MenuExit::RenderMenu(GfxSurface* data) {
    return DrawContainer(data);
}

// 0x5185D0
void MenuExit::SpriteClicked(int spriteId) {
    if (spriteId == kBtnConfirmExit) {       // подтверждён выход из игры
        gGameApp.mExitRequested = 1;
    } else if (spriteId == kBtnCancelExit) { // закрыть диалог, вернуться в главное меню
        SetActive();
        gMenuMain->m_pCurrentActiveMenu = nullptr;
        gMenuMain->Preload();
    }
}
