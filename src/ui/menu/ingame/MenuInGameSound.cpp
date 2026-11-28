#include "ui/menu/ingame/MenuInGameSound.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "io/Joystick.h"
#include "ui/Font.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteScroll.h"

#include <new>

// 0x516C10 - слайдер "voll": master-громкость + громкость MIDI (без старт/стоп).
int MenuInGameSound::OnVolumeChanged(Sprite*) {
    MenuInGameSound* self = gMenuInGameSound;
    SetMasterVolumeScaled(static_cast<float>(static_cast<double>(self->mSfxVol) * 0.01));
    SetMidiVolume(static_cast<double>(self->mSfxVol * self->mMidiVol) * 0.0001);
    return 0;
}

// 0x516C70 - слайдер "musl": громкость MIDI + старт/стоп по порогу 5.
int MenuInGameSound::OnMidiVolumeChanged(Sprite*) {
    MenuInGameSound* self = gMenuInGameSound;
    SetMidiVolume(static_cast<double>(self->mSfxVol * self->mMidiVol) * 0.0001);
    if (self->mMidiVol > 5) {
        if (!self->mMidiPlaying) {
            MidiResume();
            self->mMidiPlaying = 1;
        }
    }
    if (self->mMidiVol < 5 && self->mMidiPlaying) {
        MidiPlayerDestroy();
        self->mMidiPlaying = 0;
    }
    return 0;
}

// 0x516D60. Подложка BackEscSnd + кнопки ok/canc + 4 слайдера громкости;
// active-значения читаются из config при создании.
MenuInGameSound::MenuInGameSound(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // внешний контейнер-подложка "MENU"(4) с текстурой BackEscSnd во всех состояниях
    SpriteContainer* backdrop     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscSnd.txr" : "m_16\\BackEscSnd.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    // контейнер кнопок "MENU"(0): ok / canc
    SpriteContainer* buttons = new SpriteContainer("MENU", 0);

    Sprite* okBtn = CreateInGameMenuBtn("ok", kBtnApply);
    buttons->AddChild(okBtn);
    okBtn->mRect.right += 21 - okBtn->mRect.left;
    okBtn->mRect.bottom = 762 - okBtn->mRect.top + okBtn->mRect.bottom;
    okBtn->mRect.left   = 21;
    okBtn->mRect.top    = 762;

    Sprite* cancelBtn = CreateInGameMenuBtn("canc", kBtnCancel);
    buttons->AddChild(cancelBtn);
    cancelBtn->mRect.right += 77 - cancelBtn->mRect.left;
    cancelBtn->mRect.bottom = 762 - cancelBtn->mRect.top + cancelBtn->mRect.bottom;
    cancelBtn->mRect.left   = 77;
    cancelBtn->mRect.top    = 762;

    backdrop->AddChild(buttons);

    // контейнер слайдеров "MENU"(0): skid / eng / mus / vol
    SpriteContainer* sliders = new SpriteContainer("MENU", 0);

    SpriteScroll* skidScroll = CreateSpriteScrollH_("skidl", "skidr", &mSkiVol, nullptr, 140);
    sliders->AddChild(skidScroll);
    skidScroll->SetSpriteId(kScrollSkid);

    SpriteScroll* engScroll = CreateSpriteScrollH_("engl", "engr", &mEngVol, nullptr, 140);
    sliders->AddChild(engScroll);
    engScroll->SetSpriteId(kScrollEngine);

    SpriteScroll* musScroll = CreateSpriteScrollH_("musl", "musr", &mMidiVol, OnMidiVolumeChanged, 140);
    sliders->AddChild(musScroll);
    musScroll->SetSpriteId(kScrollMusic);

    SpriteScroll* volScroll = CreateSpriteScrollH_("voll", "volr", &mSfxVol, OnVolumeChanged, 140);
    sliders->AddChild(volScroll);
    int shiftX = volScroll->mRect.top - volScroll->mRect.bottom + 70;
    volScroll->SetSpriteId(kScrollVolume);
    sliders->ShiftX(shiftX);

    // разместить контейнер слайдеров
    int32 sTop    = sliders->mRect.top;
    int32 sBottom = sliders->mRect.bottom;
    sliders->mRect.right += 22 - sliders->mRect.left;
    sliders->mRect.left   = 22;
    sliders->mRect.top    = 489;
    sliders->mRect.bottom = 489 - sTop + sBottom;
    backdrop->AddChild(sliders);

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y
    backdrop->mRect.right += gBackF2PosX - backdrop->mRect.left;
    backdrop->mRect.bottom += gBackF2PosY - backdrop->mRect.top;
    backdrop->mRect.left = gBackF2PosX;
    backdrop->mRect.top  = gBackF2PosY;

    mParent->AddChild(backdrop);

    // Active-значения из EFFECTS-секции конфига
    const char* cfg = gGameApp.mConfigFileName;
    int value;
    GetPrivateProfileInt2("EFFECTS", "sfxvol", 50, &value, cfg);
    mSfxVol = static_cast<int16>(value);
    GetPrivateProfileInt2("EFFECTS", "midivol", 50, &value, cfg);
    mMidiVol = static_cast<int16>(value);
    GetPrivateProfileInt2("EFFECTS", "engvol", 50, &value, cfg);
    mEngVol = static_cast<int16>(value);
    GetPrivateProfileInt2("EFFECTS", "skivol", 50, &value, cfg);
    mSkiVol = static_cast<int16>(value);
}

