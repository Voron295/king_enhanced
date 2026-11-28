#pragma once
#include "MainMenuElement.h"

class Mask;
class SpriteList;
class SpriteTextBox;

class MenuDriver : public MainMenuElement {
public:
    // id спрайтов меню
    enum : int {
        kListDrivers     = 125,
        kBoxDriverName   = 126,
        kBtnDeleteDriver = 127,
        kBtnNextLogo     = 128,
        kBtnPrevLogo     = 129,
        kBtnNextPhoto    = 130,
        kBtnPrevPhoto    = 131,
    };

protected:
    Mask* m_pLogoMasks[8] {};
    Mask* m_pPhotoMasks[51] {};
    SpriteList* m_pDriversSpriteList;
    SpriteTextBox* m_pDriverTextBox;
    // Экран водителя открыт из меню мультиплеера: по OK/Cancel возврат
    // идёт в MenuMultiplayer, а не в главное меню. MainMenu (кнопка "change
    // driver") сбрасывает флаг перед показом экрана.
    int mFromMultiplayer {};
    int m_dwLogoId;
    int m_dwCurrentLogoId {};
    int m_dwPhotoId;
    int m_dwCurrentPhotoId {};
    char m_sLastDriverName[36] {};
    char m_sDriverName[36] {};

public:
    MenuDriver(ScreenElement* a2);

    const char* GetLastDriverName() const { return m_sLastDriverName; }
    int GetLogoId() const { return m_dwLogoId; }
    int GetPhotoId() const { return m_dwPhotoId; }
    void SetFromMultiplayer(int v) { mFromMultiplayer = v; }

    void Preload() override;

    // sprite overrides
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;
};

// 0x6CECF8 - глобальный инстанс (создаёт MainMenu)
extern MenuDriver* gMenuDriver;
