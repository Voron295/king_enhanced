#include "MenuStart.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuDriver.h"
#include "MenuGameStart.h"
#include "PlayerProfile.h"
#include "core/GameApp.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"

#include <cstdio>
#include <cstring>

MenuStart* gMenuStart = nullptr; // 0x6CECBC

// 0x51C8F0
MenuStart::MenuStart(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    MenuMouse* mouse = new MenuMouse("cursor.msk");
    cursor           = mouse;
    cursor2          = mouse;

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("s\\backSing.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* pageContainer = new SpriteContainer("MENU", 0);
    pageContainer->AddChild(Sprite::CreateButtonAtPos("s\\canc", kBtnCancel, 323, 485));

    int val;
    GetPrivateProfileInt2("EFFECTS", "trafs", 50, &val, gGameApp.mConfigFileName);
    m_wTrafficSize = (int16)val;
    GetPrivateProfileInt2("EFFECTS", "days", 50, &val, gGameApp.mConfigFileName);
    m_wDaySize = (int16)val;
    GetPrivateProfileInt2("EFFECTS", "weats", 60, &val, gGameApp.mConfigFileName);
    m_wWeather = (int16)val;

    SpriteContainer* loadPage     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("s\\backSingLoad.txr");
    loadPage->mSpriteData[0]      = gDefaultStateDataTmp2;
    loadPage->mSpriteData[1]      = gDefaultStateDataTmp;
    loadPage->mSpriteData[2]      = gDefaultStateDataTmp2;
    loadPage->mSpriteData[3]      = gDefaultStateDataTmp2;

    m_pLoadGameSpriteList                 = new SpriteList("***************", Sprite::kDrawMask, 50);
    m_pLoadGameSpriteList->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pLoadGameSpriteList->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pLoadGameSpriteList->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pLoadGameSpriteList->mSpriteData[3] = gDefaultStateDataTmp7;

    m_pLoadGameSpriteList->GetScroller()->SetSpriteId(kListSaves);
    m_pLoadGameSpriteList->SetSpriteId(kListSaves);

    m_pLoadGameSpriteList->mRect.right += 315 - m_pLoadGameSpriteList->mRect.left;
    m_pLoadGameSpriteList->mRect.bottom += 407 - m_pLoadGameSpriteList->mRect.top;
    m_pLoadGameSpriteList->mRect.left = 315;
    m_pLoadGameSpriteList->mRect.top  = 407;

    m_pLoadGameSpriteList->mRowsIndentX = 41;
    m_pLoadGameSpriteList->UpdateScroller(10);
    m_pLoadGameSpriteList->GetScroller()->SetupArrows(59);

    loadPage->AddChild(m_pLoadGameSpriteList);
    m_pLoadGameBtn = Sprite::CreateButtonAtPos("s\\load", kBtnLoadGame, 323, 355);
    loadPage->AddChild(m_pLoadGameBtn);

    loadPage->mRect.right += 300 - loadPage->mRect.left;
    loadPage->mRect.bottom += 353 - loadPage->mRect.top;
    loadPage->mRect.left = 300;
    loadPage->mRect.top  = 353;
    loadPage->RecalculatePos();

    pageContainer->AddChild(loadPage);

    m_pNewGameSpriteContainer                 = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture             = NamedResourceStorage::GetByName<Texture>("s\\backSingNew.txr");
    m_pNewGameSpriteContainer->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pNewGameSpriteContainer->mSpriteData[1] = gDefaultStateDataTmp;
    m_pNewGameSpriteContainer->mSpriteData[2] = gDefaultStateDataTmp2;
    m_pNewGameSpriteContainer->mSpriteData[3] = gDefaultStateDataTmp2;

    SpriteContainer* vehicleContainer = new SpriteContainer("MENU", 0);
    vehicleContainer->AddChild(Sprite::CreateSmallButton("s\\metruck", kBtnTruck, 444, 301, false));
    vehicleContainer->AddChild(Sprite::CreateSmallButton("s\\mecar", kBtnCar, 350, 301, true));
    m_pNewGameSpriteContainer->AddChild(vehicleContainer);

    SpriteContainer* settingsContainer = new SpriteContainer("MENU", 0);
    SpriteScroll* weatherScroll        = SpriteScroll::Create("aleft", "aright", &m_wWeather, 350, 271, 0, 187);
    settingsContainer->AddChild(weatherScroll);
    weatherScroll->SetSpriteId(kScrollWeather);
    SpriteScroll* dayScroll = SpriteScroll::Create("aleft", "aright", &m_wDaySize, 350, 241, 0, 187);
    settingsContainer->AddChild(dayScroll);
    dayScroll->SetSpriteId(kScrollDaySize);
    SpriteScroll* trafficScroll = SpriteScroll::Create("aleft", "aright", &m_wTrafficSize, 350, 211, 0, 187);
    settingsContainer->AddChild(trafficScroll);
    trafficScroll->SetSpriteId(kScrollTraffic);
    m_pNewGameSpriteContainer->AddChild(settingsContainer);

    SpriteContainer* modeContainer = new SpriteContainer("MENU", 0);
    modeContainer->AddChild(Sprite::CreateSmallButton("s\\simul", kBtnSimulation, 444, 174, true));
    modeContainer->AddChild(Sprite::CreateSmallButton("s\\arcad", kBtnArcade, 350, 174, false));
    modeContainer->AddChild(Sprite::CreateButtonAtPos("s\\new", kBtnNewGame, 323, 120));
    m_pNewGameSpriteContainer->AddChild(modeContainer);

    m_pNewGameSpriteContainer->mRect.right += 300 - m_pNewGameSpriteContainer->mRect.left;
    m_pNewGameSpriteContainer->mRect.bottom += 92 - m_pNewGameSpriteContainer->mRect.top;
    m_pNewGameSpriteContainer->mRect.left = 300;
    m_pNewGameSpriteContainer->mRect.top  = 92;
    m_pNewGameSpriteContainer->RecalculatePos();

    pageContainer->AddChild(m_pNewGameSpriteContainer);
    // Невиртуальный пересчёт границ
    pageContainer->RecalcBoundsFromContent();
    mParent->AddChild(pageContainer);
}

// 0x51D1B0
void MenuStart::Preload() {
    // подсветить активные кнопки режима (arcade/sim) и типа ТС (car/truck)
    int arc = gMenuControls->GetArcarIni() != 0;
    m_pNewGameSpriteContainer->GetChildById(kBtnSimulation - arc)->mStateFlags |= Sprite::kStateActive;
    m_pNewGameSpriteContainer->GetChildById(arc + kBtnArcade)->mStateFlags &= ~Sprite::kStateActive;
    int ct = gMenuControls->GetCartruckIni() != 0;
    m_pNewGameSpriteContainer->GetChildById(kBtnTruck - ct)->mStateFlags |= Sprite::kStateActive;
    m_pNewGameSpriteContainer->GetChildById(ct + kBtnCar)->mStateFlags &= ~Sprite::kStateActive;

    m_pLoadGameSpriteList->Reset();
    LoadSaveGamesToSpriteList(gMenuDriver->GetLastDriverName(), m_pLoadGameSpriteList);
    m_pLoadGameSpriteList->SetActiveRow(0);
    // кнопка "загрузить" недоступна, если активная строка списка пуста
    m_pLoadGameBtn->mIsDisabled = m_pLoadGameSpriteList->GetActiveRowText() ? 0 : 1;

    // бэкап активных значений (восстанавливается по Cancel в SpriteClicked)
    mSavedTrafficSize = m_wTrafficSize;
    mSavedDaySize     = m_wDaySize;
    mSavedWeather     = m_wWeather;
    mThumbnail.Reset();

    ScreenElement::Preload();
}

// 0x51C7E0 - превью сохранёнки: listofgames/<name>/cont в профиле
// последнего водителя.
static Texture* LoadSaveGameThumbnail(const char* saveName, uint8* header) {
    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileRead);
    if (!file) {
        return nullptr;
    }
    std::unique_ptr<CfbStorage> listStorage = file->OpenStorage("listofgames");
    if (!listStorage) {
        return nullptr;
    }
    std::unique_ptr<CfbStorage> saveStorage = listStorage->OpenStorage(saveName);
    if (!saveStorage) {
        return nullptr;
    }
    std::unique_ptr<CfbStream> stream = saveStorage->OpenStream("cont");
    if (!stream) {
        return nullptr;
    }
    return ReadSaveThumbnail(stream.get(), header);
}