// 0x51EC80 - фон-скриншот паузы + отрисовка контейнера.
int MenuInGameSound::RenderMenu(GfxSurface* data) {
    return InGameMenuRenderBackdrop(this, data);
}

// 0x5171D0
void MenuInGameSound::SpriteClicked(int spriteId) {
    const char* cfg = gGameApp.mConfigFileName;

    if (spriteId == kBtnCancel || spriteId == kBtnEscape) { // откатить к backup и вернуться в меню паузы
        mSfxVol  = mBakSfx;
        mMidiVol = mBakMidi;
        mEngVol  = mBakEng;
        mSkiVol  = mBakSki;
        SetActive();
        gInGameLeftMenu->ScreenElement::Preload();
        SetMasterVolumeScaled(static_cast<float>(static_cast<double>(mSfxVol) * 0.01));
        SetMidiVolume(static_cast<double>(mSfxVol * mMidiVol) * 0.0001);
        if (mMidiVol > 5) {
            if (!mMidiPlaying) {
                MidiResume();
                mMidiPlaying = 1;
            }
        }
        if (mMidiVol < 5 && mMidiPlaying) {
            MidiPlayerDestroy();
            mMidiPlaying = 0;
        }
    } else if (spriteId == kBtnApply) { // применить, сохранить config, вернуться в игру
        SetActive();
        SetMasterVolumeScaled(static_cast<float>(static_cast<double>(mSfxVol) * 0.01));
        SetMidiVolume(static_cast<double>(mSfxVol * mMidiVol) * 0.0001);
        if (gPauseScreenshot) {
            delete gPauseScreenshot;
        }
        gPauseScreenshot = nullptr;
        gTheGame->bFlags |= ScreenElement::kScreenShown;
        ResetPagerFlag();
        gTheGame->Preload();
        gGameApp.SetInputScreen(mSavedScreen);
        PutMouseAt320x240();
        joySendFFBCommand(8);
        WritePrivateProfileInt("EFFECTS", "sfxvol", mSfxVol, cfg);
        WritePrivateProfileInt("EFFECTS", "midivol", mMidiVol, cfg);
        WritePrivateProfileInt("EFFECTS", "engvol", mEngVol, cfg);
        WritePrivateProfileInt("EFFECTS", "skivol", mSkiVol, cfg);
    }
}

// 0x516D00. Показать меню: снять active-значения в backup, запомнить экран
// возврата и открыться виртуальным Preload. Порог MIDI - строго > 5 (тот же у
// слайдера OnMidiVolumeChanged и у отката в SpriteClicked). mBakReserved не пишется.
void MenuInGameSound::Open(ScreenElement* returnTo) {
    mBakMidi     = mMidiVol;
    mMidiPlaying = static_cast<int16>(mMidiVol > 5 ? 1 : 0);
    mSavedScreen = returnTo;
    mBakSfx      = mSfxVol;
    mBakEng      = mEngVol;
    mBakSki      = mSkiVol;
    Preload();
}
