#include "ui/menu/ingame/MenuInGameSave.h"

#include "core/GameApp.h"
#include "core/Log.h" // LogError
#include "core/StringHelpers.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/tasks/wipers/TaskWipers.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Screenshot.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "net/InetDataWrite.h" // SaveGameStateToStorage
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuDriver.h"
#include "ui/menu/PlayerProfile.h"     // OpenFileForPlayer - docfile профиля водителя
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteList.h"
#include "ui/sprite/SpriteScroll.h"
#include "ui/sprite/SpriteTextBox.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <new>

// 0x6CECC0
MenuInGameSave* gMenuInGameSave = nullptr;

namespace {
// Запись потока "env": три double
struct SaveEnvRecord {
    double mDayTime;
    double mWeatherPhase; // фаза цикла погоды, нормированная к [0, 1)
    double mWeatherTarget;
};
} // namespace

// 0x51D660 - потоки сохранёнки рядом с "XAI": "env" (время суток и погода), "stat"
// (счётчик 6, затем шесть опций), "anm" (реестр модулей) и "cont" (миниатюра 72x54).
// Неудачный CreateStream завершает игру (LogError). Машина игрока не проверяется
// на ноль.
static void SaveGameMetadata(CfbStorage* storage, int useFrozenScreenshot) {
    std::unique_ptr<CfbStream> stream = storage->CreateStream("env");
    if (!stream) {
        LogError("can not open env settings for saving game");
    }
    SaveEnvRecord env;
    env.mDayTime       = gTaskWeather->mDayTime;
    env.mWeatherPhase  = gTaskWeather->mWeatherAngle * 0.15915494580678602; // 1 / 6.2831852
    env.mWeatherTarget = gTaskWeather->mWeatherTarget;
    stream->Write(&env, sizeof(env));

    stream = storage->CreateStream("stat");
    if (!stream) {
        LogError("can not open stat settings for saving game");
    }
    int32 rec[6];
    rec[0] = 6;
    stream->Write(rec, 4);
    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    rec[0]                 = (vehicle->mCarData && vehicle->mCarData->mIsHandbrakeOn) ? 1 : 0;
    rec[1]                 = vehicle->mHeadlightMode;
    rec[2]                 = AreWipersOn();
    rec[3]                 = gRaceOpt3;
    rec[4]                 = gRaceOpt4;
    rec[5]                 = gMenuControls->GetArcarIni();
    stream->Write(rec, sizeof(rec));

    stream = storage->CreateStream("anm");
    if (!stream) {
        LogError("can not open anm param for saving game");
    }
    gTheGame->mModuleRegistry.SaveToStream(stream.get());

    stream = storage->CreateStream("cont");
    if (!stream) {
        LogError("can not open context for saving game");
    }
    WriteSaveThumbnail(stream.get(), 0x48, 0x36, useFrozenScreenshot);
}

// 0x51D880 - сохранить игру под именем. Структура файла профиля
// (составной файл ".\<водитель>.pl1"):
//     корень                   <- OpenFileForPlayer(..., kProfileReadWrite)
//       └ "listofgames"        <- OpenStorage
//           └ "<имя сейва>"    <- CreateStorage        (одно сохранение)
//               ├ "XAI"        <- SaveGameStateToStorage (состояние мира)
//               └ метаданные   <- SaveGameMetadata
// Каждый из трёх отказов завершает игру (LogError).
static void SaveGameByName(const char* name, int useFrozenScreenshot) {
    SyncVehiclesToStateObjects();

    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileReadWrite);
    if (!file) {
        LogError("Unable open file for player.", nullptr);
    }

    std::unique_ptr<CfbStorage> listOfGames = file->OpenStorage("listofgames");
    if (!listOfGames) {
        LogError("old version of format", nullptr);
    }

    std::unique_ptr<CfbStorage> saveStorage = listOfGames->CreateStorage(name);
    if (!saveStorage) {
        LogError("Can not create storage for saving game", nullptr);
    }

    SaveGameStateToStorage(saveStorage.get());
    SaveGameMetadata(saveStorage.get(), useFrozenScreenshot);
}

void QuickSaveGame() {
    if (gMenuControls->GetMultiplayerMode() == 0) {
        SaveGameByName(GetLocaleString(kStrQuickSaveName), 0);
    }
}

