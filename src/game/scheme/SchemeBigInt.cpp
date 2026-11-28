#include "game/scheme/SchemeBigInt.h"

#include "io/GameFile.h"

#include <cfloat> // DBL_MAX
#include <cmath>  // HUGE_VAL (+Inf)

// Ядро bignum-библиотеки над POD SchemeBigInt.

// 0x488650 - фатальная ошибка числовой библиотеки: "<подсистема> Error: <текст>"
// в stderr и abort. Не возвращается.
static void SchemeFatalError(const char* subsystem, const char* message) {
    fputs(subsystem, stderr);
    fputs(" Error: ", stderr);
    fputs(message, stderr);
    fputs("\n", stderr);
    abort();
}

// Размер блока = (степень двойки >= 2*limbCount+12) - 4, ёмкость = (размер-6)/2
// лимбов (минимум блок 12 байт = 3 лимба). От 0x1FFFE байт - фатальная ошибка.
// mCapacity ставится здесь, остальную шапку заполняет вызыватель.
static SchemeBigInt* SchemeBigInt_AllocForCount(uint32 limbCount) {
    uint32 need  = 2 * limbCount + 12;
    uint32 block = 16;
    while (block < need) {
        block *= 2;
    }
    block -= 4;
    if (block >= 0x1FFFE) {
        SchemeFatalError("Integer", "Requested length out of range");
    }
    SchemeBigInt* p = static_cast<SchemeBigInt*>(::operator new(block));
    p->mCapacity    = (uint16)((block - 6) >> 1);
    return p;
}

// 0x48B210 - запись беззнакового 32-битного модуля (1-2 лимба; ноль = 0 лимбов).
// Знак всегда плюс - подписывает вызыватель.
SchemeBigInt* SchemeBigInt_SetFromUint32(SchemeBigInt* dst, uint32 value) {
    uint16 limbs[2];
    uint16 count = 0;
    for (uint32 v = value; v != 0; v >>= 16) {
        limbs[count++] = (uint16)v;
    }
    SchemeBigInt* p = dst;
    if (!p || count > p->mCapacity) {
        if (p && p->mCapacity) {
            ::operator delete(p);
        }
        p = SchemeBigInt_AllocForCount(count);
    }
    p->mLimbCount = count;
    p->mSign      = 1;
    for (int32 i = 0; i < count; ++i) {
        p->mLimbs[i] = limbs[i];
    }
    return p;
}

// 0x48B1E0 - новое целое из знакового int.
SchemeBigInt* SchemeBigInt_FromInt(SchemeBigInt* dst, int32 value) {
    uint32 magnitude = value < 0 ? (uint32)-value : (uint32)value;
    SchemeBigInt* p  = SchemeBigInt_SetFromUint32(dst, magnitude);
    p->mSign         = (uint16)(value >= 0);
    return p;
}

// 0x48B0D0 - dst = src. src == 0 - "очистить": лимбы зануляются, count = 0;
// при dst == 0 создаётся пустой минимальный объект. При нехватке ёмкости dst
// освобождается и переаллоцируется.
SchemeBigInt* SchemeBigInt_Assign(SchemeBigInt* dst, SchemeBigInt* src) {
    if (dst == src) {
        return dst;
    }
    if (!src) {
        if (!dst) {
            SchemeBigInt* fresh = static_cast<SchemeBigInt*>(::operator new(12));
            fresh->mCapacity    = 3;
            fresh->mLimbCount   = 0;
            fresh->mSign        = 1;
            return fresh;
        }
        for (int32 i = 0; i < dst->mLimbCount; ++i) {
            dst->mLimbs[i] = 0;
        }
        dst->mLimbCount = 0;
        dst->mSign      = 1;
        return dst;
    }
    uint16 count    = src->mLimbCount;
    SchemeBigInt* p = dst;
    if (!p || count > p->mCapacity) {
        if (p && p->mCapacity) {
            ::operator delete(p);
        }
        p = SchemeBigInt_AllocForCount(count);
    }
    p->mLimbCount = count;
    p->mSign      = src->mSign;
    for (int32 i = 0; i < count; ++i) {
        p->mLimbs[i] = src->mLimbs[i];
    }
    return p;
}

// 0x48B2D0 - p = 0 на месте (count = 0, лимбы не зануляются). Null/статическая
// константа (ёмкость 0) - вернуть библиотечный ноль.
SchemeBigInt* SchemeBigInt_SetZero(SchemeBigInt* p) {
    if (!p || !p->mCapacity) {
        return kSchemeBigIntZero;
    }
    p->mLimbCount = 0;
    p->mSign      = 1;
    return p;
}

// 0x48B300 - p = +-1 на месте (sign: 1 = плюс). Null/статическая константа -
// вернуть библиотечную единицу нужного знака.
SchemeBigInt* SchemeBigInt_SetSignedOne(SchemeBigInt* p, int32 sign) {
    if (p && p->mCapacity >= 1) {
        p->mLimbCount = 1;
        p->mSign      = (uint16)sign;
        p->mLimbs[0]  = 1;
        return p;
    }
    return sign ? kSchemeBigIntOne : kSchemeBigIntMinusOne;
}

// 0x48B350 - сравнение модулей: сначала разность числа лимбов, при равенстве -
// разность первого несовпавшего лимба со старшего конца (0 = равны).
int32 SchemeBigInt_CompareMagnitude(SchemeBigInt* a, SchemeBigInt* b) {
    int32 diff = a->mLimbCount - b->mLimbCount;
    if (diff != 0) {
        return diff;
    }
    for (int32 i = a->mLimbCount - 1; i >= 0; --i) {
        diff = a->mLimbs[i] - b->mLimbs[i];
        if (diff != 0) {
            break;
        }
    }
    return diff;
}

