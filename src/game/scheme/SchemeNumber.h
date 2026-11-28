#pragma once
#include "core/common.h"
#include "game/scheme/SchemeBigInt.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeValue.h"

// 0x64C044 - SchemeNumber: числовое value (тег 6), пара double (вещественная и
// мнимая части). Аллокация - числовой пул через классовый operator new.
class SchemeNumber : public SchemeItem {
public:
    // Пул класса 0x20
    static void* operator new(size_t size) { return SchemeNumberPool_Alloc((uint32)size); }
    static void operator delete(void* p) { SchemeNumberPool_Free(p); }

    // 0x4B0D50 - число из целого (мнимая часть зануляется).
    SchemeNumber(int isLiteral, uint32 value);

    // 0x4B0DA0 - то же, но значение знаковое.
    SchemeNumber(int isLiteral, int32 value);

    // 0x4B0DD0 - число из пары рациональных дробей числовой башни.
    SchemeNumber(int inexact, SchemeRational* real, SchemeRational* imag);

    virtual int TypeTag() { return kSchemeTagNumber; }  // 0x4B0D10
    virtual const char* ToString() { return "Number"; } // 0x4B0D20

    // 0x4B1080
    double ToDouble() { return mValue; }
    // 0x4B1090 - усечение к нулю
    int64 ToInt64() { return (int64)mValue; }

    double mValue; // вещественная часть
    double mImag;  // мнимая часть (полярная форма: угол)
};

// 0x4A28A0 - число из пула: value = (double)(uint32)*pValue, флаг литерала =
// *pIsLiteral. ctx игнорируется.
SchemeValue Scheme_makeNumber(void* ctx, int* pIsLiteral, uint32* pValue);

// 0x4B2A60 - число из пары рациональных дробей числовой башни; *pInexact взводит
// бит 0 флагов. ctx не используется.
SchemeValue Scheme_makeNumberFromRational(void* ctx, int* pInexact, SchemeRational* real, SchemeRational* imag);

// 0x457790 - то же, что Scheme_makeNumber, но со знаковым значением. Зовут
// конфиг-загрузчики evehicles.sch (LoadEVehiclesFromScheme) и сценария.
SchemeValue Scheme_makeNumberFromInt(void* ctx, int* pIsLiteral, int32* pValue);
