#include "ui/menu/movie/ScreenElementMovie.h"

#include "audio/MidiPlayer.h"
#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/Log.h"
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/MirrorObj.h"
#include "graphics/canvas/Canvas.h"
#include "graphics/frame/FrameRenderer.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "io/Joystick.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/menu/MainMenu.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/MenuGameStart.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/menu/ingame/MenuInGameService.h"
#include "ui/menu/ingame/MenuInGameSound.h"

#include <algorithm>
#include <string>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

// 0x6CECA8
ScreenElementMovie* gScreenMovie = nullptr;

// 0x528BA0
ScreenElementMovie::ScreenElementMovie(ScreenElement* src)
    : ScreenElement(src, &ScreenElement::DefaultPos, 0) {
}

// Чёрная заливка кадра под роликом, обрезанная по размеру кадра
static void FillFrame(int32 width, int32 height) {
    const uint32 right  = std::min(static_cast<uint32>(width), gFrameRenderer.GetWidth());
    const uint32 bottom = std::min(static_cast<uint32>(height), gFrameRenderer.GetHeight());
#ifdef KING_TEST_HARNESS
    harness::OnColorClear("R", 0, 0, static_cast<int32>(right), static_cast<int32>(bottom), 0);
#endif
    gCanvas.FillRect({0.0f, 0.0f, static_cast<float>(right), static_cast<float>(bottom)}, 0xFF000000u);
}

// Часть 0x528C20. mFrameIndex здесь - состояние ролика: < 7 идёт, 7 - досмотрен
// (Finish), иное - ничего не делать.
// Широкий экран: кадр 800x600 центрируется (знаковое деление на 2), а весь
// экран перед этим заливается чёрным.
void ScreenElementMovie::Render() {
    if (mPlayer.mFrameIndex < 7) {
        int32 x      = 0;
        int32 y      = 0;
        int32 width  = GetWidth();
        int32 height = GetHeight();
        if (width > 800) {
            x                 = (width - 800) / 2;
            width             = 800;
            y                 = (height - 600) / 2;
            height            = 600;
            const int32 fillH = GetHeight();
            const int32 fillW = GetWidth();
            FillFrame(fillW, fillH);
        }
        if (mPlayer.DecodeFrame(x, y, width, height)) {
            Finish();
        }
    }
}

// Часть 0x528C20. Выход из досмотренного ролика: режимы 0/1 (меню) - вернуть 800x600 и меню,
// 2/3/4 - экран итогов в фазе 0/2/5, 5 - возврат в игру, 6 - интро новой игры.
void ScreenElementMovie::Update() {
    if (mPlayer.mFrameIndex != 7) {
        return;
    }

    mPlayer.Stop();
    mPlayer.Close();
    if (mPlayer.mMode < MoviePlayer::kModeGameOver) {
        gGameApp.AdjustWin(800, 600, kDepth8, GetMenuGraphicsFlags());
        ApplyMenuPalette();
    } else {
        gGameApp.mClearMode = -1;
    }
    gGameApp.mRootScreen->ClearDevice(0);
    gGameApp.mRootScreen->SwapBuffers();
    if (mPlayer.mMode == MoviePlayer::kModeIntro) {
        ValidateLastDriverProfile();
    }

    const int32 mode = mPlayer.mMode;
    if (mode < MoviePlayer::kModeGameOver) {
        gMenuMain->Preload();
    } else if (mode == MoviePlayer::kModeGameOver) {
        gMenuEndGame->Open(MenuEndGame::kResultLost);
    } else if (mode == MoviePlayer::kModeCareerWon) {
        gMenuEndGame->Open(MenuEndGame::kResultWon);
    } else if (mode == MoviePlayer::kModeBankrupt) {
        gMenuEndGame->Open(MenuEndGame::kResultBankrupt);
    } else if (mode == MoviePlayer::kModeInGameClip) {
        if (gMenuControls->GetEnableMusic() && gMenuInGameSound->GetMidiVol() > 5) {
            MidiResume();
        }
        ResetInGameKeyStates();
        ResetPagerFlag();
        gTheGame->Preload();
        gCabChan->bFlags |= ScreenElement::kScreenShown;
        gMirrorObj.Reinstall();
        gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
        joySendFFBCommand(8);
    } else if (mode == MoviePlayer::kModeNewGame) {
        SetupSideBarOffsets(0);
    }
    SetActive();
}

// 0x528FA0
int ScreenElementMovie::ProcessEvents(void* controllerData) {
    const ControllerData* data = static_cast<const ControllerData*>(controllerData);
    if (data->id != platform::kEvChar) {
        return 0;
    }
    if (data->keyPressed != '\r' || mPlayer.mMode != MoviePlayer::kModeDemo) {
        Finish();
    }
    return 1;
}

// 0x528ED0. Возврат - результат виртуального Preload, mFrameIndex зануляется уже
// после него.
void ScreenElementMovie::Play(const char* path, int mode) {
    mPlayer.mMode = mode;

    if (mPlayer.Open(path, MoviePlayer::kPlayStretch)) {
        WriteDebugWarning("avi subsystem error", 0);
    }

    Preload();
    mPlayer.mFrameIndex = 0;
}

// 0x527970. Режимы - MoviePlayer::kMode*. При mode > kModeDemo && mode != kModeNewGame
// ролик идёт поверх игры: каталог принудительно сбрасывается в "." и гасится всё
// внутриигровое (SetActive у ScreenElement переключает активность).
int PlayMovie(const char* movieName, int mode) {
    if (!gScreenMovie) {
        return 0;
    }

    char movieDir[1024];
    IniReadString("INSTALL", "movie", ".", movieDir, sizeof(movieDir), gGameApp.mConfigFileName);

    const bool overGame  = (mode > MoviePlayer::kModeDemo && mode != MoviePlayer::kModeNewGame);
    std::string fileName = overGame ? "." : movieDir;
    fileName += movieName;

    // Проверка "файл вообще есть" - открыть и сразу закрыть
    FILE* probe = FilePath::OpenFile(fileName.c_str(), "rb");
    if (!probe) {
        return 0;
    }
    fclose(probe);

    if (overGame) {
        gTheGame->mMenuInGamePause->SetActive();
        gMenuInGameSound->SetActive();
        gMenuInGameCtrl->SetActive();
        gMenuInGameSave->SetActive();
        gTheGame->ResumeWorld();
        gTheGame->SetActive();
        gMenuInGameMy->SetActive();
        gMenuInGameService->SetActive();
        gMenuInGameGas->SetActive();
        gMenuInGameConnect->SetActive();
        gMirrorObj.Init2();
        gCabChan->SetActive();
        gGameApp.ReapStaleVoices();
        gGameApp.ReapStaleVoices();
        StopAllResourceSounds();
        if (gMenuControls->GetEnableMusic()) {
            MidiPlayerDestroy();
        }
    }

    gScreenMovie->Play(fileName.c_str(), mode);
    return 1;
}