// 0x48AE00 - собрать число из сырого диапазона лимбов: count = limbCount, первые
// srcCount лимбов копируются из srcLimbs, хвост зануляется. Источник может быть
// лимбами самого dst (сдвиги внутри деления): старый dst освобождается после
// копирования, копирование строго вперёд.
SchemeBigInt* SchemeBigInt_BuildFromLimbs(SchemeBigInt* dst, const uint16* srcLimbs, int32 srcCount, uint16 sign, int32 limbCount) {
    SchemeBigInt* p = dst;
    if (!p || limbCount > p->mCapacity) {
        p = SchemeBigInt_AllocForCount(limbCount);
    }
    p->mSign      = sign;
    p->mLimbCount = (uint16)limbCount;
    for (int32 i = 0; i < srcCount; ++i) {
        p->mLimbs[i] = srcLimbs[i];
    }
    for (int32 i = srcCount; i < p->mLimbCount; ++i) {
        p->mLimbs[i] = 0;
    }
    if (dst != p && dst && dst->mCapacity) {
        ::operator delete(dst);
    }
    return p;
}

// 0x48AEE0 - нулевое число из limbCount лимбов (все лимбы 0, знак плюс).
// Прежнее содержимое не сохраняется.
SchemeBigInt* SchemeBigInt_MakeZeroed(SchemeBigInt* dst, int32 limbCount) {
    SchemeBigInt* p = dst;
    if (!p || limbCount > p->mCapacity) {
        if (p && p->mCapacity) {
            ::operator delete(p);
        }
        p = SchemeBigInt_AllocForCount(limbCount);
    }
    p->mLimbCount = (uint16)limbCount;
    p->mSign      = 1;
    for (int32 i = 0; i < (uint16)limbCount; ++i) {
        p->mLimbs[i] = 0;
    }
    return p;
}

// 0x48AF80 - изменить число лимбов, сохранив содержимое: новый хвост
// [oldCount..limbCount) зануляется, при уменьшении - усечение. Знак сохраняется;
// у свежего объекта (dst == 0) - плюс.
SchemeBigInt* SchemeBigInt_ResizePreserve(SchemeBigInt* dst, int32 limbCount) {
    uint16 oldCount = 0;
    SchemeBigInt* p;
    if (!dst) {
        p        = SchemeBigInt_AllocForCount(limbCount);
        p->mSign = 1;
    } else {
        oldCount = dst->mLimbCount;
        if (limbCount <= dst->mCapacity) {
            p = dst;
        } else {
            p = SchemeBigInt_AllocForCount(limbCount);
            for (int32 i = 0; i < oldCount; ++i) {
                p->mLimbs[i] = dst->mLimbs[i];
            }
            p->mSign = dst->mSign;
            if (dst->mCapacity) {
                ::operator delete(dst);
            }
        }
    }
    p->mLimbCount = (uint16)limbCount;
    for (int32 i = oldCount; i < (uint16)limbCount; ++i) {
        p->mLimbs[i] = 0;
    }
    return p;
}

