#include "platform/miniaudio/MaEngine.h"

#include <SDL3/SDL_platform.h>
#include <algorithm>
#include <mutex>
#include <vector>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace platform {

namespace {

std::mutex gEnginesLock;
std::vector<MaEngine*> gEngines;
bool gFocusMuted = false;

#ifdef SDL_PLATFORM_IOS
// Свой контекст движка нёс бы категорию по умолчанию (PlayAndRecord); общий
// живёт до конца процесса
ma_context* DeviceContext() {
    static ma_context context;
    static const bool ready = [] {
        const ma_context_config config = MaEngine::ContextConfig();
        return ma_context_init(nullptr, 0, &config, &context) == MA_SUCCESS;
    }();
    return ready ? &context : nullptr;
}
#endif

} // namespace

// Ambient смешивается с чужим звуком и молчит в беззвучном режиме, как у игр
ma_context_config MaEngine::ContextConfig() {
    ma_context_config config         = ma_context_config_init();
    config.coreaudio.sessionCategory = ma_ios_session_category_ambient;
    return config;
}

std::shared_ptr<MaEngine> MaEngine::Create(uint32 offlineSampleRate) {
    std::shared_ptr<MaEngine> engine(new MaEngine());
    ma_engine_config config = ma_engine_config_init();
    // Раздельные усиления L/R держатся на стерео-панорамере движка; разводку
    // на большее число колонок делает устройство
    config.channels = 2;
    if (offlineSampleRate != 0) {
        config.noDevice   = MA_TRUE;
        config.sampleRate = offlineSampleRate;
    }
#ifdef SDL_PLATFORM_IOS
    if (offlineSampleRate == 0) {
        config.pContext = DeviceContext();
    }
#endif
    if (ma_engine_init(&config, &engine->mEngine) != MA_SUCCESS) {
        engine.reset();
        return nullptr;
    }
    std::lock_guard<std::mutex> guard(gEnginesLock);
    gEngines.push_back(engine.get());
    engine->ApplyVolumeLocked();
    return engine;
}

MaEngine::~MaEngine() {
    {
        std::lock_guard<std::mutex> guard(gEnginesLock);
        const auto it = std::find(gEngines.begin(), gEngines.end(), this);
        // Вне реестра - ma_engine_init не удался, снимать нечего
        if (it == gEngines.end()) {
            return;
        }
        gEngines.erase(it);
    }
    ma_engine_uninit(&mEngine);
}

void MaEngine::SetMasterCentibels(int32 cb) {
    std::lock_guard<std::mutex> guard(gEnginesLock);
    mMasterCb = (std::clamp)(cb, kCentibelsMin, 0);
    ApplyVolumeLocked();
}

void MaEngine::SetFocusMuted(bool muted) {
    std::lock_guard<std::mutex> guard(gEnginesLock);
    gFocusMuted = muted;
    for (MaEngine* engine : gEngines) {
        engine->ApplyVolumeLocked();
    }
}

void MaEngine::SetSuspended(bool suspended) {
    std::lock_guard<std::mutex> guard(gEnginesLock);
    for (MaEngine* engine : gEngines) {
        if (!ma_engine_get_device(&engine->mEngine)) {
            continue;
        }
        if (suspended) {
            ma_engine_stop(&engine->mEngine);
        } else {
            ma_engine_start(&engine->mEngine);
        }
    }
}

void MaEngine::ApplyVolumeLocked() {
    bool muted = gFocusMuted;
#ifdef KING_TEST_HARNESS
    // Прогон харнесса беззвучен: звук играет как обычно, глушится только вывод
    muted = muted || harness::IsActive();
    // Движок без устройства пишет запись прогона: её не глушит ни харнесс, ни фокус окна
    if (harness::IsActive() && !ma_engine_get_device(&mEngine)) {
        muted = false;
    }
#endif
    ma_engine_set_volume(&mEngine, muted ? 0.0f : CentibelsToGain(mMasterCb));
}

} // namespace platform
