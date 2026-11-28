#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;

// 0x64E620 - внутриигровой диалог подтверждения выхода (кнопки excanc / exnsave /
// exsave = отмена / выйти без сохранения / сохранить-и-выйти). Показывается
// поверх скриншота паузы; mMode задаёт цель (MenuInGameSave::kAfterSave*).
// Создаёт InitInGameMenus.
class MenuInGameExit : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnSaveAndExit = 170,
        kBtnExitNoSave  = 171,
        kBtnBack        = 172,
    };

private:
    // Цель выхода MenuInGameSave::kAfterSave*: в главное меню
    // (ResetGameInterfacesAndVars) или из игры; передаётся и в
    // MenuInGameSave::PreloadSaveGames. Пишет меню паузы.
    int mMode {};

public:
    MenuInGameExit(ScreenElement* screen);     // 0x51E8F0

    int RenderMenu(GfxSurface* data) override; // 0x51EC80
    void SpriteClicked(int spriteId) override; // 0x51ECC0

    // 0x51EC60 - показать диалог с целью выхода mode (MenuInGameSave::kAfterSave*):
    // запомнить режим и открыться через виртуальный Preload. Зовёт роутер команд
    // паузы TheGame::PauseMenuCommand.
    void Open(int mode) {
        mMode = mode;
        Preload();
    }
};

// 0x6CED0C - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameExit* gMenuInGameExit = nullptr;
