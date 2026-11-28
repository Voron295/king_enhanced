#include "Locale.h"

#include "core/StringHelpers.h"
#include "core/common.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <cstdio>
#include <cstring>

// 0x71E878 - таблица локализованных строк
static char* gLocalizationText[1000] = {};

// 0x5D2B70. Первые три строки получают заглушку, затем из mess.txt берётся по
// одной строке в кавычках на запись; `\NNN` - восьмеричный код символа
static void LoadLocalizationText() {
    static const char kFallback[] = "Internal error, please contact ";
    for (int32 i = 0; i < 3; ++i) {
        gLocalizationText[i] = new char[sizeof(kFallback)];
        strcpy(gLocalizationText[i], kFallback);
    }

    FILE* const file = FilePath::OpenFile("mess.txt", "r");
    if (!file) {
        return;
    }
    char line[120] = {};
    char text[120];
    for (int32 i = 0; i < 1000; ++i) {
        if (feof(file)) {
            continue;
        }
        int32 quote    = 0;
        bool hasString = false;
        for (;;) {
            fgetsLine(line, 100, file);
            for (quote = 0; line[quote] && line[quote] != '"'; ++quote) {
            }
            if (line[quote] == '"') {
                hasString = true;
                break;
            }
            if (feof(file)) {
                break;
            }
        }
        if (!hasString) {
            continue;
        }

        int32 length = 0;
        for (const char* p = &line[quote + 1]; *p && *p != '"'; ++p, ++length) {
            if (*p == '\\' && p[1] && p[2] && p[3]) {
                text[length] = static_cast<char>(8 * (p[2] + 16) + (p[1] << 6) + p[3] - 48);
                p += 3;
            } else {
                text[length] = *p;
            }
        }
        text[length] = '\0';

        delete[] gLocalizationText[i];
        gLocalizationText[i] = new char[strlen(text) + 1];
        strcpy(gLocalizationText[i], text);
    }
    fclose(file);
}

namespace {
const struct LocalizationInit {
    LocalizationInit() { LoadLocalizationText(); }
} sLocalizationInit;
} // namespace

// 0x5D2DC0. Вне диапазона [0, 1000) - nullptr; строки, которой нет в mess.txt, - пустая строка
const char* GetLocaleString(int id) {
    if (id >= 1000) {
        return nullptr;
    }
    if (id < 0) {
        return nullptr;
    }
    return gLocalizationText[id] ? gLocalizationText[id] : "";
}

char gGameVersion[0x40] = {}; // 0x7200A0

// 0x5D2E30. Строка длиннее 63 символов обрезается
void SetGameVersion(const char* version) {
    CopyString(gGameVersion, version);
}
