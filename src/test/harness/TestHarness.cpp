#include "test/harness/TestHarness.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockBase.h"
#include "game/core/BackgroundModuleLoad.h"
#include "game/core/PoseInterpolation.h"
#include "game/core/SimulationSettings.h"
#include "game/core/SimulationTuning.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/FrameProfiler.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "platform/Window.h"
#include "test/harness/HarnessUtil.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/InGameMenu.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdlib>

#ifdef _WIN32
#include <stdlib.h>
#endif

namespace {

// Первые пурпурные кадры сохраняются все, дальше - каждый N-й
constexpr uint32 kMagentaSavedAll   = 16;
constexpr uint32 kMagentaSaveEvery  = 25;
constexpr uint32 kNo3DSavedMax      = 30;
constexpr uint32 kSeedBase          = 12345u;
constexpr int16 kDefaultFixedStepMs = 33;
// Кадры сценария считаются в 1/30 с при любой частоте кадров прогона
constexpr uint32 kScenarioFps = 30;
// Метка ввода харнесса в поле which: настоящий ввод фильтр отбрасывает
constexpr SDL_MouseID kHarnessMouse       = 0x52484D53u;
constexpr SDL_KeyboardID kHarnessKeyboard = 0x52484B42u;

void PushKey(const char* name, bool down) {
    SDL_Event event {};
    event.type         = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    event.key.scancode = SDL_GetScancodeFromName(name);
    event.key.key      = SDL_GetKeyFromScancode(event.key.scancode, SDL_KMOD_NONE, false);
    event.key.down     = down;
    event.key.windowID = 0;
    event.key.which    = kHarnessKeyboard;
    SDL_PushEvent(&event);
}

void PushMouse(Uint32 type, float x, float y) {
    SDL_Event event {};
    event.type = type;
    // Слой imgui принимает события только своего окна
    const SDL_WindowID window = SDL_GetWindowID(static_cast<SDL_Window*>(platform::MainWindowSdlWindow()));
    if (type == SDL_EVENT_MOUSE_MOTION) {
        event.motion.windowID = window;
        event.motion.which    = kHarnessMouse;
        event.motion.x        = x;
        event.motion.y        = y;
    } else {
        event.button.windowID = window;
        event.button.which    = kHarnessMouse;
        event.button.button   = SDL_BUTTON_LEFT;
        event.button.down     = type == SDL_EVENT_MOUSE_BUTTON_DOWN;
        event.button.clicks   = 1;
        event.button.x        = x;
        event.button.y        = y;
    }
    SDL_PushEvent(&event);
}

// Мышь и клавиатура - только из сценария: настоящий курсор и случайные нажатия
// в окне прогона меняли бы кадры
bool SDLCALL DropRealInput(void*, SDL_Event* event) {
    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION:
            return event->motion.which == kHarnessMouse;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            return event->button.which == kHarnessMouse;
        case SDL_EVENT_MOUSE_WHEEL:
            return false;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            return event->key.which == kHarnessKeyboard;
        case SDL_EVENT_TEXT_INPUT:
            return false;
        default:
            return true;
    }
}

} // namespace

TestHarness& TestHarness::Get() {
    static TestHarness sHarness;
    return sHarness;
}

TestHarness::TestHarness() {
    const char* const script = getenv("KING_HARNESS_SCRIPT");
    const char* const out    = getenv("KING_HARNESS_OUT");
    if (!script || !out) {
        return;
    }
    mActive     = true;
    mScriptPath = script;
    mOutDir     = out;
    if (const char* const replay = getenv("KING_HARNESS_REPLAY")) {
        mReplayName = replay;
    }
    if (const char* const config = getenv("KING_HARNESS_INI")) {
        mConfigPath = config;
    }
    if (const char* const directory = getenv("KING_HARNESS_CONFIG")) {
        mConfigDirectory = directory;
    }
#ifdef _WIN32
    // Сбой проверки пишется в stderr и завершает процесс без окна, которое ждало бы человека
    _set_error_mode(_OUT_TO_STDERR);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif
}

