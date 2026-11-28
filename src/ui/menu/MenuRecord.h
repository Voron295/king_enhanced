#pragma once
#include "MainMenuElement.h"
#include "ui/menu/SaveThumbnailCache.h"

class SpriteTextBox;
class SpriteList;

class MenuRecord : public MainMenuElement {
public:
    // id спрайтов меню
    enum : int {
        kBtnReplay       = 145,
        kBtnRecordOn     = 146,
        kBtnRecordOff    = 147, // чекбокс kBtnRecordOn при снятии отметки
        kBoxRecordName   = 148,
        kListRecords     = 149,
        kBtnDeleteRecord = 281,
    };

protected:
    // RecordPlayState на входе в экран: кнопка 2 возвращает его
    int32 mRecordPlayStateOnEnter {};
    Sprite* mRecordButton;
    SpriteTextBox* m_pRecordNameBox;
    SpriteList* m_pRecordsSpriteList;
    char m_sRecordName[64] {};
    SaveThumbnailCache mThumbnail;

public:
    // Имя записываемого реплея (буфер 64 б). HUD отдаёт его в WriteReplayPreviewMvp
    // (формат "%s.mvp").
    const char* GetRecordName() const { return m_sRecordName; }
    SpriteList* GetRecordsList() const { return m_pRecordsSpriteList; }

    MenuRecord(ScreenElement* a2);

    void Preload() override;

    // sprite overrides
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;
};

// 0x6CECB0 - экран записи/воспроизведения реплея. Читатели вне самого экрана:
// RestoreGraphicsForMainMenu / SetupSideBarOffsets (снимают "нажато" с кнопки 146)
extern MenuRecord* gMenuRecord;