// 0x48B3A0 - сложение/вычитание со знаком: dst = (negA?-a:a) + (negB?-b:b).
// negX инвертирует знак ненулевого операнда. Если операнд == dst, его лимбы
// читаются из приёмника - ResizePreserve сохранил их там.
SchemeBigInt* SchemeBigInt_AddSub(SchemeBigInt* a, int32 negA, SchemeBigInt* b, int32 negB, SchemeBigInt* dst) {
    if (!a) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    if (!b) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    int32 na    = a->mLimbCount;
    int32 nb    = b->mLimbCount;
    int32 signA = (negA && a->mLimbCount) ? (a->mSign == 0) : a->mSign;
    int32 signB = (negB && b->mLimbCount) ? (b->mSign == 0) : b->mSign;

    bool aAliasesDst = (a == dst);
    bool bAliasesDst = (b == dst);

    SchemeBigInt* result;

    if (nb == 0) {
        // b == 0 -> результат = a с эффективным знаком.
        result = SchemeBigInt_BuildFromLimbs(dst, a->mLimbs, na, (uint16)signA, na);
    } else if (na == 0) {
        // a == 0 -> результат = b с эффективным знаком.
        result = SchemeBigInt_BuildFromLimbs(dst, b->mLimbs, nb, (uint16)signB, nb);
    } else if (signA == signB) {
        // Одинаковый знак -> сложение модулей (ёмкость max+1 под перенос).
        int32 cap       = (na < nb ? nb : na) + 1;
        SchemeBigInt* r = (aAliasesDst || bAliasesDst)
                              ? SchemeBigInt_ResizePreserve(dst, cap)
                              : SchemeBigInt_MakeZeroed(dst, cap);
        r->mSign        = (uint16)signA;

        uint16* wp = r->mLimbs;
        uint16* shortPtr;
        uint16* shortEnd;
        uint16* longPtr;
        uint16* longEnd;
        if (na < nb) {
            shortPtr = aAliasesDst ? r->mLimbs : a->mLimbs;
            shortEnd = shortPtr + na;
            longPtr  = bAliasesDst ? r->mLimbs : b->mLimbs;
            longEnd  = longPtr + nb;
        } else {
            longPtr  = aAliasesDst ? r->mLimbs : a->mLimbs;
            longEnd  = longPtr + na;
            shortPtr = bAliasesDst ? r->mLimbs : b->mLimbs;
            shortEnd = shortPtr + nb;
        }

        uint32 carry = 0;
        while (shortPtr < shortEnd) {
            uint32 s   = carry + *shortPtr++;
            uint32 sum = *longPtr++ + s;
            *wp++      = (uint16)sum;
            carry      = sum >> 16;
        }
        bool skipTail = false;
        if (carry != 0) {
            bool cleared = false;
            while (longPtr < longEnd) {
                uint32 v = *longPtr++ + carry;
                *wp++    = (uint16)v;
                carry    = v >> 16;
                if (carry == 0) {
                    cleared = true;
                    break;
                }
            }
            if (!cleared) {
                // Лимбы старшего операнда кончились с ненулевым переносом -
                // он ложится отдельным лимбом, хвост копировать не нужно.
                *wp      = (uint16)carry;
                skipTail = true;
            }
        }
        // Дописать хвост старшего операнда (если приёмник не совпал с ним).
        if (!skipTail && wp != longPtr && longPtr < longEnd) {
            do {
                *wp++ = *longPtr++;
            } while (longPtr < longEnd);
        }
        result = r;
    } else {
        // Разные знаки -> вычитание меньшего модуля из большего.
        int32 cmp = SchemeBigInt_CompareMagnitude(a, b);
        if (cmp == 0) {
            result = SchemeBigInt_SetZero(dst);
        } else {
            int32 cap       = (na < nb ? nb : na);
            SchemeBigInt* r = (aAliasesDst || bAliasesDst)
                                  ? SchemeBigInt_ResizePreserve(dst, cap)
                                  : SchemeBigInt_MakeZeroed(dst, cap);
            uint16* wp      = r->mLimbs;
            uint16* minuPtr;
            uint16* minuEnd;
            uint16* subPtr;
            uint16* subEnd;
            uint16 rsign;
            if (cmp <= 0) {
                // |a| < |b| -> b - a, знак b.
                subPtr  = aAliasesDst ? r->mLimbs : a->mLimbs;
                subEnd  = subPtr + na;
                minuPtr = bAliasesDst ? r->mLimbs : b->mLimbs;
                minuEnd = minuPtr + nb;
                rsign   = (uint16)signB;
            } else {
                // |a| > |b| -> a - b, знак a.
                minuPtr = aAliasesDst ? r->mLimbs : a->mLimbs;
                minuEnd = minuPtr + na;
                subPtr  = bAliasesDst ? r->mLimbs : b->mLimbs;
                subEnd  = subPtr + nb;
                rsign   = (uint16)signA;
            }
            r->mSign = rsign;

            // borrow: 1 = нет заёма, 0 = заём
            uint32 borrow = 1;
            if (subPtr < subEnd) {
                do {
                    int32 diff = (int32)*minuPtr++ - (int32)*subPtr++;
                    uint32 v   = borrow + diff + 0xFFFF;
                    *wp++      = (uint16)v;
                    borrow     = v >> 16;
                } while (subPtr < subEnd);
                if (borrow == 0) {
                    while (minuPtr < minuEnd) {
                        uint32 v = *minuPtr++ + 0xFFFF;
                        *wp++    = (uint16)v;
                        if (v & 0xFFFF0000) {
                            break;
                        }
                    }
                }
            }
            if (wp != minuPtr && minuPtr < minuEnd) {
                do {
                    *wp++ = *minuPtr++;
                } while (minuPtr < minuEnd);
            }
            result = r;
        }
    }

    // Срез старших нулевых лимбов, знак нуля -> плюс
    int32 n   = result->mLimbCount;
    uint16* p = &result->mLimbs[n];
    while (n > 0) {
        if (*--p) {
            break;
        }
        --n;
    }
    result->mLimbCount = (uint16)n;
    if ((uint16)n == 0) {
        result->mSign = 1;
    }
    return result;
}

// 0x48B750 - умножение: dst = a * b. Ёмкость na+nb; при алиасинге dst с операндом
// приёмник расширяется ResizePreserve, а произведение считается во временном
// буфере, чтобы не затирать читаемые лимбы операнда.
SchemeBigInt* SchemeBigInt_Mul(SchemeBigInt* a, SchemeBigInt* b, SchemeBigInt* dst) {
    if (!a) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    if (!b) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    int32 na         = a->mLimbCount;
    int32 nb         = b->mLimbCount;
    uint16 signEqual = (uint16)(a->mSign == b->mSign);
    bool aAliasesDst = (a == dst);
    bool bAliasesDst = (b == dst);

    SchemeBigInt* result;

    if (na == 0 || nb == 0) {
        result = SchemeBigInt_SetZero(dst);
    } else if (na == 1 && a->mLimbs[0] == 1) {
        result = SchemeBigInt_Assign(dst, b);
    } else if (nb == 1 && b->mLimbs[0] == 1) {
        result = SchemeBigInt_Assign(dst, a);
    } else {
        int32 cap     = na + nb;
        bool aliasing = aAliasesDst || bAliasesDst;
        result        = aliasing ? SchemeBigInt_ResizePreserve(dst, cap)
                                 : SchemeBigInt_MakeZeroed(dst, cap);

        // При алиасинге исходный указатель операнда-dst мог быть освобождён
        // внутри ResizePreserve - его лимбы читаем из приёмника (сохранены).
        const uint16* aLimbs = aAliasesDst ? result->mLimbs : a->mLimbs;
        const uint16* bLimbs = bAliasesDst ? result->mLimbs : b->mLimbs;

        uint16* owned = 0;
        uint16* work;
        if (aliasing) {
            owned = new uint16[cap];
            for (int32 i = 0; i < cap; ++i) {
                owned[i] = 0;
            }
            work = owned;
        } else {
            work = result->mLimbs; // уже занулён MakeZeroed
        }

        for (int32 j = 0; j < nb; ++j) {
            uint32 carry = 0;
            uint32 bj    = bLimbs[j];
            for (int32 i = 0; i < na; ++i) {
                uint32 t    = (uint32)aLimbs[i] * bj + work[i + j] + carry;
                work[i + j] = (uint16)t;
                carry       = t >> 16;
            }
            work[na + j] = (uint16)carry;
        }

        if (owned) {
            for (int32 i = 0; i < cap; ++i) {
                result->mLimbs[i] = owned[i];
            }
            delete[] owned;
        }
    }

    result->mSign = signEqual;
    // Срез старших нулей, знак нуля -> плюс
    int32 n   = result->mLimbCount;
    uint16* p = &result->mLimbs[n];
    while (n > 0) {
        if (*--p) {
            break;
        }
        --n;
    }
    result->mLimbCount = (uint16)n;
    if ((uint16)n == 0) {
        result->mSign = 1;
    }
    return result;
}

