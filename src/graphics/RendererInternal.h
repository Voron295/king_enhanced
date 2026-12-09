#pragma once
#include "core/common.h"

#include <atomic>

// Начало прохода: следующий материал настраивается целиком
void ResetMaterialCache();

// 0x67EF88 - глобальный счётчик поколений world-transform (снимок в mTransformStamp)
inline std::atomic<int32> gTransformGeneration {1};
