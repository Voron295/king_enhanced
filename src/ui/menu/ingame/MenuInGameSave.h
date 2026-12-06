#pragma once
#include "ui/menu/Menu.h"

// 0x51DA10 - быстрое сохранение под локализованным именем 0x67 (вне
// мультиплеера), миниатюра - с текущего кадра.
void QuickSaveGame();

class GfxSurface;
class ScreenElement;
class SpriteList;
class SpriteTextBox;

// 0x64E510 - внутриигровое меню сохранения игры (список сохранёнок + поле ввода
// имени + кнопки nsave/delgame/save). Создаёт InitInGameMenus. Открывается из
// диалога выхода ("сохранить и выйти") через PreloadSaveGames(mode) - mode задаёт,
// куда уйти после сохранения.
class MenuInGameSave : public Menu {
public:
    // Куда уйти после сохранения: mMode и цель выхода MenuInGameExit::mMode
    enum : int {
        kAfterSaveResume   = 0,
        kAfterSaveMainMenu = 1,
        kAfterSaveQuit     = 2,
    };

    // id спрайтов меню
    enum : int {
        kListSaves     = 117,
        kBtnBack       = 172,
        kBtnSave       = 173,
        kBoxSaveName   = 174,
        kBtnDeleteSave = 282,
    };

private:
    char mSaveGameName[32] {};       // имя сохранёнки (поле ввода/выбор строки)
    SpriteList* mSaveGameList;       // список сохранёнок (kListSaves)
    SpriteTextBox* mSaveGameNameBox; // поле ввода имени (kBoxSaveName, mSaveGameName)
    int mMode {};                    // kAfterSave*; пишет PreloadSaveGames

public:
    MenuInGameSave(ScreenElement* screen, int flag = 0); // 0x51DA40, flag не читается

    int RenderMenu(GfxSurface* data) override;           // 0x51EC80
    void SpriteClicked(int spriteId) override;           // 0x51E0D0

    // 0x51E000. Заполнить список сохранёнок водителя, запомнить режим возврата,
    // показать меню (базовый ScreenElement::Preload). Зовёт MenuInGameExit при
    // выборе "сохранить и выйти".
    void PreloadSaveGames(int mode);
};

// 0x6CECC0 - самоуказатель меню сохранения (строит InitInGameMenus; читает MenuInGameExit)
extern MenuInGameSave* gMenuInGameSave;
