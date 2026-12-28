#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Rand-таблицы растительности террейна. Заполняет их InitRandomTables при
// создании чанк-слоёв, читает сэмплер клеток TerrainDetailGridLayer. За 256
// основными записями идёт дубль первых 258: сэмплеры индексируют до 513.
inline constexpr int32 kVegTableDup  = 258;
inline constexpr int32 kVegTableSize = 256 + kVegTableDup;

// Нижний порог высоты для растительности; InitRandomTables его не трогает
inline float gVegAltMin                   = 467.0f; // 0x728868
inline float gVegCellScale[kVegTableSize] = {};     // 0x72886C - масштаб клетки 0.25..0.5
inline int32 gVegTypes[kVegTableSize]     = {};     // 0x729074 - типы клеток 0..3
inline Vector3 gVegNormals[kVegTableSize] = {};     // 0x729880 - единичные векторы
inline int32 gVegShuffle[kVegTableSize]   = {};     // 0x72B098 - перестановка
inline int32 gVegAlive[kVegTableSize]     = {};     // 0x72B8A0 - клетка занята
