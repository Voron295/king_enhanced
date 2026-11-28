#pragma once
#include "MainMenuElement.h"

class MenuGraphics : public MainMenuElement {
public:
    // Поля mVideoIni (ini "EFFECTS/video"): глубина kDepth*, ступень разрешения кадра
    enum : int {
        kVideoDepthMask = 0xF,
        kVideoResMask   = 0xF0,
        kVideoResStep   = 0x10,
        kVideoResSmall  = 0x10, // 640x480
        kVideoResMedium = 0x20, // 800x600
        kVideoResLarge  = 0x30, // 1024x768
        kVideoResHuge   = 0x40, // 1600x1200
        // Переключать экран в разрешение кадра
        kVideoChangeMode = 0x100,
    };

protected:
    // Доступность видеорежимов текущего адаптера (1 = поддерживается, 0 = нет);
    // заполняет TestGraphicsAccelerator. В скобках - ini-ключи секции DRV%d.
    int mSmallResAvailable {}; // "vpas"  - 640x480
    int mMedResAvailable {};   // "vpam"  - 800x600
    int mLargeResAvailable {}; // "vpal"  - 1024x768
    int mHugeResAvailable {};  // "vpasl" - 1600x1200

    int mVideoIni;             // упакованный видеорежим kVideo*
    int mCurrentDriver;        // индекс выбранного видеоадаптера
    int mDepthMode {};         // режим цветности (GetDepthMode)
    int16 mGraphicsQuality;    // ini "grf" - качество графики (слайдер 0..182)
    int16 mDetailLevel;        // ini "dtl" - детализация (слайдер 0..182)
    // Цвет очистки кадра до открытия экрана; mUnderlay - заливка подложки включена
    int mSavedClearMode {};
    bool mUnderlay {};

public:
    MenuGraphics(ScreenElement* a2);

    int GetVideoIni() const { return mVideoIni; }
    // Размер кадра заезда по выбору при старте: монитор, заданный размер либо
    // штатный режим из mVideoIni; false - режим не задан
    bool GetGameFrameSize(int32& width, int32& height) const;
    // Размер кадра заезда задан при старте, а не кнопками этого экрана
    bool HasDisplayFrameSize() const;
    // Набор графики интерфейса заезда (kVideoResSmall ... kVideoResHuge):
    // самый крупный, который помещается в кадр заезда
    int32 GetHudMode() const;
    // Пишет MenuPopup::SpriteClicked при откате на обычное разрешение
    void SetVideoIni(int v) { mVideoIni = v; }
    // Пишется при запуске игры из меню (StartGameFromMenu)
    void SetDepthMode(int mode) { mDepthMode = mode; }
    int GetDepthMode() const { return mDepthMode; }
    // Слайдеры 0..182; читатель вне меню - AEffectsRestart (плотность
    // растительности терраина: Terrain::SetDetailDensity(grf*0.01, dtl*0.01))
    int16 GetGraphicsQuality() const { return mGraphicsQuality; }
    int16 GetDetailLevel() const { return mDetailLevel; }
    // Пишет окно настроек графики; в ini значения уходят при выходе из экрана
    void SetGraphicsQuality(int16 value) { mGraphicsQuality = value; }
    void SetDetailLevel(int16 value) { mDetailLevel = value; }

    // 0x515670 - по доступности режимов выбрать разрешение по умолчанию и пересчитать
    // качество графики (dtl/grf/traffic). Пишет глобальный gMenuGraphics (и
    // gMenuStart/gMenuHost), а не this. Зовётся из TestGraphicsAccelerator.
    static void ApplyDefaultVideoMode(int smallResAvailable, int medResAvailable, int largeResAvailable);

    // Пока экран открыт, кадр под меню заливается цветом подложки окна настроек
    void Preload() override;
    void SetActive() override;
    void SpriteClicked(int spriteId) override;
};

// 0x6CEC90 - экран настроек графики; создаёт его MainMenu. Читают и вне меню:
// Viewer (видеорежим) и кластер aeffects (слайдеры grf/dtl).
inline MenuGraphics* gMenuGraphics = nullptr;
