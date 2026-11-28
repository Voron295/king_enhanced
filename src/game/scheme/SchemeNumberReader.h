#pragma once
#include "core/SchemeDeque.h"
#include "core/common.h"
#include "game/scheme/SchemeBigInt.h"
#include "game/scheme/SchemeValue.h"

// Числовая башня ридера Scheme. Первый аргумент всех функций - дека лексера
// (вызывают и ридер, и string->number со своей декой). Fill() никто не зовёт -
// разбор идёт по уже набранной лексером строке.
// 0x4B16E0 - экспонента после маркера e/s/f/d/l: съесть маркер, необязательный
// знак, десятичные цифры. Возврат - значение экспоненты со знаком.
int SchemeReader_ParseExponent(SchemeDeque<int>* buf);

// 0x4B1900 - десятичный путь: целая часть, дробная после '.', экспонента.
// Накапливает pNum (числитель) и pDen (знаменатель, *=10 на каждую дробную
// цифру). Возврат: 1 - встретилась '.' или экспонента, 0 - чистое целое
// (по этому флагу вызыватель решает, допустима ли рациональная черта '/').
int SchemeReader_ParseDecimalDigits(SchemeBigInt** pNum, SchemeBigInt** pDen, int radix, SchemeDeque<int>* buf);

// 0x4B1D70 - цифры в произвольном радиксе (для #b/#o/#x). Ни точки, ни
// экспоненты не понимает. Возврат = out, *out - свежее целое.
SchemeBigInt** SchemeReader_ParseRadixDigits(SchemeBigInt** out, int radix, SchemeDeque<int>* buf);

// 0x4B1F20 - вещественное: знак + цифры (+ дробь/экспонента в радиксе 10) +
// необязательная рациональная черта '/'. Возврат = out (нормализованная дробь).
SchemeRational* SchemeReader_ParseReal(SchemeRational* out, int radix, SchemeDeque<int>* buf);

// 0x4B22B0 - вход башни: префиксы #b/#o/#d/#x/#e/#i (до двух), затем комплексная
// грамматика - "+i" / "-i" / real / real@angle / real+imag*i / real-imag*i.
// ctx не используется.
SchemeValue SchemeReader_ParseNumberTower(void* ctx, SchemeDeque<int>* buf);
