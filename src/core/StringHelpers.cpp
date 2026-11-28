#include "StringHelpers.h"

// 0x50BC80
char* RemoveDoubleSpacesFromString(char* str) {
    char* start = str;
    if (*start == ' ') {
        // пропустить ведущие пробелы
        while (*++start == ' ') {
        }
    }
    if (!*start) {
        return nullptr; // строка из одних пробелов
    }

    char* end = start;
    while (*++end) {
    }
    --end;
    if (*end == ' ') {
        // обрезать замыкающие пробелы на месте
        do {
            *end = '\0';
        } while (*--end == ' ');
    }
    return start;
}

bool FormatMatchesArgs(const char* format, const char* kinds) {
    for (const char* p = format; *p; ++p) {
        if (*p != '%') {
            continue;
        }
        ++p;
        if (*p == '%') {
            continue;
        }
        while (*p && strchr("-+ #0", *p)) {
            ++p;
        }
        while (*p >= '0' && *p <= '9') {
            ++p;
        }
        if (*p == '.') {
            ++p;
            while (*p >= '0' && *p <= '9') {
                ++p;
            }
        }
        const bool isLong = *p == 'l';
        if (isLong) {
            ++p;
        }
        char kind = 0;
        switch (*p) {
            case 'd':
            case 'i':
            case 'u':
            case 'x':
            case 'X':
            case 'o':
            case 'c':
                kind = isLong ? 0 : 'd';
                break;
            case 'f':
            case 'F':
            case 'e':
            case 'E':
            case 'g':
            case 'G':
                kind = 'f';
                break;
            case 's':
                kind = isLong ? 0 : 's';
                break;
            default:
                break;
        }
        if (!kind || *kinds != kind) {
            return false;
        }
        ++kinds;
    }
    return true;
}
