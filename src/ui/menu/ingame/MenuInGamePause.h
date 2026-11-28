#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class TheGame;

// 0x64DDC0 - меню паузы ("левое меню" в игре): 8 кнопок exitsys/main/sound/control/
// 911/restart/loadg/savg. Строит его TheGame::CreateInGameMenu, а не
// InitInGameMenus. SpriteClicked пересылает кнопки в TheGame::PauseMenuCommand.
class MenuInGamePause : public Menu {
public:
    // id спрайтов меню; обрабатывает TheGame::PauseMenuCommand
    enum : int {
        kBtnLoad     = 110,
        kBtnMainMenu = 163,
        kBtnSound    = 164,
        kBtnControls = 165,
        kBtnTowTruck = 166,
        kBtnSave     = 167,
        kBtnRestart  = 168,
        kBtnQuit     = 169,
    };

private:
    TheGame* mTheGame; // владелец (для Preload/SpriteClicked)

public:
    // 0x5110D0 - строит подложку BackEscMain + внутренний контейнер с 8 кнопками;
    // restart/loadg/savg серые в мультиплеере. Пишет game->mMenuFont и
    // game->mMenuPauseSpriteContainer.
    explicit MenuInGamePause(TheGame* game);

    void Preload() override;                   // 0x511620
    int RenderMenu(GfxSurface* data) override; // 0x511700
    void SpriteClicked(int spriteId) override; // 0x5116E0
};

// 0x50C180 - закрыть паузу: при живом замороженном скриншоте удалить
// его, вернуть игре флаги отрисовки и сбросить пейджер.
void CloseInGamePause();

// 0x50C070 - заморозить кадр под меню, если скриншота паузы ещё нет.
void TakePauseScreenshot();
