#include "game/scheme/SchemeLexer.h"

#include "game/scheme/SchemeError.h"
#include "game/scheme/SchemePort.h"

#include <stdio.h>
#include <string.h>

// 0x4B4FF0 - дека + копия source-handle + пустой буфер строки + счётчики + ctx.
// src приходит по значению: его release - деструкция параметра.
SchemeLexer::SchemeLexer(SchemeInterpreter* ctx, SchemeValue src)
    : mBuf(0),
      mSource(src),
      mLine(),
      mCtx(ctx) {
}

// 0x4B2D40 - пока в деке < count элементов, читать полную строку из source (до \n
// или EOF), зеркаля каждый код в деку и буфер строки; на старте строки сбросить
// буфер, ++lineNo, column = 0. Возврат - итоговый размер.
uint32 SchemeLexer::Fill(uint32 count) {
    while (true) {
        uint32 have = mBuf.size();
        if (have >= count) {
            return have;
        }
        mLine.clear();
        ++mLineNo;
        mColumn = 0;
        int c;
        do {
            if (!mSource.mObj) {
                Scheme_AssertNonNull(0, 1);
            }
            if (mSource.mTag & SchemeValue::kImmediateBit) {
                Scheme_AssertNonNull(4, 1);
            }
            // Source - любой input-Port, диспатч по фактической vtable объекта
            c = static_cast<SchemePort*>(mSource.mObj)->NextChar();
            mBuf.push_back(c);
            mLine.push_back((char)c);
        } while (c != '\n' && c != -1);
    }
}

typedef SchemeDeque<int> IntDeque;
typedef SchemeDeque<int>::Iter LexIter;

// 0x4B37F0 - fill(1) + снять символ + ++column. Возврат - новая колонка.
int SchemeLexer::ConsumeColumn() {
    Fill(1);
    mBuf.pop_front();
    return ++mColumn;
}

// 0x4B2B50 - пробельный символ (код <= 0x20).
int SchemeLexer_IsWhitespace(uint8 c) {
    return c <= 0x20;
}

// 0x4B2B60 - делимитер (int <= 32; EOF -1 тоже делимитер).
int SchemeLexer_IsDelim(int c) {
    return c <= 32;
}

// 0x4B2B80 - пунктуация-составляющая символа Scheme (|!$%&*+-./:<=>?@^_~).
int SchemeLexer_IsPunct(char c) {
    return c == '|' || c == '!' || c == '$' || c == '%' || c == '&' || c == '*' || c == '+' || c == '-' || c == '.' || c == '/' || c == ':' || c == '<' || c == '=' || c == '>' || c == '?' || c == '@' || c == '^' || c == '_' || c == '~';
}

// 0x4B2E80 - пропустить пробелы и `;`-комментарии. Возврат - указатель на
// статический нормализованный front-итератор: живёт до следующего вызова,
// вызыватель читает его сразу.
LexIter* SchemeLexer_SkipWs(SchemeValue* port, SchemeLexer* lex) {
    // port - общий параметр сигнатуры ридеров, не используется
    (void)port;
    static LexIter result;
    while (true) {
        while (true) {
            lex->Fill(1);
            // EOF (-1) как uint8 - 255, не пробел; иначе EOF съедался бы бесконечно
            if (!SchemeLexer_IsWhitespace(static_cast<uint8>(lex->mBuf.peekValue(0)))) {
                break;
            }
            lex->Fill(1);
            lex->mBuf.pop_front();
            ++lex->mColumn;
        }
        if (lex->mBuf.peekValue(0) != ';') {
            return IntDeque::peek(&result, lex->mBuf.frontIter(), 0);
        }
        // `;`-комментарий: съесть до newline / EOF
        while (true) {
            lex->Fill(1);
            lex->mBuf.pop_front();
            ++lex->mColumn;
            lex->Fill(1);
            int c = lex->mBuf.peekValue(0);
            if (c == -1) {
                return IntDeque::peek(&result, lex->mBuf.frontIter(), 0);
            }
            if (c == '\n') {
                break;
            }
        }
    }
}

// 0x4B3060 - fill(1) с общей сигнатурой ридеров, port не используется.
// Возврат вызыватели игнорируют.
uint32 SchemeLexer_Fill1(SchemeValue* port, SchemeLexer* lex) {
    (void)port;
    return lex->Fill(1);
}

// 0x4B2BE0 - текст диагностики разбора в `out`, C-строка вида
//     (12:7)\n
//     (текущая строка исходника)\n
//           ^\n\0
void SchemeLexer::TokenText(std::vector<char>* out) {
    char header[128];
    sprintf(header, "(%d:%d)\n", mLineNo, mColumn);

    out->insert(out->end(), header, header + strlen(header));
    out->insert(out->end(), mLine.begin(), mLine.end());
    out->push_back('\n');

    for (int32 i = 0; i < mColumn - 1; ++i) {
        out->push_back(' ');
    }
    out->push_back('^');
    out->push_back('\n');
    out->push_back('\0');
}