void TestHarness::Start() {
    mStarted = true;
    mLog     = fopen((mOutDir + "/harness.log").c_str(), "a");
    if (!mScenario.Load(mScriptPath.c_str()) && mLog) {
        fprintf(mLog, "script %s not found\n", mScriptPath.c_str());
    }
    if (const char* const list = getenv("KING_HARNESS_SAVEFRAMES")) {
        ParseSaveFrames(list);
    }
    mMagenta         = getenv("KING_HARNESS_MAGENTA") != nullptr;
    mRealTime        = getenv("KING_HARNESS_REALTIME") != nullptr;
    mUiInFrame       = getenv("KING_HARNESS_UI") != nullptr;
    const char* step = getenv("KING_HARNESS_STEP");
    gFixedStepMs     = step ? static_cast<int16>(atoi(step)) : kDefaultFixedStepMs;
    const char* fps  = getenv("KING_HARNESS_FPS");
    mFps             = fps && atoi(fps) > 0 ? static_cast<uint32>(atoi(fps)) : kScenarioFps;
    mClock.SetFrameRate(mFps);
    if (const char* const replay = getenv("KING_HARNESS_DTFILE")) {
        if (!mClock.LoadReplay(replay)) {
            fprintf(mLog, "dtfile %s not found\n", replay);
        }
    }
    mStepDone.assign(mScenario.GetSteps().size(), false);
    if (getenv("KING_HARNESS_SIMLOG")) {
        mSimLog = fopen((mOutDir + "/sim.log").c_str(), "w");
    }
    SDL_SetEventFilter(DropRealInput, nullptr);
    // Курсор, который игра успела получить от настоящей мыши, уходит в угол окна
    PushMouse(SDL_EVENT_MOUSE_MOTION, 0.0f, 0.0f);
}

// Список кадров от начала игры: "a-b,c,..."
void TestHarness::ParseSaveFrames(const char* list) {
    const std::string text = list;
    size_t pos             = 0;
    while (pos < text.size()) {
        size_t end = text.find(',', pos);
        if (end == std::string::npos) {
            end = text.size();
        }
        const std::string item = text.substr(pos, end - pos);
        const size_t dash      = item.find('-');
        if (dash == std::string::npos) {
            mSaveFrames.insert(static_cast<uint32>(atoi(item.c_str())));
        } else {
            const uint32 first = static_cast<uint32>(atoi(item.substr(0, dash).c_str()));
            const uint32 last  = static_cast<uint32>(atoi(item.substr(dash + 1).c_str()));
            for (uint32 i = first; i <= last; ++i) {
                mSaveFrames.insert(i);
            }
        }
        pos = end + 1;
    }
}

bool TestHarness::IsStepNow(const ScenarioStep& step) const {
    if (step.mRelative) {
        if (mFirstPassSeen) {
            return GetStepPass(step) <= mNextPass;
        }
        return mGameStart != 0 && ScaleFrame(step.mFrame) + mGameStart == mFrame;
    }
    return ScaleFrame(step.mFrame) == mFrame;
}

uint32 TestHarness::ScaleFrame(uint32 frame) const {
    return static_cast<uint32>((static_cast<uint64>(frame) * mFps + kScenarioFps / 2) / kScenarioFps);
}

uint32 TestHarness::GetStepPass(const ScenarioStep& step) const {
    const double seconds = static_cast<double>(step.mFrame) / kScenarioFps;
    return mFirstPass + static_cast<uint32>(seconds / gSimulationTuning.StepSeconds() + 0.5);
}

// Проход ждёт шаг сценария, который пора выполнить: шаг выполняется в конце кадра, а его
// ввод игра разбирает в следующем кадре, поэтому проходы стоят и в нём
bool TestHarness::OnSimPass(uint32 tick, bool fixed) {
    if (!fixed) {
        LogSimPass(tick);
        return true;
    }
    if (!mFirstPassSeen) {
        mFirstPassSeen = true;
        mFirstPass     = tick;
    }
    // Часы сценария - проходы расчёта плюс время пауз
    const uint32 clock = tick + mIdlePasses;
    mNextPass          = clock;
    if (mFrame <= mHoldThroughFrame) {
        return false;
    }
    const std::vector<ScenarioStep>& steps = mScenario.GetSteps();
    for (size_t i = 0; i < steps.size(); ++i) {
        if (steps[i].mRelative && !mStepDone[i] && GetStepPass(steps[i]) <= clock) {
            return false;
        }
    }
    KingSrand(kSeedBase + tick);
    LogSimPass(tick);
    mNextPass = clock + 1;
    return true;
}