// ============================================================================
//  Листья bignum-библиотеки. При in-place-алиасинге счёт идёт во временном буфере.
// ============================================================================

// Нормализация модуля результата: срез старших нулевых лимбов, у нуля знак -> плюс.
static void SchemeBigInt_TrimAndFixSign(SchemeBigInt* p) {
    int32 n   = p->mLimbCount;
    uint16* q = &p->mLimbs[n];
    while (n > 0) {
        if (*--q) {
            break;
        }
        --n;
    }
    p->mLimbCount = (uint16)n;
    if ((uint16)n == 0) {
        p->mSign = 1;
    }
}

// 0x48C940 - dst = -src. Копия через Assign (если приёмник не сам src), затем
// инверсия знака у ненулевого модуля.
SchemeBigInt* SchemeBigInt_Neg(SchemeBigInt* src, SchemeBigInt* dst) {
    if (!src) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    SchemeBigInt* result = dst;
    if (src != dst) {
        result = SchemeBigInt_Assign(dst, src);
    }
    if (result->mLimbCount) {
        result->mSign = (uint16)(result->mSign == 0);
    }
    return result;
}

// 0x48C0C0 - деление лимбового массива на один лимб (base-2^16 long division).
// Частное в quotientOut (может совпадать с dividend - чтение перед записью на
// каждом индексе), возврат - остаток. quotientOut == 0 -> только остаток.
int SchemeBigInt_DivModSmall(uint16* dividend, int32 count, uint16 divisor, uint16* quotientOut) {
    if (count == 0 || divisor == 1) {
        return 0;
    }
    uint32 rem = 0;
    if (quotientOut) {
        for (int32 k = count - 1; k >= 0; --k) {
            uint32 cur     = dividend[k] | (rem << 16);
            quotientOut[k] = (uint16)(cur / divisor);
            rem            = cur % divisor;
        }
    } else {
        for (int32 k = count - 1; k >= 0; --k) {
            uint32 cur = dividend[k] | (rem << 16);
            rem        = cur % divisor;
        }
    }
    return (uint16)rem;
}

// 0x48BAB0 - dst = src * scalar. Быстрые пути: scalar 0 / src 0 -> ноль,
// scalar 1 -> копия. Ёмкость na + число лимбов |scalar|.
SchemeBigInt* SchemeBigInt_ScaleBySmall(SchemeBigInt* src, int32 scalar, SchemeBigInt* dst) {
    if (!src) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    SchemeBigInt* result;
    int32 na = src->mLimbCount;
    if (na == 0 || scalar == 0) {
        result = SchemeBigInt_SetZero(dst);
    } else if (scalar == 1) {
        result = SchemeBigInt_Assign(dst, src);
    } else {
        uint16 rsign      = (uint16)(src->mSign == (scalar >= 0));
        uint32 magnitude  = scalar < 0 ? (uint32)-scalar : (uint32)scalar;
        int32 scalarLimbs = 0;
        for (uint32 v = magnitude; v != 0; v >>= 16) {
            ++scalarLimbs;
        }
        int32 cap     = na + scalarLimbs;
        bool aliasing = (src == dst);
        result        = aliasing ? SchemeBigInt_ResizePreserve(dst, cap)
                                 : SchemeBigInt_MakeZeroed(dst, cap);

        const uint16* srcLimbs = aliasing ? result->mLimbs : src->mLimbs;
        uint16* owned          = 0;
        uint16* work;
        if (aliasing) {
            owned = new uint16[cap];
            for (int32 i = 0; i < cap; ++i) {
                owned[i] = 0;
            }
            work = owned;
        } else {
            work = result->mLimbs;
        }

        uint32 carry = 0;
        int32 i      = 0;
        for (; i < na; ++i) {
            uint32 t = (uint32)srcLimbs[i] * magnitude + carry;
            work[i]  = (uint16)t;
            carry    = t >> 16;
        }
        while (carry != 0) {
            work[i++] = (uint16)carry;
            carry >>= 16;
        }

        if (owned) {
            for (int32 k = 0; k < cap; ++k) {
                result->mLimbs[k] = owned[k];
            }
            delete[] owned;
        }
        result->mSign = rsign;
    }

    SchemeBigInt_TrimAndFixSign(result);
    return result;
}

