#include "GameApp.h"

#include "Log.h"
#include "audio/Sound.h"
#include "audio/SoundGlobals.h"
#include "audio/SoundVoice.h"
#include "core/GameClock.h"
#include "core/InstallType.h"
#include "core/Log.h"
#include "core/MainWindow.h"
#include "core/StringCompare.h"
#include "core/SystemCursor.h"
#include "core/TruckConfig.h"
#include "debug/DebugUi.h"
#include "game/ai/AiCheatCode.h"
#include "game/ai/Player.h" // MappedFile / StateDumpFile - отладочный дамп кадра
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/DebugSceneView.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/MirrorObj.h"
#include "graphics/RenderStats.h"
#include "graphics/frame/FrameRenderer.h"
#include "input/GamepadLayout.h"
#include "input/InputDevices.h"
#include "input/InputEvents.h"
#include "input/InputManager.h"
#include "input/InputPoll.h"
#include "input/JoyProfile.h"
#include "input/TouchControls.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Joystick.h"
#include "net/NetSession.h"
#include "platform/Events.h"
#include "platform/Platform.h"
#include "platform/Window.h"
#include "ui/ControllerData.h"
#include "ui/Font.h" // Font + DrawMenuText (отладочный оверлей DrawDebugInfo)
#include "ui/GraphicsSettingsWindow.h"
#include "ui/ScreenSprite.h"
#include "ui/hud/HudDraw.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/Map.h"
#include "ui/menu/MainMenu.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGameStart.h" // OpenRecordReplayFile
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/RaceFrameResize.h"
#include "ui/menu/movie/ScreenElementMovie.h" // PlayMovie
#include "ui/sprite/Sprite.h"

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// 0x696770 - объект приложения
GameApp gGameApp("truck.ini");

TheGame* gTheGameInstance = nullptr; // 0x6974E4

Texture* gScreen2Tex = nullptr;      // 0x696D3C

// Приложение простаивает: OnIdle ставит 1 в холостой ветке и 0 на время кадра
int32 gAppIsIdle = 0;                                   // 0x721794

int32 gConsoleEnabled = 0;                              // 0x721788

int32 gPadButtonHeld[input::kDeviceKeyCount]      = {}; // 0x696B28
float gPadButtonPressTime[input::kDeviceKeyCount] = {}; // 0x696930

namespace {

// Углы POV для кодов направлений: вверх, влево, вниз, вправо
const uint32 kPovDirAngles[input::kJoyPovDirCount] = {0, 27000, 18000, 9000};

// Ось геймпада после отклика: стики -1..1, курки 0..1
float PadAxisResponse(const JoyState& state, int32 padAxis) {
    const float raw = static_cast<float>(state.mPadAxis[padAxis] * gAxisScale);
    if (padAxis >= platform::kPadAxisLeftTrigger) {
        return ApplyTriggerResponse(raw);
    }
    return ApplyStickResponse(raw);
}

bool IsDeviceKeyPressed(const JoyState& state, const JoyDeviceCaps* caps, int32 code) {
    using namespace input;
    if (code < kCodeJoyPovFirst) {
        return (state.mButtons[code - kCodeJoyButtonFirst] & JoyState::kButtonDown) != 0;
    }
    if (code < kCodeJoyEnd) {
        // Диагонали POV не дают ничего. С kPovCentered сравниваются только младшие 16 бит, углы - полным значением
        const uint32 pov = state.mPov[0];
        if (caps->mNumPovs == 0 || gCurrentInputDevice.mPovBindingsEnabled == 0 || static_cast<uint16>(pov) == JoyState::kPovCentered) {
            return false;
        }
        return pov == kPovDirAngles[code - kCodeJoyPovFirst];
    }
    if (code < kCodePadTriggerFirst) {
        return (state.mPadButtons[code - kCodePadFirst] & JoyState::kButtonDown) != 0;
    }
    if (code < kCodePadStickFirst) {
        return IsPadAxisPressed(PadAxisResponse(state, platform::kPadAxisLeftTrigger + (code - kCodePadTriggerFirst)));
    }
    const int32 stick      = (code - kCodePadStickFirst) / 4;
    const int32 dir        = (code - kCodePadStickFirst) % 4;
    const bool vertical    = dir == kStickUp || dir == kStickDown;
    const float response   = PadAxisResponse(state, 2 * stick + (vertical ? 1 : 0));
    const bool negativeDir = dir == kStickUp || dir == kStickLeft;
    return IsPadAxisPressed(negativeDir ? -response : response);
}

// Кнопки устройства -> gKeyEntries. Нажатие пишется в таблицу клавиш только на фронте; отпускание
// отложено на 0.03 с после последнего кадра удержания и только у записи, задействованной в привязках
void UpdateDeviceKeys(const JoyState& state, float now) {
    const JoyDeviceCaps* const caps = gJoyDeviceCaps;
    for (int32 i = 0; i < input::kDeviceKeyCount; ++i) {
        KeyEntry& entry = gKeyEntries[input::DeviceKeyCode(i)];
        if (IsDeviceKeyPressed(state, caps, input::DeviceKeyCode(i))) {
            if (gPadButtonHeld[i] == 0) {
                entry.pressed = 1;
            }
            gPadButtonHeld[i]      = 1;
            gPadButtonPressTime[i] = now;
        } else {
            gPadButtonHeld[i] = 0;
            if (entry.used && static_cast<double>(now) - static_cast<double>(gPadButtonPressTime[i]) > 0.3) {
                entry.pressed = 0;
            }
        }
    }
}

// Оси устройства -> gAxisEntries по слотам. Курок ложится на ось как полный
// ход: отпущен -1, выжат +1.
void UpdateDeviceAxes(const JoyState& state) {
    const JoyDeviceCaps* const caps = gJoyDeviceCaps;
    for (int32 slot = 0; slot < input::kAxisSlotCount; ++slot) {
        bool enabled = false;
        double value = 0.0;
        if (slot < input::kJoyAxisSlotCount) {
            enabled = caps->mAxisEnabled[slot] != 0;
            value   = (slot < 6 ? state.mAxis[slot] : state.mSlider[slot - 6]) * gAxisScale;
        } else {
            const int32 padAxis = slot - input::kJoyAxisSlotCount;
            const float result  = PadAxisResponse(state, padAxis);
            enabled             = caps->mKind == platform::JoyDeviceKind::Gamepad;
            value               = padAxis >= platform::kPadAxisLeftTrigger ? 2.0 * result - 1.0 : result;
        }

        AxisEntry& entry = gAxisEntries[slot];
        if (!enabled) {
            entry.value = 0.0f;
            continue;
        }
        if (entry.inverted != 0) {
            value = -value;
        }
        if (!(value >= -1.0)) { // NaN уходит в нижний кламп
            entry.value = -1.0f;
        } else {
            entry.value = static_cast<float>(value > 1.0 ? 1.0 : value);
        }
    }
}

} // namespace

