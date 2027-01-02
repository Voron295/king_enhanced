#pragma once
#include "Menu.h"

class Texture;
class Mask;
class Font;
class Cluster;
class MenuControls;
class MenuGraphics;
class MenuControlsInGame;
class MenuExit;
class MenuRecord;
class MenuMultiplayer;
class MenuHost;
class MenuDriver;
class MenuStart;

class MainMenu : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnRecord       = 101,
        kBtnSinglePlayer = 102,
        kBtnControls     = 103,
        kBtnMultiplayer  = 104,
        kBtnChangeDriver = 105,
        kBtnDemo         = 106,
        kBtnGraphics     = 107,
        kBtnExit         = 108,
    };

protected:
    Texture* back_main_txr;

public:
    // Меню-сиблинги (MenuDriver и др.) пишут поле напрямую
    Menu* m_pCurrentActiveMenu {};

    MainMenu(ScreenElement* a2);
    ~MainMenu();

    // ScreenElement overrides
    void Update() override;
    void Render() override;
    int ProcessEvents(void* controllerData) override;

    // SpriteContainerMenu overrides
    void SpriteClicked(int spriteId) override;

    void SetActiveMenu(Menu* a2);
};

// 0x6CECA0 - активный экземпляр главного меню.
extern MainMenu* gMenuMain;

// 0x675AB0 - разрешение довести смену активного меню до конца. SetActiveMenu
// ставит 1 перед тем, как дать уходящему экрану обработать "OK" (SpriteClicked(kBtnOk)),
// и прерывает переключение, если тот сбросил флаг в 0 (MenuGraphics так уходит
// в сетевую игру вместо возврата в меню).
extern int gMenuSwitchAllowed;

// 0x6F2EF0/F4/F8 - активные маски тултипа HUD (их читает DrawTheHud). Пишут
// конструктор MainMenu (вариант меню + бэкапы) и StartGameFromMenu
// (внутриигровой вариант "m_15\\"/"m_16\\" по глубине экрана).
extern Mask* tip1_leftMsk;
extern Mask* tip1_middMsk;
extern Mask* tip1_rightMsk;

// 0x6CED14 - 2D-кластер меню. Переинициализируется при входе в игру
// (PrepareStartGame) и выходе из неё (RestoreGraphicsForMainMenu).
extern Cluster* gMenuCluster;

// 0x6CED18 - бэкап шрифта меню: PrepareStartGame сохраняет сюда gMatrix1Font
// перед запуском игры, RestoreGraphicsForMainMenu возвращает его обратно.
extern Font* gMenuFontBackup;

// 0x50BE00 - стандартный набор флагов отрисовки: без ускорителя старшие биты
// режима памяти не выставляются. Читают RestoreGraphicsForMainMenu и PrepareStartGame.
int GetStandardGraphicsFlags();
// Флаги кадра главного меню: 800x600 в индексах палитры, рисует видеокарта
int GetMenuGraphicsFlags();
// Палитра меню в устройство и в корневую поверхность: по ней же 8-битные картинки меню
// переводятся в ARGB при первом рисовании
void ApplyMenuPalette();

// 0x527E30 - колбэк наведения на спрайт меню (кладётся в gSetMenuActiveCb):
// курсор экрана игры по наличию спрайта + запомнить спрайт для тултипа.
// Прямые вызыватели шлют (0, 0).
int SetMenuActiveCallback(SpriteContainer* container, Sprite* sprite);

// 0x512BD0 - выход из игры в главное меню: снос менеджера света, освобождение
// игровых шрифтов, пересоздание графики 800x600x8бит и возврат меню-ресурсов
// (в т.ч. tip1-масок из бэкапов). Зовёт MenuPopup при откате видеорежима.
void RestoreGraphicsForMainMenu();

// 0x527D70 - проверить docfile последнего водителя, перечитать
// привязки и залить палитру меню.
void ValidateLastDriverProfile();