// 0x48C440 - сдвиг модуля на bits бит (bits > 0 влево, bits <= 0 вправо), знак
// сохраняется. Ёмкость: влево na+whole+1, вправо na-whole (при < 0 -> ноль).
SchemeBigInt* SchemeBigInt_ShiftBits(SchemeBigInt* src, int32 bits, SchemeBigInt* dst) {
    if (!src) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    int32 na = src->mLimbCount;
    if (na == 0 || bits == 0) {
        return SchemeBigInt_Assign(dst, src);
    }

    uint16 srcSign   = src->mSign;
    uint32 mag       = bits < 0 ? (uint32)-bits : (uint32)bits;
    int32 wholeLimbs = (int32)(mag >> 4);  // сдвиг в целых лимбах (16 бит)
    int32 bitRem     = (int32)(mag & 0xF); // остаток бит [0..15]

    SchemeBigInt* result;
    if (bits > 0) {
        int32 cap              = na + wholeLimbs + 1;
        bool aliasing          = (src == dst);
        result                 = aliasing ? SchemeBigInt_ResizePreserve(dst, cap)
                                          : SchemeBigInt_MakeZeroed(dst, cap);
        const uint16* srcLimbs = aliasing ? result->mLimbs : src->mLimbs;
        uint16* owned          = 0;
        uint16* work;
        if (aliasing) {
            owned = new uint16[cap];
            for (int32 i = 0; i < cap; ++i) {
                owned[i] = 0;
            }
            work = owned;
        } else {
            work = result->mLimbs;
        }
        for (int32 i = 0; i < na; ++i) {
            uint32 chunk = (uint32)srcLimbs[i] << bitRem;
            work[i + wholeLimbs] |= (uint16)chunk;
            work[i + wholeLimbs + 1] |= (uint16)(chunk >> 16);
        }
        if (owned) {
            for (int32 k = 0; k < cap; ++k) {
                result->mLimbs[k] = owned[k];
            }
            delete[] owned;
        }
    } else {
        int32 cap = na - wholeLimbs;
        if (cap < 0) {
            result        = SchemeBigInt_SetZero(dst);
            result->mSign = srcSign;
            SchemeBigInt_TrimAndFixSign(result);
            return result;
        }
        bool aliasing          = (src == dst);
        result                 = aliasing ? SchemeBigInt_ResizePreserve(dst, cap)
                                          : SchemeBigInt_MakeZeroed(dst, cap);
        const uint16* srcLimbs = aliasing ? result->mLimbs : src->mLimbs;
        uint16* owned          = 0;
        uint16* work;
        if (aliasing) {
            owned = new uint16[cap];
            for (int32 i = 0; i < cap; ++i) {
                owned[i] = 0;
            }
            work = owned;
        } else {
            work = result->mLimbs;
        }
        for (int32 i = 0; i < cap; ++i) {
            uint32 lo = (uint32)srcLimbs[i + wholeLimbs] >> bitRem;
            uint32 hi = (i + wholeLimbs + 1 < na)
                            ? ((uint32)srcLimbs[i + wholeLimbs + 1] << (16 - bitRem))
                            : 0;
            work[i]   = (uint16)(lo | hi);
        }
        if (owned) {
            for (int32 k = 0; k < cap; ++k) {
                result->mLimbs[k] = owned[k];
            }
            delete[] owned;
        }
    }

    result->mSign = srcSign;
    SchemeBigInt_TrimAndFixSign(result);
    return result;
}

// ============================================================================
//  Многолимбовое деление (частное) двоичным длинным делением.
// ============================================================================

// Сравнение сырых лимбовых массивов: r (rlen лимбов) >= v (n лимбов)?
static bool SchemeBigInt_RawGE(const uint16* r, int32 rlen, const uint16* v, int32 n) {
    for (int32 i = rlen - 1; i >= n; --i) {
        if (r[i]) {
            return true;
        }
    }
    for (int32 i = n - 1; i >= 0; --i) {
        if (r[i] != v[i]) {
            return r[i] > v[i];
        }
    }
    return true;
}

// r -= v на месте (r - rlen лимбов, v - n лимбов, r >= v гарантировано).
static void SchemeBigInt_RawSub(uint16* r, int32 rlen, const uint16* v, int32 n) {
    int32 borrow = 0;
    int32 i      = 0;
    for (; i < n; ++i) {
        int32 t = (int32)r[i] - (int32)v[i] - borrow;
        r[i]    = (uint16)t;
        borrow  = (t < 0) ? 1 : 0;
    }
    for (; i < rlen && borrow; ++i) {
        int32 t = (int32)r[i] - borrow;
        r[i]    = (uint16)t;
        borrow  = (t < 0) ? 1 : 0;
    }
}

// Двоичное длинное деление: q[0..qlen-1] = floor(u / v). u - m лимбов, v - n
// лимбов (старший ненулевой), qlen = m - n + 1. q должен быть предзанулён.
static void SchemeBigInt_BinaryLongDivide(const uint16* u, int32 m, const uint16* v, int32 n, uint16* q, int32 qlen) {
    int32 rlen = n + 1;
    uint16* r  = new uint16[rlen];
    for (int32 i = 0; i < rlen; ++i) {
        r[i] = 0;
    }
    for (int32 bit = m * 16 - 1; bit >= 0; --bit) {
        // r = (r << 1) | бит делимого
        uint32 carry = (u[bit >> 4] >> (bit & 15)) & 1;
        for (int32 i = 0; i < rlen; ++i) {
            uint32 t = ((uint32)r[i] << 1) | carry;
            r[i]     = (uint16)t;
            carry    = t >> 16;
        }
        if (SchemeBigInt_RawGE(r, rlen, v, n)) {
            SchemeBigInt_RawSub(r, rlen, v, n);
            int32 limb = bit >> 4;
            if (limb < qlen) { // старшие биты частного заведомо нулевые
                q[limb] |= (uint16)(1u << (bit & 15));
            }
        }
    }
    delete[] r;
}