// 0x5FD120 - удаление устаревших голосов кадра
void GameApp::ReapStaleVoices() {
    if (!gAudioInitialized) {
        return;
    }
    for (Sound** s = gResSounds; s < gResSounds + 32; ++s) {
        Sound* snd = *s;
        if (snd && snd->mVoiceSlot != -1 && snd->mVoiceGeneration != gVoiceGeneration && !snd->mPlayFlag) {
            SoundVoice_Stop(snd->mVoiceSlot);
            snd->mVoiceSlot = -1;
            snd->mIsPlaying = 0;
            *s              = nullptr;
        }
    }
    SoundVoice::GC();
    ++gVoiceGeneration;
}

// 0x5B62C0 - точка внутри прямоугольника, границы включительно
static bool RectAreCoordsIn(const Rect* rect, int32 x, int32 y) {
    if (x < rect->left) {
        return false;
    }
    if (x > rect->right) {
        return false;
    }
    if (y < rect->top) {
        return false;
    }
    return y <= rect->bottom;
}

// 0x5E1C00 - экранный элемент под координатами. Обход от хвоста списка назад по mPrev:
// верхний элемент побеждает в hit-тесте
ScreenElement* GameApp::GetElementOnCoords(int32 x, int32 y) {
    ScreenElement* element = mScreenListTail;
    Rect window            = {0, 0, 0, 0};
    while (element) {
        if (element->bFlags & ScreenElement::kScreenVisible) {
            const Rect surfaceRect = element->pGraphicsData->GetWindowRect();
            window                 = surfaceRect;
            if (RectAreCoordsIn(&window, x, y)) {
                return element;
            }
        }
        element = static_cast<ScreenElement*>(element->mPrev);
    }
    return nullptr;
}

// 0x5DD3D0 - цикл сообщений отдаёт сюда управление при пустой очереди. Возврат всегда 1, поэтому
// кадры идут непрерывно. После запроса выхода mFrameEnabled остаётся 0, и следующий OnIdle
// только выставит gAppIsIdle
int GameApp::OnIdle(int32 /*idleCount*/) {
    if (mFrameEnabled == 0) {
        gAppIsIdle = 1;
        return 1;
    }
    gAppIsIdle    = 0;
    mFrameEnabled = 0; // guard опускается до кадра
    ApplyGraphicsSettingsChanges();
    ProcessFrame();
    if (mExitRequested != 0) {
        DestroyScreenElements();
        platform::DestroyMainWindow();
        return 1;
    }
    mFrameEnabled = 1; // guard поднимается после кадра
    return 1;
}

// 0x4E1330 - id команды FFB в код руля: 0 -> 4 (глушение), иначе 8 (возобновление)
static void JoySendFFBCommandId(int32 id) {
    if (id) {
        joySendFFBCommand(8);
    } else {
        joySendFFBCommand(4);
    }
}

// 0x4E0DD0 - слот +0xAC игровой vtable. Сумма считается в double, в gFixedStepTime пишется float
void GameApp::ProcessGamepad() {
    if (gFixedStepMs != 0) {
        gFixedStepTime = static_cast<float>(static_cast<double>(gFixedStepMs) * 0.001 + static_cast<double>(gFixedStepTime));
    } else {
        gFixedStepTime = static_cast<float>(gTheGame->mTimePassed);
    }

    if (!gViewerInstance) {
        return;
    }
    Vehicle* const attached = gViewerInstance->mAttachedVehicle;
    if (!attached) {
        return;
    }
    // Валидация возможно протухшего указателя обходом глобального списка
    if (!FindVehicleInList(attached)) {
        return;
    }
    CarVBase* const car = gViewerInstance->mAttachedVehicle->mCarData;
    if (!car) {
        return;
    }
    if (car->mCabState.mIsPlayerDriven == 1 && (gTheGame->bFlags & ScreenElement::kScreenVisible) != 0) {
        gViewerInstance->ProcessPlayerInput();
    }
}

// Время прошлого отладочного кадра (мс) и дельта кадра; дельту никто не читает
static double gDebugPrevFrameTime = 0.0; // 0x7217B8
static double gDebugFrameDelta    = 0.0; // 0x7217B0

