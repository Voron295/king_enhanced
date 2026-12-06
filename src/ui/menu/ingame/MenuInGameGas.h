#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;
class Sprite;

// 0x64E730 - внутриигровое меню заправки (левый сайдбар на АЗС): ползунок целевого
// уровня бака, чекбокс "полный бак", кнопки "оплатить"/"отмена". Создаёт InitInGameMenus.
class MenuInGameGas : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnPay         = 275,
        kBtnFullTankOn  = 276,
        kBtnFullTankOff = 277, // чекбокс kBtnFullTankOn при снятии отметки
        kScrollFill     = 278,
    };

private:
    double mRefuelAmount {};  // остаток литров к наливу (убывает покадрово)
    double mFuelCurrent {};   // текущее топливо (л)
    double mTankCapacity {};  // ёмкость бака (верхний узел mFuelCurve)
    double mFuelPumped {};    // налито за текущую заправку
    int16 mFillPercent {};    // целевой уровень %; ползунок + чекбокс "полный" = 100
    Sprite* mGasFullCheckbox; // чекбокс "gasfull"

public:
    MenuInGameGas(ScreenElement* screen);             // 0x5201D0

    void Preload() override;                          // 0x520530
    int ProcessEvents(void* controllerData) override; // 0x520C10
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;        // 0x520690
    void SpriteClicked(int spriteId) override;        // 0x520C70
};

// 0x6CECCC - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameGas* gMenuInGameGas = nullptr;
