#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;

// 0x64E848 - внутриигровое меню ожидания подключения в сети (левый сайдбар):
// список ников игроков с состоянием загрузки, кнопки "старт"/"в главное меню".
// Создаёт InitInGameMenus.
class MenuInGameConnect : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnStart    = 162,
        kBtnMainMenu = 163,
    };

public:
    MenuInGameConnect(ScreenElement* screen);  // 0x522870

    int RenderMenu(GfxSurface* data) override; // 0x522A80
    void SpriteClicked(int spriteId) override; // 0x522B70
};

// 0x6CECD4 - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameConnect* gMenuInGameConnect = nullptr;
