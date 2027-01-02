#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;
class Sprite;

// 0x64E008 - внутриигровое меню настроек управления (3 слайдера: чувствительность/
// центровка-power/сила-FFB + чекбокс "автокоробка" agear; настройка mhor - зеркало
// горизонта). Создаёт InitInGameMenus. Деструктор сохраняет power/sens/autgb в
// config (OK-хендлер config не пишет). Active-значения при показе снимаются в backup.
// Не путать с MenuControlsInGame.
class MenuInGameCtrl : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kScrollSensitivity = 175,
        kScrollCentering   = 176,
        kScrollForce       = 177,
        kBtnAutoGearOn     = 178,
        kBtnAutoGearOff    = 179, // чекбокс kBtnAutoGearOn при снятии отметки
        kBtnApply          = 184,
    };

private:
    ScreenElement* mSavedScreen {}; // экран возврата в игру (OK)
    int16 mBakSens {};              // backup (заполняет Open)
    int16 mBakPower {};
    int16 mBakForce {};
    int16 mBakAutGb {};
    int16 mBakMhor {};
    Sprite* mCheckbox; // чекбокс "agear"
    int16 mSens;       // слайдер "sensl" id175; config sens
    int16 mPower;      // слайдер "centerl" id176; config power
    int16 mForce;      // слайдер "forcel" id177; FeedbackSettings::strength, %
    int16 mAutGb;      // чекбокс id178/179; config autgb; Car_V::SetAutoGearbox
    int16 mMhor;       // config mhor; Viewer.mFlags бит 0x100

public:
    // Читает вход в заезд (TheGame::InitHudAndSpawnTasks): ненулевое
    // значение поднимает бит 0x100 в Viewer::mFlags.
    int16 GetMhor() const { return mMhor; }
    int16 GetSens() const { return mSens; }
    int16 GetPower() const { return mPower; }
    int16 GetAutGb() const { return mAutGb; }

    MenuInGameCtrl(ScreenElement* screen);     // 0x5173F0
    ~MenuInGameCtrl() override;                // 0x517C00 (пишет config power/sens/autgb)

    int RenderMenu(GfxSurface* data) override; // 0x51EC80
    void SpriteClicked(int spriteId) override; // 0x517990

    // 0x517900 - показать меню: запомнить экран возврата, открыться (виртуальный
    // Preload), выставить галку agear по mAutGb и снять active-значения в backup.
    void Open(ScreenElement* returnTo);
};

// 0x6CEC94 - самоуказатель меню (строит InitInGameMenus)
inline MenuInGameCtrl* gMenuInGameCtrl = nullptr;
