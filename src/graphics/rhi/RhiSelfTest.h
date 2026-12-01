#pragma once
#include "graphics/rhi/Device.h"

namespace rhi {

// Настройка render.rhiTest: самотест после создания устройства
inline bool gRunSelfTest = false;

// Цели нескольких форматов в одном проходе, глубина D32F для выборки и чтения,
// куб и массив с целями на грань и слой, сэмплер сравнения, смещение и зажим
// глубины, виды и формат sRGB: рисует, читает назад и сверяет. Итог и каждая
// проверка - в журнал отладки. false - есть расхождения
bool RunSelfTest(Device& device);

} // namespace rhi
