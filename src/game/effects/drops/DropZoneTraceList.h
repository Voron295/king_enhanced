#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneList.h"
#include "game/effects/traces/TraceGroundRef.h"
#include "math/Vector3.h"

class BlockRoom;
class ColPoint;

// Кольцо из 50 привязок к земле; запись - TraceGroundRef, тот же тип, что у следов шин
class DropZoneTraceList : public DropZoneList {
public:
    // 0x4C17C0 / 0x4C1E70 / 0x4C1900
    DropZoneTraceList();

    // 0x4C1390 - три гейта подряд (привязка есть / модуль совпадает с модулем машины
    // игрока / дистанция до камеры < 100), затем ветвление по типу формы 5 / 6 / 8 / прочее
    int Sample(int32 idx, Vector3* outPos, Vector3* outNormal) override;

    // Записать попадание в кольцо и сдвинуть курсор
    void StoreContact(const ColPoint& contact, BlockRoom* room);

    TraceGroundRef mZones[50];
};
