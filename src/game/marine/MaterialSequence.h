#pragma once
#include "core/common.h"

class Material;

// Анимированная последовательность материалов (флипбук) моря, создаётся
// MarineSurface::AllocSeaMaterialRef. Для воды count = 1 (единственный материал
// "mat_sea0" морского сегмента), поэтому кадр всегда 0
struct MaterialSequence {
    uint32 mCount {};   // число кадров (0 - кадр всегда 0)
    int32 mBaseTime {}; // базовое время анимации, мс
    // Никто не пишет: ненулевое значение защищает Update от деления на ноль
    int32 mStep {1};         // мс на кадр
    uint32 mCurrentFrame {}; // индекс в mMaterials
    Material* mMaterials[10] {};

    // 0x6056E0. count больше 10 не проверяется и затирает память за объектом
    MaterialSequence(uint32 count, Material* const* materials);

    // 0x605720 - пересчитать текущий кадр по времени. Возврат - число полных
    // прокруток последовательности
    uint32 Update(int32 time);

    // 0x605780
    Material* GetMaterial() const;
};
