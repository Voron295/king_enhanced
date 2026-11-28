#include "MenuHost.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuGameStart.h"
#include "MenuNode.h"
#include "core/GameApp.h"
#include "game/core/ScreenElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "ui/Font.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"

MenuHost* gMenuHost = nullptr; // 0x6CECB8

// 0x51ACA0
MenuHost::MenuHost(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(new MenuMouse("cursor.msk"));

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("h\\backHost.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* mainMenuBlock = new SpriteContainer("MENU", 0);

    SpriteContainer* subMenuBlock = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("h\\backHostNext.txr");
    subMenuBlock->mSpriteData[0]  = gDefaultStateDataTmp2;
    subMenuBlock->mSpriteData[1]  = gDefaultStateDataTmp;
    subMenuBlock->mSpriteData[2]  = gDefaultStateDataTmp2;
    subMenuBlock->mSpriteData[3]  = gDefaultStateDataTmp2;

    SpriteContainer* gameModeBlock = new SpriteContainer("MENU", 0);
    m_pGameModeSpriteContainer     = gameModeBlock;

    gameModeBlock->AddChild(Sprite::CreateSmallButton("h\\arcad", kBtnArcade, 348, 254, 0));
    gameModeBlock->AddChild(Sprite::CreateSmallButton("h\\simul", kBtnSimulation, 450, 254, 1));
    subMenuBlock->AddChild(gameModeBlock);

    SpriteContainer* raceTypeBlock = new SpriteContainer("MENU", 0);
    raceTypeBlock->AddChild(Sprite::CreateSmallButton("h\\tball", kBtnTBall, 473, 202, 0));
    raceTypeBlock->AddChild(Sprite::CreateSmallButton("h\\trial", kBtnTrial, 402, 202, 0));
    raceTypeBlock->AddChild(Sprite::CreateSmallButton("h\\circ", kBtnCircuit, 324, 202, 1));
    subMenuBlock->AddChild(raceTypeBlock);

    SpriteContainer* effectMenuBlock = new SpriteContainer("MENU", 0);

    int trafficSize, daySize, weather;
    GetPrivateProfileInt2("EFFECTS", "trafm", 50, &trafficSize, gGameApp.mConfigFileName);
    m_wTrafficSize = (int16)trafficSize;
    GetPrivateProfileInt2("EFFECTS", "daym", 50, &daySize, gGameApp.mConfigFileName);
    m_wDaySize = (int16)daySize;
    GetPrivateProfileInt2("EFFECTS", "weatm", 60, &weather, gGameApp.mConfigFileName);
    m_wWeather = (int16)weather;

    SpriteScroll* weatherScroll = SpriteScroll::Create("aleft", "aright", &m_wWeather, 356, 366, 0, 187);
    effectMenuBlock->AddChild(weatherScroll);
    weatherScroll->SetSpriteId(kScrollWeather);

    SpriteScroll* dayScroll = SpriteScroll::Create("aleft", "aright", &m_wDaySize, 356, 336, 0, 187);
    effectMenuBlock->AddChild(dayScroll);
    dayScroll->SetSpriteId(kScrollDaySize);

    SpriteScroll* trafficScroll = SpriteScroll::Create("aleft", "aright", &m_wTrafficSize, 356, 306, 0, 187);
    effectMenuBlock->AddChild(trafficScroll);
    trafficScroll->SetSpriteId(kScrollTraffic);

    effectMenuBlock->AddChild(Sprite::CreateButtonAtPos("h\\next", kBtnNext, 372, 412));
    subMenuBlock->AddChild(effectMenuBlock);

    int32 dy = 182 - subMenuBlock->mRect.top;
    subMenuBlock->mRect.right += 310 - subMenuBlock->mRect.left;
    subMenuBlock->mRect.bottom += dy;
    subMenuBlock->mRect.left = 310;
    subMenuBlock->mRect.top  = 182;
    subMenuBlock->RecalculatePos();

    mainMenuBlock->AddChild(subMenuBlock);
    mainMenuBlock->AddChild(Sprite::CreateButtonAtPos("h\\cancel", kBtnCancel, 323, 477));
    // Невиртуальный пересчёт границ
    mainMenuBlock->RecalcBoundsFromContent();
    mParent->AddChild(mainMenuBlock);
}

// 0x51B470
void MenuHost::Preload() {
    ScreenElement::Preload();

    // подсветить активной кнопку режима (arcade/simulation) по arcar_ini
    int arc = gMenuControls->GetArcarIni() != 0;
    m_pGameModeSpriteContainer->GetChildById(kBtnSimulation - arc)->mStateFlags |= Sprite::kStateActive;
    m_pGameModeSpriteContainer->GetChildById(arc + kBtnArcade)->mStateFlags &= ~Sprite::kStateActive;

    m_wTrafficSizeCur = m_wTrafficSize;
    m_wDaySizeCur     = m_wDaySize;
    m_wWeatherCur     = m_wWeather;
}

// 0x51B220. Кнопки экрана "создать сетевую игру".
void MenuHost::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnCancel: // вернуться в главное меню и откатить ползунки
            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            gMenuMain->Preload();
            m_wTrafficSize = m_wTrafficSizeCur;
            m_wDaySize     = m_wDaySizeCur;
            m_wWeather     = m_wWeatherCur;
            break;
        case kBtnArcade:
            gMenuControls->SetArcarIni(1);
            break;
        case kBtnSimulation:
            gMenuControls->SetArcarIni(0);
            break;
        case kBtnNext: // сохранить настройки и поднять сетевую игру хостом
            if (PrepareForGameStart()) {
                WritePrivateProfileInt("EFFECTS", "arcad", gMenuControls->GetArcarIni(), gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "trafm", m_wTrafficSize, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "daym", m_wDaySize, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "weatm", m_wWeather, gGameApp.mConfigFileName);
                gMenuControls->SetMultiplayerMode(1);
                gMenuMain->m_pCurrentActiveMenu = nullptr;
                SetActive();
                gMenuNode3->InitMultiplayer(0);
            }
            break;
        case kBtnCircuit:
            mRaceType = kRaceCircuit;
            break;
        case kBtnTrial:
            mRaceType = kRaceTrial;
            break;
        case kBtnTBall:
            mRaceType = kRaceTBall;
            break;
        default:
            break;
    }
}
