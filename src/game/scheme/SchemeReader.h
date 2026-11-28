#pragma once
#include "core/common.h"
#include "game/scheme/SchemeLexer.h"
#include "game/scheme/SchemeValue.h"

// Ридеры Scheme-конфигов (текст -> cons-дерево). Аргумент port во всех ридерах
// только пробрасывается; контекст интерпретера живёт в lex->mCtx.

// 0x4B34B0 - строка "..." (escape \n \r \t, прочие - буквально; терминатор '\0')
SchemeValue SchemeReader_ReadString(SchemeValue* port, SchemeLexer* lex);

// 0x4B3880 - идентификатор/символ (isalnum + пунктуация), тег 9
SchemeValue SchemeReader_ReadIdentifier(SchemeValue* port, SchemeLexer* lex);

// 0x4B3CF0 - символьный литерал #\c, #\newline, #\space - immediate Char (тег 8)
SchemeValue SchemeReader_ReadChar(SchemeValue* port, SchemeLexer* lex);

// 0x4B3850 - число: fill(1) + числовая башня
SchemeValue SchemeReader_ReadNumber(SchemeValue* port, SchemeLexer* lex);

// 0x4B4010 - диспетчер: читает одно выражение (атом / список / вектор / quote-
// обёртки / комментарии), рекурсивен. Вход всего парсера - Scheme_ReadDatum.
SchemeValue SchemeReadExpression(SchemeValue* port, SchemeLexer* lex);

// 0x4B3420 - список `(...)`: съесть `(`, пропустить пробелы, уйти в хвост.
SchemeValue SchemeReader_ReadList(SchemeValue* port, SchemeLexer* lex);

// 0x4B3070 - хвост списка: цепочка cons-ячеек до `)`, поддержка dotted-пары
// `(a . b)`. Рекурсия по хвосту.
SchemeValue SchemeReader_ReadListTail(SchemeValue* port, SchemeLexer* lex);

// 0x4B3AB0 - вектор `#(...)`: элементы кладутся копией с ++refcount.
SchemeValue SchemeReader_ReadVector(SchemeValue* port, SchemeLexer* lex);

// 0x4B4E00 - вход парсера: прочитать одно выражение из порта. Handle порта
// потребляется деструкцией параметра. ctx - интерпретатор, владелец GC-списка,
// в который ридер вшивает cons-ячейки.
SchemeValue Scheme_ReadDatum(SchemeInterpreter* ctx, SchemeValue port);
