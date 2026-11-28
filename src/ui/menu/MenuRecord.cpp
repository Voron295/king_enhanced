#include "MenuRecord.h"

#include "io/FilePath.h"

MenuRecord* gMenuRecord = nullptr; // 0x6CECB0

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuGameStart.h"
#include "PlayerProfile.h"
#include "core/StringHelpers.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteCheckbox.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"
#include "ui/sprite/SpriteTextBox.h"

#include <cstdio>
#include <cstring>
#include <string>

// 0x518BE0
MenuRecord::MenuRecord(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(new MenuMouse("cursor.msk"));

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("r\\backRcrd.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    SpriteContainer* pageContainer = new SpriteContainer("MENU", 0);

    SpriteContainer* containerReplay = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture    = NamedResourceStorage::GetByName<Texture>("r\\backRcrdReplay.txr");
    containerReplay->mSpriteData[0]  = gDefaultStateDataTmp2;
    containerReplay->mSpriteData[1]  = gDefaultStateDataTmp;
    containerReplay->mSpriteData[2]  = gDefaultStateDataTmp2;
    containerReplay->mSpriteData[3]  = gDefaultStateDataTmp2;

    m_pRecordsSpriteList                 = new SpriteList("*************", Sprite::kDrawMask, 110);
    m_pRecordsSpriteList->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pRecordsSpriteList->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pRecordsSpriteList->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pRecordsSpriteList->mSpriteData[3] = gDefaultStateDataTmp7;

    m_pRecordsSpriteList->mRect.right += 332 - m_pRecordsSpriteList->mRect.left;
    m_pRecordsSpriteList->mRect.bottom += 199 - m_pRecordsSpriteList->mRect.top;
    m_pRecordsSpriteList->mRect.left = 332;
    m_pRecordsSpriteList->mRect.top  = 199;

    m_pRecordsSpriteList->mRowsIndentX = 41;
    m_pRecordsSpriteList->GetScroller()->SetSpriteId(kListRecords);
    m_pRecordsSpriteList->SetSpriteId(kListRecords);
    m_pRecordsSpriteList->UpdateScroller(10);
    m_pRecordsSpriteList->GetScroller()->SetupArrows(118);

    containerReplay->AddChild(m_pRecordsSpriteList);
    containerReplay->AddChild(Sprite::CreateButtonAtPos("r\\delrec", kBtnDeleteRecord, 475, 285));
    containerReplay->AddChild(Sprite::CreateButtonAtPos("r\\repl", kBtnReplay, 332, 145));

    containerReplay->mRect.right += 300 - containerReplay->mRect.left;
    containerReplay->mRect.bottom += 141 - containerReplay->mRect.top;
    containerReplay->mRect.left = 300;
    containerReplay->mRect.top  = 141;
    containerReplay->RecalculatePos();
    pageContainer->AddChild(containerReplay);

    SpriteContainer* containerRecord = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture    = NamedResourceStorage::GetByName<Texture>("r\\backRcrdRec.txr");
    containerRecord->mSpriteData[0]  = gDefaultStateDataTmp2;
    containerRecord->mSpriteData[1]  = gDefaultStateDataTmp;
    containerRecord->mSpriteData[2]  = gDefaultStateDataTmp2;
    containerRecord->mSpriteData[3]  = gDefaultStateDataTmp2;

    m_pRecordNameBox = new SpriteTextBox(m_sRecordName, 34);
    m_pRecordNameBox->SetSpriteId(kBoxRecordName);
    m_pRecordNameBox->mSpriteData[0] = gDefaultStateDataTmp2;
    m_pRecordNameBox->mSpriteData[1] = gDefaultStateDataTmp3;
    m_pRecordNameBox->mSpriteData[2] = gDefaultStateDataTmp6;
    m_pRecordNameBox->mSpriteData[3] = gDefaultStateDataTmp7;
    m_pRecordNameBox->mRect.left     = 341;
    m_pRecordNameBox->mRect.top      = 407;
    m_pRecordNameBox->mRect.right    = m_pRecordNameBox->mRect.left + 125;
    m_pRecordNameBox->mRect.bottom   = m_pRecordNameBox->mRect.top + 10;
    containerRecord->AddChild(m_pRecordNameBox);

    mRecordButton = SpriteCheckbox::Create("r\\rec", kBtnRecordOn, 332, 343, false);
    containerRecord->AddChild(mRecordButton);

    containerRecord->mRect.right += 300 - containerRecord->mRect.left;
    containerRecord->mRect.bottom += 341 - containerRecord->mRect.top;
    containerRecord->mRect.left = 300;
    containerRecord->mRect.top  = 341;
    containerRecord->RecalculatePos();
    pageContainer->AddChild(containerRecord);

    pageContainer->AddChild(Sprite::CreateButtonAtPos("r\\canc", kBtnCancel, 332, 465));
    // Невиртуальный пересчёт границ
    pageContainer->RecalcBoundsFromContent();
    mParent->AddChild(pageContainer);

    CopyString(m_sRecordName, GetLocaleString(kStrMovie));
}

// 0x5187C0
void MenuRecord::Preload() {
    ScreenElement::Preload();
    mThumbnail.Reset();

    int state               = gMenuControls->GetRecordPlayState();
    mRecordPlayStateOnEnter = state;
    if (state == kRecordOff) {
        mRecordButton->mStateFlags &= ~Sprite::kStateActive;
    } else {
        mRecordButton->mStateFlags |= Sprite::kStateActive;
    }

    const std::vector<FileEntry> files = FilePath::ListFiles("", "*.tr");
    m_pRecordsSpriteList->Reset();
    m_pRecordNameBox->SetFlags(m_pRecordNameBox->GetFlags() | Sprite::kClearOnFirstInput);

    for (const FileEntry& file : files) {
        // Имя строки копируется в поле имени реплея: не помещающееся в список не попадает
        const std::string name = StripExtension(file.mName);
        if (!file.mIsDirectory && name.size() < sizeof(m_sRecordName)) {
            m_pRecordsSpriteList->AddRowSorted(name.c_str());
        }
    }
}

// 0x518620 - превью реплея: поток "cont" docfile'а "<name>.mvp".
static Texture* LoadReplayThumbnail(const char* recordName, uint8* header) {
    const std::string fileName          = std::string(recordName) + ".mvp";
    std::unique_ptr<CfbStorage> storage = CompoundFile::Open(fileName.c_str(), false);
    if (!storage) {
        return nullptr;
    }
    std::unique_ptr<CfbStream> stream = storage->OpenStream("cont");
    if (!stream) {
        return nullptr;
    }
    return ReadSaveThumbnail(stream.get(), header);
}

// 0x5186E0. Дерево меню, затем превью выбранного
// реплея и его дата.
int MenuRecord::RenderMenu(GfxSurface* data) {
    DrawContainer(data);

    Texture* thumbnail = mThumbnail.Get(m_pRecordsSpriteList->GetActiveRowText(), &LoadReplayThumbnail);
    if (!thumbnail) {
        return 0;
    }
    DrawTexture2(pGraphicsData, 0x1DE, 0xCB, thumbnail);
    const uint8* header = mThumbnail.GetHeader();

    char text[64];
    sprintf(text, "%02d-%02d %02d:%02d", header[2], header[3], header[5], header[6]);
    DrawMenuText(pGraphicsData, 0x1E3, 0x114, gTheGame->mMenuFont, text, 5, 0);
    return 0;
}

// 0x5188B0
void MenuRecord::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnOk: // назад
            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            gMenuMain->Preload();
            break;
        case kBtnCancel: // назад с восстановлением режима записи
            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            gMenuMain->Preload();
            gMenuControls->SetRecordPlayState(mRecordPlayStateOnEnter);
            break;
        case kBtnReplay: // воспроизвести выбранный реплей
            if (m_pRecordsSpriteList->GetActiveRowText()) {
                gMenuControls->SetRecordPlayState(kReplayPlayback);
                StartGameFromMenu(nullptr, 1);
            }
            break;
        case kBtnRecordOn: // режим записи вкл
            gMenuControls->SetRecordPlayState(kRecordOn);
            break;
        case kBtnRecordOff: // режим записи выкл
            gMenuControls->SetRecordPlayState(kRecordOff);
            break;
        case kListRecords: // выбрана строка списка -> имя реплея в поле ввода
            if (const char* text = m_pRecordsSpriteList->GetActiveRowText()) {
                strcpy(m_sRecordName, text);
            }
            break;
        case kBtnDeleteRecord: // удалить выбранный реплей (файлы .tr и .mvp)
            if (const char* text = m_pRecordsSpriteList->GetActiveRowText()) {
                char nameBuf[64];
                strcpy(nameBuf, text); // копия до RemoveRow, которая освободит узел/текст
                m_pRecordsSpriteList->RemoveRow(text);
                char* trimmed = RemoveDoubleSpacesFromString(nameBuf);

                char fileName[80];
                snprintf(fileName, sizeof(fileName), ".\\%s.tr", trimmed);
                FilePath::RemoveFile(fileName);
                snprintf(fileName, sizeof(fileName), ".\\%s.mvp", trimmed);
                FilePath::RemoveFile(fileName);

                const char* newText = m_pRecordsSpriteList->GetActiveRowText();
                if (newText) {
                    strcpy(m_sRecordName, newText);
                } else {
                    strcpy(m_sRecordName, "");
                }
            }
            break;
    }
}