SchemeBigInt* SchemeBigInt_Divide(SchemeBigInt* src, SchemeBigInt* b, SchemeBigInt* dst) {
    if (!src) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    if (!b) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    int32 m = src->mLimbCount;
    int32 n = b->mLimbCount;
    if (n == 0) {
        SchemeFatalError("Integer", "attempted division by zero");
    }

    int32 cmp     = SchemeBigInt_CompareMagnitude(src, b);
    uint16 signEq = (uint16)(src->mSign == b->mSign);

    SchemeBigInt* result;
    if (cmp < 0) {
        // |src| < |b| -> частное 0.
        result = SchemeBigInt_SetZero(dst);
    } else if (cmp == 0) {
        // |src| == |b| -> частное +-1.
        result = SchemeBigInt_SetSignedOne(dst, signEq);
    } else if (n == 1) {
        // Однолимбовый делитель: копия src, деление на месте
        result = SchemeBigInt_Assign(dst, src);
        SchemeBigInt_DivModSmall(result->mLimbs, result->mLimbCount, b->mLimbs[0], result->mLimbs);
    } else {
        // Многолимбовое деление. Снимок операндов до MakeZeroed: dst может
        // совпадать с src, и зануление затрёт делимое.
        uint16* u = new uint16[m];
        for (int32 i = 0; i < m; ++i) {
            u[i] = src->mLimbs[i];
        }
        uint16* v = new uint16[n];
        for (int32 i = 0; i < n; ++i) {
            v[i] = b->mLimbs[i];
        }
        int32 qlen = m - n + 1;
        result     = SchemeBigInt_MakeZeroed(dst, qlen);
        SchemeBigInt_BinaryLongDivide(u, m, v, n, result->mLimbs, qlen);
        delete[] u;
        delete[] v;
    }

    result->mSign = signEq;
    SchemeBigInt_TrimAndFixSign(result);
    return result;
}

// ============================================================================
//  НОД бинарным алгоритмом Штейна на сырых uint16-массивах; результат - свежее
//  положительное целое. gcd(2^i*p, 2^j*q) = 2^min(i,j) * gcd(p,q) для нечётных p,q.
// ============================================================================

static int32 SchemeBigInt_RawNormLen(const uint16* a, int32 len) {
    while (len > 0 && a[len - 1] == 0) {
        --len;
    }
    return len;
}

static int32 SchemeBigInt_RawCmp(const uint16* a, int32 alen, const uint16* b, int32 blen) {
    if (alen != blen) {
        return alen < blen ? -1 : 1;
    }
    for (int32 i = alen - 1; i >= 0; --i) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}

// Число младших нулевых бит (a - ненулевое, len - нормализованная длина).
static int32 SchemeBigInt_RawCtz(const uint16* a, int32 len) {
    int32 limb = 0;
    while (limb < len && a[limb] == 0) {
        ++limb;
    }
    int32 bits = limb * 16;
    uint16 w   = a[limb];
    while ((w & 1) == 0) {
        ++bits;
        w = (uint16)(w >> 1);
    }
    return bits;
}

// a >>= bits на месте, возврат новой нормализованной длины.
static int32 SchemeBigInt_RawShrInPlace(uint16* a, int32 len, int32 bits) {
    int32 wholeLimbs = bits >> 4;
    int32 bitRem     = bits & 15;
    int32 newLen     = len - wholeLimbs;
    if (newLen <= 0) {
        return 0;
    }
    for (int32 i = 0; i < newLen; ++i) {
        uint32 lo = (uint32)a[i + wholeLimbs] >> bitRem;
        uint32 hi = (i + wholeLimbs + 1 < len)
                        ? ((uint32)a[i + wholeLimbs + 1] << (16 - bitRem))
                        : 0;
        a[i]      = (uint16)(lo | hi);
    }
    return SchemeBigInt_RawNormLen(a, newLen);
}

// out = a << bits (out предзанулён на outCap лимбов), возврат длины.
static int32 SchemeBigInt_RawShlInto(const uint16* a, int32 len, int32 bits, uint16* out, int32 outCap) {
    int32 wholeLimbs = bits >> 4;
    int32 bitRem     = bits & 15;
    for (int32 i = 0; i < outCap; ++i) {
        out[i] = 0;
    }
    for (int32 i = 0; i < len; ++i) {
        uint32 chunk = (uint32)a[i] << bitRem;
        out[i + wholeLimbs] |= (uint16)chunk;
        out[i + wholeLimbs + 1] |= (uint16)(chunk >> 16);
    }
    return SchemeBigInt_RawNormLen(out, outCap);
}

