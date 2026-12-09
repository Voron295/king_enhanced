#pragma once
#include "core/common.h"

class BlockBase;
class ModelInstanceState;

// Индексы таблицы зон повреждения кузова (ключи "Damage<зона>Key")
enum : int32 {
    // Зона "1"
    kWearZoneMain        = 0,
    kWearZoneFrontCenter = 1,
    kWearZoneFrontRight  = 2,
    kWearZoneFrontLeft   = 3,
    kWearZoneRight       = 4,
    kWearZoneLeft        = 5,
    kWearZoneBackRight   = 6,
    kWearZoneBackLeft    = 7,
    kWearZoneBackCenter  = 8,
};

// Запись таблицы зон повреждения кузова, которую строит BuildWearRecords в
// MovingBox::mWearRecords: девять записей, по одной на ключ геометрии
// "Damage<зона>Key" (зоны "1", FC, FR, FL, R, L, BR, BL, BC)
struct VehicleWearRecord {
    BlockBase* mDamageKeyBlock; // блок "Damage<зона>Key"
    // Текущий уровень повреждения зоны (-> Vehicle::mDamageLevels[i]); построитель
    // оставляет 0, наполняет геймплей
    int32 mValue;
    int32 mSource;   // максимум зоны: 4 у "1", 3 у FC/FR/FL/BR/BL, 1 у R/L/BC
    float mFraction; // доля износа зоны в [-1, 1]
    float mRate;     // 0.1f у всех зон, кроме FC (0.05f)

    // 0x5893B0 - принять долю износа зоны; вне [0, 1] не пишется ни mFraction, ни mValue
    void SetFraction(float v);
    // 0x5893F0 - добавить износ amount * mRate (доля ограничена сверху единицей) и
    // пересчитать уровень повреждения
    void AddWear(float amount);
    // 0x589380 - выставить уровень зоны level в [0, mSource] (иначе ничего) и долю
    // mFraction = level / mSource
    void SetLevel(int32 level);
    // 0x589430 - расход бюджета ремонта или повреждения зоны: положительный *budget
    // чинит, отрицательный ломает. 1 - бюджет израсходован полностью
    int32 Repair(float* budget, float weight);
};

// 0x546840 - таблица зон повреждения в состояние экземпляра: блоку-ключу каждой зоны - номер
// списка по уровню повреждения
void ApplyWearRecordsTable(ModelInstanceState& state, const VehicleWearRecord* records, int32 count);

// 0x546570 - построить таблицу зон повреждения и её счётчик (всегда 9)
void BuildWearRecords(VehicleWearRecord** records, int32* count);
