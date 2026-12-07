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

    CONFIG_FIELD(rhi::Backend, renderApi, rhi::Backend::D3D11, {.label = "Бэкенд", .tooltip = "Вне Windows d3d11 становится gl, на Android и iOS всегда gles", .names = kRenderApiNames})
    CONFIG_FIELD(uint32, thread, kDefaultRenderThread, {.max = 2, .label = "Поток рендера", .tooltip = "0 - прямые вызовы бэкенда, 1 - поток рендера, 2 - запись и проигрывание в том же потоке (отладка записи)"})
    CONFIG_FIELD(uint32, persistentBuffers, 1, {.max = 2, .label = "Постоянно отображённые буферы", .tooltip = "0 - выключены, 1 - включены на GLES, 2 - и на настольном OpenGL"})
    CONFIG_FIELD(uint32, commandLogFrames, {}, {.label = "Кадров в журнале команд", .tooltip = "Число первых кадров, команды которых пишутся в render_commands.log (при thread не 0)"})
    CONFIG_FIELD(bool, dumpShaders, {}, {.label = "Выгрузка шейдеров GL", .tooltip = "Собранные варианты программы сцены GL дописываются в shader_variants.txt (для tools/shader_check)"})
    CONFIG_FIELD(bool, rhiTest, {}, {.label = "Самотест RHI", .tooltip = "Проверка возможностей RHI после создания устройства, итог - в king_debug.log"})
    CONFIG_FIELD(float, scale, 1.0f, {.min = 0.5, .max = 1.0, .label = "Доля кадра", .tooltip = "Трёхмерные виды рисуются в цель этой доли кадра"})
    CONFIG_FIELD(bool, stats, {}, {.label = "Статистика кадра"})
    CONFIG_FIELD(bool, debugView, {}, {.label = "Вид из фар", .tooltip = "Вид из фар машины игрока в углу кадра"})
    CONFIG_FIELD(bool, globalLamps, true, {.label = "Лампы светят всему виду", .tooltip = "Выключено - лампа поддерева светит только своему поддереву, как в forward"})
    CONFIG_FIELD(bool, offscreenLamps, true, {.label = "Лампы вне обхода", .tooltip = "Подавать лампы, до блоков которых обход вида не дошёл; только при globalLamps"})
    CONFIG_FIELD(float, exposure, 1.0f, {.min = 0.05, .max = 20.0, .label = "Экспозиция", .tooltip = "Множитель яркости перед tone mapping"})
    CONFIG_FIELD(float, glowGain, 2.0f, {.min = 0.0, .max = 20.0, .label = "Усиление свечений", .tooltip = "Множитель яркости светящегося отложенного прозрачного"})
    CONFIG_FIELD(float, glassShift, 0.1f, {.min = 0.0, .max = 0.2, .label = "Капли на стекле: сдвиг", .tooltip = "Насколько капля сдвигает картинку за стеклом у своего края, в долях высоты кадра", .format = "%.3f"})
    CONFIG_FIELD(float, glassBlur, 0.0025f, {.min = 0.0, .max = 0.02, .label = "Капли на стекле: размытие", .tooltip = "Радиус размытия картинки в капле, в долях высоты кадра", .format = "%.4f"})
    CONFIG_FIELD(float, glassShade, 0.1f, {.min = 0.0, .max = 1.0, .label = "Капли на стекле: тёмный край", .tooltip = "Затемнение края капли, 0 - без затемнения", .format = "%.2f"})
    CONFIG_FIELD(bool, headlightCones, true, {.label = "Лучи фар", .tooltip = "Выключено - прожекторы фар модели, как в forward, без света стоп-сигналов и заднего хода"})

    void Apply() const;
};

inline RenderSettings gRenderSettings;
