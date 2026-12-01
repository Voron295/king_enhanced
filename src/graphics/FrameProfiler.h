#pragma once
#include "core/common.h"
#include "graphics/rhi/FrameCounters.h"

// Статистика рендера, усреднённая за секунду: строки для экрана и журнала.
// Включается настройкой render.stats или из отладочного меню
class FrameProfiler {
public:
    static constexpr uint32 kLineCount = 16;
    static constexpr uint32 kLineSize  = 256;
    // Строка теней deferred
    static constexpr uint32 kShadowLine = 14;
    // Строка отражений окружения deferred
    static constexpr uint32 kEnvLine = 15;

    bool IsEnabled() const { return mEnabled; }
    void SetEnabled(bool enabled);

    // Конец кадра: счётчики кадра уходят в сумму и обнуляются
    void EndFrame(uint64 presentTicks);

    // Пустая строка - данных ещё нет
    const char* GetLine(uint32 index) const { return mLines[index]; }

private:
    void Publish(double seconds);
    void ResetPeaks();

    bool mEnabled {};
    uint64 mWindowStart {};
    uint32 mFrames {};
    rhi::FrameCounters mSum {};
    rhi::BackendCounters mBackendSum {};
    uint64 mPresentTicks {};
    // Наибольшие за кадр в окне: байты колец Scene3D, байты эффектов в раскладках Scene3D
    uint32 mPeakSceneVertexBytes {};
    uint32 mPeakSceneIndexBytes {};
    uint32 mPeakEffectBytes {};
    // Наибольшие за кадр в окне: источников света, не попавших в 8 слотов
    uint32 mPeakLightsApplied {};
    uint32 mPeakLightsCut {};
    // Наибольшие за кадр в окне: источников вида deferred, отложенных отрисовок
    uint32 mPeakDeferredLights {};
    uint32 mPeakLate {};
    char mLines[kLineCount][kLineSize] {};
};

extern FrameProfiler gFrameProfiler;
