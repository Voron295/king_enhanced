#pragma once
#include "core/common.h"

// SchemeBigInt / SchemeRational - числовое представление Scheme-башни.
// Башня считает всё в произвольной точности: даже целое "123" накапливается как
// bignum, а дробь хранится рационально (num/den) и сводится в double только в
// конструкторе SchemeNumber.
//
// SchemeBigInt: шапка из трёх uint16, за ней 16-битные лимбы little-endian.
// mCapacity == 0 - статическая константа библиотеки, такой объект никогда не
// освобождается (проверка `if (p && p->mCapacity)` перед delete).
struct SchemeBigInt {
    uint16 mLimbCount; // 0x00
    uint16 mCapacity;  // 0x02  0 = статическая константа (не освобождать)
    uint16 mSign;      // 0x04  1 = плюс
    uint16 mLimbs[1];  // 0x06  лимбы little-endian (реальная длина mLimbCount)
};

// Статические константы библиотеки (ёмкость 0 - не освобождаются, их можно
// свободно класть в поля).
inline SchemeBigInt gSchemeBigIntZero {1, 0, 1, {0}};     // 0x6703F0
inline SchemeBigInt gSchemeBigIntOne {1, 0, 1, {1}};      // 0x6703F8
inline SchemeBigInt gSchemeBigIntMinusOne {1, 0, 0, {1}}; // 0x670400
static SchemeBigInt* const kSchemeBigIntZero     = &gSchemeBigIntZero;
static SchemeBigInt* const kSchemeBigIntOne      = &gSchemeBigIntOne;
static SchemeBigInt* const kSchemeBigIntMinusOne = &gSchemeBigIntMinusOne;

// 0x48B210 - запись беззнакового 32-битного модуля (1-2 лимба, знак -> плюс).
SchemeBigInt* SchemeBigInt_SetFromUint32(SchemeBigInt* dst, uint32 value);

// 0x48B1E0 - целое из знакового int.
SchemeBigInt* SchemeBigInt_FromInt(SchemeBigInt* dst, int32 value);

// 0x48B0D0 - dst = src (dst переаллоцируется при нехватке; dst == 0 -> новый;
// src == 0 -> очистка с занулением лимбов).
SchemeBigInt* SchemeBigInt_Assign(SchemeBigInt* dst, SchemeBigInt* src);

// 0x48B2D0 - p = 0 на месте (лимбы не зануляются); null/константа -> библиотечный ноль.
SchemeBigInt* SchemeBigInt_SetZero(SchemeBigInt* p);

// 0x48B300 - p = +-1 на месте (sign: 1 = плюс); null/константа -> библиотечная +-1.
SchemeBigInt* SchemeBigInt_SetSignedOne(SchemeBigInt* p, int32 sign);

// 0x48B350 - сравнение модулей (разность числа лимбов / старшего несовпадения).
int32 SchemeBigInt_CompareMagnitude(SchemeBigInt* a, SchemeBigInt* b);

// 0x48AE00 - сборка из сырого диапазона лимбов (хвост зануляется; источник
// может лежать в лимбах самого dst - старый dst освобождается после копии).
SchemeBigInt* SchemeBigInt_BuildFromLimbs(SchemeBigInt* dst, const uint16* srcLimbs, int32 srcCount, uint16 sign, int32 limbCount);

// 0x48AEE0 - нулевое число из limbCount лимбов (содержимое не сохраняется).
SchemeBigInt* SchemeBigInt_MakeZeroed(SchemeBigInt* dst, int32 limbCount);

// 0x48AF80 - изменить число лимбов, сохранив содержимое (новый хвост - нули).
SchemeBigInt* SchemeBigInt_ResizePreserve(SchemeBigInt* dst, int32 limbCount);

// 0x48B750 - dst = a * b (dst - подсказка-приёмник, обычно один из операндов).
SchemeBigInt* SchemeBigInt_Mul(SchemeBigInt* a, SchemeBigInt* b, SchemeBigInt* dst);

// 0x48B3A0 - dst = (negA ? -a : a) + (negB ? -b : b).
SchemeBigInt* SchemeBigInt_AddSub(SchemeBigInt* a, int32 negA, SchemeBigInt* b, int32 negB, SchemeBigInt* dst);