// 0x50BCC0. Имя сохранёнки: без лишних пробелов; nullptr, если имя пустое
static char* TrimString(char* str) {
    // Символы, недопустимые в имени элемента файла профиля, выбрасываются
    char* out = str;
    for (const char* in = str; *in; ++in) {
        if (*in != '/' && *in != '\\' && *in != ':' && *in != '!') {
            *out++ = *in;
        }
    }
    *out = '\0';
    return RemoveDoubleSpacesFromString(str);
}
// 0x51DA40. Подложка BackEscSave + кнопки nsave/delgame/save + список сохранёнок +
// поле ввода имени. save недоступна в мультиплеере.
MenuInGameSave::MenuInGameSave(ScreenElement* screen, int /*flag*/)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, gMatrix2Font) {
    SetCursors(GetCursorMask());

    // Локальный SpriteData для поля ввода (цвет текста 5, остальное - дефолт)
    SpriteData boxData;
    boxData.mTextColor = 5;

    // внешний контейнер-подложка "MENU"(4) с текстурой BackEscSave во всех состояниях
    SpriteContainer* backdrop     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscSave.txr" : "m_16\\BackEscSave.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    // кнопки nsave / delgame / save (добавляются прямо в подложку)
    Sprite* nsaveBtn = CreateInGameMenuBtn("nsave", kBtnBack);
    backdrop->AddChild(nsaveBtn);
    {
        int32 oldTop    = nsaveBtn->mRect.top;
        int32 oldBottom = nsaveBtn->mRect.bottom;
        nsaveBtn->mRect.right += 24 - nsaveBtn->mRect.left;
        nsaveBtn->mRect.left   = 24;
        nsaveBtn->mRect.bottom = 769 - oldTop + oldBottom;
        nsaveBtn->mRect.top    = 769;
    }

    Sprite* delgameBtn = CreateInGameMenuBtn("delgame", kBtnDeleteSave);
    backdrop->AddChild(delgameBtn);
    {
        int32 oldTop    = delgameBtn->mRect.top;
        int32 oldBottom = delgameBtn->mRect.bottom;
        delgameBtn->mRect.right += 24 - delgameBtn->mRect.left;
        delgameBtn->mRect.left   = 24;
        delgameBtn->mRect.bottom = 724 - oldTop + oldBottom;
        delgameBtn->mRect.top    = 724;
    }

    Sprite* saveBtn = CreateInGameMenuBtn("save", kBtnSave);
    backdrop->AddChild(saveBtn);
    if (gMenuControls->GetMultiplayerMode()) {
        saveBtn->mIsDisabled = 1;
    }
    {
        int32 oldTop    = saveBtn->mRect.top;
        int32 oldBottom = saveBtn->mRect.bottom;
        saveBtn->mRect.right += 24 - saveBtn->mRect.left;
        saveBtn->mRect.left   = 24;
        saveBtn->mRect.top    = 679;
        saveBtn->mRect.bottom = 679 - oldTop + oldBottom;
    }

    // список сохранёнок
    mSaveGameList                            = new SpriteList("***********", Sprite::kDrawTexture, 160);
    mSaveGameList->mSpriteData[StateDefault] = gDefaultStateDataTmp2;
    mSaveGameList->mSpriteData[StateHover]   = gDefaultStateDataTmp3;
    mSaveGameList->mSpriteData[StateActive]  = gDefaultStateDataTmp6;
    mSaveGameList->mSpriteData[StatePressed] = gDefaultStateDataTmp7;
    SpriteScroll* scroller                   = mSaveGameList->GetScroller();
    scroller->SetSpriteId(kListSaves);
    mSaveGameList->SetSpriteId(kListSaves);
    mSaveGameList->UpdateScroller(10);
    SetupScrollerArrowMasks(scroller, "mup", "mdown");
    {
        int32 oldTop    = mSaveGameList->mRect.top;
        int32 oldBottom = mSaveGameList->mRect.bottom;
        mSaveGameList->mRect.right += 44 - mSaveGameList->mRect.left;
        mSaveGameList->mRect.left   = 44;
        mSaveGameList->mRect.top    = 497;
        mSaveGameList->mRect.bottom = 497 - oldTop + oldBottom;
    }
    {
        int32 oldRight         = scroller->mRect.right;
        int32 oldTop           = scroller->mRect.top;
        int32 oldBottom        = scroller->mRect.bottom;
        int32 oldLeft          = scroller->mRect.left;
        scroller->mRect.left   = -28;
        scroller->mRect.right  = oldRight + (-28 - oldLeft);
        scroller->mRect.top    = 11;
        scroller->mRect.bottom = 11 - oldTop + oldBottom;
    }
    scroller->SetTrackLength(155);
    backdrop->AddChild(mSaveGameList);

    // поле ввода имени сохранёнки
    mSaveGameNameBox                            = new SpriteTextBox(mSaveGameName, 32);
    mSaveGameNameBox->mSpriteData[StateDefault] = boxData;
    mSaveGameNameBox->mSpriteData[StateHover]   = boxData;
    mSaveGameNameBox->mSpriteData[StateActive]  = boxData;
    mSaveGameNameBox->mSpriteData[StatePressed] = boxData;
    mSaveGameNameBox->SetSpriteId(kBoxSaveName);
    mSaveGameNameBox->UpdateRect();
    {
        int32 oldTop    = mSaveGameNameBox->mRect.top;
        int32 oldBottom = mSaveGameNameBox->mRect.bottom;
        mSaveGameNameBox->mRect.right += 44 - mSaveGameNameBox->mRect.left;
        mSaveGameNameBox->mRect.left   = 44;
        mSaveGameNameBox->mRect.top    = 472;
        mSaveGameNameBox->mRect.bottom = 472 - oldTop + oldBottom;
    }
    mSaveGameNameBox->mRect.right = mSaveGameNameBox->mRect.left + 100;
    mSaveGameNameBox->SetFlags(mSaveGameNameBox->GetFlags() | Sprite::kNoHoverActivate);
    backdrop->AddChild(mSaveGameNameBox);

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y
    {
        int32 oldTop    = backdrop->mRect.top;
        int32 oldBottom = backdrop->mRect.bottom;
        backdrop->mRect.right += gBackF2PosX - backdrop->mRect.left;
        backdrop->mRect.left   = gBackF2PosX;
        backdrop->mRect.top    = gBackF2PosY;
        backdrop->mRect.bottom = gBackF2PosY - oldTop + oldBottom;
    }
    mParent->AddChild(backdrop);
}

