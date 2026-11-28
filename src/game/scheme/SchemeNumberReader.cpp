#include "game/scheme/SchemeNumberReader.h"

#include "game/scheme/SchemeError.h"
#include "game/scheme/SchemeNumber.h"

// Числовая башня ридера Scheme.

// toupper "C"-локали с усечением результата до младшего байта со знаком: код >= 0x80
// уходит в отрицательные и не попадает ни в один case.
static int ToUpperByte(int c) {
    int upper = (c >= 'a' && c <= 'z') ? c - 32 : c;
    return (int)(int8)upper;
}

// isdigit получает сырой int: в деке живёт in-band -1 = EOF.
static int IsDigitRaw(int c) {
    return c >= '0' && c <= '9';
}

// Маркеры экспоненты Scheme (после toupper): e/s/f/d/l.
static int IsExponentMarker(int c) {
    return c == 'D' || c == 'E' || c == 'F' || c == 'L' || c == 'S';
}

// Не завершает разбор: после диагностики работа продолжается.
static void ReportNumberError(const char* message) {
    Scheme_AssertTypeExpected(20, 0x300, message);
}

// acc = acc * radix + digit. Каждый операнд - свежий bignum, который тут же освобождается.
static void AccumulateDigit(SchemeBigInt** pAcc, int digit, int radix) {
    SchemeBigInt* radixBig = SchemeBigInt_FromInt(0, radix);
    *pAcc                  = SchemeBigInt_Mul(*pAcc, radixBig, *pAcc);
    SchemeBigInt_Free(radixBig);

    SchemeBigInt* digitBig = SchemeBigInt_FromInt(0, digit);
    *pAcc                  = SchemeBigInt_AddSub(*pAcc, 0, digitBig, 0, *pAcc);
    SchemeBigInt_Free(digitBig);
}

// acc *= 10 (масштаб знаменателя дробной части и экспоненты).
static void MulByTen(SchemeBigInt** pAcc) {
    SchemeBigInt* ten = SchemeBigInt_FromInt(0, 10);
    *pAcc             = SchemeBigInt_Mul(*pAcc, ten, *pAcc);
    SchemeBigInt_Free(ten);
}

// 0x4B16E0 - экспонента. Сначала безусловно съедает текущий символ (маркер
// e/s/f/d/l), затем необязательный знак и десятичные цифры. Возврат = value * sign.
int SchemeReader_ParseExponent(SchemeDeque<int>* buf) {
    buf->pop_front(); // маркер экспоненты

    int value = 0;
    int sign  = 1;
    if (buf->peekValue(0) == '+') {
        buf->pop_front();
        sign = 1;
    } else if (buf->peekValue(0) == '-') {
        buf->pop_front();
        sign = -1;
    }

    if (!IsDigitRaw(buf->peekValue(0))) {
        ReportNumberError("Digit expected");
    }

    // Сравнение идёт по байту со знаком, поэтому отрицательный байт (в т.ч. EOF)
    // выходит из цикла.
    for (int c = ToUpperByte(buf->peekValue(0)); c >= '0' && c <= '9';
         c     = ToUpperByte(buf->peekValue(0))) {
        value = c + 10 * value - '0';
        buf->pop_front();
    }
    return value * sign;
}

// 0x4B1D70 - цифры в произвольном радиксе: только 0-9 и A-F, ни точки, ни
// экспоненты. Выход - на первом не-цифровом символе.
SchemeBigInt** SchemeReader_ParseRadixDigits(SchemeBigInt** out, int radix, SchemeDeque<int>* buf) {
    SchemeBigInt* acc = SchemeBigInt_FromInt(0, 0);

    for (;;) {
        int c = ToUpperByte(buf->peekValue(0));
        int digit;
        if (c >= 'A' && c <= 'F') {
            // Буквенная цифра даёт c - 'A' без +10: #xA читается как 0, #xAB как 1
            digit = c - 'A';
        } else if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else {
            break;
        }
        if (digit >= radix) {
            ReportNumberError("Illegal digit for given radix");
        }
        AccumulateDigit(&acc, digit, radix);
        buf->pop_front();
    }

    *out = SchemeBigInt_Assign(0, acc);
    SchemeBigInt_Free(acc);
    return out;
}

