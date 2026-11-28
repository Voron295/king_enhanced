#include "EffectColor.h"

#include <cmath>

namespace {

// 0x4BE690 - максимум из трёх; при равенстве побеждает второй/третий аргумент
float Max3(float a, float b, float c) {
    const float m = (a <= b) ? b : a;
    return (c > m) ? c : m;
}

// 0x4BE6C0 - минимум из трёх; при равенстве побеждает второй/третий аргумент
float Min3(float a, float b, float c) {
    const float m = (a >= b) ? b : a;
    return (c < m) ? c : m;
}

// 0x4BE860 - канал по позиции тона в градусах. h однократно (не по модулю)
// загоняется в [0,360), затем кусочно-линейно: [0,60) подъём, [60,180) плато,
// [180,240) спуск, [240,360) низ
float HueToRgb(float m1, float m2, float h) {
    if (h > 360.0f) {
        h -= 360.0f;
    }
    if (h < 0.0f) {
        h += 360.0f;
    }
    if (h < 60.0f) {
        return m1 + (m2 - m1) * h * (1.0f / 60.0f);
    }
    if (h < 180.0f) {
        return m2;
    }
    if (h < 240.0f) {
        return m1 + (m2 - m1) * (240.0f - h) * (1.0f / 60.0f);
    }
    return m1;
}

} // namespace

// 0x4BE6F0 - тон в градусах. Ахроматический вход (delta <= 1e-7) даёт
// hue = FLT_MAX, saturation = 0 - маркер "тона нет"; порог - (double)(float)1e-7
void RgbToHsl(float r, float g, float b, float* hue, float* lightness, float* saturation) {
    const float maxc = Max3(r, g, b);
    const float minc = Min3(r, g, b);

    const float delta = maxc - minc;
    const float sum   = minc + maxc;

    *lightness = static_cast<float>((minc + maxc) * 0.5);

    if (std::fabs(static_cast<double>(delta)) > static_cast<double>(1.0e-7f)) {
        // Насыщенность считается по разным знаменателям выше и ниже L = 0.5
        if (static_cast<double>(*lightness) >= 0.5) {
            *saturation = delta / (2.0f - maxc - minc);
        } else {
            *saturation = delta / sum;
        }

        const float kr = (maxc - r) / delta;
        const float kg = (maxc - g) / delta;
        const float kb = (maxc - b) / delta;

        float h;
        if (r == maxc) {
            h = kb - kg;
        } else if (g == maxc) {
            h = kr + 2.0f - kb;
        } else {
            h = kg + 4.0f - kr;
        }

        h *= 60.0f;
        *hue = h;
        if (h < 0.0f) {
            *hue = h + 360.0f;
        }
    } else {
        // FLT_MAX - маркер "тона нет"; нулевая насыщенность гасит его у потребителя
        *hue        = 3.4028235e38f;
        *saturation = 0.0f;
    }
}

// 0x4BE900 - обратное к RgbToHsl. m2/m1 - верхняя и нижняя опорные точки шкалы;
// три канала берутся сдвигом тона на +120 / 0 / -120 градусов
void HslToRgb(float hue, float lightness, float saturation, float* r, float* g, float* b) {
    float m2;
    if (lightness > 0.5f) {
        m2 = lightness + saturation - lightness * saturation;
    } else {
        m2 = (saturation + 1.0f) * lightness;
    }
    const float m1 = lightness + lightness - m2;

    if (saturation == 0.0f) {
        *r = lightness;
        *g = lightness;
        *b = lightness;
    } else {
        *r = HueToRgb(m1, m2, hue + 120.0f);
        *g = HueToRgb(m1, m2, hue);
        *b = HueToRgb(m1, m2, hue - 120.0f);
    }
}
