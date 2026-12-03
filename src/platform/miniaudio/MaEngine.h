#pragma once

#include "core/IntTypes.h"
#include "third_party/miniaudio/miniaudio.h"

#include <cmath>
#include <memory>

namespace platform {

// Шкала громкости DirectSound: целые сотые доли дБ, -10000 - тишина. Голоса и
// мастер проходят через неё, чтобы уровни совпадали с исходной игрой.
const int32 kCentibelsMin = -10000;

inline int32 AmplitudeToCentibels(float amplitude) {
    if (amplitude > 0.0f) {
        return static_cast<int32>(2000.0 * std::log10(static_cast<double>(amplitude)));
    }
    return kCentibelsMin;
}

// Усиление, которое DirectSound даёт на громкости cb (cb <= 0).
inline float CentibelsToGain(int32 cb) {
    if (cb <= kCentibelsMin) {
        return 0.0f;
    }
    return static_cast<float>(std::pow(10.0, static_cast<double>(cb) / 2000.0));
}

// Движок miniaudio: стерео на родной частоте устройства. Живёт, пока на него
// ссылаются устройство эффектов, голоса и потоки. Пока окно не в фокусе, все
// живые движки молчат.
class MaEngine {
public:
    // offlineSampleRate != 0 - без устройства, звук забирается
    // ma_engine_read_pcm_frames. nullptr - движок не поднялся.
    static std::shared_ptr<MaEngine> Create(uint32 offlineSampleRate = 0);
    ~MaEngine();

    MaEngine(const MaEngine&)            = delete;
    MaEngine& operator=(const MaEngine&) = delete;

    ma_engine* Get() {
        return &mEngine;
    }

    // Громкость в сотых долях дБ, кламп в -10000..0.
    void SetMasterCentibels(int32 cb);
    int32 GetMasterCentibels() const {
        return mMasterCb;
    }

    // Шина звуков, которые отражают стены вокруг слушателя: на выходе движка они звучат
    // вместе с отражениями места (SetSpaceMix)
    ma_node* GetSpaceBus();
    // Доли тоннеля и полуоткрытого места, 0..1; обе 0 - звук без отражений
    void SetSpaceMix(float tunnel, float open);

    // Настройки контекста устройств: на iOS - категория AVAudioSession
    static ma_context_config ContextConfig();

    static void SetFocusMuted(bool muted);
    // Остановка устройств всех движков, пока приложение в фоне
    static void SetSuspended(bool suspended);

private:
    struct SpaceBus;

    MaEngine();
    // Под блокировкой реестра движков.
    void ApplyVolumeLocked();

    ma_engine mEngine {};
    int32 mMasterCb = 0;
    std::unique_ptr<SpaceBus> mSpaceBus;
};

} // namespace platform
