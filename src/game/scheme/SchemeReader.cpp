#include "game/scheme/SchemeReader.h"

#include "game/scheme/SchemeError.h"
#include "game/scheme/SchemeNumberReader.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "game/scheme/SchemeVector.h"

#include <ctype.h>
#include <vector>

// Ридеры Scheme-конфигов: атомы (строка, идентификатор, символьный литерал, число),
// списки, векторы и диспетчер выражения. "Consume символа" = fill(1) +
// pop_front + ++column; "дописать символ" = Deref handle'а + push_back в
// char-vector объекта.

// Имена читаются посимвольно с индекса 1: нулевой символ уже опознан диспетчером.
static const char* const kCharNameNewline = "newline";
static const char* const kCharNameSpace   = "space";

// Consume одного символа лексера
static void ConsumeChar(SchemeLexer* lex) {
    lex->Fill(1);
    lex->mBuf.pop_front();
    ++lex->mColumn;
}

// 0x4B34B0 - строковый литерал. Съесть открывающую кавычку и складывать символы в
// пустую String до закрывающей; `\` вводит escape (n/r/t -> 10/13/9, любой другой
// символ - он сам). В конце - завершающий '\0' и consume закрывающей кавычки.
// EOF не проверяется: незакрытая строка бесконечно дописывает (char)0xFF.
SchemeValue SchemeReader_ReadString(SchemeValue* port, SchemeLexer* lex) {
    (void)port;
    ConsumeChar(lex); // открывающая кавычка

    SchemeValue str = Scheme_makeString();

    while (true) {
        lex->Fill(1);
        int c = lex->mBuf.peekValue(0);
        char ch;
        if (c == '\\') {
            ConsumeChar(lex); // сам `\`
            lex->Fill(1);
            int esc = lex->mBuf.peekValue(0);
            if (esc == 'n') {
                ch = 10;
            } else if (esc == 'r') {
                ch = 13;
            } else if (esc == 't') {
                ch = 9;
            } else {
                ch = (char)esc; // неизвестный escape - символ как есть
            }
        } else if (c == '"') {
            break;
        } else {
            ch = (char)c;
        }
        static_cast<SchemeString*>(str.Deref())->mText.push_back(ch);
        ConsumeChar(lex); // символ, который только что записали
    }

    static_cast<SchemeString*>(str.Deref())->mText.push_back(0);
    lex->ConsumeColumn(); // закрывающая кавычка
    return str;
}

// 0x4B3880 - идентификатор (символ, тег 9). Сначала считает длину пробега по
// lookahead'у (isalnum или пунктуация), затем переносит ровно столько символов в
// имя пустого Symbol и дописывает '\0'. Лексер добирает данные целой строкой,
// поэтому пробег заведомо лежит в деке. isalnum получает код как есть (0..255
// либо -1 EOF), пунктуация - усечённым до char.
SchemeValue SchemeReader_ReadIdentifier(SchemeValue* port, SchemeLexer* lex) {
    SchemeValue sym = Scheme_makeSymbolEmpty();
    SchemeLexer_Fill1(port, lex);

    int count = 0;
    while (true) {
        int c = lex->mBuf.peekValue(count);
        if (!isalnum(c) && !SchemeLexer_IsPunct((char)c)) {
            break;
        }
        ++count;
    }

    for (; count; --count) {
        char ch = (char)lex->mBuf.peekValue(0);
        static_cast<SchemeSymbol*>(sym.Deref())->mName.push_back(ch);
        ConsumeChar(lex);
    }

    static_cast<SchemeSymbol*>(sym.Deref())->mName.push_back(0);
    return sym;
}

// Общий хвост трёх веток char-ридера: immediate-Char с кодом code через
// проверяющий ctor CharPtr.
static void AssignCharCode(SchemeValue& result, int code) {
    SchemeValue ch = Scheme_makeChar(0, code);
    SchemeCharPtr expected(ch);
    result = expected;
}

