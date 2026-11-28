#include "MenuMultiplayer.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuGameStart.h"
#include "MenuHost.h"
#include "MenuNode.h"
#include "core/GameApp.h"
#include "core/Log.h"                         // LogError - "Incorrect prefix"
#include "game/core/ScreenElement.h"
#include "game/vehicle/VehicleGlobals.h"      // gTechData
#include "game/vehicle/tech/TechData.h"       // TechData::mResourcePrefix
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataCount
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "net/NetSession.h"
#include "ui/Font.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"

#include <cstdio>
#include <cstring>

static const char* gVehicleImageNames[11] = {"Peter", "Mers", "Frei", "Volvo", "Scania", "Zil", "Daf", "Kamaz", "Reno", "Kenw", "Mack"}; // 0x675AB4

// Префиксы ресурсов тех же 11 машин ("PETERBILT_TRACTOR", ...), индекс - mSelectedVehicle.
// Читает только BuildMpCarResourceName.
static const char* gCarPrefixes[11] = {"PETERBILT_TRACTOR", "MERCEDES_TRACTOR", "FREIGHTLINER_TRACTOR", "VOLVO_TRACTOR", "SCANIA_TRACTOR", "ZIL_TRACTOR", "DAF_TRACTOR", "KAMAZ_TRACTOR", "RENAULT_TRACTOR", "KENWORTH_TRACTOR", "MACK_TRACTOR"}; // 0x675AE0

// Префиксы техданных тех же 11 машин - именно они лежат в TechData::mResourcePrefix
// (ключ .tch "prefix"/"car_node"). Имена "<...>_TRACTOR" в техданных не встречаются,
// поиск по ним не сходится.
static const char* gTechPrefixes[11] = {"Peterbilt", "Mercedes", "Freightliner", "Volvo", "Scania", "Zil", "Daf", "Kamaz", "Renault", "Kenworth", "Mack"}; // 0x675B0C

// Общий статический буфер имени ресурса машины игрока: вызыватель кладёт указатель
// в AiWorldStartInfo::mLiveVehicleName, копии не делает.
static char gMpCarResourceName[68] = {}; // 0x6CE9CC

// 0x51A370. Цвет инкрементируется до вызова sprintf.
char* BuildMpCarResourceName() {
    sprintf(gMpCarResourceName, "%s%d", gCarPrefixes[gMenuMultiplayer->GetSelectedVehicle()], gMenuMultiplayer->GetSelectedColor() + 1);
    return gMpCarResourceName;
}

// 0x51A3B0. При нулевом gTechDataCount сразу уходит в ветку ошибки.
int32 FindTechIndexByMpCarPrefix() {
    const char* const prefix = gTechPrefixes[gMenuMultiplayer->GetSelectedVehicle()];
    for (int32 i = 0; i < gTechDataCount; ++i) {
        if (strcmp(prefix, gTechData[i].mResourcePrefix) == 0) {
            return i;
        }
    }
    LogError("Incorrect prefix", gTechPrefixes[gMenuMultiplayer->GetSelectedVehicle()]);
    return 0;
}