// Счётчик кадров в левом верхнем углу: среднее за полсекунды
static void DrawFpsCounter(GameApp* app) {
    static double windowStart = 0.0;
    static int32 frames       = 0;
    static int32 shown        = 0;
    if (!app->mShowFps || !app->mRootScreen || !app->mMenuFont) {
        return;
    }
    const double now = GameTimeMs();
    ++frames;
    if (now - windowStart >= 500.0) {
        shown       = static_cast<int32>(frames * 1000.0 / (now - windowStart) + 0.5);
        frames      = 0;
        windowStart = now;
    }
    char text[32];
    sprintf(text, "%d fps", shown);
    DrawMenuText(app->mRootScreen->pGraphicsData, 8, GetTopOverlayTop() + 10, app->mMenuFont, text, 7, 0);
}

// 0x5E1C90 - отладочный оверлей таймингов (truck.ini [RENDER] statistic) и покадровая съёмка в .\F7DIR
static void DrawDebugInfo(GameApp* app) {
    // kAppStatistic - сам оверлей таймингов, kAppStatisticFull - дополнительная
    // построчная статистика экранных элементов (проверяется парой ниже)
    if ((app->mStateFlags & GameApp::kAppStatistic) != 0 && app->mRootScreen != nullptr && app->mMenuFont != nullptr) {
        const double now        = GameTimeMs();
        const double frameDelta = now - gDebugPrevFrameTime;
        gDebugFrameDelta        = frameDelta;
        double delta            = frameDelta;
        if (!(delta >= 1.0)) { // NaN уходит в кламп
            delta = 1.0;
        }

        int32 rowY       = app->mHeight - 20;
        Font* const font = static_cast<Font*>(app->mMenuFont);
        char text[64];

        sprintf(text, "%d", static_cast<int32>(delta));
        DrawMenuText(app->mRootScreen->pGraphicsData, 50, rowY, font, text, 5, 0);

        sprintf(text, "%d", gD3DTexSize);
        DrawMenuText(app->mRootScreen->pGraphicsData, 100, rowY + 9, font, text, 5, 0);

        DrawHLine(app->mRootScreen->pGraphicsData, rowY, 100, static_cast<int32>(delta * app->mScaleTime) + 100, SurfaceColor::Index(7));
        DrawHLine(app->mRootScreen->pGraphicsData, rowY - 1, 100, static_cast<int32>(delta * app->mScaleTime) + 100, SurfaceColor::Index(7));
        DrawHLine(app->mRootScreen->pGraphicsData, rowY - 2, 100, static_cast<int32>(delta * app->mScaleTime) + 100, SurfaceColor::Index(7));

        sprintf(text, "%d fps,%d xres,%d yres", static_cast<int32>(1000.0 / delta), gGameApp.mWidth, gGameApp.mHeight);
        DrawMenuText(app->mRootScreen->pGraphicsData, 50, rowY - 10, font, text, 7, 0);

        if ((app->mStateFlags & (GameApp::kAppStatistic | GameApp::kAppStatisticFull)) == (GameApp::kAppStatistic | GameApp::kAppStatisticFull)) {
            // Каждый элемент с kScreenPresent, кроме текущего главного, дорисовывает свой блок статистики
            // и возвращает новую строку
            for (ScreenElement* e = app->mScreenListHead; e;
                 e                = static_cast<ScreenElement*>(e->mNext)) {
                if ((e->bFlags & ScreenElement::kScreenPresent) != 0 && e != app->mRootScreen) {
                    rowY = e->DrawProfilerStats(app->mRootScreen, rowY - 20);
                }
            }
        }

        gDebugPrevFrameTime = now;
    }

    // Съёмка последовательности в .\F7DIR. mRootScreen здесь не проверяется: без корневого экрана -
    // разыменование нуля
    if (gMakeScreenSeq && gScreenSeqCount < 9999) {
        char dir[20];
        char filename[128];
        sprintf(dir, "%s\\", ".\\F7DIR");
        FilePath::MakeDirectory(".\\F7DIR");
        sprintf(filename, "%sphoto%04d.tga", dir, gScreenSeqCount);
        FILE* f = FilePath::OpenFile(filename, "wb");
        WriteScreenshot(app->mRootScreen->pGraphicsData, f);
        fclose(f);
        ++gScreenSeqCount;
    }
}

// Состояние оверлея паузы: был ли хотя бы один паузный кадр; снимок снят чужим (MenuInGamePause::Preload)
// и освобождать его нельзя; mGamePause прошлого вызова - для детекта фронта паузы
static int32 gPauseOverlayRan  = 0; // 0x6CED5C
static int32 gPauseShotForeign = 0; // 0x6CED60
static int32 gPauseWasPaused   = 0; // 0x6CED64