// 0x4B3CF0 - символьный литерал. Съедает `#` и `\`, затем по первому символу:
// 'n' -> имя "newline" (код 10), 's' -> "space" (код 32), иначе - сам символ.
// Возврат - immediate Char (тег 8). При несовпадении имени ("#\nope") выходит без
// consume и без ошибки с пустым handle - вызыватель зацикливается на том же
// символе. EOF внутри имени не проверяется.
SchemeValue SchemeReader_ReadChar(SchemeValue* port, SchemeLexer* lex) {
    (void)port;
    ConsumeChar(lex); // `#`
    ConsumeChar(lex); // `\`
    lex->Fill(1);

    SchemeValue result;

    int c = lex->mBuf.peekValue(0);
    if (c == 'n') {
        lex->Fill(8);
        int i = 1;
        while (i < 7 && lex->mBuf.peekValue(i) == kCharNameNewline[i]) {
            ++i;
        }
        if (i == 7) { // имя совпало целиком - съесть его и отдать '\n'
            do {
                lex->ConsumeColumn();
            } while (--i);
            AssignCharCode(result, 10);
        }
    } else if (c == 's') {
        lex->Fill(6);
        int i = 1;
        while (i < 5 && lex->mBuf.peekValue(i) == kCharNameSpace[i]) {
            ++i;
        }
        if (i == 5) { // "space" -> пробел
            do {
                lex->ConsumeColumn();
            } while (--i);
            AssignCharCode(result, 32);
        }
    } else {
        AssignCharCode(result, lex->mBuf.peekValue(0));
        ConsumeChar(lex);
    }

    return result;
}

// 0x4B3850 - число: убедиться, что в деке есть символ, и уйти в числовую башню
// (ей нужна только дека лексера).
SchemeValue SchemeReader_ReadNumber(SchemeValue* port, SchemeLexer* lex) {
    SchemeLexer_Fill1(port, lex);
    return SchemeReader_ParseNumberTower(lex->mCtx, &lex->mBuf);
}

// ============================================================================
//  0x4B4010 - диспетчер: читает одно выражение, switch по первому символу после
//  пропуска пробелов и комментариев. Рекурсивен.
// ============================================================================

// Диагностика ошибки разбора: текст текущего токена в систему сообщений.
static void ReportTokenError(SchemeLexer* lex, const char* message) {
    std::vector<char> tokenText;
    lex->TokenText(&tokenText);
    Scheme_AssertType(20, 768, message, tokenText.data());
}

// Атом: число, идентификатор или ошибка. false - сработала ветка ошибки, вызыватель
// перезапускает главный цикл; если сообщение не завершает процесс, цикл крутится
// вечно на том же символе.
static bool ReadAtomOrReport(SchemeValue& out, SchemeValue* port, SchemeLexer* lex) {
    if (isdigit(lex->mBuf.peekValue(0))) {
        out = SchemeReader_ReadNumber(port, lex);
        return true;
    }
    if (isalnum(lex->mBuf.peekValue(0)) || SchemeLexer_IsPunct((char)lex->mBuf.peekValue(0))) {
        out = SchemeReader_ReadIdentifier(port, lex);
        return true;
    }
    ReportTokenError(lex, "Unexpected symbol");
    return false;
}

// Тело блок-комментария `#| ... |#`. true - найдена закрывающая пара "|#", false -
// EOF. Найденные "|#" не съедаются: управление уходит в атом-путь, и хвост "|#..."
// разбирается как идентификатор. Блок-комментариев в игровых .sch нет.
static bool ScanBlockCommentEnd(SchemeLexer* lex) {
    while (true) {
        lex->Fill(2);
        if (lex->mBuf.peekValue(0) == '|' && lex->mBuf.peekValue(1) == '#') {
            return true;
        }
        if (lex->mBuf.peekValue(0) == -1) {
            return false;
        }
        lex->ConsumeColumn();
    }
}