// Строка sim.log на проход: время игры, позиция машины игрока, хеш состояния
void TestHarness::LogSimPass(uint32 tick) {
    if (!mSimLog || !gTheGame) {
        return;
    }
    Vector3 pos {};
    if (gViewerInstance && gViewerInstance->mAttachedVehicle) {
        pos = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix().pos;
    }
    uint32 players    = 0;
    const uint64 hash = HashState(&players);
    fprintf(mSimLog, "p %u t %.5f pos %.4f %.4f %.4f rand %08x hash %016llx\n", tick, gTheGame->mTimePassed, pos.x, pos.y, pos.z, KingRandState(), static_cast<unsigned long long>(hash));
}

// Строка sim.log на кадр с фиксированным шагом: время часов, доля шага и позиция, в которой кадр нарисовал
// машину игрока
void TestHarness::OnDrawnFrame(double alpha) {
    if (!mSimLog || !gTheGame || !mGameStart) {
        return;
    }
    Vector3 pos {};
    if (gViewerInstance && gViewerInstance->mAttachedVehicle) {
        pos = gViewerInstance->mAttachedVehicle->GetDrawnPose().pos;
    }
    fprintf(mSimLog, "f %u clock %.5f alpha %.4f pos %.4f %.4f %.4f cam %.4f %.4f %.4f\n", mFrame - mGameStart, static_cast<double>(mClock.Read()) * 1e-9, alpha, pos.x, pos.y, pos.z, gCameraMatrix.pos.x, gCameraMatrix.pos.y, gCameraMatrix.pos.z);
}

uint32 TestHarness::GetGameFrame() const {
    return mGameStart ? mFrame - mGameStart : 0;
}

void TestHarness::OnPresent() {
    if (!mActive) {
        return;
    }
    if (!mStarted) {
        Start();
    }
    ++mFrame;
    if (const uint32 other = mClock.TakeOtherThreadCalls(); other && mLog && !mRealTime) {
        fprintf(mLog, "clockx %u g%u %u\n", mFrame, GetGameFrame(), other);
    }
    if (mRealTime && mGameStart != 0) {
        LogStats();
        const std::vector<ScenarioStep>& steps = mScenario.GetSteps();
        for (size_t i = 0; i < steps.size(); ++i) {
            if (!mStepDone[i] && IsStepNow(steps[i])) {
                if (steps[i].mRelative) {
                    mStepDone[i]      = true;
                    mHoldThroughFrame = mFrame;
                }
                RunStep(steps[i]);
            }
        }
        return;
    }
    mClock.SetFrame(mFrame);
    if (mGameStart != 0) {
        LogStats();
    }
    if (mGameStart == 0 && rhi::gFrameCounters.mDraws3D > 0) {
        mGameStart = mFrame;
        mClock.StartReplay(mFrame);
        if (mLog) {
            fprintf(mLog, "game start at frame %u\n", mFrame);
        }
        if (mRealTime) {
            mClock.SwitchToRealTime();
        }
    }
    // В паузе и меню проходов нет: время шагов сценария идёт по кадрам
    if (mFirstPassSeen && !mGameFrameRan) {
        mIdleTime += 1.0 / mFps;
        for (; mIdleTime >= gSimulationTuning.StepSeconds(); mIdleTime -= gSimulationTuning.StepSeconds()) {
            ++mIdlePasses;
            ++mNextPass;
        }
    }
    mGameFrameRan = false;

    const std::vector<ScenarioStep>& steps = mScenario.GetSteps();
    std::vector<size_t> due;
    for (size_t i = 0; i < steps.size(); ++i) {
        if (!mStepDone[i] && IsStepNow(steps[i])) {
            due.push_back(i);
        }
    }
    const char* shotName = nullptr;
    for (const size_t i : due) {
        if (steps[i].mCommand == "shot") {
            shotName = steps[i].mArg.c_str();
        }
    }
    LogScene();
    AnalyzeFrame(shotName);
    LogState();
    // С фиксированным шагом зерно ставит каждый проход
    if (!mFirstPassSeen) {
        KingSrand(kSeedBase + mFrame);
    }
    for (const size_t i : due) {
        // Шаг от начала игры выполняется один раз; после него проходы ждут кадр, пока его
        // ввод дойдёт до игры
        if (steps[i].mRelative) {
            mStepDone[i]      = true;
            mHoldThroughFrame = mFrame;
        }
        RunStep(steps[i]);
    }
    mClears.Reset();
}

