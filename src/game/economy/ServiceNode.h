#pragma once
#include "core/common.h"
#include "game/economy/VehCoeff.h"
#include "game/scheme/SchemeValue.h"
#include "math/dVector3.h"

#include <vector>

// Запись узла сервиса.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool):
//   ( service  STO_AA  ""  0  "STO_AA"
//       ( ( PR_FORCED_ENGINE 1 ) ( PR_TIRES 2 ) ... ) )
//   ( service  BENZO_AC  ""  10  "benzo_ac"  ( ( PR_FUEL 1 ) )  ( 4031 ) )
// Позиционно: [1] ключ-символ, [2] отображаемое имя, [3] число -> mKind,
// [4] имя узла (обязательно - ненайденное фатально), [5] список предложений
// (<ключ системы RESTABLE.SCH> <маска вариантов>), [6] необязательный список
// чисел.
class ServiceNode {
public:
    // 19 элементов mCoeffs {mId = 0, mCoeff = 1.0}, mNodeId = -1.
    ServiceNode();

    // Какие апгрейды предлагает узел. Индекс = позиция системы в gRestable
    // (RESTABLE.SCH), mId - маска вариантов из конфига (у PR_TIRES бывает 2).
    VehCoeff mCoeffs[19];
    SchemeValue mName;              // ключ записи (символ конфига)
    std::vector<char> mDisplayName; // вторая строка записи (в стоке пустая)
    int32 mKind {};                 // число записи; никем не читается
    int32 mNodeId {-1};             // индекс узла в gNodes
    dVector3 mPos {};               // координаты узла
    std::vector<int32> mNumbers;    // необязательный последний элемент
                                    // записи: список чисел как есть
                                    // (в стоке одно, напр. 4031;
                                    // назначение не установлено)

    // 0x4046B0
    ~ServiceNode();
};
