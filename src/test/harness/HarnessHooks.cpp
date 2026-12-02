#include "test/harness/HarnessHooks.h"

#include "test/harness/TestHarness.h"

#include <SDL3/SDL.h>
#include <cstring>

namespace harness {

bool IsActive() {
    return TestHarness::Get().IsActive();
}

uint64 PerfCounter() {
    return TestHarness::Get().GetClock().Read();
}

uint64 PerfFrequency() {
    return VirtualClock::kFrequency;
}

uint32 CoarseTicksMs() {
    return static_cast<uint32>(PerfCounter() / 1000000ull);
}

platform::ClockTrack SetClockTrack(platform::ClockTrack track) {
    return TestHarness::Get().GetClock().SetTrack(track);
}

platform::ClockTrack CurrentClockTrack() {
    return TestHarness::Get().GetClock().GetTrack();
}

void OnPresent() {
    TestHarness::Get().OnPresent();
}

bool OnSimPass(uint32 tick, bool fixed) {
    return !TestHarness::Get().IsActive() || TestHarness::Get().OnSimPass(tick, fixed);
}

void OnFixedStepFrame() {
    TestHarness::Get().OnFixedStepFrame();
}

void OnDrawnFrame(double alpha) {
    if (TestHarness::Get().IsActive()) {
        TestHarness::Get().OnDrawnFrame(alpha);
    }
}

bool DrawsUiInFrame() {
    return TestHarness::Get().IsActive() && TestHarness::Get().DrawsUiInFrame();
}

void OnFreshTargetClear(float* rgba) {
    if (TestHarness::Get().IsMagenta()) {
        rgba[0] = 1.0f;
        rgba[1] = 0.0f;
        rgba[2] = 1.0f;
        rgba[3] = 1.0f;
    }
}

void OnColorClear(const char* kind, int32 left, int32 top, int32 right, int32 bottom, uint32 color) {
    TestHarness::Get().OnColorClear(kind, left, top, right, bottom, color);
}

bool OnWarpMouse(float x, float y) {
    return TestHarness::Get().OnWarpMouse(x, y);
}

const char* MapConfigFile(const char* fileName) {
    const std::string& config = TestHarness::Get().GetConfigPath();
    if (config.empty() || !fileName) {
        return fileName;
    }
    const char* name = fileName;
    for (const char* p = fileName; *p; ++p) {
        if (*p == '/' || *p == '\\') {
            name = p + 1;
        }
    }
    return SDL_strcasecmp(name, "truck.ini") == 0 ? config.c_str() : fileName;
}

std::string MapConfigDirectory(const char* directory) {
    TestHarness& harness = TestHarness::Get();
    if (!harness.IsActive()) {
        return directory;
    }
    if (!harness.GetConfigDirectory().empty()) {
        return harness.GetConfigDirectory();
    }
    return harness.GetOutDir() + "/" + directory;
}

std::string MapOutputFile(const char* fileName) {
    TestHarness& harness = TestHarness::Get();
    if (!harness.IsActive() || !fileName || strpbrk(fileName, "/\\:")) {
        return fileName ? fileName : "";
    }
    return harness.GetOutDir() + "/" + fileName;
}

const char* OverrideReplayName(const char* name) {
    const std::string& replay = TestHarness::Get().GetReplayName();
    return replay.empty() ? name : replay.c_str();
}

} // namespace harness
