#pragma once
#include "ui/menu/Menu.h"
// PlayerId - псевдоним (итератор списка записей игроков), форвард-объявить его нельзя.
#include "game/ai/PlayerId.h"

class GfxSurface;
class ScreenElement;

// 0x64E9E8 - внутриигровое меню "поиск по радио" (F5): сканирует ближайших игроков в
// радиусе 100 м, раскладывает лучшего по 5 категориям (полиция/мафия/оппонент/
// сосед/прочий), кнопки F5search (перебор найденного) / F5talk (открыть диалог
// связи). Создаёт InitInGameMenus.
class MenuInGameRadioSearch : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnSearch = 188,
        kBtnTalk   = 189,
    };

    // Категории найденных игроков, индексы mBestPlayer
    enum : uint32 {
        kCategoryPolice     = 0,
        kCategoryMafia      = 1,
        kCategoryCompetitor = 2,
        kCategoryForSale    = 3,
        kCategoryOther      = 4,
    };

private:
    uint32 mFoundMask {};        // битовая маска найденных категорий (Preload)
    uint32 mSelectedCategory {}; // выбранная kCategory* (курсор перебора)
    uint32 mCandidateCount {};   // число кандидатов в радиусе (Preload)
    PlayerId mBestPlayer[5];     // лучший игрок по категории (ctor = gPlayersPool.end())
    double mBestDist[5] {};      // дистанция до лучшего по категории (Preload = 100.0)

public:
    MenuInGameRadioSearch(ScreenElement* screen);     // 0x525A60

    void Preload() override;                          // 0x525F90
    int ProcessEvents(void* controllerData) override; // 0x526380
    int RenderMenu(GfxSurface* data) override;        // 0x525E80
    void SpriteClicked(int spriteId) override;        // 0x525D50
};

// 0x6CED10 - самоуказатель меню поиска радио (строит InitInGameMenus)
inline MenuInGameRadioSearch* gMenuInGameRadioSearch = nullptr;