// 0x50C250 - оверлей паузы: на первом паузном кадре гасит клавиши и снимает экран, дальше рисует
// снимок и маску "PAUSE", на выходе из паузы освобождает снимок, если снимал его сам
static void DrawPauseOverlay() {
    if (gGameApp.mGamePause != 0) {
        if (gPauseScreenshot == nullptr) {
            ResetInGameKeyStates();
            DoScreenshot(&gPauseScreenshot);
            gPauseShotForeign = 0; // снимок наш - освободим сами
        } else if (gPauseWasPaused == 0) {
            // Пауза только что включилась, а снимок уже был: его сделал
            // MenuInGamePause::Preload - освобождать его нам нельзя
            gPauseShotForeign = 1;
        }

        ScreenElement* const screen = gGameApp.mRootScreen;
        GfxSurface* const surface   = screen->pGraphicsData;

        if (gPauseScreenshot != nullptr) {
            DrawFrameSnapshot(gPauseScreenshot);
        }
        if (gPauseMask != nullptr) {
            const int32 x = (screen->GetWidth() - gPauseMask->mWidth) / 2;
            const int32 y = (screen->GetHeight() - gPauseMask->mHeight) / 2;
            DrawMask2(surface, x, y, gPauseMask, 0);
        }

        gPauseOverlayRan = 1;
        gPauseWasPaused  = gGameApp.mGamePause;
        return;
    }

    // Паузы нет
    if (gPauseScreenshot == nullptr || gPauseOverlayRan == 0) {
        gPauseWasPaused = gGameApp.mGamePause; // в этой ветке всегда 0
        return;
    }
    gPauseOverlayRan = 0;
    if (gPauseShotForeign == 0) {
        CloseFrozenPause();
    }
    gPauseShotForeign = 0;
    gPauseWasPaused   = gGameApp.mGamePause;
}

// 0x4E0E70 - слот +0xB0 игровой vtable: HUD, отладочный и паузный оверлеи
void GameApp::Draw2D() {
    DrawFrameOverlays();
    DrawTheHud();
}

void GameApp::DrawFrameOverlays() {
    DrawDebugInfo(this);
    DrawFpsCounter(this);
    DrawPauseOverlay();

    // Первые два тика сессии экран заливается индексом палитры 0: мир ещё не построен
    if (gViewerInstance && gMenuControls->GetTheGame()->mTaskManager.mTickCount < 2) {
        Rect rect;
        rect.left   = 0;
        rect.top    = 0;
        rect.right  = mWidth;
        rect.bottom = mHeight;
        // flags = 2 - заливка прямоугольника цветом 0
        DrawSpriteState(mRootScreen->pGraphicsData, &rect, 2, SpriteData {});
    }
}

// Отметки времени ввода читаются по дорожке часов рендера: число событий в кадре не
// должно сдвигать время расчёта
static double InputTimeMs() {
    const ClockTrackScope clock(platform::ClockTrack::Render);
    return GameTimeMs();
}

void GameApp::PollDeviceInput() {
    ReleaseUnboundKeys(gKeyEntries); // 0x4E0F16

    // Отметка времени в десятых долях секунды
    const float now = static_cast<float>(InputTimeMs() * 0.01);

    gTouchControls.Update();
    if (gInputDevicesReady) {
        JoyState state {};
        if (joyReadState(&state, 0) == 0) {
            UpdateDeviceKeys(state, now);
            UpdateDeviceAxes(state);
        }
    }
}

// 0x5E1FB0 - драйвер кадра, слот +0xA4 vtable семейства GameApp
void GameApp::DrawFrame() {
    gTestInfoCount = 0;

    // Сброс mmap-дампа и метка начала кадра; mPos обнуляется до проверки буфера
    if (gConsoleEnabled) {
        MappedFile& dump = gStateDumpFile;
        dump.mPos        = 0;
        if (dump.mMappedData) {
            std::memset(dump.mMappedData, 0, dump.mSize);
        }
        dump.WriteString("\n\nBEGIN FRAME\n");
    }

    // Ввод кадра. Опрос идёт до раздачи событий: он гасит клавиши одного нажатия, и
    // обратный порядок стёр бы нажатие раньше, чем его увидит расчёт
    PollDeviceInput();
    if (mInputScreen) {
        ProcessInputEvents();
    }
    // Время кадра для профайлера не включает ввод: его обработчик может загрузить уровень
    const double renderStart = GameTimeMs();

    if (mGamePause == 0) {
        // Обычный кадр: расчёт всех экранов, затем отрисовка
        // Перерисовка не двигает игру, и ввод игрока в ней не читается
        if (!gTheGame || !gTheGame->mRedrawOnly) {
            ProcessGamepad();
        }
        UpdateScreenElements();

        gFrameRenderer.BeginGameFrame();
        mRootScreen->SetupViewport();
        mRootScreen->ClearDevice(mClearMode);
        gClearTime = static_cast<float>(GameTimeMs() - renderStart);

        if (gConsoleEnabled) {
            gStateDumpFile.WriteString("BEGIN EXECUTE\n");
        }

        // Прогон экранных элементов, кроме текущего главного: сначала трёхмерные виды, затем остальные
        RenderScreenElements(true);
        // Верхнее зеркало - тот же гейт, что у его вывода в HUD (DrawMapAndEtc)
        if (mInputScreen == gTheGame) {
            gMirrorObj.RenderTopMirror();
            gDebugSceneView.Render();
        }
        gFrameRenderer.EndScene();
        RenderScreenElements(false);

        if (gConsoleEnabled) {
            gStateDumpFile.WriteString("END EXECUTE\n");
        }

        mRootScreen->SetupViewport(); // второй раз
        Draw2D();
        gDebugSceneView.Present();
        // Пауза учтена: её длительность уже вычел GameBase
        mPauseDurationMs = 0.0;
    } else {
        // В паузе рисуется только 2D-накладка: без clear, ProcessGamepad и цикла элементов
        mRootScreen->SetupViewport();
        Draw2D();
    }
    gGraphicsDevice.MarkFrameComplete();
    CompleteRaceFrameResize();

    DrawHudAfterInput();
    WriteRequestedPhoto();
    if (mInputScreen) {
        DrawCursor();
    }

    if (gConsoleEnabled) {
        gStateDumpFile.WriteString("END FRAME\n");
    }

    // Отладочный второй clear за кадр, поверх курсора
    if (gRenderStateFlags & kRenderAntialias) {
        mRootScreen->ClearDevice(mClearMode);
    }

    const double swapStart = GameTimeMs();
    if (!(mStateFlags & kAppNoPresent)) {
        mRootScreen->SwapBuffers();
    }
    gSwapTime = static_cast<float>(GameTimeMs() - swapStart);

    // Кольцо отложенного удаления: хвост догоняет голову по модулю 10
    while (mPendingRemoveTail != mPendingRemoveHead) {
        RemoveSprite(static_cast<ScreenSprite*>(mPendingRemove[mPendingRemoveTail]));
        mPendingRemoveTail = (mPendingRemoveTail + 1) % 10;
    }

    // Запрошенный размер разошёлся с текущим - пересоздать графику
    if (mWidth != mRequestedWidth || mHeight != mRequestedHeight) {
        ReinitGraphics(mRequestedWidth, mRequestedHeight, mDepth, static_cast<int32>(mDrawFlags));
    }
}

