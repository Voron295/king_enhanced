#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// AI-конфиги уровня:
//   ms.sch    -> gAiMessages         - список пар (ключ . "текст");
//   vd.sch    -> gAiVehicles         - описания техники по строковому id;
//   names.sch -> gVrIdentityRegistry - разобранные записи "личностей" NPC.
// Первые две таблицы хранят cons-дерево как есть.

// Запись names.sch: (<имя> <пол> <роль> <лицо> <флаги> (<порогА> <порогБ>)).
// Хвост необязателен: недочитанные поля остаются от конструктора.
class VrIdentityEntry {
public:
    // Значения mSex
    enum : int32 {
        kSexMale   = 1,
        kSexFemale = 2
    };

    // Значения mRole
    enum : int32 {
        kIdentityTrucker = 1,
        kIdentityMafia   = 2,
        kIdentityPolice  = 3
    };

    // 0x40E370
    VrIdentityEntry() = default;

    int32 mSex {};           // 0x00
    std::vector<char> mName; // 0x04
    int32 mFlags {};         // 0x10
    int32 mImageIndex {};    // 0x14  индекс лица; запись ищется по паре (mRole, mImageIndex)
    int32 mRole {};          // 0x18
    // Счётчики занятости: первый для TractorType 1/2/5/6, второй для 7/8/9.
    // Заполняются в рантайме.
    int32 mRefCountMain {};    // 0x1C
    int32 mRefCountService {}; // 0x20

    // Вероятностные пороги, сравниваются как `порог * 1e6` против `rand % 1e6`:
    //   mOrderSeekChance  - шанс взять ближайший заказ вместо случайного маршрута;
    //   mMafiaPeaceChance - шанс мафии НЕ атаковать (1.0 - не атакует никогда).
    double mOrderSeekChance {1.0};  // 0x28
    double mMafiaPeaceChance {1.0}; // 0x30
};

inline std::vector<SchemeValue> gAiMessages; // 0x68A870

// 0x40E3A0 - текст сообщения по ключу из gAiMessages.
// Ключа нет - фатальный ассерт "Cannot find message".
const char* FindAiMessage(const char* key);
inline std::vector<SchemeValue> gAiVehicles;             // 0x68B9D8
inline std::vector<VrIdentityEntry> gVrIdentityRegistry; // 0x68A978

// 0x40D2E0 - прочитать ms.sch, vd.sch и names.sch каталога уровня.
void LoadAiSchemeFiles();
