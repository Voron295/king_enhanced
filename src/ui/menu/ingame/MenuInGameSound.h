#pragma once
#include "ui/menu/Menu.h"

class GfxSurface;
class ScreenElement;
class Sprite;

// 0x64DF80 - внутриигровое меню настроек звука (4 слайдера громкости: эффекты/
// музыка/двигатель/пробуксовка). Создаёт InitInGameMenus. Слайдеры хранят
// active-значения; при показе меню (Open, зовёт меню паузы) active копируется в
// backup, canc восстанавливает.
class MenuInGameSound : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kScrollVolume = 180,
        kScrollMusic  = 181,
        kScrollEngine = 182,
        kScrollSkid   = 183,
        kBtnApply     = 184,
    };

private:
    ScreenElement* mSavedScreen {}; // экран возврата в игру (OK)
    int16 mBakSfx {};               // backup (заполняет Open)
    int16 mBakMidi {};
    int16 mBakReserved {};          // пара к mReserved50, не используется
    int16 mBakEng {};
    int16 mBakSki {};
    int16 mSfxVol;  // слайдер "voll", cb OnVolumeChanged; sfxvol
    int16 mMidiVol; // слайдер "musl", cb OnMidiVolumeChanged; midivol
    // Множитель громкости игровых звуков-эффектов в процентах. Слайдера и записи в
    // config у него нет, но PlaySoundWithMenuVolume масштабирует громкость на
    // value*0.01, то есть по умолчанию режет её вдвое. Поле знаковое.
    int16 mReserved50 {50};
    int16 mEngVol;         // слайдер "engl"; engvol
    int16 mSkiVol;         // слайдер "skidl"; skivol
    int16 mMidiPlaying {}; // флаг; ставит Open

    // Колбэки протаскивания слайдеров (читают gMenuInGameSound), аргумент не читается.
    static int OnVolumeChanged(Sprite*);     // 0x516C10 ("voll")
    static int OnMidiVolumeChanged(Sprite*); // 0x516C70 ("musl")

public:
    MenuInGameSound(ScreenElement* screen);    // 0x516D60

    int RenderMenu(GfxSurface* data) override; // 0x51EC80
    void SpriteClicked(int spriteId) override; // 0x5171D0

    // 0x516D00 - показать меню: снять active-значения в backup, запомнить экран
    // возврата и открыться через виртуальный Preload.
    void Open(ScreenElement* returnTo);

    // Active-громкость эффектов - читает SetupSideBarOffsets
    // при старте игры, чтобы выставить master-громкость.
    int16 GetSfxVol() const { return mSfxVol; }
    int16 GetMidiVol() const { return mMidiVol; }
    // Читает PlaySoundWithMenuVolume
    int16 GetEffectVolumePercent() const { return mReserved50; }
    int16 GetEngineVolumePercent() const { return mEngVol; }
    int16 GetSkidVolumePercent() const { return mSkiVol; }
};

// 0x6CEC98 - меню звука (пишет InitInGameMenus).
inline MenuInGameSound* gMenuInGameSound = nullptr;
