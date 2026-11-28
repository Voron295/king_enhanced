#include "MenuControlsInGame.h"

#include "MainMenu.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "ui/Font.h"
#include "ui/hud/HudLayout.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteText.h"

// 0x517D70
MenuControlsInGame::MenuControlsInGame(ScreenElement* a2)
    : Menu(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    mSpriteData[0] = gDefaultStateDataTmp;
    mSpriteData[1] = gDefaultStateDataTmp;
    mSpriteData[2] = gDefaultStateDataTmp;
    mSpriteData[3] = gDefaultStateDataTmp;

    SpriteContainer* menuContainer = new SpriteContainer("MENU", 0);

    SpriteText* okButton     = new SpriteText("OK", Sprite::kDrawFillTranslucent, kBtnOk);
    okButton->mSpriteData[0] = gDefaultStateDataTmp2;
    okButton->mSpriteData[1] = gDefaultStateDataTmp3;
    okButton->mSpriteData[2] = gDefaultStateDataTmp6;
    okButton->mSpriteData[3] = gDefaultStateDataTmp7;
    menuContainer->AddChild(okButton);

    SpriteContainer* columnsContainer = new SpriteContainer("MENU", 0);

    SpriteContainer* labelsColumn = new SpriteContainer("MENU", 0);
    labelsColumn->AddChild(Sprite::CreateControls("Accelerate            "));
    labelsColumn->AddChild(Sprite::CreateControls("Brake                 "));
    labelsColumn->AddChild(Sprite::CreateControls("Turn                  "));
    labelsColumn->AddChild(Sprite::CreateControls("Change Gear Up        "));
    labelsColumn->AddChild(Sprite::CreateControls("Change Gear Down      "));
    labelsColumn->AddChild(Sprite::CreateControls("Switch   Camera On/Off"));
    labelsColumn->AddChild(Sprite::CreateControls("Choose   Camera       "));
    labelsColumn->AddChild(Sprite::CreateControls("Rear Camera           "));
    labelsColumn->AddChild(Sprite::CreateControls("TV Director           "));
    labelsColumn->AddChild(Sprite::CreateControls("Recover and Continue  "));
    labelsColumn->AddChild(Sprite::CreateControls("Horn                  "));
    labelsColumn->AddChild(Sprite::CreateControls("Wipers                "));
    labelsColumn->AddChild(Sprite::CreateControls("Cockpit Toggle        "));
    labelsColumn->AddChild(Sprite::CreateControls("Left  View            "));
    labelsColumn->AddChild(Sprite::CreateControls("Right View            "));
    labelsColumn->AddChild(Sprite::CreateControls("Chase Camera Control  "));
    labelsColumn->ShiftX(-5);
    columnsContainer->AddChild(labelsColumn);

    SpriteContainer* keysColumn = new SpriteContainer("MENU", 0);
    keysColumn->AddChild(Sprite::CreateControls("<Up>                   - "));
    keysColumn->AddChild(Sprite::CreateControls("<Down>                 - "));
    keysColumn->AddChild(Sprite::CreateControls("<Left>,<Right>         - "));
    keysColumn->AddChild(Sprite::CreateControls("<A>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<Z>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<M>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<C>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<N>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<U>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<0>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<H>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<W>                    - "));
    keysColumn->AddChild(Sprite::CreateControls("<V>                    - "));
    keysColumn->AddChild(Sprite::CreateControls(" <                     - "));
    keysColumn->AddChild(Sprite::CreateControls(" >                     - "));
    keysColumn->AddChild(Sprite::CreateControls("<Home><End><Del><PgDn> - "));
    keysColumn->ShiftX(-5);
    columnsContainer->AddChild(keysColumn);

    columnsContainer->ShiftY(4);
    menuContainer->AddChild(columnsContainer);

    menuContainer->ShiftX(30);
    int32 newRight   = menuContainer->mRect.right + 150;
    int32 freeVSpace = menuContainer->mRect.top + GetSideHudSpace().mHeight - menuContainer->mRect.bottom;
    int32 oldBottom  = menuContainer->mRect.bottom;
    menuContainer->mRect.left += 150;
    menuContainer->mRect.top    = freeVSpace / 2 + menuContainer->mRect.top;
    menuContainer->mRect.right  = newRight;
    menuContainer->mRect.bottom = freeVSpace / 2 + oldBottom;
    mParent->AddChild(menuContainer);

    m_pControlMask = NamedResourceStorage::GetByName<Mask>("control.msk");
}

// 0x518340 - только контейнер, своей отрисовки нет.
int MenuControlsInGame::RenderMenu(GfxSurface* data) {
    return DrawContainer(data);
}

// 0x518320
void MenuControlsInGame::SpriteClicked(int spriteId) {
    if (spriteId == kBtnOk) {
        SetActive();
        gMenuMain->Preload();
    }
}