// Строки статистики рендера при каждом обновлении (раз в секунду)
void TestHarness::LogStats() {
    if (!mLog || gFrameProfiler.GetLine(0)[0] == '\0') {
        return;
    }
    std::string line;
    for (uint32 i = 0; i < FrameProfiler::kLineCount; ++i) {
        const char* const text = gFrameProfiler.GetLine(i);
        if (text[0] != '\0') {
            line += line.empty() ? text : std::string(" | ") + text;
        }
    }
    if (line != mStatsLine) {
        fprintf(mLog, "stats g%u %s\n", GetGameFrame(), line.c_str());
        mStatsLine = line;
    }
}

void TestHarness::OnColorClear(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color) {
    if (!mMagenta) {
        return;
    }
    mClears.Add(kind, left, top, right, bottom, color);
}

// Перенос курсора доходит до игры событием движения: от системы - когда
// придётся, от харнесса - к следующему опросу событий
bool TestHarness::OnWarpMouse(float x, float y) {
    if (!mActive) {
        return false;
    }
    PushMouse(SDL_EVENT_MOUSE_MOTION, x, y);
    return true;
}

void TestHarness::LogScene() {
    if (!mLog) {
        return;
    }
    const uint32 game = GetGameFrame();
    if (gCurrentRoomBlock != mRoom) {
        fprintf(mLog, "room g%u %s\n", game, gCurrentRoomName);
        mRoom = gCurrentRoomBlock;
    }
    // Фоновая догрузка модуля: заявка и кадр, на котором модуль вошёл в мир
    const BackgroundModuleLoad* const loader = gTheGame ? gTheGame->mBackgroundLoader : nullptr;
    const char* const pending                = loader ? loader->mPendingModuleName : nullptr;
    if (pending != mPendingModule) {
        fprintf(mLog, "module g%u %s\n", game, pending ? pending : "-");
        mPendingModule = pending;
    }
    if (gViewerInstance && gViewerInstance->mAttachedVehicle && mSaveFrames.count(game)) {
        Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
        const Matrix pose      = vehicle->GetTaskPosMatrix();
        BlockBase* const block = vehicle->GetTaskBlock();
        fprintf(mLog, "veh g%u block %s pos %.3f %.3f %.3f cam %.3f %.3f %.3f viewroom %s rtime %.1f", game, block ? block->mName : "-", pose.pos.x, pose.pos.y, pose.pos.z, gCameraMatrix.pos.x, gCameraMatrix.pos.y, gCameraMatrix.pos.z, gCurrentRoomName, gTheGame ? gTheGame->mReplayTimeMs : 0.0);
        // С фиксированным шагом - камера нарисованного кадра, между двумя проходами
        if (gTheGame && gTheGame->IsFixedStepActive()) {
            const Vector3& drawn = gPoseInterpolation.GetDrawnCameraPos();
            fprintf(mLog, " drawncam %.3f %.3f %.3f", drawn.x, drawn.y, drawn.z);
        }
        fputc('\n', mLog);
    }
}

