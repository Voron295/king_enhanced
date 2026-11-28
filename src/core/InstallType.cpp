#include "core/InstallType.h"

#include "core/GameClock.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <cstdlib>
#include <cstring>
#include <ctime>

// 0x4E13A0 - тип установки. Проверка CD и пересадка путей [INSTALL] на букву привода не выполняются:
// игра ставится целиком, а без диска в приводе эти шаги не делают ни одной записи
void GetInstallType() {
}

// 0x6974F8 / 0x697504 - IP_BEGIN / IP_END трёх функций из .map отладочной
// сборки (их читает трассировщик стека 0x4E3D9F); 0x6735D4 - база кода из .map,
// до загрузки 0x401000
static uint32 gTraceIpBegin[3] = {};
static uint32 gTraceIpEnd[3]   = {};
static uint32 gMapCodeBase     = 0x401000; // 0x6735D4

// 0x4E366F - отладочный загрузчик символов: если рядом лежит htruck(2).exe и свежий .map,
// вытащить из .map базу кода и границы трёх функций. В поставке htruck*.exe нет - выход на первой же проверке
void IsHardTruckExe() {
    // 0x6735D8 - имена функций в .map
    static const char* const kSymbols[3] = {"?OnWndMsg", "?OnTimer", "?frame@vrSysAppl"};

    for (int32 i = 0; i < 3; ++i) {
        if (gTraceIpBegin[i]) {
            return;
        }
    }

    int32 isFirstExe    = 1;
    int64 exeModifyTime = 0;
    if (!FilePath::GetFileInfo("htruck.exe", nullptr, &exeModifyTime)) {
        isFirstExe = 0;
        if (!FilePath::GetFileInfo("htruck2.exe", nullptr, &exeModifyTime)) {
            return;
        }
    }

    FILE* file = nullptr;
    tm mapTime {};
    tm exeTime {};
    int64 mapModifyTime = 0;
    if (FilePath::GetFileInfo(isFirstExe ? "htruck.map" : "htruck2.map", nullptr, &mapModifyTime)) {
        const time_t mapSeconds = static_cast<time_t>(mapModifyTime);
        const time_t exeSeconds = static_cast<time_t>(exeModifyTime);
        if (const tm* t = gmtime(&mapSeconds)) {
            mapTime = *t;
        }
        if (const tm* t = gmtime(&exeSeconds)) {
            exeTime = *t;
        }
        // Для htruck2 тоже открывается htruck.map
        file = FilePath::OpenFile("htruck.map", "rt");
    }

    const bool fresh = file && mapTime.tm_year == exeTime.tm_year && mapTime.tm_mon == exeTime.tm_mon && mapTime.tm_mday == exeTime.tm_mday && (mapTime.tm_hour == exeTime.tm_hour || abs(mapTime.tm_hour - exeTime.tm_hour) <= 1 || abs(mapTime.tm_min - exeTime.tm_min) <= 2) && abs(mapTime.tm_min - exeTime.tm_min) <= 2;
    if (!fresh) {
        // Открытый .map здесь не закрывается, обнуляются только два первых IP_BEGIN
        if (gTheGameInstance) {
            gTraceIpBegin[0] = 0;
            gTraceIpBegin[1] = 0;
        }
        return;
    }

    const char* const baseLine = " 0001:00000000       ";
    int32 symbolLength[3];
    int32 found[3];
    for (int32 j = 0; j < 3; ++j) {
        symbolLength[j] = static_cast<int32>(strlen(kSymbols[j]));
        found[j]        = 0;
    }
    const size_t baseLength = strlen(baseLine);
    int32 baseFound         = 0;
    int32 minFound          = 0;
    int32 pending           = -1; // найдено начало, ждём строку с концом

    // Колонка имени символа в строке .map - с 21-го байта
    char line[200];
    while (fgets(line, 200, file) && (minFound < 2 || !baseFound)) {
        int32 matched = 0;
        if (!baseFound && strncmp(baseLine, line, baseLength) == 0) {
            baseFound = 1;
            size_t k  = baseLength + 1;
            while (line[k] && line[k] != ' ') {
                ++k;
            }
            gMapCodeBase = strtoul(&line[k], nullptr, 16);
        }
        if (minFound >= 2) {
            continue;
        }
        int32 alive[3] = {1, 1, 1};
        for (int32 n = 0; line[n] && n < 30; ++n) {
            int32 hit = -1;
            for (int32 s = 0; s < 3; ++s) {
                if (line[21 + n] == kSymbols[s][matched] && alive[s] && !found[s]) {
                    hit = s;
                } else {
                    alive[s] = 0;
                }
            }
            if (hit == -1 && pending == -1) {
                break;
            }
            if (hit != -1) {
                ++matched;
            }
            const bool symbolDone = hit != -1 && matched == symbolLength[hit];
            const bool endLine    = pending != -1 && found[pending] == 1;
            if (!symbolDone && !endLine) {
                continue;
            }
            int32 c = 1;
            while (line[c] && line[c - 1] != ':') {
                ++c;
            }
            if (pending == -1 && hit != -1 && found[hit] == 0) {
                gTraceIpBegin[hit] = strtoul(&line[c], nullptr, 16);
                pending            = hit;
                ++found[pending];
            } else {
                gTraceIpEnd[pending] = strtoul(&line[c], nullptr, 16);
                ++found[pending];
                pending = -1;
            }
            minFound = 2;
            for (int32 s = 0; s < 3; ++s) {
                if (found[s] < minFound) {
                    minFound = found[s];
                }
            }
            break;
        }
    }

    for (int32 i = 0; i < 3; ++i) {
        gTraceIpBegin[i] += gMapCodeBase;
        gTraceIpEnd[i] += gMapCodeBase;
    }
    fclose(file);
}
