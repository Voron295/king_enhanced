#pragma once
#include "core/common.h"

// Шаг генератора MSVC CRT, записанный явно: rand других CRT отдаёт иные числа
// и до RAND_MAX больше 32767, а на шкалу 1/32767 опираются циклы отбора
inline int32 MsvcRandNext(uint32& state) {
    state = state * 214013u + 2531011u;
    return static_cast<int32>((state >> 16) & 0x7FFF);
}

// 0x61ED5E / 0x61ED51 - rand/srand игры, поток случайных чисел логики. Состояние
// у каждого потока своё и начинается с 1, как в MSVC CRT
inline uint32& KingRandState() {
    static thread_local uint32 state = 1;
    return state;
}
inline int KingRand() {
    return MsvcRandNext(KingRandState());
}
inline void KingSrand(uint32 seed) {
    KingRandState() = seed;
}

// Поток для того, что влияет только на картинку и звук (частицы, огоньки,
// деревья, погода). Отделён от KingRand, чтобы число выборок, зависящее от
// камеры, разрешения и видимости, не сдвигало поток логики
inline uint32& VisualRandState() {
    static thread_local uint32 state = 0x56495355u;
    return state;
}
inline int VisualRand() {
    return MsvcRandNext(VisualRandState());
}
inline void VisualSrand(uint32 seed) {
    VisualRandState() = seed;
}

// Множитель перевода KingRand() в [0..1], ровно 1/32767. Производные шкалы из него не выводятся:
// у искр 0.8/32767 расходится с 0.8f * kKingRandScale в последнем бите, такие константы -
// литералом на месте вызова
static const float kKingRandScale = 1.0f / 32767.0f;
