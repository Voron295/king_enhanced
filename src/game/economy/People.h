#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// Пешеходная группа - запись `people` файлов ENV/mod_*.sch. Одна запись даёт
// несколько объектов, и в реестр их кладёт сам разборщик.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool):
//   ( people  "ad"
//       ( DAYGW    "AD1_people_key"  0.65 )
//       ( DAYONLY  "AD2_people_key"  0.55 )
//       ( DAYGW    "AD4_people_key"  0.55 ) )
// [1] - модуль уровня (общий для всех групп записи), дальше - произвольное
// число троек (<условие> <ключ ресурса> <вероятность>).

class PeopleGroup {
public:
    // Условие появления группы (символ первого элемента тройки).
    enum Condition {
        kUnconditional  = 1, // UNCONDITIONAL
        kDayOnly        = 2, // DAYONLY
        kGoodWeather    = 3, // GOODWEATHER
        kDayGoodWeather = 4, // DAYGW
    };

    // 0x4124B0. mCondition и mChance пишет разбор (неизвестный символ условия -
    // диагностика "Undefined" severity 1, она завершает игру).
    PeopleGroup();

    std::vector<char> mKey; // ключ ресурса ("AD1_people_key")
    int32 mModuleId {-1};   // модуль уровня из [1]
    // Та же строка, что и в mKey: оба поля читаются из одного элемента тройки.
    std::vector<char> mKeyCopy;
    uint8 mActive {};    // группа включена по условию и броску mChance
    int32 mCondition {}; // Condition
    double mChance {};   // вероятность из тройки (0.45..1.0)
};

inline std::vector<PeopleGroup*> gPeopleGroups; // 0x68CED0

// 0x411DB0 - разбор записи `people`, handle потребляется. Результата нет:
// группы кладёт в gPeopleGroups сам разборщик.
void LoadPeopleFromScheme(SchemeValue entry);
