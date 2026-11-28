#pragma once
#include "ui/ScreenSprite.h"
#include "ui/sprite/SpriteContainerMenu.h"

class Font;

class Menu : public ScreenSprite, public SpriteContainerMenu {
public:
    // Общие id для SpriteClicked
    enum : int {
        // OK; его же SetActiveMenu шлёт уходящему меню
        kBtnOk     = 1,
        kBtnCancel = 2,
        // Непоглощённый Esc: ProcessInput возвращает kEventHandled | kKeyEscape
        kBtnEscape = 0x1B,
    };

    // ScreenSprite overrides
    void SetActive() override;

    // SpriteContainerMenu overrides

    Menu(ScreenElement* src, Rect rect, int flags, Font* font1, Font* font2);
    ~Menu() override;
};
