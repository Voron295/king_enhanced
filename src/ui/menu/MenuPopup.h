#pragma once
#include "Menu.h"

// 0x64E8D0 - диалог подтверждения видеорежима. Поднимается StartGameFromMenu, когда
// игра стартует в "широком" режиме (mVideoIni & 0xF0 == 0x40) при ini "EFFECTS/slarge":
// показывает поверх картинки загрузки три строки локализации (123 "режим
// установлен", 124, 125 "восстановление через %d секунд") и две кнопки
// "5yes" (160 - оставить) / "5no" (161 - вернуть прежний режим). Через 15 секунд
// без ответа меню само жмёт 161.
class MenuPopup : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnYes = 160,
        kBtnNo  = 161,
    };

public:
    // Момент показа (GameTimeMs, мс): ставит Preload; от него идут обратный отсчёт
    // и авто-отмена по 15-секундному таймауту
    double mShowTime {};
    // Ширина маски рамки ("m15\\MenuPopupA5.msk" / "m16\\...") как double:
    // RenderMenu центрует по ней строки - (mFrameWidth - textLen) * 0.5 + 550.0
    double mFrameWidth;

public:
    // 0x522C80
    MenuPopup(ScreenElement* screen);

    // 0x5230E0
    void Preload() override;
    // Часть 0x522EF0 - авто-нажатие 161 после 15000 мс
    void UpdateMenu() override;
    // 0x522EF0 - картинка loadpix, база SpriteContainerMenu::Draw, три строки (Y 560/575/590)
    int RenderMenu(GfxSurface* data) override;
    // 0x523100
    void SpriteClicked(int spriteId) override;
};

// 0x6CECD8 - текущий диалог; StartGameFromMenu пересоздаёт его на каждом запуске
extern MenuPopup* gMenuPopup;
