#pragma once
#include "core/common.h"

class Vector3;

// Слот источника подсветки деревьев (фары/фонари): позиция + радиус действия
// (Z в интенсивности не участвует - спад только по XY-дистанции).
struct TreeLamp {
    float x {};      // 0x00
    float y {};      // 0x04
    float z {};      // 0x08
    float radius {}; // 0x0C

    // 0x5CDA00 - вклад фонаря в точке pos.
    double Intensity(const Vector3* pos) const;
};

// Список фонарей кадра. Фары добавляются по ходу кадра (расчёт пятен машины, раз за кадр), а
// подсветку деревьев все виды кадра считают по фонарям прошлого кадра: набор не зависит от
// того, нарисованы машины до деревьев или после, и одинаков в главном виде, кабине и зеркалах
struct TreeLampGrid {
    static constexpr uint32 kMaxLamps = 10;

    TreeLamp mLamps[kMaxLamps];   // фонари прошлого кадра - их читает SumLight
    uint32 mCount {};
    TreeLamp mPending[kMaxLamps]; // фонари этого кадра
    uint32 mPendingCount {};

    // 0x5CDA70
    TreeLampGrid() = default;

    // 0x5CDAA0 - суммарная подсветка от всех фонарей.
    double SumLight(const Vector3* pos) const;

    // 0x5CDB20 - одиннадцатый фонарь кадра молча теряется
    void AddLamp(const TreeLamp& lamp) {
        if (mPendingCount != kMaxLamps) {
            mPending[mPendingCount] = lamp;
            ++mPendingCount;
        }
    }

    // Начало кадра (подготовка кадра): собранное за прошлый кадр становится видимым
    void BeginFrame() {
        for (uint32 i = 0; i < mPendingCount; ++i) {
            mLamps[i] = mPending[i];
        }
        mCount        = mPendingCount;
        mPendingCount = 0;
    }
};

// 0x70EC18 - nullptr, пока не создан
inline TreeLampGrid* gTreeLampGrid = nullptr;
