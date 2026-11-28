#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneTraceList.h"

class TheGame;

// 0x64C668 - зона с фильтром попадания по типу поверхности
class DropZoneTraceRay : public DropZoneTraceList {
public:
    // 0x4C1F50 - один трассирующий луч за кадр: случайная точка в конусе обзора ->
    // поиск сцены -> вертикальный отрезок
    void Refill(TheGame* game) override;
};
