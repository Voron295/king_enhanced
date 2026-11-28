#include "game/config/GameCnfLoad.h"

#include "core/StringHelpers.h"
#include "game/ai/Player.h"           // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/SchemeConfigLoad.h"
#include "game/road/RoadGlobals.h"    // gWayDirPrefix
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h" // ToInt64 / ToDouble
#include "game/scheme/SchemePair.h"   // SchemePair_Car/Cdr + Checked, Scheme_Nth
#include "game/scheme/SchemeString.h" // GetText у `(live ... "<техника>" ...)`
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals

#include <cstring>
#include <string>

// Ключ секции или записи playertypes: car - символ, сравниваемый по имени.
static bool KeyIs(SchemeValue& list, const char* keyword) {
    SchemeValue key = SchemePair_CarChecked(list);
    return SchemeSymbol_NameEquals(&key, keyword);
}

// Единственный аргумент секции как целое: car(cdr(section)), обязательно Number.
static int32 SectionInt(SchemeValue& section) {
    SchemeValue tail = SchemePair_CdrChecked(section);
    SchemeValue head = SchemePair_Car(tail);
    SchemeNumberPtr num(head);

    return static_cast<int32>(static_cast<SchemeNumber*>(num.Deref())->ToInt64());
}

// Секция (dumb N) не читается: слот dumb численности заполняется из этого глобала,
// который никто не пишет, поэтому число из конфига игнорируется.
static int32 gDumbPlayerCount = 0; // 0x68D130

// Первое число записи playertypes: car(cdr(entry)), обязательно Number. Возвращает владеющий handle.
static SchemeNumberPtr ReadEntryNumber(SchemeValue& entry) {
    SchemeValue tail = SchemePair_CdrChecked(entry);
    SchemeValue head = SchemePair_Car(tail);
    return SchemeNumberPtr(head);
}

// 0x4076C0 - разбор одной записи секции playertypes, например (live 1 "ZilR" 1) или (aitruck 50).
// Проверки ключей независимы (не else-if); ключа dumb здесь нет.
static void ParseAiPopulationEntry(SchemeValue entry) {
    // (live <кол-во> "<техника>" <id>)
    if (KeyIs(entry, "live")) {
        SchemeNumberPtr count(Scheme_Nth(1, entry));
        gAiTypeCounts[kRoleHuman] =
            static_cast<int32>(static_cast<SchemeNumber*>(count.Deref())->ToInt64());

        SchemeStringPtr name(Scheme_Nth(2, entry));
        // Пустой handle - элемента нет, копирование имени пропускается; id читается в любом случае.
        if (name.mTag != 0 || name.mObj != 0) {
            CopyString(gLivePlayerVehicleName, static_cast<SchemeString*>(name.Deref())->GetText());
        }

        SchemeNumberPtr id(Scheme_Nth(3, entry));
        if (id.mTag != 0 || id.mObj != 0) {
            gLivePlayerVehicleId = static_cast<int32>(
                static_cast<SchemeNumber*>(id.Deref())->ToInt64());
        }
    }

    // (aitruck N) / (police N) / (mafia N): кроме счётчика, третий элемент записи - дескриптор роли.
    // В стоковых game.cnf его нет, дескриптор остаётся пустым и createNewPlayer не срабатывает.
    static const struct {
        const char* mKeyword;
        int32 mRole;
    } kCountedRoles[] = {
        {"aitruck", kRoleTrucker},
        {"police", kRolePolice},
        {"mafia", kRoleMafia},
    };
    for (int32 i = 0; i < 3; ++i) {
        if (!KeyIs(entry, kCountedRoles[i].mKeyword)) {
            continue;
        }
        SchemeNumberPtr num = ReadEntryNumber(entry);
        gAiTypeCounts[kCountedRoles[i].mRole] =
            static_cast<int32>(static_cast<SchemeNumber*>(num.Deref())->ToInt64());

        SchemeValue descr                          = Scheme_Nth(2, entry);
        gAiTypeDescriptors[kCountedRoles[i].mRole] = descr;
    }

    // (ghost N) / (dealer N): значение вещественное, округляется как (int)(v + 0.001) с усечением к нулю.
    static const struct {
        const char* mKeyword;
        int32 mRole;
    } kRoundedRoles[] = {
        {"ghost", kRoleGhost},
        {"dealer", kRoleDealer},
    };
    for (int32 i = 0; i < 2; ++i) {
        if (!KeyIs(entry, kRoundedRoles[i].mKeyword)) {
            continue;
        }
        SchemeNumberPtr num                   = ReadEntryNumber(entry);
        gAiTypeCounts[kRoundedRoles[i].mRole] = static_cast<int32>(
            static_cast<SchemeNumber*>(num.Deref())->ToDouble() + 0.001);
    }
}