void GameApp::UpdateScreenElements() {
    for (ScreenElement* e = mScreenListHead; e; e = static_cast<ScreenElement*>(e->mNext)) {
        if ((e->bFlags & ScreenElement::kScreenVisible) && e != mRootScreen) {
            e->Update();
        }
    }
}

void GameApp::RenderScreenElements(bool sceneViews) {
    bool overlaySeen = false;
    for (ScreenElement* e = mScreenListHead; e;
         e                = static_cast<ScreenElement*>(e->mNext)) {
        if (!(e->bFlags & ScreenElement::kScreenVisible) || e == mRootScreen) {
            continue;
        }
        if (e->IsSceneView() != sceneViews) {
            overlaySeen = overlaySeen || !e->IsSceneView();
            continue;
        }
        // Трёхмерные виды рисуются до 2D: вид после 2D-элемента в списке поменял бы порядок кадра
        if (sceneViews && overlaySeen) {
            DebugLog("RenderScreenElements: scene view after an overlay element");
        }
        const double elemStart = GameTimeMs();
        e->SetupViewport();
        e->setupTime = GameTimeMs() - elemStart;
        e->Render();
        // Между двумя выборками таймера нет работы, поэтому unkTime - шум около нуля
        const double afterRender = GameTimeMs();
        const double now         = GameTimeMs();
        e->unkTime               = now - afterRender;
        e->drawTime              = now - elemStart;
    }
}

void GameApp::ProcessInputEvents() {
    // ev объявлена вне цикла: при mSuppressInputPump != 0 событие не
    // выбирается, и цикл работает с прежним содержимым
    ControllerData ev {};
    int32 ringEmpty = 1;
    for (;;) {
        // mSuppressInputPump гасит весь насос: если его взвести внутри обработки события, ringEmpty
        // останется 0 и то же ev будет обрабатываться бесконечно
        if (mSuppressInputPump == 0) {
            ringEmpty = PopInputEvent(&ev);
        }
        if (ringEmpty) {
            break;
        }
        // kEvLButtonDblClk уходит в клавиатурную ветку default, а не в мышиную
        switch (ev.id) {
            case platform::kEvLButtonDown:
            case platform::kEvLButtonUp:
            case platform::kEvRButtonDown:
            case platform::kEvRButtonUp:
                ringEmpty      = 0;
                mLastInputTime = InputTimeMs();
                [[fallthrough]];
            case platform::kEvMouseMove: {
                mLastInputTime         = InputTimeMs();
                const int32 stateFlags = mStateFlags; // снимок до вызовов
                if (stateFlags & kAppMouseSmoothing) {
                    // Сглаживание: среднее прежней и новой координаты с усечением к нулю
                    mMousePosX = static_cast<int32>(
                        (static_cast<double>(mMousePosX) + static_cast<double>(ev.x)) * 0.5);
                    mMousePosY = static_cast<int32>(
                        (static_cast<double>(mMousePosY) + static_cast<double>(ev.y)) * 0.5);
                    // В событие уходят только младшие 16 бит, без клампа
                    ev.x = static_cast<int16>(mMousePosX);
                    ev.y = static_cast<int16>(mMousePosY);
                } else {
                    mMousePosX = ev.x;
                    mMousePosY = ev.y;
                }
                ScreenElement* target = nullptr;
                if (stateFlags & kAppMouseToInputScreen) {
                    target = mInputScreen;
                } else {
                    target = GetElementOnCoords(mMousePosX, mMousePosY);
                }
                if (!target) {
                    continue;
                }
                if (mGamePause != 0) {
                    continue;
                }
                // Координаты события приводятся к системе корневой поверхности
                target->pGraphicsData->ClientToParent(&ev.x, &ev.y);
                target->ProcessEvents(&ev);
                continue;
            }
            default: { // клавиатура и kEvLButtonDblClk
                mInputScreen->pGraphicsData->ClientToParent(&ev.x, &ev.y);
                if (!(mStateFlags & (kAppNoPresent | kAppGameKeysLocked)) && ev.id == platform::kEvKeyDown) {
                    mLastInputTime  = InputTimeMs();
                    const int16 key = ev.keyPressed;
                    if (key == platform::kKeyPause && gNetSession.mIsOn) {
                        // В сетевой игре паузы нет
                    } else if (key == platform::kKeyPause) {
                        mGamePause ^= 1;
                        if (mGamePause != 0) {
                            JoySendFFBCommandId(0);           // глушим FFB
                            mPauseDurationMs = InputTimeMs(); // отметка начала
                        } else {
                            JoySendFFBCommandId(1);           // возвращаем FFB
                            mPauseDurationMs = InputTimeMs() - mPauseDurationMs;
                        }
                    } else if (mGamePause != 0) {
                        ProcessCheatcode(key);
                    }
                }
                // Alt+F4
                if (ev.id == platform::kEvSysKeyDown && ev.keyPressed == platform::kKeyF4) {
                    OnAltF4();
                }
                // Зовётся на каждом клавиатурном событии: F6 при живом Viewer проверяет сама MakeScreenshot,
                // иначе событие уходит в DispatchKeyEvent
                MakeScreenshot(&ev);
                continue;
            }
        }
    }
}