// Хвост обеих фаз десятичного разбора: применить экспоненту к дроби.
static int ApplyExponent(SchemeBigInt** pNum, SchemeBigInt** pDen, SchemeDeque<int>* buf) {
    int exp = SchemeReader_ParseExponent(buf);
    if (exp > 0) {
        for (int i = exp; i; --i) {
            MulByTen(pNum);
        }
    }
    // -exp > 0 проверяется отдельно - защита от INT_MIN
    if (exp < 0 && -exp > 0) {
        for (int i = -exp; i; --i) {
            MulByTen(pDen);
        }
    }
    return 1;
}

// 0x4B1900 - десятичный путь (радикс всегда 10). Две фазы с одинаковой таблицей
// переходов: целая часть и дробная (после '.'). Обе ограничены диапазоном
// (uint32)(toupper(c) - '#') <= 0x30 - всё вне него завершает разбор.
// Возврат: 0 - чистое целое, 1 - была точка или экспонента.
int SchemeReader_ParseDecimalDigits(SchemeBigInt** pNum, SchemeBigInt** pDen, int radix, SchemeDeque<int>* buf) {
    // --- целая часть ---
    for (;;) {
        int c = ToUpperByte(buf->peekValue(0));
        if ((uint32)(c - '#') > 0x30) {
            return 0;
        }
        if (c >= '0' && c <= '9') {
            if (c - '0' >= radix) {
                ReportNumberError("Illegal digit for given radix");
            }
            AccumulateDigit(pNum, c - '0', radix);
        } else if (c == '.') {
            buf->pop_front(); // съесть точку -> дробная часть
            break;
        } else if (IsExponentMarker(c)) {
            return ApplyExponent(pNum, pDen, buf);
        } else if (c != '#') {
            return 0; // default таблицы переходов
        }
        // '#' (цифра-плейсхолдер R4RS) только съедается, накопитель не домножается
        // на радикс: "1##" читается как 1, а не 100
        buf->pop_front();
    }

    // --- дробная часть ---
    for (;;) {
        int c = ToUpperByte(buf->peekValue(0));
        if ((uint32)(c - '#') > 0x30) {
            return 1;
        }
        if (c >= '0' && c <= '9') {
            if (c - '0' >= radix) {
                ReportNumberError("Illegal digit for given radix");
            }
            AccumulateDigit(pNum, c - '0', radix);
            MulByTen(pDen); // каждая дробная цифра делит на 10
        } else if (IsExponentMarker(c)) {
            return ApplyExponent(pNum, pDen, buf);
        } else if (c != '#') {
            return 1;
        }
        buf->pop_front();
    }
}

// 0x4B1F20 - вещественное число как дробь: [знак] цифры [. дробь] [экспонента]
// [/ знаменатель]. Рациональная черта допустима только у чистого целого.
// Результат нормализуется (сокращение на НОД).
SchemeRational* SchemeReader_ParseReal(SchemeRational* out, int radix, SchemeDeque<int>* buf) {
    SchemeBigInt* num = SchemeBigInt_FromInt(0, 0);
    SchemeBigInt* den = SchemeBigInt_FromInt(0, 1);
    int negative      = 0;
    int sawDotOrExp   = 0;

    if (buf->peekValue(0) == '-') {
        negative = 1;
        buf->pop_front();
    } else if (buf->peekValue(0) == '+') {
        negative = 0;
        buf->pop_front();
    }

    if (radix == 10) {
        sawDotOrExp = SchemeReader_ParseDecimalDigits(&num, &den, 10, buf);
    } else {
        SchemeBigInt* digits;
        SchemeReader_ParseRadixDigits(&digits, radix, buf);
        num = SchemeBigInt_Assign(num, digits);
        SchemeBigInt_Free(digits);
    }

    if (buf->peekValue(0) == '/' && !sawDotOrExp) {
        buf->pop_front();
        SchemeBigInt* digits;
        SchemeReader_ParseRadixDigits(&digits, radix, buf);
        den = SchemeBigInt_Assign(den, digits);
        SchemeBigInt_Free(digits);
    }

    if (negative) {
        SchemeBigInt* negated;
        SchemeBigInt_Negate(&negated, &num);
        {
            SchemeRational value;
            value.mNum = SchemeBigInt_Assign(0, negated);
            value.mDen = SchemeBigInt_Assign(0, den);
            value.Normalize();
            out->mNum = SchemeBigInt_Assign(0, value.mNum);
            out->mDen = SchemeBigInt_Assign(0, value.mDen);
        }
        SchemeBigInt_Free(negated);
    } else {
        SchemeRational value;
        value.mNum = SchemeBigInt_Assign(0, num);
        value.mDen = SchemeBigInt_Assign(0, den);
        value.Normalize();
        out->mNum = SchemeBigInt_Assign(0, value.mNum);
        out->mDen = SchemeBigInt_Assign(0, value.mDen);
    }

    SchemeBigInt_Free(den);
    SchemeBigInt_Free(num);
    return out;
}