// Обёртка `(sym datum)` для quote/quasiquote/unquote(-splicing): car внешней пары
// уже заполнен символом, дальше - consume знака, внутренняя пара в cdr,
// рекурсивное чтение выражения в её car. outer потребляется деструкцией параметра.
static SchemeValue WrapWithReader(SchemeValue outer, SchemeValue* port, SchemeLexer* lex) {
    ConsumeChar(lex); // знак ' ` или ,

    SchemeValue inner                             = Scheme_makePair(0, lex->mCtx);
    static_cast<SchemePair*>(outer.Deref())->mCdr = inner;

    SchemeValue datum                             = SchemeReadExpression(port, lex);
    static_cast<SchemePair*>(inner.Deref())->mCar = datum;

    return outer;
}

// 0x4B3070 - хвост списка: читает элементы до `)`, на каждый своя cons-ячейка
// (car - выражение, cdr - хвост; рекурсия, глубина = длина списка). Dotted-пара
// `(a . b)`: точка + делимитер -> b уходит прямо в cdr. Ошибки диагностируются,
// но собранная часть списка всё равно возвращается.
SchemeValue SchemeReader_ReadListTail(SchemeValue* port, SchemeLexer* lex) {
    lex->Fill(1);
    if (lex->mBuf.peekValue(0) == ')') { // конец списка -> nil
        ConsumeChar(lex);
        return SchemeValue();
    }

    SchemeValue pair = Scheme_makePair(0, lex->mCtx);

    {
        SchemeValue head                             = SchemeReadExpression(port, lex);
        static_cast<SchemePair*>(pair.Deref())->mCar = head;
    }

    SchemeLexer_SkipWs(port, lex);
    lex->Fill(2);
    if (lex->mBuf.peekValue(0) == -1) { // список не закрыт
        ReportTokenError(lex, "Unexpected EOF");
        return pair;                    // отдаём собранное
    }

    if (lex->mBuf.peekValue(0) == '.' && SchemeLexer_IsDelim(lex->mBuf.peekValue(1))) {
        ConsumeChar(lex); // точка dotted-пары
        {
            SchemeValue tail                             = SchemeReadExpression(port, lex);
            static_cast<SchemePair*>(pair.Deref())->mCdr = tail;
        }

        SchemeLexer_SkipWs(port, lex);
        lex->Fill(1);
        if (lex->mBuf.peekValue(0) == ')') {
            ConsumeChar(lex);
        } else {
            ReportTokenError(lex, "Expected )");
        }
    } else {
        SchemeValue rest                             = SchemeReader_ReadListTail(port, lex);
        static_cast<SchemePair*>(pair.Deref())->mCdr = rest;
    }
    return pair;
}

// 0x4B3420 - список: съесть `(`, пропустить пробелы и уйти в хвост.
SchemeValue SchemeReader_ReadList(SchemeValue* port, SchemeLexer* lex) {
    lex->Fill(1);
    lex->mBuf.pop_front(); // сам `(`
    ++lex->mColumn;
    lex->Fill(1);
    SchemeLexer_SkipWs(port, lex);
    return SchemeReader_ReadListTail(port, lex);
}

// 0x4B3AB0 - вектор `#(...)`: съесть `#` и `(` и складывать выражения копией до `)`.
// `#()` даёт пустой вектор. EOF внутри вектора не проверяется - бесконечный цикл.
SchemeValue SchemeReader_ReadVector(SchemeValue* port, SchemeLexer* lex) {
    ConsumeChar(lex); // `#`
    ConsumeChar(lex); // `(`

    SchemeValue vec = Scheme_makeVector(0, lex->mCtx);

    SchemeLexer_SkipWs(port, lex);
    while (lex->mBuf.peekValue(0) != ')') {
        {
            SchemeValue datum = SchemeReadExpression(port, lex);
            static_cast<SchemeVector*>(vec.Deref())->mItems.push_back(datum);
        }
        SchemeLexer_SkipWs(port, lex);
    }
    ConsumeChar(lex); // `)`

    return vec;
}

