#pragma once
#include "core/SchemeDeque.h"
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <vector>

// SchemeLexer - состояние лексера Scheme-конфигов: source-Port-handle,
// deque<int> lookahead-буфер кодов символов (EOF -1 и newline in-band) и буфер
// текущей строки для текста ошибок. Объект живёт на стеке Scheme_ReadDatum.
class SchemeInterpreter;

class SchemeLexer {
public:
    SchemeDeque<int> mBuf;   // lookahead кодов символов (-1 EOF / 10 newline in-band)
    SchemeValue mSource;     // source Port handle
    std::vector<char> mLine; // текущая строка (для текста ошибки)
    int mLineNo {};
    int mColumn {};
    // Контекст интерпретера - владелец GC-списка для makePair/makeVector
    SchemeInterpreter* mCtx;

    // 0x4B4FF0 - дека + копия source-handle.
    SchemeLexer(SchemeInterpreter* ctx, SchemeValue src);

    uint32 Fill(uint32 count); // 0x4B2D40 - дочитать строку, пока в деке < count
    int ConsumeColumn();       // 0x4B37F0 - fill(1) + снять символ + ++column

    // 0x4B2BE0 - текст диагностики разбора в `out` (C-строка с завершающим
    // нулём): "(строка:колонка)\n", вся текущая строка исходника, перевод
    // строки, отступ пробелами до колонки, '^' и ещё перевод строки.
    void TokenText(std::vector<char>* out);
};

// Предикаты символов - зовут и ридеры, и skip-ws.
int SchemeLexer_IsWhitespace(uint8 c); // 0x4B2B50 - код <= 0x20
int SchemeLexer_IsDelim(int c);        // 0x4B2B60 - int <= 32 (ловит и EOF)
int SchemeLexer_IsPunct(char c);       // 0x4B2B80 - |!$%&*+-./:<=>?@^_~

// 0x4B3060 - fill(1) с общей сигнатурой ридеров (port не используется).
uint32 SchemeLexer_Fill1(SchemeValue* port, SchemeLexer* lex);

// 0x4B2E80 - пропустить пробелы и `;`-комментарии. Возврат - указатель на
// статический нормализованный front-итератор (живёт до следующего вызова).
SchemeDeque<int>::Iter* SchemeLexer_SkipWs(SchemeValue* port, SchemeLexer* lex);
