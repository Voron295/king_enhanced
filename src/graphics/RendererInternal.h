#pragma once
#include "core/common.h"

// Начало прохода: следующий материал настраивается целиком
void ResetMaterialCache();

// 0x67EF88 - глобальный счётчик поколений world-transform (снимок в mTransformStamp)
inline int32 gTransformGeneration = 1;
