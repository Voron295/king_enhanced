#pragma once
#include "core/common.h"

// Табличные sin/cos морской волны. Аргумент в радианах квантуется до целых
// градусов, поэтому подменять их библиотечными нельзя: волна изменится.
// Обработка знака аргумента перепутана между функциями:
// MarineCosLut(x) = sign(x) * cos(|x|), MarineSinLut(x) = sin(|x|). Фазы в
// SampleWaveHeight/BuildVertexPlain бывают отрицательными, так что это влияет на волну.
// Таблицы наполняет MarineLutInit из MarineSurface::Init

// 0x60B950
double MarineSinLut(float rad);

// 0x60B9D0
double MarineCosLut(float rad);

// 0x60BA90 - наполнить таблицы синусов, косинусов и falloff-рампу. Идемпотентна
void MarineLutInit();