// Итоговое изображение кадра перед выводом в окно: хеш, пурпурные пиксели, снимки
void TestHarness::AnalyzeFrame(const char* shotName) {
    FrameRenderer::OutputFrame frame;
    if (!gFrameRenderer.MapOutputFrame(&frame)) {
        return;
    }
    const uint32 game = GetGameFrame();
    uint64 hash       = harness::kFnvBasis;
    uint32 magenta    = 0;
    uint32 minX = 0xFFFF, minY = 0xFFFF, maxX = 0, maxY = 0;
    for (uint32 y = 0; y < frame.mHeight; ++y) {
        const uint8* const row = frame.mData + static_cast<size_t>(y) * frame.mPitch;
        for (uint32 x = 0; x < frame.mWidth; ++x) {
            const uint8* const pixel = row + x * 4;
            hash                     = harness::Fnv1a(pixel, 3, hash);
            if (pixel[0] == 255 && pixel[1] == 0 && pixel[2] == 255) {
                ++magenta;
                minX = std::min(minX, x);
                minY = std::min(minY, y);
                maxX = std::max(maxX, x);
                maxY = std::max(maxY, y);
            }
        }
    }
    if (magenta) {
        ++mMagentaFrames;
    }
    const rhi::FrameCounters& counters = rhi::gFrameCounters;
    if (mLog) {
        fprintf(mLog, "img %u g%u hw %016llx d3 %u d2 %u mag %u", mFrame, game, static_cast<unsigned long long>(hash), counters.mDraws3D, counters.mDraws2D, magenta);
        if (magenta) {
            fprintf(mLog, " bbox %u,%u-%u,%u", minX, minY, maxX, maxY);
        }
        fprintf(mLog, "\n");
        if (mMagenta) {
            fprintf(mLog, "clr %u g%u %s\n", mFrame, game, mClears.Format(frame.mWidth, frame.mHeight).c_str());
        }
    }
    const std::string prefix = mOutDir + "/";
    if (mMagenta && magenta && (mMagentaSaved < kMagentaSavedAll || mMagentaFrames % kMagentaSaveEvery == 0)) {
        ++mMagentaSaved;
        harness::WriteFramePng(prefix + "mag_" + std::to_string(mFrame) + ".png", frame.mData, frame.mWidth, frame.mHeight, frame.mPitch);
    }
    // Кадр игры без трёхмерной сцены - признак мигания комнаты
    if (mGameStart && counters.mDraws3D == 0 && mNo3DSaved < kNo3DSavedMax) {
        ++mNo3DSaved;
        harness::WriteFramePng(prefix + "no3d_g" + std::to_string(game) + ".png", frame.mData, frame.mWidth, frame.mHeight, frame.mPitch);
    }
    if (mGameStart && mSaveFrames.count(game)) {
        harness::WriteFramePng(prefix + "f" + std::to_string(game) + ".png", frame.mData, frame.mWidth, frame.mHeight, frame.mPitch);
    }
    if (shotName) {
        harness::WriteFramePng(prefix + shotName + ".png", frame.mData, frame.mWidth, frame.mHeight, frame.mPitch);
    }
    gFrameRenderer.UnmapOutputFrame();
}

// Хеш денег, позиций и скоростей всех игроков и состояние KingRand
void TestHarness::LogState() {
    if (mGameStart == 0 || !mLog) {
        return;
    }
    uint32 players    = 0;
    const uint64 hash = HashState(&players);
    fprintf(mLog, "state %u players %u rand %08x hash %016llx\n", mFrame - mGameStart, players, KingRandState(), static_cast<unsigned long long>(hash));
}

uint64 TestHarness::HashState(uint32* players) const {
    uint64 hash = harness::kFnvBasis;
    for (AI_Player& player : gPlayersPool) {
        hash = harness::Fnv1a(&player.mMoney, sizeof(player.mMoney), hash);
        hash = harness::Fnv1a(&player.mPositionCoords, sizeof(player.mPositionCoords), hash);
        hash = harness::Fnv1a(&player.mCabPos, sizeof(player.mCabPos), hash);
        hash = harness::Fnv1a(&player.mVrAt, sizeof(player.mVrAt), hash);
        hash = harness::Fnv1a(&player.mSpeed, sizeof(player.mSpeed), hash);
        hash = harness::Fnv1a(&player.mPosition, sizeof(player.mPosition), hash);
        ++*players;
    }
    return hash;
}

