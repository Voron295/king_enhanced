#pragma once

// Цветовые хелперы эффектов: модель HSL с углом тона в градусах (0..360)

// 0x4BE6F0 - ахроматический вход (max - min <= 1e-7) отдаёт hue = FLT_MAX,
// saturation = 0; потребитель обязан гасить его нулевой насыщенностью
void RgbToHsl(float r, float g, float b, float* h, float* l, float* s);

// 0x4BE900 - при saturation == 0 отдаёт серый (r = g = b = lightness),
// поэтому FLT_MAX в hue безвреден
void HslToRgb(float h, float l, float s, float* r, float* g, float* b);
