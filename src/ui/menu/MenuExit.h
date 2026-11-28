#pragma once
#include "MainMenuElement.h"

class MenuExit : public MainMenuElement {
public:
    // id спрайтов меню
    enum : int {
        kBtnConfirmExit = 153,
        kBtnCancelExit  = 154,
    };

public:
    MenuExit(ScreenElement* a2);

    // sprite overrides
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;
};