SchemeBigInt* SchemeBigInt_Gcd(SchemeBigInt* a, SchemeBigInt* b) {
    if (!a) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    if (!b) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }

    int32 na = a->mLimbCount;
    int32 nb = b->mLimbCount;
    if (nb == 0) {
        // gcd(a, 0) = |a|.
        return SchemeBigInt_BuildFromLimbs(0, a->mLimbs, na, 1, na);
    }
    if (na == 0) {
        // gcd(0, b) = |b|.
        return SchemeBigInt_BuildFromLimbs(0, b->mLimbs, nb, 1, nb);
    }

    int32 maxLen = na > nb ? na : nb;
    uint16* ba   = new uint16[maxLen];
    uint16* bb   = new uint16[maxLen];
    for (int32 i = 0; i < na; ++i) {
        ba[i] = a->mLimbs[i];
    }
    for (int32 i = 0; i < nb; ++i) {
        bb[i] = b->mLimbs[i];
    }
    int32 aLen = na;
    int32 bLen = nb;

    // Вынос общего фактора двойки, приведение обеих частей к нечётным.
    int32 tzA         = SchemeBigInt_RawCtz(ba, aLen);
    int32 tzB         = SchemeBigInt_RawCtz(bb, bLen);
    int32 commonShift = tzA < tzB ? tzA : tzB;
    aLen              = SchemeBigInt_RawShrInPlace(ba, aLen, tzA);
    bLen              = SchemeBigInt_RawShrInPlace(bb, bLen, tzB);

    // Штейн на нечётных модулях: меньший вычитается из большего, результат
    // (чётный) сдвигается к нечётному; цикл до равенства.
    for (;;) {
        int32 c = SchemeBigInt_RawCmp(ba, aLen, bb, bLen);
        if (c == 0) {
            break;
        }
        if (c > 0) {
            uint16* pt = ba;
            ba         = bb;
            bb         = pt;
            int32 lt   = aLen;
            aLen       = bLen;
            bLen       = lt;
        }
        // |ba| < |bb|, оба нечётные -> bb -= ba (чётное, ненулевое).
        SchemeBigInt_RawSub(bb, bLen, ba, aLen);
        bLen = SchemeBigInt_RawNormLen(bb, bLen);
        bLen = SchemeBigInt_RawShrInPlace(bb, bLen, SchemeBigInt_RawCtz(bb, bLen));
    }

    // gcd = (нечётный НОД) << commonShift.
    int32 outCap         = aLen + (commonShift >> 4) + 1;
    uint16* out          = new uint16[outCap];
    int32 outLen         = SchemeBigInt_RawShlInto(ba, aLen, commonShift, out, outCap);
    SchemeBigInt* result = SchemeBigInt_BuildFromLimbs(0, out, outLen, 1, outLen);

    delete[] ba;
    delete[] bb;
    delete[] out;
    return result;
}

SchemeBigInt** SchemeBigInt_GcdInto(SchemeBigInt** out, SchemeBigInt** pa, SchemeBigInt** pb) {
    SchemeBigInt* g = SchemeBigInt_Gcd(*pa, *pb);
    *out            = SchemeBigInt_Assign(0, g);
    if (g && g->mCapacity) {
        ::operator delete(g);
    }
    return out;
}

// 0x4911B0 - нормализация дроби: знак в числитель, сокращение на НОД.
void SchemeRational::Normalize() {
    SchemeBigInt* den = mDen;
    if (den->mLimbCount == 0) {
        SchemeFatalError("Rational", "Zero denominator.");
    } else if (den->mSign == 0) {
        // Отрицательный знаменатель -> знак переносится в числитель
        mDen = SchemeBigInt_Neg(mDen, mDen);
        mNum = SchemeBigInt_Neg(mNum, mNum);
    }

    SchemeBigInt* gcd;
    SchemeBigInt_GcdInto(&gcd, &mNum, &mDen);
    if (SchemeBigInt_CompareMagnitude(gcd, kSchemeBigIntOne) != 0) {
        // НОД != 1 -> сократить дробь.
        mNum = SchemeBigInt_Divide(mNum, gcd, mNum);
        mDen = SchemeBigInt_Divide(mDen, gcd, mDen);
    }
    if (gcd && gcd->mCapacity) {
        ::operator delete(gcd);
    }
}

// ============================================================================
//  Перевод дроби в double. Суммы копятся в 64-битном double (насыщение на 2^53),
//  последний бит результата может отличаться от оригинала, считавшего в 80 битах.
// ============================================================================

// 0x48AB50 - модуль bignum как double побитовым удвоением (старший бит первым;
// знак из mSign). Переполнение (result >= DBL_MAX/2) -> +-Inf.
static double SchemeBigInt_MagnitudeToDouble(const SchemeBigInt* p) {
    const double kInf      = HUGE_VAL;
    const double kOverflow = DBL_MAX / 2.0;
    double result          = 0.0;
    for (int32 idx = p->mLimbCount - 1; idx >= 0; --idx) {
        uint16 limb = p->mLimbs[idx];
        for (uint16 mask = 0x8000; mask != 0; mask = (uint16)(mask >> 1)) {
            if (result >= kOverflow) {
                return (p->mSign == 0) ? -kInf : kInf;
            }
            result = result + result;
            if (limb & mask) {
                result = result + 1.0;
            }
        }
    }
    return (p->mSign == 0) ? -result : result;
}