// 0x48C940 - dst = -src (dst - подсказка-приёмник).
SchemeBigInt* SchemeBigInt_Neg(SchemeBigInt* src, SchemeBigInt* dst);

// 0x48C0C0 - деление лимбового массива на один лимб. Частное пишется в
// quotientOut (может совпадать с dividend), возврат - остаток. quotientOut == 0 ->
// считается только остаток. divisor == 1 -> возврат 0 без записи частного.
int SchemeBigInt_DivModSmall(uint16* dividend, int32 count, uint16 divisor, uint16* quotientOut);

// 0x48BAB0 - dst = src * scalar; знак результата - src->mSign == (scalar >= 0).
SchemeBigInt* SchemeBigInt_ScaleBySmall(SchemeBigInt* src, int32 scalar, SchemeBigInt* dst);

// 0x48C440 - dst = src, сдвинутый на bits бит (bits > 0 - влево, bits <= 0 - вправо);
// сдвигается только модуль.
SchemeBigInt* SchemeBigInt_ShiftBits(SchemeBigInt* src, int32 bits, SchemeBigInt* dst);

// 0x48BCA0 - частное src / b (усечение к нулю), знак = (src.sign == b.sign).
// Остаток отбрасывается. b == 0 -> фатальная "attempted division by zero".
SchemeBigInt* SchemeBigInt_Divide(SchemeBigInt* src, SchemeBigInt* b, SchemeBigInt* dst);

// 0x48C660 - НОД модулей |a| и |b| свежим положительным целым.
SchemeBigInt* SchemeBigInt_Gcd(SchemeBigInt* a, SchemeBigInt* b);

// 0x48C990 - *out = копия Gcd(*pa, *pb); временный НОД освобождается. Возврат out.
SchemeBigInt** SchemeBigInt_GcdInto(SchemeBigInt** out, SchemeBigInt** pa, SchemeBigInt** pb);

// 0x48ABC0 - значение дроби (*pNum / *pDen) как double = (double)целая_часть +
// (double)остаток / (double)знаменатель.
double SchemeBigInt_RatioToDouble(SchemeBigInt** pNum, SchemeBigInt** pDen);

// 0x48ADD0 - освобождение временного целого (константы с ёмкостью 0 не трогаются).
inline void SchemeBigInt_Free(SchemeBigInt* p) {
    if (p && p->mCapacity) {
        ::operator delete(p);
    }
}

// SchemeRational - пара {числитель, знаменатель}. Ридер строит её для вещественной
// и мнимой части и отдаёт в конструктор SchemeNumber.
struct SchemeRational {
    SchemeBigInt* mNum;
    SchemeBigInt* mDen;

    SchemeRational()                                 = default;
    SchemeRational(const SchemeRational&)            = delete;
    SchemeRational& operator=(const SchemeRational&) = delete;

    // 0x4912A0 - сначала знаменатель, потом числитель.
    ~SchemeRational();

    // 0x4911B0 - проверка нулевого знаменателя ("Zero denominator."), вынос знака
    // из знаменателя, сокращение на НОД.
    void Normalize();
};

// 0x4B2890 - r = value / 1 (знаменатель - общая константа).
inline SchemeRational* SchemeRational_SetFromInt(SchemeRational* r, int value) {
    r->mNum = SchemeBigInt_FromInt(0, value);
    r->mDen = kSchemeBigIntOne;
    return r;
}

inline SchemeRational::~SchemeRational() {
    SchemeBigInt_Free(mDen);
    SchemeBigInt_Free(mNum);
}

// Дробь как double. Оба аргумента - указатели на слоты дроби.
inline double SchemeRational_ToDouble(SchemeRational* r) {
    return SchemeBigInt_RatioToDouble(&r->mNum, &r->mDen);
}

// 0x4B2230 - *out = -(*src) свежим объектом.
inline SchemeBigInt** SchemeBigInt_Negate(SchemeBigInt** out, SchemeBigInt** src) {
    SchemeBigInt* tmp = SchemeBigInt_Neg(*src, kSchemeBigIntZero);
    *out              = SchemeBigInt_Assign(0, tmp);
    SchemeBigInt_Free(tmp);
    return out;
}