void GameApp::DrawCursor() {
    // Курсор поверх кадра
    if (!(mInputScreen->bFlags & ScreenElement::kScreenCursor)) {
        platform::HideSystemCursor();
        return;
    }
    GfxSurface* surface = mRootScreen->pGraphicsData;
    // Вьюпорт выставляется до проверки kAppNoPresent, даже если курсор рисоваться не будет
    surface->SetupViewport();

    MenuMouse* cursor = nullptr;
    if (mStateFlags & kAppMouseToInputScreen) {
        cursor = mInputScreen->cursor;
    } else {
        ScreenElement* under = GetElementOnCoords(mMousePosX, mMousePosY);
        cursor               = under ? under->cursor : nullptr;
    }

    if (mStateFlags & kAppNoPresent) {
        platform::HideSystemCursor();
        return;
    }
    if (cursor && !DebugUiDrawsCursor() && gSystemCursor.Show(cursor->mask, cursor->x, cursor->y)) {
        return;
    }
    platform::HideSystemCursor();
    if (cursor) {
        DrawMask2(surface, mMousePosX - cursor->x, mMousePosY - cursor->y, cursor->mask, 0);
        return;
    }
    // Перекрестье: без маски рисуем линиями
    const int32 h = mCrosshairHalfSize;
    const int32 x = mMousePosX;
    const int32 y = mMousePosY;
    if (h > 3) {
        DrawHLine(surface, y + 1, x - h, x + h + 1, SurfaceColor::Index(5));
        DrawHLine(surface, y, x - h, x + h + 1, SurfaceColor::Index(5));
        DrawVLine(surface, x + 1, y - h, y + h + 1, SurfaceColor::Index(5));
        DrawVLine(surface, x, y - h, y + h + 1, SurfaceColor::Index(5));
    } else {
        DrawHLine(surface, y, x - h, x + h, SurfaceColor::Index(5));
        DrawVLine(surface, x, y - h, y + h, SurfaceColor::Index(5));
    }
}

// 0x5E3040 - запомнить позицию курсора и продублировать её системе
void GameApp::SetMousePos(int x, int y) {
    mMousePosX = x;
    mMousePosY = y;
    WinSetCursorPosition(x, y);
}

// 0x4E2588
void SetupSinTableAndOthers(TheGame* game) {
    gTheGameInstance = game;

    for (int i = 0; i < 360; i++) {
        gSinTable[i] = static_cast<float>(sin((i * 3.1415926 + i * 3.1415926) / 360.0));
    }
}

// 0x5E4190
ScreenElement* GameApp::AddScreenElement(ScreenElement* element) {
    if (mScreenListTail) {
        element->InsertAfter(mScreenListTail);
        mScreenListTail = element;
    } else {
        mScreenListHead = element;
        mScreenListTail = element;
    }
    return element;
}

// 0x5E40C0
void GameApp::SetTheGame(TheGame* game) {
    AddScreenElement(game);
    mInputScreen = game;
    mTheGame     = game;
}

// 0x5E4170
ScreenSprite* GameApp::AddSprite(ScreenSprite* sprite) {
    AddScreenElement(sprite);
    return sprite;
}

// 0x5E41D0
ScreenElement* GameApp::SetInputScreen(ScreenElement* screen) {
    ScreenElement* const prev = mInputScreen;
    mInputScreen              = screen;
    return prev;
}

// Игровые слоты vtable 0x64D830

// 0x6D20A8 / 0x6D20AC / 0x6D20B0 / 0x6D20B4 - SLTURBINE / SLRECOVER / SLREPAIR /
// SLFILLUP; 0x6CEDB4 - SLMAP
static int32& gCheatTurbine = gCodeFlags[1];
static int32& gCheatRecover = gCodeFlags[2];
static int32& gCheatRepair  = gCodeFlags[3];
static int32& gCheatFillUp  = gCodeFlags[4];
// 0x6F2C74 / 0x6F3500 - набранный в паузе префикс чит-кода и его длина
static char gCheatInput[0x40]  = {};
static int32 gCheatInputLength = 0; // 0x6F3500
// Номер следующего снимка экрана
// 0x6F34FC; -1 - номер ещё не выбран по содержимому папки
static int32 gScreenshotCounter          = -1;
static const char kScreenshotDirectory[] = ".\\screenshots";

// 0x67B760 - коды в порядке таблицы. Индекс 4 - общий литерал "DRIVER"; у него
// и у MINESOFF (9) действия нет, набор только сбрасывает ввод
static const char* const kCheatCodes[10] = {"SLREPAIR", "SLTURBINE", "SLRECOVER", "SLFILLUP", "DRIVER", "SLMAP", "SLROADS", "SLLOTTERY", "SLALLCHEATS", "MINESOFF"};
enum : int32 {
    kCheatRepair  = 0,
    kCheatTurbine = 1,
    kCheatRecover = 2,
    kCheatFillUp  = 3,
    kCheatSlMap   = 5,
    kCheatRoads   = 6,
    kCheatLottery = 7,
    kCheatAll     = 8,
};