// 0x51A450
MenuMultiplayer::MenuMultiplayer(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(new MenuMouse("cursor.msk"));

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("n\\backMult.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* multiplayerBlock = new SpriteContainer("MENU", 0);

    SpriteContainer* connectionBlock = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture    = NamedResourceStorage::GetByName<Texture>("n\\backMultConn.txr");
    connectionBlock->mSpriteData[0]  = gDefaultStateDataTmp2;
    connectionBlock->mSpriteData[1]  = gDefaultStateDataTmp;
    connectionBlock->mSpriteData[2]  = gDefaultStateDataTmp2;
    connectionBlock->mSpriteData[3]  = gDefaultStateDataTmp2;

    m_pConnectionsSpriteList                 = new SpriteList("**************************************", Sprite::kDrawMask, 70);
    m_pConnectionsSpriteList->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pConnectionsSpriteList->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pConnectionsSpriteList->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pConnectionsSpriteList->mSpriteData[3] = gDefaultStateDataTmp7;

    for (int32 i = 0; i < NetSession::kConnectionCount; ++i) {
        m_pConnectionsSpriteList->AddRow(NetSession::GetConnectionName(i));
    }

    m_pConnectionsSpriteList->GetScroller()->SetSpriteId(kListConnections);
    m_pConnectionsSpriteList->SetSpriteId(kListConnections);
    m_pConnectionsSpriteList->SetActiveRow(NetSession::kConnectionLan);

    m_pConnectionsSpriteList->mRect.right += 323 - m_pConnectionsSpriteList->mRect.left;
    m_pConnectionsSpriteList->mRect.bottom += 350 - m_pConnectionsSpriteList->mRect.top;
    m_pConnectionsSpriteList->mRect.left = 323;
    m_pConnectionsSpriteList->mRect.top  = 350;

    m_pConnectionsSpriteList->mRowsIndentX = 41;
    m_pConnectionsSpriteList->UpdateScroller(10);
    m_pConnectionsSpriteList->GetScroller()->SetupArrows(64);

    connectionBlock->AddChild(m_pConnectionsSpriteList);
    connectionBlock->AddChild(Sprite::CreateRoundButton("aleft", kBtnPrevVehicle, 323, 200));
    connectionBlock->AddChild(Sprite::CreateRoundButton("aright", kBtnNextVehicle, 528, 200));
    connectionBlock->AddChild(Sprite::CreateButtonAtPos("n\\color", kBtnNextColor, 390, 303));
    connectionBlock->AddChild(Sprite::CreateButtonAtPos("n\\join", kBtnJoin, 451, 428));
    connectionBlock->AddChild(Sprite::CreateButtonAtPos("n\\host", kBtnHost, 348, 428));

    connectionBlock->mRect.right += 310 - connectionBlock->mRect.left;
    connectionBlock->mRect.bottom += 102 - connectionBlock->mRect.top;
    connectionBlock->mRect.left = 310;
    connectionBlock->mRect.top  = 102;
    connectionBlock->RecalculatePos();
    multiplayerBlock->AddChild(connectionBlock);

    multiplayerBlock->AddChild(Sprite::CreateButtonAtPos("n\\cancel", kBtnCancel, 323, 488));
    // Невиртуальный пересчёт границ
    multiplayerBlock->RecalcBoundsFromContent();
    mParent->AddChild(multiplayerBlock);

    for (int colorId = 0; colorId < 4; ++colorId) {
        for (int v = 0; v < 11; ++v) {
            char buf[24];
            sprintf(buf, "n\\%s%d.msk", gVehicleImageNames[v], colorId);
            m_pVehicleMasks[v][colorId] = NamedResourceStorage::GetByName<Mask>(buf);
        }
    }
}

// 0x51AA20. Контейнер меню плюс маска выбранной машины поверх него: плоский индекс
// mSelectedColor + mSelectedVehicle*4 по m_pVehicleMasks[11][4], рисуется в
// собственную поверхность экрана (pGraphicsData), а не в data.
int MenuMultiplayer::RenderMenu(GfxSurface* data) {
    DrawContainer(data);
    DrawMask2(pGraphicsData, 0x168, 0x86, m_pVehicleMasks[mSelectedVehicle][mSelectedColor], -1);
    return 0;
}

// 0x51AA60. Кнопки экрана мультиплеера (список соединений + выбор машины).
void MenuMultiplayer::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnCancel:
            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            gMenuMain->Preload();
            break;
        case kBtnJoin: // подключиться клиентом к выбранному соединению
            if (PrepareForGameStart()) {
                gNetSession.mConnectionIndex = m_pConnectionsSpriteList->GetActiveRowIndex();
                SetActive();
                gMenuMain->m_pCurrentActiveMenu = nullptr;
                gMenuControls->SetMultiplayerMode(2);
                if (!gNetSession.UsesAddress()) {
                    gMenuMultiplayerScreen->ClearIpAddress();
                    gMenuNode2->InitMultiplayer(0);
                } else {
                    gMenuMultiplayerScreen->InitMultiplayer(0);
                }
            }
            break;
        case kBtnHost: // уйти на экран создания игры
            gMenuMain->m_pCurrentActiveMenu = gMenuHost;
            SetActive();
            gMenuHost->Preload();
            gNetSession.mConnectionIndex = m_pConnectionsSpriteList->GetActiveRowIndex();
            break;
        case kBtnNextVehicle: // следующая машина
            mSelectedVehicle = (mSelectedVehicle + 1) % 11;
            break;
        case kBtnPrevVehicle: // предыдущая машина
            if (--mSelectedVehicle < 0) {
                mSelectedVehicle += 11;
            }
            break;
        case kBtnNextColor: // следующая раскраска
            mSelectedColor = (mSelectedColor + 1) % 4;
            break;
        default:
            break;
    }
}