void TestHarness::RunStep(const ScenarioStep& step) {
    const std::string& command = step.mCommand;
    const char* const arg      = step.mArg.c_str();
    if (command == "key") {
        PushKey(arg, true);
        PushKey(arg, false);
    } else if (command == "keydown") {
        PushKey(arg, true);
    } else if (command == "keyup") {
        PushKey(arg, false);
    } else if (command == "move") {
        PushMouse(SDL_EVENT_MOUSE_MOTION, step.mX, step.mY);
    } else if (command == "click") {
        PushMouse(SDL_EVENT_MOUSE_MOTION, step.mX, step.mY);
        PushMouse(SDL_EVENT_MOUSE_BUTTON_DOWN, step.mX, step.mY);
        PushMouse(SDL_EVENT_MOUSE_BUTTON_UP, step.mX, step.mY);
    } else if (command == "tod") {
        if (gWeatherTask) {
            gWeatherTask->mDayTime = atof(arg);
        }
    } else if (command == "wtarget") {
        if (gWeatherTask) {
            gWeatherTask->mWeatherTarget = static_cast<decltype(gWeatherTask->mWeatherTarget)>(atof(arg));
        }
    } else if (command == "wangle") {
        if (gWeatherTask) {
            gWeatherTask->mWeatherAngle = static_cast<decltype(gWeatherTask->mWeatherAngle)>(atof(arg));
        }
    } else if (command == "gbview") {
        gGBufferViewMask = static_cast<uint32>(strtoul(arg, nullptr, 0));
    } else if (command == "replaystate") {
        gMenuControls->SetRecordPlayState(kReplayPlayback);
        if (mLog) {
            fprintf(mLog, "replaystate at %u\n", mFrame);
        }
    } else if (command == "photo") {
        Photo(arg);
    } else if (command == "thumb") {
        Thumb(arg);
    } else if (command == "togglefs") {
        const bool ok = gGraphicsDevice.ToggleFullscreen();
        if (mLog) {
            fprintf(mLog, "togglefs %d at %u\n", ok ? 1 : 0, mFrame);
        }
    } else if (command == "fixedstep") {
        // Флажок фиксированного шага посреди прогона, как переключение на вкладке "Геймплей"
        gSimulationSettings.fixedStep = atoi(arg) != 0;
        if (mLog) {
            fprintf(mLog, "fixedstep %d at %u\n", gSimulationSettings.fixedStep ? 1 : 0, mFrame);
        }
    } else if (command == "quit") {
        Quit();
    }
}

// Снимок средствами игры (клавиша фото): PNG игры и хеш его байтов
uint64 TestHarness::WritePhoto(const std::string& fileName, size_t* size) {
    const std::string png = mOutDir + "/" + fileName + ".png";
    if (FILE* const file = fopen(png.c_str(), "wb")) {
        gGraphicsDevice.WritePhotoPng(file);
        fclose(file);
    }
    std::string bytes;
    harness::ReadFile(png, &bytes);
    if (size) {
        *size = bytes.size();
    }
    return harness::Fnv1a(bytes.data(), bytes.size());
}

void TestHarness::Photo(const std::string& name) {
    size_t size       = 0;
    const uint64 hash = WritePhoto("photo_" + name, &size);
    if (mLog) {
        fprintf(mLog, "photo %s %zu %016llx\n", name.c_str(), size, static_cast<unsigned long long>(hash));
    }
}

// 16-битная копия кадра паузы - источник миниатюры сохранения
void TestHarness::Thumb(const std::string& name) {
    if (!gPauseScreenshot) {
        if (mLog) {
            fprintf(mLog, "thumb %s none\n", name.c_str());
        }
        return;
    }
    gSurfaces.ReadFrameCopy(gPauseScreenshot);
    const size_t size = static_cast<size_t>(gPauseScreenshot->mWidth) * gPauseScreenshot->mHeight * 2;
    if (mLog) {
        fprintf(mLog, "thumb %s %dx%d %016llx\n", name.c_str(), gPauseScreenshot->mWidth, gPauseScreenshot->mHeight, static_cast<unsigned long long>(harness::Fnv1a(gPauseScreenshot->mImageData, size)));
    }
    harness::WriteRgb565Png(mOutDir + "/thumb_" + name + ".png", gPauseScreenshot->mImageData, gPauseScreenshot->mWidth, gPauseScreenshot->mHeight);
}

void TestHarness::Quit() {
    if (mLog) {
        fprintf(mLog, "summary frames %u gamestart %u gameframes %u magframes %u\n", mFrame, mGameStart, GetGameFrame(), mMagentaFrames);
        fprintf(mLog, "magframes %u\nframe %u quit\n", mMagentaFrames, mFrame);
        fclose(mLog);
        mLog = nullptr;
    }
    if (mSimLog) {
        fclose(mSimLog);
        mSimLog = nullptr;
    }
    fflush(nullptr);
    _Exit(0);
}
