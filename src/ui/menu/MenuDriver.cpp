#include "MenuDriver.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuMultiplayer.h"
#include "PlayerProfile.h"
#include "core/GameApp.h"
#include "core/Log.h"
#include "core/StringHelpers.h"
#include "game/core/ScreenElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/Ini.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"
#include "ui/sprite/SpriteTextBox.h"

#include <cstdio>
#include <string>

MenuDriver* gMenuDriver = nullptr; // 0x6CECF8

// 0x51B5B0
MenuDriver::MenuDriver(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    MenuMouse* mouse = new MenuMouse("cursor.msk");
    cursor           = mouse;
    cursor2          = mouse;

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("d\\backDriv.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* pageContainer = new SpriteContainer("MENU", 0);
    pageContainer->AddChild(Sprite::CreateButtonAtPos("d\\canc", kBtnCancel, 323, 481));

    SpriteContainer* recentPage = new SpriteContainer("MENU", Sprite::kDrawMask);
    gDefaultStateDataTmp.mMask  = NamedResourceStorage::GetByName<Mask>("d\\backDrivRcnt.msk");
    recentPage->mSpriteData[0]  = gDefaultStateDataTmp2;
    recentPage->mSpriteData[1]  = gDefaultStateDataTmp;
    recentPage->mSpriteData[2]  = gDefaultStateDataTmp2;
    recentPage->mSpriteData[3]  = gDefaultStateDataTmp2;
    recentPage->AddChild(Sprite::CreateButtonAtPos("d\\deldriv", kBtnDeleteDriver, 434, 418));

    m_pDriversSpriteList                 = new SpriteList("**************", Sprite::kDrawMask, 120);
    m_pDriversSpriteList->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pDriversSpriteList->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pDriversSpriteList->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pDriversSpriteList->mSpriteData[3] = gDefaultStateDataTmp7;

    m_pDriversSpriteList->mRect.right += 308 - m_pDriversSpriteList->mRect.left;
    m_pDriversSpriteList->mRect.bottom += 322 - m_pDriversSpriteList->mRect.top;
    m_pDriversSpriteList->mRect.left = 308;
    m_pDriversSpriteList->mRect.top  = 322;

    m_pDriversSpriteList->mRowsIndentX = 41;
    m_pDriversSpriteList->GetScroller()->SetSpriteId(kListDrivers);
    m_pDriversSpriteList->SetSpriteId(kListDrivers);
    m_pDriversSpriteList->UpdateScroller(10);
    m_pDriversSpriteList->GetScroller()->SetupArrows(128);

    recentPage->AddChild(m_pDriversSpriteList);
    recentPage->mRect.right += 295 - recentPage->mRect.left;
    recentPage->mRect.bottom += 310 - recentPage->mRect.top;
    recentPage->mRect.left = 295;
    recentPage->mRect.top  = 310;
    recentPage->RecalculatePos();

    pageContainer->AddChild(recentPage);

    SpriteContainer* currentPage = new SpriteContainer("MENU", Sprite::kDrawMask);
    gDefaultStateDataTmp.mMask   = NamedResourceStorage::GetByName<Mask>("d\\backDrivCurr.msk");
    currentPage->mSpriteData[0]  = gDefaultStateDataTmp2;
    currentPage->mSpriteData[1]  = gDefaultStateDataTmp;
    currentPage->mSpriteData[2]  = gDefaultStateDataTmp2;
    currentPage->mSpriteData[3]  = gDefaultStateDataTmp2;

    m_pDriverTextBox = new SpriteTextBox(m_sDriverName, 34);
    m_pDriverTextBox->SetSpriteId(kBoxDriverName);
    m_pDriverTextBox->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pDriverTextBox->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pDriverTextBox->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pDriverTextBox->mSpriteData[3] = gDefaultStateDataTmp7;
    m_pDriverTextBox->mRect.left     = 313;
    m_pDriverTextBox->mRect.top      = 274;
    m_pDriverTextBox->mRect.right    = m_pDriverTextBox->mRect.left + 90;
    m_pDriverTextBox->mRect.bottom   = m_pDriverTextBox->mRect.top + 10;

    currentPage->AddChild(Sprite::CreateRoundButton("aleft", kBtnPrevLogo, 308, 175));
    currentPage->AddChild(Sprite::CreateRoundButton("aright", kBtnNextLogo, 463, 175));
    currentPage->AddChild(Sprite::CreateRoundButton("aleft", kBtnPrevPhoto, 416, 265));
    currentPage->AddChild(Sprite::CreateRoundButton("aright", kBtnNextPhoto, 571, 265));
    currentPage->AddChild(m_pDriverTextBox);

    currentPage->mRect.right += 295 - currentPage->mRect.left;
    currentPage->mRect.left = 295;
    currentPage->mRect.bottom += 100 - currentPage->mRect.top;
    currentPage->mRect.top = 100;
    currentPage->RecalculatePos();
    currentPage->mRect.bottom -= 30;

    pageContainer->AddChild(currentPage);
    // Невиртуальный пересчёт границ: виртуальный UpdateRect активирует панели с флагом 8
    pageContainer->RecalcBoundsFromContent();
    mParent->AddChild(pageContainer);

    IniReadString("EFFECTS", "lastp", GetLocaleString(kStrDriver), m_sLastDriverName, 0x21u, gGameApp.mConfigFileName);
    IniReadString("EFFECTS", "lastp", GetLocaleString(kStrDriver), m_sDriverName, 0x21u, gGameApp.mConfigFileName);

    int logoId;
    GetPrivateProfileInt2("EFFECTS", "logo", 5, &logoId, gGameApp.mConfigFileName);
    m_dwLogoId = logoId;

    int photoId;
    GetPrivateProfileInt2("EFFECTS", "photo", 0, &photoId, gGameApp.mConfigFileName);
    m_dwPhotoId = photoId;

    char buf[24];
    for (int i = 0; i < 8; ++i) {
        sprintf(buf, "d\\logo%d.msk", i + 1);
        m_pLogoMasks[i] = NamedResourceStorage::GetByName<Mask>(buf);
    }
    for (int i = 0; i < 51; ++i) {
        sprintf(buf, "d\\photo%02d.msk", i + 1);
        m_pPhotoMasks[i] = NamedResourceStorage::GetByName<Mask>(buf);
    }
}

// 0x51BD30
void MenuDriver::Preload() {
    const std::vector<FileEntry> files = FilePath::ListFiles("", "*.pl1");
    m_pDriversSpriteList->Reset();
    m_pDriverTextBox->SetFlags(m_pDriverTextBox->GetFlags() | Sprite::kClearOnFirstInput);

    for (const FileEntry& file : files) {
        // Имя строки копируется в поле имени водителя: не помещающееся в список не попадает
        const std::string name = StripExtension(file.mName);
        if (!file.mIsDirectory && name.size() < sizeof(m_sDriverName)) {
            m_pDriversSpriteList->AddRow(name.c_str());
        }
    }

    strcpy(m_sDriverName, m_sLastDriverName);
    ScreenElement::Preload();

    // прочитать сохранённые logo/photo id из потока настроек профиля
    if (std::unique_ptr<CfbStream> stream = OpenPlayerProfileSettings(kProfileRead)) {
        int32 buf[2];
        const uint32 bytesRead = stream->Read(buf, 8);
        m_dwLogoId             = buf[0];
        if (bytesRead > 4) {
            m_dwPhotoId = buf[1];
        }
    }

    m_dwCurrentPhotoId = m_dwPhotoId;
    m_dwCurrentLogoId  = m_dwLogoId;

    int rowId = m_pDriversSpriteList->GetRowId(m_sLastDriverName);
    if (rowId < 0) {
        rowId = 0;
    }
    m_pDriversSpriteList->SetActiveRow(rowId);
}

// 0x51BEB0. Контейнер меню плюс логотип и фото выбираемого (не подтверждённого)
// водителя: индексы m_dwLogoId/m_dwPhotoId, а не пара m_dwCurrent*. Обе маски идут
// в собственную поверхность экрана (pGraphicsData), а не в data.
int MenuDriver::RenderMenu(GfxSurface* data) {
    DrawContainer(data);
    DrawMask2(pGraphicsData, 0x156, 0x81, m_pLogoMasks[m_dwLogoId], -1);
    DrawMask2(pGraphicsData, 0x1C2, 0xDB, m_pPhotoMasks[m_dwPhotoId], -1);
    return 0;
}

// 0x51C010
void MenuDriver::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnOk: { // сохранить водителя
            char* name = RemoveDoubleSpacesFromString(m_sDriverName);
            if (!name) {
                break;
            }

            if (OpenFileForPlayer(name, kProfileRead)) {
                // водитель с таким именем уже есть - обновляем его файл
                strcpy(m_sDriverName, name);
                strcpy(m_sLastDriverName, name);
                gMenuControls->WriteControlsToProfile();

                SetActive();
                if (mFromMultiplayer) {
                    gMenuMultiplayer->Preload();
                } else {
                    gMenuMain->m_pCurrentActiveMenu = nullptr;
                    if (gGameApp.mInputScreen == static_cast<ScreenElement*>(this)) {
                        gMenuMain->Preload();
                    }
                }

                IniWriteString("EFFECTS", "lastp", m_sLastDriverName, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "logo", m_dwLogoId, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "photo", m_dwPhotoId, gGameApp.mConfigFileName);

                const int32 streamData[2] = {m_dwLogoId, m_dwPhotoId};
                OpenPlayerProfileSettings(kProfileReadWrite)->Write(streamData, 8);
                mFromMultiplayer = 0;
            } else {
                // новый водитель - создаем файл и первичную структуру
                {
                    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(name, kProfileCreate);
                    if (!file) {
                        LogError("Unable create file for new player.", nullptr);
                    }
                    strcpy(m_sLastDriverName, name);
                    strcpy(m_sDriverName, name);

                    const int32 streamData[2] = {m_dwLogoId, m_dwPhotoId};
                    file->CreateStream("settings")->Write(streamData, 8);

                    const int32 version = 4;
                    file->CreateStream("ver")->Write(&version, 4);

                    file->CreateStorage("listofgames");
                }
                gMenuControls->WriteControlsToProfile_();

                SetActive();
                if (mFromMultiplayer) {
                    gMenuMultiplayer->Preload();
                } else {
                    gMenuMain->m_pCurrentActiveMenu = nullptr;
                    if (gGameApp.mInputScreen == static_cast<ScreenElement*>(this)) {
                        gMenuMain->Preload();
                    }
                }

                IniWriteString("EFFECTS", "lastp", m_sLastDriverName, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "logo", m_dwLogoId, gGameApp.mConfigFileName);
                WritePrivateProfileInt("EFFECTS", "photo", m_dwPhotoId, gGameApp.mConfigFileName);
                mFromMultiplayer = 0;
            }
            break;
        }
        case kBtnCancel: { // отмена, вернуть исходные логотип и фото
            if (std::unique_ptr<CfbStorage> file = OpenFileForPlayer(m_sLastDriverName, kProfileRead)) {
                SetActive();
                if (mFromMultiplayer) {
                    gMenuMultiplayer->Preload();
                } else {
                    gMenuMain->m_pCurrentActiveMenu = nullptr;
                    gMenuMain->Preload();
                }
                mFromMultiplayer = 0;
            }
            m_dwLogoId  = m_dwCurrentLogoId;
            m_dwPhotoId = m_dwCurrentPhotoId;
            break;
        }
        case kListDrivers: { // клик по строке списка водителей - выбрать водителя
            const char* selected = m_pDriversSpriteList->GetActiveRowText();
            strcpy(m_sDriverName, selected);
            char* name = RemoveDoubleSpacesFromString(m_sDriverName);
            if (name) {
                strcpy(m_sLastDriverName, name);
                Preload();
            }
            break;
        }
        case kBtnDeleteDriver: { // удалить водителя из списка
            const char* selected = m_pDriversSpriteList->GetActiveRowText();
            if (selected) {
                char nameCopy[64];
                char rowCopy[64];
                strcpy(nameCopy, selected);
                strcpy(rowCopy, selected);
                char* cleaned = RemoveDoubleSpacesFromString(nameCopy);

                const std::string fileName = std::string(".\\") + (cleaned ? cleaned : "") + ".pl1";

                m_pDriversSpriteList->RemoveRow(selected);

                const char* newActive = m_pDriversSpriteList->GetActiveRowText();
                if (newActive) {
                    FilePath::RemoveFile(fileName.c_str());
                    strcpy(m_sDriverName, newActive);
                    strcpy(m_sLastDriverName, RemoveDoubleSpacesFromString(m_sDriverName));
                    Preload();
                } else {
                    m_pDriversSpriteList->AddRow(rowCopy);
                }
            }
            break;
        }
        case kBtnNextLogo:
            m_dwLogoId = (m_dwLogoId + 1) % 8;
            break;
        case kBtnPrevLogo:
            m_dwLogoId = (m_dwLogoId + 7) % 8;
            break;
        case kBtnNextPhoto:
            m_dwPhotoId = (m_dwPhotoId + 1) % 51;
            break;
        case kBtnPrevPhoto:
            m_dwPhotoId = (m_dwPhotoId + 50) % 51;
            break;
        default:
            break;
    }
}