SchemeValue SchemeReadExpression(SchemeValue* port, SchemeLexer* lex) {
    while (true) {
        lex->Fill(1);
        SchemeLexer_SkipWs(port, lex);

        switch (lex->mBuf.peekValue(0)) {
            case -1: { // EOF -> nil
                ConsumeChar(lex);
                return SchemeValue();
            }

            case '"': { // строковый литерал
                return SchemeReader_ReadString(port, lex);
            }

            case '(': { // список
                return SchemeReader_ReadList(port, lex);
            }

            case '#': {
                lex->Fill(2);
                switch (lex->mBuf.peekValue(1)) {
                    case '(': { // вектор #(...)
                        return SchemeReader_ReadVector(port, lex);
                    }
                    case '\\': { // символьный литерал
                        return SchemeReader_ReadChar(port, lex);
                    }
                    case 'b':
                    case 'd':
                    case 'e': // радикс/точность числа
                    case 'i':
                    case 'o':
                    case 'x': {
                        return SchemeReader_ReadNumber(port, lex);
                    }
                    case 't': { // #t (значение -1, не 1)
                        lex->ConsumeColumn();
                        lex->ConsumeColumn();
                        return Scheme_makeBool(0, -1);
                    }
                    case 'f': { // #f
                        lex->ConsumeColumn();
                        lex->ConsumeColumn();
                        return Scheme_makeBool(0, 0);
                    }
                    case '|': { // блок-комментарий
                        if (!ScanBlockCommentEnd(lex)) {
                            ReportTokenError(lex, "Unclosed comment");
                            return SchemeValue();
                        }
                        break; // "|#" -> в атом-путь
                    }
                    default:
                        ReportTokenError(lex, "Unexpected symbol");
                        break; // -> в атом-путь
                }
                SchemeValue atom;
                if (ReadAtomOrReport(atom, port, lex)) {
                    return atom;
                }
                continue;
            }

            case '\'':  // 'x -> (quote x)
            case '`': { // `x -> (quasiquote x)
                SchemeValue outer = Scheme_makePair(0, lex->mCtx);

                const char* name = "quote";
                if (lex->mBuf.peekValue(0) != '\'') {
                    name = "quasiquote";
                }
                {
                    SchemeValue sym                               = Scheme_makeSymbolFromCStr(0, &name);
                    static_cast<SchemePair*>(outer.Deref())->mCar = sym;
                }

                return WrapWithReader(outer, port, lex);
            }

            case ',': { // ,x / ,@x
                SchemeValue outer = Scheme_makePair(0, lex->mCtx);

                lex->Fill(2);
                bool splicing = (lex->mBuf.peekValue(1) == '@');
                {
                    SchemeValue sym =
                        Scheme_makeSymbolFromLiteral(0, splicing ? "unquote-splicing" : "unquote");
                    static_cast<SchemePair*>(outer.Deref())->mCar = sym;
                }
                if (splicing) {
                    ConsumeChar(lex); // `@` (сам `,` съест обёртка)
                }

                return WrapWithReader(outer, port, lex);
            }

            case '+':
            case '-':
            case '.': { // знак/точка: число или символ
                lex->Fill(2);
                if (isdigit(lex->mBuf.peekValue(1))) {
                    return SchemeReader_ReadNumber(port, lex);
                }
                return SchemeReader_ReadIdentifier(port, lex);
            }

            case ';': { // строчный комментарий
                while (true) {
                    char c = (char)lex->mBuf.peekValue(0);
                    ConsumeChar(lex);
                    if (c == '\n') { // конец строки - читать заново
                        break;
                    }
                    if (c == -1) { // EOF -> nil
                        return SchemeValue();
                    }
                    lex->Fill(2);
                }
                continue;
            }

            default: { // атом (число/идентификатор)
                SchemeValue atom;
                if (ReadAtomOrReport(atom, port, lex)) {
                    return atom;
                }
                continue;
            }
        }
    }
}

// 0x4B4E00 - вход парсера: читает одно выражение из порта (цикл по файлу делают
// вызыватели). Handle порта потребляет деструкция параметра; лексер получает
// свою копию.
SchemeValue Scheme_ReadDatum(SchemeInterpreter* ctx, SchemeValue port) {
    SchemeValue source = port;
    SchemeLexer lex(ctx, source);

    return SchemeReadExpression(&port, &lex);
}
