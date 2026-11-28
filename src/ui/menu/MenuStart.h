#pragma once
#include "MainMenuElement.h"
#include "ui/menu/SaveThumbnailCache.h"

class SpriteList;

class MenuStart : public MainMenuElement {
public:
    // id спрайтов меню
    enum : int {
        kBtnNewGame    = 109,
        kBtnLoadGame   = 110,
        kBtnArcade     = 111,
        kBtnSimulation = 112,
        kScrollTraffic = 113,
        kScrollDaySize = 114,
        kScrollWeather = 115,
        kListSaves     = 116,
        kBtnCar        = 273,
        kBtnTruck      = 274,
    };

protected:
    // Бэкап активных значений (traffic/day/weather), снимается в Preload при
    // входе в меню и восстанавливается по кнопке Cancel (spriteId 2).
    int16 mSavedTrafficSize {};
    int16 mSavedDaySize {};
    int16 mSavedWeather {};
    Sprite* m_pLoadGameBtn;
    SpriteContainer* m_pNewGameSpriteContainer;
    SpriteList* m_pLoadGameSpriteList;
    int16 m_wTrafficSize;
    int16 m_wDaySize;
    int16 m_wWeather;
    SaveThumbnailCache mThumbnail;

public:
    MenuStart(ScreenElement* a2);

    // Пишется из MenuGraphics::ApplyDefaultVideoMode при пересчёте дефолтов графики
    void SetTrafficSize(int16 v) { m_wTrafficSize = v; }

    // Ползунки настроек одиночного заезда, знаковые int16
    int16 GetTrafficSize() const { return m_wTrafficSize; }
    int16 GetDaySize() const { return m_wDaySize; }
    int16 GetWeather() const { return m_wWeather; }

    void Preload() override;

    // sprite overrides
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;
};

// 0x6CECBC - глобальный инстанс (создаёт MainMenu)
extern MenuStart* gMenuStart;
