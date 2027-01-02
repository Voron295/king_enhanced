#include "core/Settings.h"

#include "core/JobSettings.h"
#include "core/UserSettings.h"
#include "core/config/Registry.h"
#include "game/effects/DustSettings.h"
#include "game/effects/TyreSmokeSettings.h"
#include "game/tasks/viewer/CabViewSettings.h"
#include "game/tasks/wipers/GlassDropSettings.h"
#include "game/vehicle/ClodSettings.h"
#include "game/vehicle/carv/AbsSettings.h"
#include "game/weather/WeatherSettings.h"
#include "graphics/RenderSettings.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ShadowSettings.h"
#include "input/TriggerSettings.h"
#include "net/NetDevSettings.h"

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace {

const char kConfigDirectory[] = "config";

void RegisterSections() {
    using config::Registry;
    Registry::AddUser(gUserSettings);
    Registry::AddDev("render", gRenderSettings);
    Registry::AddDev("shadows", gShadowSettings);
    Registry::AddDev("reflections", gReflectionSettings);
    Registry::AddDev("net", gNetDevSettings);
    Registry::AddDev("jobs", gJobSettings);
    Registry::AddDev("headlights", gHeadlightSettings);
    Registry::AddDev("weather", gWeatherDeferred);
    Registry::AddDev("dust", gDustSettings);
    Registry::AddDev("cabview", gCabViewSettings);
    Registry::AddDev("clods", gClodSettings);
    Registry::AddDev("abs", gAbsSettings);
    Registry::AddDev("triggers", gTriggerSettings);
    Registry::AddDev("tyreSmoke", gTyreSmokeSettings);
    Registry::AddDev("glassdrops", gGlassDropSettings);
}

} // namespace

void LoadSettings() {
    using config::Registry;
#ifdef KING_TEST_HARNESS
    Registry::SetDirectory(harness::MapConfigDirectory(kConfigDirectory));
#else
    Registry::SetDirectory(kConfigDirectory);
#endif
    if (Registry::Entries().empty()) {
        RegisterSections();
    }
    Registry::LoadAll();
    gRenderSettings.Apply();
}

bool SaveSettings() {
    return config::Registry::SaveUser();
}
