#pragma once
#include "Menu.h"

class GfxSurface;
class ScreenElement;
class Sprite;
class SpriteContainer;
class Texture;

// Внутриигровое меню "конец гонки" (SP + MP), центрируется на экране. Два внутренних
// контейнера кнопок: "проигрыш" (в главное меню / рестарт) и "победа" (в главное меню /
// продолжить / рестарт); фаза mResultState выбирает отрисовку и блокировку ввода.
// 0x64E6A8 - создаёт InitInGameMenus.
class MenuEndGame : public Menu {
public:
    // Фаза экрана: аргумент Open и mResultState
    enum : int {
        kResultLost          = 0,
        kResultLostOnTime    = 1,
        kResultWon           = 2,
        kResultNetRestart    = 3,
        kResultNetToMainMenu = 4,
        kResultBankrupt      = 5,
        // Хост выходит из игры; клиентам при этом уходит kResultNetToMainMenu
        kResultNetQuit = 6,
    };

    // Первый байт пакета kNetMsgEndGame - фаза для Open у получателя, кроме
    // kNetCmdExitToMenu: хост покинул экран результата, клиент выходит в главное
    // меню. Совпадение значения с kResultNetQuit случайно, по сети эта фаза не идёт.
    enum : int {
        kNetCmdExitToMenu = 6,
    };

    // id спрайтов меню
    enum : int {
        kBtnMainMenu = 163,
        kBtnRestart  = 168,
        kBtnContinue = 172,
    };

private:
    Texture* mBgLoose2; // опорный фон (размер для центровки + подложка)
    Texture* mBgLoose1;
    Texture* mBgWin;
    Texture* mBgWin1;
    Texture* mBgLoose3;
    Texture* mBgWin2;
    Texture* mBgLoose4;
    Texture* mBgLoose5;
    Texture* mResultBg {};            // фон текущего результата (Open держит его поверхность)
    int mResultState {};              // kResult* (ставит внешний код)
    double mStartTime {};             // опорное время (таймауты авто-выхода)
    Sprite* mMainMenuBtnLoose;        // "o_main"
    Sprite* mRestBtnLoose;            // "o_rest"
    Sprite* mMainMenuBtnWin;          // "ow_main"
    Sprite* mContinueBtnWin;          // "ow_cont"
    Sprite* mRestBtnWin;              // "ow_rest"
    SpriteContainer* mLooseContainer; // контейнер "проигрыш"
    SpriteContainer* mWinContainer;   // контейнер "победа"

public:
    MenuEndGame(ScreenElement* screen); // 0x51EE30

    // 0x51F310 - показать экран результата в фазе phase (kResult*)
    void Open(int phase);

    int ProcessEvents(void* controllerData) override; // 0x51FCC0
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;        // 0x51F6F0
    void SpriteClicked(int spriteId) override;        // 0x51FD00
};

// 0x6CECC8 - самоуказатель меню (строит InitInGameMenus)
inline MenuEndGame* gMenuEndGame = nullptr;
