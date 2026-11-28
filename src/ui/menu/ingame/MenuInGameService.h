#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;
class SpriteContainer;

// 0x64E7C0 - внутриигровое меню СТО (левый сайдбар на станции обслуживания).
// Две группы чекбоксов:
//  A - апгрейды 19 систем машины (id 217..253 + 20-й чекбокс 255 "выбрать всё").
//      Что предлагает станция - ServiceInfo::mCoeffs, что уже стоит у игрока -
//      VehicleOrders::mCoeffs (PVEH), цены - таблица RESTABLE.SCH через
//      GetRepairPrice. Система 9 имеет два взаимоисключающих варианта (чекбоксы
//      235/237), поэтому чекбоксов 19+1, а систем 19.
//  B - расходники: 7 категорий износа машины (id 257..269, цена = износ * 5000)
//      плюс 8-й чекбокс 271 "полное ТО" (он же "выбрать всё" для группы B).
// Создаёт InitInGameMenus.
class MenuInGameService : public Menu {
public:
    // Цен - 19, а чекбоксов группы A двадцать: последний (id 255) = "выбрать всё".
    static constexpr int kUpgradeCount = 19;
    // Цен - 7, чекбоксов группы B восемь: последний (id 271) = "полное ТО".
    static constexpr int kSupplyCount = 7;

private:
    SpriteContainer* mUpgradeContainer; // группа A (id 217..255)
    SpriteContainer* mSupplyContainer;  // группа B (id 257..271)
    int mSelectedCost {};               // бегущий итог отмеченного (обе группы)
    // Цена апгрейда i (-1 = станция его не предлагает). Элемент [kUpgradeCount] -
    // не цена, а сумма ещё не отмеченного по группе A (последняя строка табло).
    int mUpgradeCost[kUpgradeCount + 1] {};
    // Цена расходника j (-1 = износа нет). Элемент [kSupplyCount] - сумма ещё не
    // отмеченного по группе B.
    int mSupplyCost[kSupplyCount + 1] {};

public:
    MenuInGameService(ScreenElement* screen);         // 0x520DC0

    void Preload() override;                          // 0x5213C0
    int ProcessEvents(void* controllerData) override; // 0x521FF0
    int RenderMenu(GfxSurface* data) override;        // 0x521D90
    void SpriteClicked(int spriteId) override;        // 0x522050
};

// 0x6CECD0 - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameService* gMenuInGameService = nullptr;