// 0x4B22B0 - вход башни.
// Фаза 1 - до двух префиксов вида `#<буква>`: радикс (b/o/d/x) и точность
// (e/i). Неизвестная буква после '#' всё равно съедается парой символов.
// Фаза 2 - комплексная грамматика. ctx не используется.
SchemeValue SchemeReader_ParseNumberTower(void* ctx, SchemeDeque<int>* buf) {
    (void)ctx;

    int inexact = 0; // #i -> 1, #e -> 0
    int radix   = 10;

    for (int prefix = 0; prefix < 2; ++prefix) {
        if (buf->peekValue(0) != '#') {
            break;
        }
        switch (buf->peekValue(1)) {
            case 'i':
                inexact = 1;
                break;
            case 'e':
                inexact = 0;
                break;
            case 'b':
                radix = 2;
                break;
            case 'o':
                radix = 8;
                break;
            case 'd':
                radix = 10;
                break;
            case 'x':
                radix = 16;
                break;
            default:
                break; // неизвестный префикс - просто съесть
        }
        buf->pop_front();
        buf->pop_front();
    }

    // "+i" - чисто мнимая единица.
    if (buf->peekValue(0) == '+' && buf->peekValue(1) == 'i') {
        buf->pop_front();
        buf->pop_front();
        SchemeRational imag;
        imag.mNum = SchemeBigInt_FromInt(0, 1);
        imag.mDen = kSchemeBigIntOne;
        SchemeRational real;
        real.mNum = SchemeBigInt_FromInt(0, 0);
        real.mDen = kSchemeBigIntOne;
        return Scheme_makeNumberFromRational(0, &inexact, &real, &imag);
    }

    // "-i".
    if (buf->peekValue(0) == '-' && buf->peekValue(1) == 'i') {
        buf->pop_front();
        buf->pop_front();
        SchemeRational imag;
        imag.mNum = SchemeBigInt_FromInt(0, -1);
        imag.mDen = kSchemeBigIntOne;
        SchemeRational real;
        real.mNum = SchemeBigInt_FromInt(0, 0);
        real.mDen = kSchemeBigIntOne;
        return Scheme_makeNumberFromRational(0, &inexact, &real, &imag);
    }

    SchemeValue result;
    SchemeRational real;
    SchemeReader_ParseReal(&real, radix, buf);

    if (buf->peekValue(0) == '@') {
        // Полярная форма real@angle - угол уходит во второй слот числа
        buf->pop_front();
        SchemeRational angle;
        SchemeReader_ParseReal(&angle, radix, buf);
        result = Scheme_makeNumberFromRational(0, &inexact, &real, &angle);
    } else if (buf->peekValue(0) == '+') {
        buf->pop_front();
        SchemeRational imag;
        if (buf->peekValue(0) == 'i') { // "real+i"
            buf->pop_front();
            imag.mNum = SchemeBigInt_FromInt(0, 1);
            imag.mDen = kSchemeBigIntOne;
        } else { // "real+imag i"
            SchemeReader_ParseReal(&imag, radix, buf);
            if (buf->peekValue(0) == 'i') {
                buf->pop_front();
            } else {
                ReportNumberError("'i' expected");
            }
        }
        result = Scheme_makeNumberFromRational(0, &inexact, &real, &imag);
    } else if (buf->peekValue(0) == '-') {
        SchemeRational imag;
        // Второй peek берёт индекс 0, а '-' ещё не съеден: условие никогда не
        // выполняется, и короткая форма "real-i" не распознаётся
        if (buf->peekValue(0) == 'i') {
            buf->pop_front();
            buf->pop_front();
            SchemeRational_SetFromInt(&imag, -1);
        } else {
            // '-' остаётся в потоке - его съест сам ParseReal как знак числа.
            SchemeReader_ParseReal(&imag, radix, buf);
            if (buf->peekValue(0) == 'i') {
                buf->pop_front();
            } else {
                ReportNumberError("'i' expected");
            }
        }
        result = Scheme_makeNumberFromRational(0, &inexact, &real, &imag);
    } else {
        // Обычное вещественное: мнимая часть - нулевая дробь 0/1.
        SchemeRational imag;
        SchemeRational_SetFromInt(&imag, 0);
        result = Scheme_makeNumberFromRational(0, &inexact, &real, &imag);
    }

    return result;
}