// 0x4081D0 - разбор одной секции game.cnf; неизвестный ключ игнорируется.
static void ParseScenarioConfigSection(SchemeValue section) {
    if (KeyIs(section, "playertypes")) {
        // Вложенный список записей; не-пары пропускаются.
        SchemeValue cur;
        cur = SchemePair_CdrChecked(section);
        while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
            bool isPair;
            {
                SchemeValue head = SchemePair_Car(cur);
                isPair           = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
            }
            if (isPair) {
                SchemeValue head = SchemePair_Car(cur);
                SchemePairPtr entry(head);
                ParseAiPopulationEntry(entry);
            }
            Scheme_AdvanceCdr(cur);
        }

    } else if (KeyIs(section, "startposition")) {
        SchemeNumberPtr x, y, z;
        {
            SchemeValue t1   = SchemePair_CdrChecked(section);
            SchemeValue head = SchemePair_Car(t1);
            x                = SchemeNumberPtr(head);
        }
        gLevelStartPos.x = static_cast<SchemeNumber*>(x.Deref())->ToDouble();
        {
            SchemeValue t1   = SchemePair_CdrChecked(section);
            SchemeValue t2   = SchemePair_Cdr(t1);
            SchemeValue head = SchemePair_Car(t2);
            y                = SchemeNumberPtr(head);
        }
        gLevelStartPos.y = static_cast<SchemeNumber*>(y.Deref())->ToDouble();
        {
            SchemeValue t1   = SchemePair_CdrChecked(section);
            SchemeValue t2   = SchemePair_Cdr(t1);
            SchemeValue t3   = SchemePair_Cdr(t2);
            SchemeValue head = SchemePair_Car(t3);
            z                = SchemeNumberPtr(head);
        }
        gLevelStartPos.z = static_cast<SchemeNumber*>(z.Deref())->ToDouble();

        // Стартовое значение опорной точки активности AI - стартовая позиция игрока.
        gAiActivityCenter = gLevelStartPos;

    } else if (KeyIs(section, "forsale")) {
        gCarsForSaleCount = SectionInt(section);
    } else if (KeyIs(section, "forsale_used")) {
        gCarsForSaleCountUsed = SectionInt(section);
    } else if (KeyIs(section, "forsale_stolen")) {
        gCarsForSaleCountStolen = SectionInt(section);
    } else if (KeyIs(section, "forhire")) {
        gCarsForHireCount = SectionInt(section);
    } else if (KeyIs(section, "fuel")) {
        gSpawnCountFuel = SectionInt(section);
    } else if (KeyIs(section, "containers")) {
        gSpawnCountContainers = SectionInt(section);
    } else if (KeyIs(section, "semitrailers")) {
        gSpawnCountSemitrailers = SectionInt(section);
    } else if (KeyIs(section, "missions")) {
        gSpawnCountMissions = SectionInt(section);
    } else if (KeyIs(section, "parkings")) {
        gSpawnCountParkings = SectionInt(section);
    } else if (KeyIs(section, "scenario")) {
        SchemeSymbolPtr mode;
        {
            SchemeValue tail = SchemePair_CdrChecked(section);
            SchemeValue head = SchemePair_Car(tail);
            mode             = SchemeSymbolPtr(head);
        }
        // Сброс в карьеру стоит до обеих проверок; races и trial проверяются независимо.
        gGameMode = kGameModeCareer;
        if (SchemeSymbol_NameEquals(&mode, "races")) {
            gGameMode = kGameModeRaces;
        }
        if (SchemeSymbol_NameEquals(&mode, "trial")) {
            gGameMode = kGameModeTrial;
        }
    }
}

// 0x409250 - обойти список секций; не-пары пропускаются.
static void WalkGameCnfSections(SchemeValue sections) {
    SchemeValue cur = sections;

    while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
        bool isPair;
        {
            SchemeValue head = SchemePair_Car(cur);
            isPair           = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
        }
        if (isPair) {
            SchemeValue head = SchemePair_Car(cur);
            SchemePairPtr section(head);
            ParseScenarioConfigSection(section);
        }
        Scheme_AdvanceCdr(cur);
    }
}

// 0x409460
void LoadGameCnf() {
    // gWayDirPrefix - каталог уровня с разделителем на конце.
    const std::string path =
        std::string(gWayDirPrefix.data(), gWayDirPrefix.size()) + "game.cnf";

    SchemeValue port;
    if (!SchemeConfig_OpenFileOptional(port, path.c_str())) {
        // Severity 100 - фатально. В сообщении голое "game.cnf", хотя открывается полный путь,
        // поэтому общий SchemeConfig_OpenFile здесь не подходит.
        PrintAimsLog(23, 100, kAiMainFile, kAiMainId, 2023, "Cannot open", "game.cnf", "");
    }

    SchemeValue datum = SchemeConfig_ReadDatum(port);

    // Весь файл - один список секций.
    SchemePairPtr sections(datum);
    WalkGameCnfSections(sections);

    gAiTypeCounts[kRoleTraffic] = gDumbPlayerCount;
}