// 0x576480 - дописать символ к вводу и сверить с кодами: префикс кода - ждать дальше,
// полный код - применить и сбросить ввод, иначе сбросить ввод
static void CheckCheatCodeChar(char key) {
    gCheatInput[gCheatInputLength] = key;
    ++gCheatInputLength;
    gCheatInput[gCheatInputLength] = '\0';

    int32 index = 0;
    while (strncmp(kCheatCodes[index], gCheatInput, gCheatInputLength) != 0) {
        ++index;
        if (index >= 10) {
            gCheatInputLength = 0;
            return;
        }
    }
    if (static_cast<int32>(strlen(kCheatCodes[index])) != gCheatInputLength) {
        return;
    }
    switch (index) {
        case kCheatRepair:
            gCheatRepair = 1;
            break;
        case kCheatTurbine:
            gCheatTurbine = 1;
            break;
        case kCheatRecover:
            gCheatRecover = 1;
            break;
        case kCheatFillUp:
            gCheatFillUp = 1;
            break;
        case kCheatSlMap:
            gCheatSlMap = 1;
            break;
        case kCheatRoads:
            aiCheatCode(kAiCheatClearObstacles);
            break;
        case kCheatLottery:
            aiCheatCode(kAiCheatLottery);
            break;
        case kCheatAll:
            gCheatRepair  = 1;
            gCheatTurbine = 1;
            gCheatRecover = 1;
            gCheatFillUp  = 1;
            gCheatSlMap   = 1;
            aiCheatCode(1);
            aiCheatCode(kAiCheatClearObstacles);
            aiCheatCode(kAiCheatLottery);
            gMinesOff = 1;
            break;
        default:
            break;
    }
    gCheatInputLength = 0;
}

// 0x5695E0 - кадр (слот +0xA4), затем отложенные запросы игры
void GameApp::ProcessFrame() {
    DrawFrame();
    DebugUiRunRequests();
    ProcessFrameRequests();
}

// Запросы, которые расчёт и ввод ставят посреди кадра, исполняются между кадрами: ролик
// "\trirr.bne", выход в меню, конец сессии
void GameApp::ProcessFrameRequests() {
    if (gPendingMovieRequest) {
        PlayMovie("\\trirr.bne", MoviePlayer::kModeGameOver);
        gPendingMovieRequest = 0;
    }
    const bool gameRan          = gTheGame->mUpdatedThisFrame;
    gTheGame->mUpdatedThisFrame = false;
    if (gTheGame->mExitToMenuPending) {
        gTheGame->mExitToMenuPending = 0;
        if (mSoundEnabled) {
            ReapStaleVoices();
        }
        ResetGameInterfacesAndVars();
        // Уровень снят: запрос конца сессии этого же кадра исполнять не на чем
        gTheGame->mSessionEndPending   = 0;
        gTheGame->mReplayReopenPending = false;
        return;
    }
    if (!gTheGame->mSessionEndPending) {
        return;
    }
    // Рестарт при записи и воспроизведении: задачи старой сессии снимаются, файл реплея
    // открывается заново
    if (gTheGame->mReplayReopenPending) {
        gTheGame->mReplayReopenPending = false;
        if (gMenuControls->GetRecordPlayState()) {
            // Без задач подгрузку некому закончить, а конец сессии ждёт её простоя
            if (gTheGame->mBackgroundLoader) {
                gTheGame->mBackgroundLoader->CompletePending();
            }
            gTheGame->ClearTasks();
            gViewerInstance = nullptr;
            OpenRecordReplayFile();
        }
    }
    if (gMenuControls->GetMultiplayerMode()) {
        gTheGame->OnSessionEnd();
        gTheGame->mSessionEndPending = 0;
        return;
    }
    // Сессия пересоздаётся только в кадре, где игра считалась: не под меню, не на паузе
    if (gameRan) {
        gTheGame->EndSessionIfIdle();
    }
}

// 0x4E1ED0 - Alt+F4: запрос выхода
void GameApp::OnAltF4() {
    mExitRequested = 1;
}

// 0x4E1FA0
void GameApp::ProcessCheatcode(int32 key) {
    CheckCheatCodeChar(static_cast<char>(key));
}

// 0x5763D0 - F6 при живом Viewer: щелчок затвора и снимок экрана в .\screenshots,
// иначе событие уходит базовому разбору. Номер снимка - следующий за наибольшим в папке
void GameApp::MakeScreenshot(ControllerData* event) {
    if (!gViewerInstance || event->id != platform::kEvKeyDown || event->keyPressed != platform::kKeyF6) {
        DispatchKeyEvent(event);
        return;
    }
    Sound* const sound = NamedResourceStorage::GetByName<Sound>("photoSound");
    if (sound) {
        sound->Play(1.0f, 1.0f);
    }
    mPhotoRequested = true;
}

void GameApp::WriteRequestedPhoto() {
    if (!mPhotoRequested) {
        return;
    }
    mPhotoRequested = false;
    FilePath::MakeDirectory(kScreenshotDirectory);
    if (gScreenshotCounter < 0) {
        gScreenshotCounter = 0;
        for (const FileEntry& entry : FilePath::ListFiles(kScreenshotDirectory, "ddphoto*.*")) {
            const int32 number = std::atoi(entry.mName.c_str() + std::strlen("ddphoto"));
            gScreenshotCounter = std::max(gScreenshotCounter, number + 1);
        }
    }
    char fileName[64];
    std::snprintf(fileName, sizeof(fileName), "%s\\ddphoto%04d.png", kScreenshotDirectory, gScreenshotCounter);
    ++gScreenshotCounter;
    FILE* const file = FilePath::OpenFile(fileName, "wb");
    if (!file) {
        DebugLog("Screenshot: %s not opened", fileName);
        return;
    }
    const bool written = gGraphicsDevice.WritePhotoPng(file);
    fclose(file);
    if (!written) {
        DebugLog("Screenshot: %s not written", fileName);
    }
}