// 0x51EC80 - фон-скриншот паузы + отрисовка контейнера.
int MenuInGameSave::RenderMenu(GfxSurface* data) {
    return InGameMenuRenderBackdrop(this, data);
}

// 0x51E000. Заполнить список сохранёнок, запомнить режим, показать меню.
void MenuInGameSave::PreloadSaveGames(int mode) {
    mMode = mode;
    mSaveGameList->Reset();
    LoadSaveGamesToSpriteList(gMenuDriver->GetLastDriverName(), mSaveGameList);
    if (!mSaveGameName[0]) {
        const char* activeRow = mSaveGameList->GetActiveRowText();
        if (!activeRow) {
            std::snprintf(mSaveGameName, sizeof(mSaveGameName), "%s", GetLocaleString(kStrQuickSaveName));
        } else {
            std::snprintf(mSaveGameName, sizeof(mSaveGameName), "%s", activeRow);
        }
    }
    ScreenElement::Preload();
}

// 0x51E0D0
void MenuInGameSave::SpriteClicked(int spriteId) {
    if (spriteId > kBtnBack) {
        if (spriteId <= kBoxSaveName) { // save или Enter в поле ввода -> сохранить
            char name[128];
            strcpy(name, mSaveGameName);
            char* trimmed = TrimString(name);
            if (!trimmed || !*trimmed) {
                // пустое имя -> подставить локализованную заглушку, без сохранения
                std::snprintf(mSaveGameName, sizeof(mSaveGameName), "%s", GetLocaleString(kStrQuickSaveName));
                return;
            }
            SaveGameByName(trimmed, 1);
            SetActive();
            PutMouseAt320x240();
            joySendFFBCommand(8);
            if (gPauseScreenshot) {
                delete gPauseScreenshot;
            }
            gPauseScreenshot = nullptr;
            gTheGame->bFlags |= ScreenElement::kScreenShown;
            ResetPagerFlag();
            if (mMode == kAfterSaveMainMenu) {
                ResetGameInterfacesAndVars();
            } else if (mMode == kAfterSaveQuit) {
                gGameApp.mExitRequested = 1;
            } else {
                gTheGame->Preload();
            }
        } else if (spriteId == kBtnDeleteSave) { // удалить выбранную сохранёнку
            const char* text = mSaveGameList->GetActiveRowText();
            DeleteSaveGame(text);
            mSaveGameList->RemoveRow(text);
        }
    } else {
        if (spriteId == kBtnBack || spriteId == kBtnEscape) { // вернуться в меню паузы
            SetActive();
            gInGameLeftMenu->ScreenElement::Preload();
            return;
        }
        if (spriteId == kListSaves) { // выбор строки -> скопировать её текст в поле имени
            const char* text = mSaveGameList->GetActiveRowText();
            if (text) {
                std::snprintf(mSaveGameName, sizeof(mSaveGameName), "%s", text);
            }
        }
    }
}
