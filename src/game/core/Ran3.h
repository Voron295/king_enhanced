#pragma once
#include "core/common.h"

// Субтрактивный ГСЧ Кнута (Numerical Recipes "ran3"), 55-элементная таблица. Экземпляры независимы, каждый
// со своим seed'ом и ролью: gWorldRan3 - мировой (xAiStartWorld сеет от игрового времени ^ 0x9A4EC86, стартовые
// разбросы); gAiRan3 - рантаймовый AI (спавн техники, шансы job'ов, период ObstaclesJob, взятки и мафия);
// gMidiRan3 - перемешивание треков MIDI-плеера. Свой экземпляр есть и у Scheme-порта (SchemeRan3).
// Модуль беззнаковый: знаковое деление дало бы другую последовательность

struct Ran3State {
    int32 mTable[55] {}; // ma[]
    uint32 mInext {};
    uint32 mInextp {};

    // Все экземпляры по фиксированным адресам строятся одинаково: нулевая
    // таблица и посев константой
    Ran3State() { SeedCommon(161803398); }

    // Общая часть посева: mTable[54] = seed; 54 шага по ii = (21*i) % 55; четыре разогревочных прохода
    // t[i] -= t[(i+31) % 55]; mInext = 0; mInextp = 31. Предзануление таблицы остаётся у вызывателей и различается:
    // у мирового только mTable[0] = 0, у AI - вся таблица. Слот 34 цикл не пишет: у мирового ran3 там остаётся
    // содержимое прошлой сессии
    void SeedCommon(int32 seed) {
        mTable[54] = seed;

        int32 mj = seed;
        int32 mk = 1;
        for (uint32 i = 0; i < 0x46Eu; i += 21) {
            const uint32 ii = i % 55u;
            mTable[ii]      = mk;
            mk              = mj - mk;
            mj              = mTable[ii];
        }
        for (int32 k = 0; k < 4; ++k) {
            for (uint32 i = 0; i < 55u; ++i) {
                mTable[i] -= mTable[(i + 31u) % 55u];
            }
        }
        mInext  = 0;
        mInextp = 31;
    }

    // Один шаг генератора. Возврат - беззнаковое "сырое" число (вызыватели
    // берут от него остаток по своему модулю).
    uint32 Next() {
        mInext  = (mInext + 1) % 55u;
        mInextp = (mInextp + 1) % 55u;
        mTable[mInext] -= mTable[mInextp];
        return static_cast<uint32>(mTable[mInext]);
    }
};

inline Ran3State gWorldRan3; // 0x68A890
inline Ran3State gAiRan3;    // 0x68B9E8
inline Ran3State gMidiRan3;  // 0x723B78
