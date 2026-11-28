#include "MarineLut.h"

#include <cmath>

// Таблицы по 360 значений f(i градусов): 360 обеспечивает и индекс % 360 в читателях
static float gMarineCosTable[360] = {};
static float gMarineSinTable[360] = {};
// Falloff-рампа 1 - 0.01k / 3, 300 значений
static float gMarineFalloffTable[300] = {};

// 180 / pi
static const float gMarineDegScale = 57.2956467f;

// 0x60B950. Берётся модуль аргумента, поэтому функция чётная: sin(|x|)
double MarineSinLut(float rad) {
    float a = rad;
    if (rad < 0.0f) {
        a = -a;
    }
    const int32 deg = static_cast<int32>(static_cast<double>(gMarineDegScale) * a);
    return gMarineSinTable[deg % 360]; // a >= 0 -> deg >= 0
}

// 0x60B9D0. Результат отрицается при x < 0, поэтому функция нечётная: sign(x) * cos(|x|)
double MarineCosLut(float rad) {
    const int32 deg = static_cast<int32>(static_cast<double>(gMarineDegScale) * rad);
    if (rad < 0.0f) {
        return -gMarineCosTable[(-deg) % 360];
    }
    return gMarineCosTable[deg % 360];
}

// 0x60BA90. Угол i * 3.1416f / 180; falloff копится в double шагом 0.01f.
// Библиотечные sin/cos дают те же float-таблицы: все 720 значений далеко от
// границы округления во float
void MarineLutInit() {
    for (int32 i = 0; i < 360; ++i) {
        gMarineSinTable[i] = (float)std::sin((double)i * 3.1416f * 0.0055555557f);
    }
    for (int32 i = 0; i < 360; ++i) {
        gMarineCosTable[i] = (float)std::cos((double)i * 3.1416f * 0.0055555557f);
    }
    double x = 0.0;
    for (int32 k = 0; k < 300; ++k) {
        x += 0.01f;
        gMarineFalloffTable[k] = (float)(1.0 - x * 0.33333334f);
    }
}
