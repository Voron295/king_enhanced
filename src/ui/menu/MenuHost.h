#pragma once
#include "MainMenuElement.h"

class MenuHost : public MainMenuElement {
public:
    // Вид сетевого заезда, mRaceType
    enum : int {
        kRaceCircuit = 0,
        kRaceTrial   = 1,
        kRaceTBall   = 2,
    };

    // id спрайтов меню
    enum : int {
        kBtnArcade     = 111,
        kBtnSimulation = 112,
        kScrollTraffic = 113,
        kScrollDaySize = 114,
        kScrollWeather = 115,
        kBtnNext       = 124,
        kBtnCircuit    = 150,
        kBtnTrial      = 151,
        kBtnTBall      = 152,
    };

protected:
    SpriteContainer* m_pGameModeSpriteContainer;
    int16 m_wTrafficSizeCur {};
    int16 m_wDaySizeCur {};
    int16 m_wWeatherCur {};
    // Тип сетевой гонки: 0 круг ("circ"), 1 трайл ("trial"), 2 "tball"
    int mRaceType {kRaceCircuit}; // kRace*
    int16 m_wTrafficSize;
    int16 m_wDaySize;
    int16 m_wWeather;

public:
    MenuHost(ScreenElement* a2);

    // Пишется из MenuGraphics::ApplyDefaultVideoMode при пересчёте дефолтов графики
    void SetTrafficSize(int16 v) { m_wTrafficSize = v; }
    // Клиент сетевой игры принимает настройки заезда от хоста
    void SetRaceType(int v) { mRaceType = v; }
    void SetDaySize(int16 v) { m_wDaySize = v; }
    void SetWeather(int16 v) { m_wWeather = v; }

    // == 2 ("tball") - сетевой матч в Car_V::Run. Загрузчик уровня (TheGame::PreLoadGame)
    // берёт шире: "tball и всё, что больше".
    int GetRaceType() const { return mRaceType; }

    // Ползунки настроек сетевого заезда, знаковые int16
    int16 GetTrafficSize() const { return m_wTrafficSize; }
    int16 GetDaySize() const { return m_wDaySize; }
    int16 GetWeather() const { return m_wWeather; }

    void Preload() override;

    // sprite overrides
    void SpriteClicked(int spriteId) override;
};

// 0x6CECB8 - глобальный инстанс (создаёт MainMenu)
extern MenuHost* gMenuHost;
