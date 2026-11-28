#pragma once
#include "core/config/Section.h"
#include "graphics/rhi/RhiTypes.h"

#if defined(__ANDROID__) || defined(__APPLE__)
// Запись кадра на телефоне и Mac заметна (1-3 мс), поток рендера её прячет
inline constexpr uint32 kDefaultRenderThread = 1;
#else
inline constexpr uint32 kDefaultRenderThread = 0;
#endif

// Устройство, кадр и отложенное освещение: файл config/dev/render.json.
// Значения расходятся по глобалам подсистем в Apply - при загрузке, до создания устройства
struct RenderSettings : config::Section<RenderSettings> {
    static constexpr const char* kRenderApiNames[] = {"d3d11", "gl", "gles"};

    // Бэкенд рендера; вне Windows d3d11 становится gl, на Android и iOS всегда gles
    CONFIG_FIELD(rhi::Backend, renderApi, rhi::Backend::D3D11, {.names = kRenderApiNames})
    // 0 - прямые вызовы бэкенда, 1 - поток рендера, 2 - запись и проигрывание в том же потоке
    CONFIG_FIELD(uint32, thread, kDefaultRenderThread, {.max = 2})
    // 0 - без постоянно отображённых колец буферов, 1 - с ними, 2 - они же и на настольном OpenGL
    CONFIG_FIELD(uint32, persistentBuffers, 1, {.max = 2})
    // Число первых кадров, команды которых пишутся в render_commands.log
    CONFIG_FIELD(uint32, commandLogFrames, {})
    CONFIG_FIELD(bool, dumpShaders, {})
    CONFIG_FIELD(bool, rhiTest, {})
    // Трёхмерные виды рисуются в цель этой доли кадра
    CONFIG_FIELD(float, scale, 1.0f, {.min = 0.5, .max = 1.0})
    CONFIG_FIELD(bool, stats, {})
    CONFIG_FIELD(bool, debugView, {})
    // Лампы поддерева светят всему виду; false - только своему поддереву, как в forward
    CONFIG_FIELD(bool, globalLamps, true)
    CONFIG_FIELD(bool, offscreenLamps, true)
    CONFIG_FIELD(float, exposure, 1.0f, {.min = 0.05, .max = 20.0})
    CONFIG_FIELD(float, glowGain, 2.0f, {.min = 0.0, .max = 20.0})
    // Лучи фар машин; false - прожекторы фар модели, как в forward
    CONFIG_FIELD(bool, headlightCones, true)

    void Apply() const;
};

inline RenderSettings gRenderSettings;