// 0x51D590. Дерево меню, затем превью выбранной
// сохранёнки и её дата.
int MenuStart::RenderMenu(GfxSurface* data) {
    DrawContainer(data);

    Texture* thumbnail = mThumbnail.Get(m_pLoadGameSpriteList->GetActiveRowText(), &LoadSaveGameThumbnail);
    if (!thumbnail) {
        return 0;
    }
    const uint8* header = mThumbnail.GetHeader();
    char text[64];
    sprintf(text, "%02d-%02d %02d:%02d", header[2], header[3], header[5], header[6]);
    DrawTexture2(pGraphicsData, 0x1E7, 0x186, thumbnail);
    DrawMenuText(pGraphicsData, 0x1EA, 0x1D0, gTheGame->mMenuFont, text, 5, 0);
    return 0;
}

// 0x51D310
void MenuStart::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnArcade: // аркадный режим вкл
            gMenuControls->SetArcarIni(1);
            break;
        case kBtnSimulation: // аркадный режим выкл
            gMenuControls->SetArcarIni(0);
            break;
        case kBtnCar: // легковой
            gMenuControls->SetCartruckIni(1);
            break;
        case kBtnTruck: // грузовик
            gMenuControls->SetCartruckIni(0);
            break;
        case kBtnCancel: // назад
            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            gMenuMain->Preload();
            // восстановить активные значения из бэкапа, снятого в Preload
            m_wTrafficSize = mSavedTrafficSize;
            m_wDaySize     = mSavedDaySize;
            m_wWeather     = mSavedWeather;
            break;
        case kBtnNewGame: // новая игра
            if (PrepareForGameStart()) {
                WritePrivateProfileInt("EFFECTS", "arcad", gMenuControls->GetArcarIni(), gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "cartruck", gMenuControls->GetCartruckIni(), gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "trafs", m_wTrafficSize, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "days", m_wDaySize, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "weats", m_wWeather, gGameApp.mConfigFileName);
                StartGameFromMenu(nullptr, 1);
            }
            break;
        case kBtnLoadGame: // загрузить игру
            if (PrepareForGameStart()) {
                const char* saveName = m_pLoadGameSpriteList->GetActiveRowText();
                if (saveName && strcmp(saveName, GetLocaleString(kStrEmpty)) != 0) {
                    char dest[32];
                    sprintf(dest, "%s", saveName);
                    StartGameFromMenu(dest, 1);
                }
            }
            break;
    }
}
