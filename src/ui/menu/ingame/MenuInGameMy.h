#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;
class Sprite;
class SpriteContainer;
class SpriteList;
class Texture;
class Mask;

// 0x64EA70 - внутриигровое меню "моё"/инфо игрока (левый сайдбар): список
// игроков-соседей и иконки (фото/мафия/полиция/апгрейды/сервис) для панели
// статуса. Создаёт InitInGameMenus.
class MenuInGameMy : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnChangeVehicle = 185,
        kBtnFire          = 186,
        kListPlayers      = 187,
    };

private:
    Sprite* mBtnChan;           // кнопка "chan" (смена машины, kBtnChangeVehicle)
    Texture* mEscPhoto[51] {};  // escphoto01..51
    Texture* mEscMafia[8] {};   // escmafia01..08
    Texture* mEscPolice[15] {}; // escpolice01..15
    Texture* mEscPhoto52;
    Texture* mEscPhoto53;
    Texture* mEscPhoto54;
    // Массивы идут накрест: A - грузовые, B - легковые.
    Mask* mUpgradeMaskA[42] {}; // up_<vehParamsNames[i]>_<j>.msk, 21x2 (грузовые)
    Mask* mUpgradeMaskB[42] {}; // up_<upgradeNamesB[i]>_<j>.msk, 21x2 (легковые)
    Texture* mUpgradeT;         // upgradet.txr
    Texture* mUpgradeC;         // upgradec.txr
    Texture* mServTruck;        // servtruck.txr
    Texture* mServCar;          // servcar.txr
    SpriteList* mPlayerList;    // список игроков (сайдбар)
    int mSavedActiveRow {};     // сохранённая активная строка (Preload читает, UpdateMenu пишет)

public:
    // Для DrawVehicleStatusHud. Накрест: A - грузовые, B - легковые; то же у подложек
    // (легковая ветка берёт mUpgradeC/mServCar, грузовая - mUpgradeT/mServTruck).
    // table: 0 - грузовые (mUpgradeMaskA), 1 - легковые (mUpgradeMaskB).
    Mask* GetUpgradeMask(int32 table, int32 i) const {
        return table ? mUpgradeMaskB[i] : mUpgradeMaskA[i];
    }
    // Подложка панели F3 внутриигрового HUD (кладётся поверх ламп состояния).
    // Имя поля - от загрузчика ресурсов, а не от роли.
    Texture* GetF3Background() const { return mEscPhoto53; }
    Texture* GetUpgradeBackTruck() const { return mUpgradeT; }
    Texture* GetUpgradeBackCar() const { return mUpgradeC; }
    Texture* GetServiceBackTruck() const { return mServTruck; }
    Texture* GetServiceBackCar() const { return mServCar; }
    SpriteList* GetPlayerList() const { return mPlayerList; }

    MenuInGameMy(ScreenElement* screen); // 0x526400

    // Иконки собеседника/игрока для чужих экранов (читает RenderMenu радио).
    // Индекс из GetPlayerPhotoId однобазовый. Индексы <= 0 читают соседние поля:
    // -1 ("фото нет") отдаёт в блит mBtnChan или чужой элемент.
    Texture* GetEscPhotoByPhotoId(int photoId) { return mEscPhoto[photoId - 1]; }
    Texture* GetEscMafiaByPhotoId(int photoId) { return mEscMafia[photoId - 1]; }
    Texture* GetEscPoliceByPhotoId(int photoId) { return mEscPolice[photoId - 1]; }
    Texture* GetEscPhoto52() const { return mEscPhoto52; }

    void Preload() override;                          // 0x526B50
    int ProcessEvents(void* controllerData) override; // 0x527760
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;        // 0x526C20
    void SpriteClicked(int spriteId) override;        // 0x5271D0
};

// Самоуказатель меню "моё" (строит InitInGameMenus); его читает и RenderMenu меню
// радио - берёт оттуда фото/бейджи.
extern MenuInGameMy* gMenuInGameMy;