// 0x5E1F60 - вне паузы отдать событие экрану mInputScreen: клавиатурное при protectinput -
// слотом 14, остальное - слотом 13
void GameApp::DispatchKeyEvent(ControllerData* event) {
    if (mProtectInput && event->id == platform::kEvKeyDown) {
        if (!mGamePause) {
            mInputScreen->Draw(event);
        }
        return;
    }
    if (!mGamePause) {
        mInputScreen->ProcessEvents(event);
    }
}

// 0x5E2F20 - слот +0xA0: снос экранных элементов при выходе. Все, кроме текущего,
// сперва завершают уровень (слот 17)
void GameApp::DestroyScreenElements() {
    if (!mRootScreen) {
        return;
    }
    for (ScreenElement* element = mScreenListHead; element;) {
        ScreenElement* const next = static_cast<ScreenElement*>(element->mNext);
        if (element != mRootScreen) {
            element->EndLevel();
            delete element;
        }
        element = next;
    }
    delete mRootScreen;
    mRootScreen     = nullptr;
    mScreenListHead = nullptr;
}

// 0x4E1F00 - разрушение приложения по уровням: игровой (ввод и эффекты FFB), сетевой,
// базовый (экраны и строки путей)
void GameApp::DestroyGameLevel() {
    InputManager::DropJoystickEffects(0);
    ReleaseJoysticks();

    gNetSession.Destroy();

    mFrameEnabled = 0;
    DestroyScreenElements();
    delete[] mGamePath;
    delete[] mConfigFileName;
    delete[] mTargetTexture;
}

// 0x5DB9B0 - снять спрайтовый экран со списка и удалить его. При удалении хвоста
// mScreenListTail получает mNext удаляемого, то есть nullptr
void GameApp::RemoveSprite(ScreenSprite* sprite) {
    if (sprite == mScreenListHead) {
        mScreenListHead = static_cast<ScreenElement*>(sprite->mNext);
    }
    if (sprite == mScreenListTail) {
        mScreenListTail = static_cast<ScreenElement*>(sprite->mNext);
    }
    sprite->Remove();
    if (sprite) {
        delete sprite;
    }
}

// 0x5DB970 - кольцевой буфер на 10 элементов в самом GameApp. При переполнении запись
// молча пропускается, и объект не удаляется
void GameApp::QueuePendingRemove(void* obj) {
    int head = mPendingRemoveHead;
    int next = (head + 1) % 10;
    if (next != mPendingRemoveTail) {
        mPendingRemove[head] = obj;
        mPendingRemoveHead   = next;
    }
}

void GameApp::StartGame(int argn, const char** argv) {
    platform::AnnounceRunningInstance("kotr_app_mutex");
    GetInstallType();
    IsHardTruckExe();
    JoyProfile::ReadAll();

    if (argn >= 2 && CompareNoCase(argv[1], "/VAS"))
        WriteLogError("\n\nit is a INFO MESSAGE not error\nVas's sources date status.\n\n");

    ReadConfigFiles();
    gTouchControls.Init();

    int width  = mWidth;
    int height = mHeight;

    int offsetY = 90;
    int bottom  = 390;
    if (height < 480) {
        offsetY = (480 - height) / 2;
        bottom  = offsetY + 300;
        if (offsetY < 0)
            offsetY = 0;
        if (bottom > height)
            bottom = mHeight;
    }

    if (gPrintJoy)
        gLogFunc = WriteLogString;

    gInputDevicesReady = (::InitJoysticks(100 * gJoyDeadZone) == 0);
    InitInputData();
    SelectInputDevice(0);
    InputManager::SetupCallbacks(&InputManager::DropJoystickEffects, &InputManager::CreateJoystickEffects);

    Rect rect;
    rect.left   = 0;
    rect.top    = offsetY;
    rect.right  = width;
    rect.bottom = bottom;

    gTheGame = new TheGame(&rect);
    // без этого TheGame не попадает в список экранных элементов
    // и игровой мир не рендерится (черный экран после загрузки)
    SetTheGame(gTheGame);
    SetupSinTableAndOthers(gTheGame);
    mStateFlags |= kAppMouseToInputScreen;
    gTheGame->SetActive();

    gMirrorObj.Init();
    gMirrorObj.Init2();

    gRootBlockSpace = new BlockSpace;
    gRootRoom       = new Room(gRootBlockSpace);
    gCabChan        = new CabChan(Rect {0, 0, 0, 0});

    AddScreenElement(gCabChan);
    gCabChan->SetActive();

    mMidiEnabled = 0;

    gTheGame->mLoadScreenModule = new GameModule;

    FILE* f = FilePath::OpenFile("load.res", "rb");
    if (!f) {
        WriteLogError("LOAD.RES not found");
    }
    gTheGame->mLoadScreenModule->LoadRes(".\\", f, GameModule::kResFormatBinary, 0);

    gScreen2Tex = NamedResourceStorage::GetByName<Texture>("screen2.txr");
    mRootScreen->pGraphicsData->SetPalette(gTheGame->mLoadScreenModule->mPaletteTextures[0]);

    AddScreenElement(new MainMenu(mRootScreen));
    mStateFlags |= kAppFixedWindowSize | kAppBorderIn;
}
