#pragma once
#include "ui/menu/Menu.h"

// 0x5123C0 - быстрая загрузка: вне мультиплеера, если в профиле водителя
// есть сохранёнка с локализованным именем 0x67, запросить её загрузку концом
// сессии.
void QuickLoadGame();

class GfxSurface;
class ScreenElement;
class Sprite;
class SpriteList;

// 0x64E598 - внутриигровое меню загрузки игры (список сохранёнок + кнопки
// nsave/delgame/load). Создаёт InitInGameMenus. Кнопка load пишет выбранное имя в
// gSaveGameToLoad и просит конец сессии (RequestSessionRestart) - загрузку делает
// обработчик конца сессии.
class MenuInGameLoad : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnLoad       = 110,
        kListSaves     = 116,
        kBtnBack       = 172,
        kBtnDeleteSave = 282,
    };

private:
    Sprite* mLoadButton;       // кнопка "load" (kBtnLoad)
    SpriteList* mSaveGameList; // список сохранёнок (kListSaves)

public:
    MenuInGameLoad(ScreenElement* screen, int flag = 0); // 0x51E2D0, flag не читается

    int RenderMenu(GfxSurface* data) override;           // 0x51EC80
    void SpriteClicked(int spriteId) override;           // 0x51E7D0

    // 0x51E730 - показать меню загрузки: перечитать список сохранёнок водителя
    // в mSaveGameList, включить/выключить кнопку load и открыться.
    void Open();
};

// 0x6CECC4 - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameLoad* gMenuInGameLoad = nullptr;
