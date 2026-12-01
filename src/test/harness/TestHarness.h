#pragma once
#include "core/common.h"
#include "test/harness/ClearJournal.h"
#include "test/harness/Scenario.h"
#include "test/harness/VirtualClock.h"

#include <cstdio>
#include <set>
#include <string>
#include <vector>

// Прогон по сценарию: ввод из сценария, часы с фиксированным шагом, зерно
// KingRand на каждый кадр, хеш итогового изображения и состояния игры в
// журнал harness.log, снимки кадров в папку прогона
class TestHarness {
public:
    static TestHarness& Get();

    bool IsActive() const { return mActive; }
    bool IsMagenta() const { return mMagenta; }
    bool DrawsUiInFrame() const { return mUiInFrame; }
    const std::string& GetReplayName() const { return mReplayName; }
    const std::string& GetConfigPath() const { return mConfigPath; }
    const std::string& GetConfigDirectory() const { return mConfigDirectory; }
    const std::string& GetOutDir() const { return mOutDir; }
    VirtualClock& GetClock() { return mClock; }

    void OnPresent();
    bool OnSimPass(uint32 tick, bool fixed);
    void OnDrawnFrame(double alpha);
    void OnFixedStepFrame() { mGameFrameRan = true; }
    void OnColorClear(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color);
    bool OnWarpMouse(float x, float y);

private:
    TestHarness();

    void Start();
    bool IsStepNow(const ScenarioStep& step) const;
    // Кадр сценария (1/30 с) -> кадр прогона при частоте mFps
    uint32 ScaleFrame(uint32 frame) const;
    // С фиксированным шагом шаги от начала игры привязаны к проходам расчёта, а не к кадрам
    uint32 GetStepPass(const ScenarioStep& step) const;
    uint64 HashState(uint32* players) const;
    void LogSimPass(uint32 tick);
    uint32 GetGameFrame() const;
    void ParseSaveFrames(const char* list);
    void LogScene();
    void AnalyzeFrame(const char* shotName);
    void LogState();
    void LogStats();
    void RunStep(const ScenarioStep& step);
    uint64 WritePhoto(const std::string& fileName, size_t* size);
    void Photo(const std::string& name);
    void Thumb(const std::string& name);
    void Quit();

    bool mActive {};
    bool mStarted {};
    bool mMagenta {};
    // Замер: с начала игры настоящее время, без снимков и хешей кадров, строки
    // статистики рендера в журнал
    bool mRealTime {};
    // Слой imgui - в кадре игры, в снимках виден
    bool mUiInFrame {};
    std::string mStatsLine;
    std::string mOutDir;
    std::string mScriptPath;
    std::string mReplayName;
    std::string mConfigPath;
    std::string mConfigDirectory;
    FILE* mLog {};
    Scenario mScenario;
    VirtualClock mClock;
    ClearJournal mClears;
    std::set<uint32> mSaveFrames;
    uint32 mFrame {};
    uint32 mGameStart {};
    uint32 mMagentaFrames {};
    uint32 mMagentaSaved {};
    uint32 mNo3DSaved {};
    const void* mRoom {};
    const char* mPendingModule {};
    // Частота кадров часов прогона (KING_HARNESS_FPS)
    uint32 mFps {};
    // Проходы расчёта: первый проход фиксированного шага, следующий проход, кадр, до
    // которого проходы стоят (ввод сценария ещё идёт до игры), выполненные шаги сценария
    bool mFirstPassSeen {};
    uint32 mFirstPass {};
    uint32 mNextPass {};
    uint32 mHoldThroughFrame {};
    // Кадр без расчёта игры (пауза, меню): шаги сценария идут по времени кадров
    bool mGameFrameRan {};
    double mIdleTime {};
    uint32 mIdlePasses {};
    std::vector<bool> mStepDone;
    FILE* mSimLog {};
};
