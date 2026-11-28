#include "game/scheme/SchemeNumber.h"

#include "game/scheme/SchemeError.h"

// 0x4B0D50
SchemeNumber::SchemeNumber(int isLiteral, uint32 value) {
    mValue = (double)value;
    mImag  = 0.0;
    if (isLiteral) {
        mFlags = 1;
    }
}

// 0x4B0DA0 - то же, но со знаковым значением.
SchemeNumber::SchemeNumber(int isLiteral, int32 value) {
    mValue = (double)value;
    mImag  = 0.0;
    if (isLiteral) {
        mFlags = 1;
    }
}

// 0x4B0DD0 - обе дроби сводятся в double.
SchemeNumber::SchemeNumber(int inexact, SchemeRational* real, SchemeRational* imag) {
    mValue = SchemeRational_ToDouble(real);
    mImag  = SchemeRational_ToDouble(imag);
    if (inexact) {
        mFlags |= 1;
    }
}

// 0x4A28A0. ctx не используется.
SchemeValue Scheme_makeNumber(void* ctx, int* pIsLiteral, uint32* pValue) {
    (void)ctx;
    SchemeItem* obj = new SchemeNumber(*pIsLiteral, *pValue);
    return SchemeNumberPtr(obj);
}

// 0x457790 - то же, но со знаковым значением.
SchemeValue Scheme_makeNumberFromInt(void* ctx, int* pIsLiteral, int32* pValue) {
    (void)ctx;
    SchemeItem* obj = new SchemeNumber(*pIsLiteral, *pValue);
    return SchemeNumberPtr(obj);
}

// 0x4B2A60 - число из пары дробей. ctx не используется.
SchemeValue Scheme_makeNumberFromRational(void* ctx, int* pInexact, SchemeRational* real, SchemeRational* imag) {
    (void)ctx;
    SchemeItem* obj = new SchemeNumber(*pInexact, real, imag);
    return SchemeNumberPtr(obj);
}