// Двоичное длинное деление с выдачей остатка: q = floor(u/v), remOut = u mod v
// нормализованной длины.
static void SchemeBigInt_BinaryLongDivideRem(const uint16* u, int32 m, const uint16* v, int32 n, uint16* q, int32 qlen, uint16* remOut, int32* remLen) {
    int32 rlen = n + 1;
    uint16* r  = new uint16[rlen];
    for (int32 i = 0; i < rlen; ++i) {
        r[i] = 0;
    }
    for (int32 i = 0; i < qlen; ++i) {
        q[i] = 0;
    }
    for (int32 bit = m * 16 - 1; bit >= 0; --bit) {
        uint32 carry = (u[bit >> 4] >> (bit & 15)) & 1;
        for (int32 i = 0; i < rlen; ++i) {
            uint32 t = ((uint32)r[i] << 1) | carry;
            r[i]     = (uint16)t;
            carry    = t >> 16;
        }
        if (SchemeBigInt_RawGE(r, rlen, v, n)) {
            SchemeBigInt_RawSub(r, rlen, v, n);
            int32 limb = bit >> 4;
            if (limb < qlen) {
                q[limb] |= (uint16)(1u << (bit & 15));
            }
        }
    }
    int32 rl = SchemeBigInt_RawNormLen(r, rlen);
    for (int32 i = 0; i < rl; ++i) {
        remOut[i] = r[i];
    }
    *remLen = rl;
    delete[] r;
}

// 0x48C180 - свежие частное *pq и остаток *pr дроби num/den (освобождает вызыватель).
static void SchemeBigInt_ComputeQuotRem(SchemeBigInt* num, SchemeBigInt* den, SchemeBigInt** pq, SchemeBigInt** pr) {
    int32 m       = num->mLimbCount;
    int32 n       = den->mLimbCount;
    int32 cmp     = SchemeBigInt_CompareMagnitude(num, den);
    uint16 signEq = (uint16)(num->mSign == den->mSign);

    SchemeBigInt* q;
    SchemeBigInt* r;
    if (cmp < 0) {
        // |num| < |den|: частное 0, остаток = num.
        q = SchemeBigInt_BuildFromLimbs(0, num->mLimbs, 0, 1, 0);
        r = SchemeBigInt_BuildFromLimbs(0, num->mLimbs, m, num->mSign, m);
    } else if (cmp == 0) {
        // частное +-1, остаток 0.
        uint16 one = 1;
        q          = SchemeBigInt_BuildFromLimbs(0, &one, 1, signEq, 1);
        r          = SchemeBigInt_BuildFromLimbs(0, &one, 0, 1, 0);
    } else {
        uint16* u = new uint16[m];
        for (int32 i = 0; i < m; ++i) {
            u[i] = num->mLimbs[i];
        }
        uint16* v = new uint16[n];
        for (int32 i = 0; i < n; ++i) {
            v[i] = den->mLimbs[i];
        }
        int32 qlen     = m - n + 1;
        uint16* qLimbs = new uint16[qlen];
        uint16* rLimbs = new uint16[n];
        int32 rLen     = 0;
        SchemeBigInt_BinaryLongDivideRem(u, m, v, n, qLimbs, qlen, rLimbs, &rLen);
        q = SchemeBigInt_BuildFromLimbs(0, qLimbs, qlen, 1, qlen);
        // Многолимбовый знаменатель со старшим битом старшего лимба даёт остаток
        // со знаком плюс вместо знака числителя.
        uint16 remSign = (n > 1 && (den->mLimbs[n - 1] & 0x8000)) ? 1 : num->mSign;
        r              = SchemeBigInt_BuildFromLimbs(0, rLimbs, rLen, remSign, rLen);
        delete[] u;
        delete[] v;
        delete[] qLimbs;
        delete[] rLimbs;
    }

    q->mSign = signEq;
    SchemeBigInt_TrimAndFixSign(q);
    SchemeBigInt_TrimAndFixSign(r); // знак остатка сохранён; у нуля -> плюс
    *pq = q;
    *pr = r;
}

double SchemeBigInt_RatioToDouble(SchemeBigInt** pNum, SchemeBigInt** pDen) {
    SchemeBigInt* num = *pNum;
    if (!num) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    SchemeBigInt* den = *pDen;
    if (!den) {
        SchemeFatalError("Integer", "operation on uninitialized Integer");
    }
    if (den->mLimbCount == 0) {
        SchemeFatalError("Integer", "attempted division by zero");
    }

    SchemeBigInt* q;
    SchemeBigInt* r;
    SchemeBigInt_ComputeQuotRem(num, den, &q, &r);

    double integerPart = SchemeBigInt_MagnitudeToDouble(q);
    double result      = integerPart;

    const double kMax = DBL_MAX;
    if (integerPart < kMax && integerPart > -kMax && r->mLimbCount != 0) {
        // Дробная часть: (double)остаток / (double)знаменатель. vDen и vRem строятся
        // побитово синхронно (старший бит первым), пока vDen не насытит мантиссу.
        // vRem удваивается только на лимбах, которые есть у остатка.
        bool remNeg       = (r->mSign != 1);
        double vDen       = 0.0;
        double vRem       = 0.0;
        int32 denCount    = den->mLimbCount;
        int32 remCount    = r->mLimbCount;
        bool notSaturated = true;
        for (int32 k = denCount - 1; k >= 0 && notSaturated; --k) {
            for (uint16 mask = 0x8000; mask != 0; mask = (uint16)(mask >> 1)) {
                if (vDen + 1.0 == vDen) {
                    notSaturated = false;
                    break;
                }
                vDen = vDen + vDen;
                if (den->mLimbs[k] & mask) {
                    vDen = vDen + 1.0;
                }
                if (k < remCount) {
                    vRem = vRem + vRem;
                    if (r->mLimbs[k] & mask) {
                        vRem = vRem + 1.0;
                    }
                }
            }
        }
        if (remNeg) {
            vRem = -vRem;
        }
        result = vRem / vDen + integerPart;
    }

    if (q && q->mCapacity) {
        ::operator delete(q);
    }
    if (r && r->mCapacity) {
        ::operator delete(r);
    }
    return result;
}
