#include "game/scheme/SchemeError.h"

#include "io/GameFile.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Флаги подавления по номеру сообщения (ненулевой = не печатать).
static int32 gSchemeMessageSuppressed[34] = {}; // 0x691DDC

// 0x670A7C - таблица текстов: каждая запись начинается со своего номера, дальше сам текст.
static const char* const gSchemeMessageTable[34] = {"  0 NULL dereference\n", "  1 Name %s is too long. Truncated.\n", "  2 Illegal Reference Conversion %s to %s\n", "  3 Corruption of the structure\n", "  4 Immediate object dereference\n", "  5 Memory leak!\n", "  6 Non-immediate object assignment\n", "  7 \n", "  8 \n", "  9 \n", " 10 Copy-constructor for SchemeCollectable called\n", " 11 \n", " 12 Scheme Stack is empty\n", " 13 \n", " 14 \n", " 15 \n", " 16 Supplimantary Info:\n", " 17 \n", " 18 \n", " 19 \n", " 20 Syntax error %s %s\n", " 21 Unsupported type %s\n", " 22 \n", " 23 \n", " 24 car of non-pair\n", " 25 cdr of non-pair\n", " 26 \n", " 27 \n", " 28 \n", " 29 \n", " 30 Illegal number of arguments for procedure %s\n", " 31 () as a form head\n", " 32 Unbound variable: %s\n", " 33 \n"};

// Общий буфер собранного сообщения
static char gSchemeMessageBuffer[1024] = {}; // 0x691E64

static int32 gSchemeLastCode     = 0;        // 0x692264
static int32 gSchemeLastSeverity = 0;        // 0x692268

// 0x4A56F0
const char* Scheme_FormatMessage(int32 code, int32 severity) {
    // Номер в начале записи - контроль целостности таблицы; strtol заодно отдаёт
    // указатель на текст сразу за номером.
    char* entry = const_cast<char*>(gSchemeMessageTable[code]);
    char* text  = entry;
    if (strtol(entry, &text, 0) != code) {
        fprintf(stderr, "MESSAGE TABLE CORRUPT!\n");
    }

    char letter;
    if (severity < 768) {
        if (severity < 512) {
            if (severity < 256) {
                letter = (severity < 1) ? '?' : 'F'; // '?' - severity 0, 'F' - fatal
            } else {
                letter = 'E';
            }
        } else {
            letter = 'W';
        }
    } else {
        letter = 'I';
    }

    sprintf(gSchemeMessageBuffer, "**** %c [%03d]", letter, code);
    strncat(gSchemeMessageBuffer, text, sizeof(gSchemeMessageBuffer) - strlen(gSchemeMessageBuffer) - 1);
    return gSchemeMessageBuffer;
}

// 0x4A5650 - сообщение без подстановок.
int32 Scheme_AssertNonNull(int32 code, int32 severity) {
    int32 suppressed = gSchemeMessageSuppressed[code];
    if (suppressed) {
        return suppressed;
    }

    const char* text    = Scheme_FormatMessage(code, severity);
    gSchemeLastCode     = code;
    gSchemeLastSeverity = severity;

    if (gSchemeLogFile) {
        fputs(text, gSchemeLogFile);
    }
    if (gSchemeMessageSink) {
        char* line = new char[strlen(text) + 20];
        strcpy(line, text);
        gSchemeMessageSink(code, severity, line);
        delete[] line;
    }

    if (gSchemeLastSeverity && gSchemeLastSeverity <= 1) {
        exit(-1);
    }
    return gSchemeLastSeverity;
}

// 0x4A5790 - сообщение с одной подстановкой.
int32 Scheme_AssertTypeExpected(int32 code, int32 severity, const char* arg) {
    int32 suppressed = gSchemeMessageSuppressed[code];
    if (suppressed) {
        return suppressed;
    }

    const char* text    = Scheme_FormatMessage(code, severity);
    gSchemeLastCode     = code;
    gSchemeLastSeverity = severity;

    if (gSchemeLogFile) {
        fprintf(gSchemeLogFile, text, arg);
    }
    if (gSchemeMessageSink) {
        char* line = new char[strlen(text) + strlen(arg) + 20];
        sprintf(line, text, arg);
        gSchemeMessageSink(code, severity, line);
        delete[] line;
    }

    if (gSchemeLastSeverity && gSchemeLastSeverity <= 1) {
        exit(-1);
    }
    return gSchemeLastSeverity;
}

// 0x4A5850 - сообщение с двумя подстановками ("ожидался <тип>, получен <тип>").
int32 Scheme_AssertType(int32 code, int32 severity, const char* arg1, const char* arg2) {
    int32 suppressed = gSchemeMessageSuppressed[code];
    if (suppressed) {
        return suppressed;
    }

    const char* text    = Scheme_FormatMessage(code, severity);
    gSchemeLastCode     = code;
    gSchemeLastSeverity = severity;

    if (gSchemeLogFile) {
        fprintf(gSchemeLogFile, text, arg1, arg2);
    }
    if (gSchemeMessageSink) {
        char* line = new char[strlen(arg1) + strlen(text) + strlen(arg2) + 20];
        sprintf(line, text, arg1, arg2);
        gSchemeMessageSink(code, severity, line);
        delete[] line;
    }

    if (gSchemeLastSeverity && gSchemeLastSeverity <= 1) {
        exit(-1);
    }
    return gSchemeLastSeverity;
}
