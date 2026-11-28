#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class TheGame;

// 0x64C63C - зоны спавна TaskDrops: кольцевые кэши точек, из которых эмиттеры берут
// места рождения капель. mCount - монотонный курсор записи (не размер): индекс элемента -
// mCount % 50, выборка ограничена min(mCount-1, 49). Слот деструктора - третий
class DropZoneList {
public:
    // 0x4C1E00 - случайная точка из кольца (индекс из VisualRand); 0 - кольцо пустое
    virtual int PickRandom(Vector3* outPos, Vector3* outNormal);

    // Развернуть запись idx в конкретную точку и нормаль
    virtual int Sample(int32 idx, Vector3* outPos, Vector3* outNormal);

    // Объявлен третьим ради порядка слотов vtable
    virtual ~DropZoneList() = default;

    // 0x4C1380
    virtual void Clear() { mCount = 0; }

    // Подкачать одну новую запись за кадр; у части наследников пустой,
    // и тогда кольцо никогда не наполняется
    virtual void Refill(TheGame* game) { (void)game; }

    int32 mCount {}; // монотонный курсор записи
};
