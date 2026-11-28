#pragma once
#include "Vector3.h"

// Опорный базис движка: мир Z-вверх, Y-вперёд, X-вправо. Векторы только читаются.
inline Vector3 gWorldRight = {1.0f, 0.0f, 0.0f}; // 0x702660
inline Vector3 gWorldFront = {0.0f, 1.0f, 0.0f}; // 0x702640
inline Vector3 gWorldUp    = {0.0f, 0.0f, 1.0f}; // 0x702650
// Нулевой вектор; Vector3::Normalized отдаёт его при вырожденной длине.
inline Vector3 gZeroVector {0.0f, 0.0f, 0.0f}; // 0x702670
