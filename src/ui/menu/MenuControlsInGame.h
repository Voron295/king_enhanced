#pragma once
#include "Menu.h"

class Mask;

class MenuControlsInGame : public Menu {
protected:
    Mask* m_pControlMask;

public:
    MenuControlsInGame(ScreenElement* a2);

    // sprite overrides
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;
};
