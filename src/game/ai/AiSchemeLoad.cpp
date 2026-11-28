#include "game/ai/AiSchemeLoad.h"

#include "game/ai/Player.h"               // PrintAimsLog
#include "game/config/SchemeConfigLoad.h" // SchemeConfig_OpenFile / _ReadDatum
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals

// Ёмкость сохраняется: таблица перезаполняется на каждой загрузке уровня.
static void ReleaseAndClear(std::vector<SchemeValue>& table) {
    table.clear();
}

static void PushValue(std::vector<SchemeValue>& table, const SchemeValue& value) {
    table.push_back(value);
}

// Секции ms.sch и vd.sch: файл - плоский список, каждый элемент кладётся в
// таблицу как есть.
static void LoadValueTable(std::vector<SchemeValue>& table, const char* fileName, int line) {
    ReleaseAndClear(table);

    SchemeValue port  = SchemeConfig_OpenFile(fileName, line);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue cur = datum;
    while ((uint8)cur.mTag == kSchemeTagPair) {
        {
            SchemeValue item = SchemePair_Car(cur);
            PushValue(table, item);
        }

        cur = SchemePair_Cdr(cur);
    }
}

// Одна запись names.sch. Начиная с лица каждый шаг проверяет, что хвост ещё не
// nil, поэтому у короткой записи остаток полей остаётся от конструктора.
static void ParseVrIdentityEntry(SchemePairPtr& tail) {
    VrIdentityEntry value;

    // name
    {
        SchemeValue nameVal = SchemePair_CarChecked(tail);
        // Тег не проверяется: не-строка в поле имени читается как строка.
        SchemeString* str = static_cast<SchemeString*>(nameVal.mObj);
        value.mName       = str->mText;
    }
    tail = SchemePair_CdrChecked(tail);

    // sex
    bool isMale;
    {
        SchemeValue sexVal = SchemePair_CarChecked(tail);
        isMale             = SchemeSymbol_NameEquals(&sexVal, "male");
    }
    if (isMale) {
        value.mSex = VrIdentityEntry::kSexMale;
    } else {
        SchemeValue sexVal = SchemePair_CarChecked(tail);
        bool isFemale      = SchemeSymbol_NameEquals(&sexVal, "female");
        if (isFemale) {
            value.mSex = VrIdentityEntry::kSexFemale;
        } else {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 2802, "Unknown sex", "", "");
        }
    }
    tail = SchemePair_CdrChecked(tail);

    // role
    bool isTrucker;
    {
        SchemeValue roleVal = SchemePair_CarChecked(tail);
        isTrucker           = SchemeSymbol_NameEquals(&roleVal, "trucker");
    }
    if (isTrucker) {
        value.mRole = VrIdentityEntry::kIdentityTrucker;
    } else {
        SchemeValue roleVal = SchemePair_CarChecked(tail);
        bool isPolice       = SchemeSymbol_NameEquals(&roleVal, "police");
        if (isPolice) {
            value.mRole = VrIdentityEntry::kIdentityPolice;
        } else {
            SchemeValue mafiaVal = SchemePair_CarChecked(tail);
            bool isMafia         = SchemeSymbol_NameEquals(&mafiaVal, "mafia");
            if (isMafia) {
                value.mRole = VrIdentityEntry::kIdentityMafia;
            } else {
                PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 2815, "Unknown role", "", "");
            }
        }
    }
    tail = SchemePair_CdrChecked(tail);

    // image index
    SchemeNumberPtr imageNum;
    {
        SchemeValue numVal = SchemePair_CarChecked(tail);
        imageNum           = SchemeNumberPtr(numVal);
    }
    if (imageNum.mTag || imageNum.mObj) {
        value.mImageIndex = (int32) static_cast<SchemeNumber*>(imageNum.Deref())->ToInt64();
    }
    tail = SchemePair_CdrChecked(tail);

    if (tail.mTag || tail.mObj) {
        // flags
        SchemeNumberPtr flagsNum;
        {
            SchemeValue numVal = SchemePair_CarChecked(tail);
            flagsNum           = SchemeNumberPtr(numVal);
        }
        if (flagsNum.mTag || flagsNum.mObj) {
            value.mFlags = (int32) static_cast<SchemeNumber*>(flagsNum.Deref())->ToInt64();
        }

        if (tail.mTag || tail.mObj) {
            tail = SchemePair_CdrChecked(tail);
            if (tail.mTag || tail.mObj) {
                // пара порогов поведения
                SchemePairPtr chances;
                {
                    SchemeValue pairVal = SchemePair_CarChecked(tail);
                    chances             = SchemePairPtr(pairVal);
                }

                SchemeNumberPtr firstNum;
                {
                    SchemeValue numVal = SchemePair_CarChecked(chances);
                    firstNum           = SchemeNumberPtr(numVal);
                }
                value.mOrderSeekChance =
                    static_cast<SchemeNumber*>(firstNum.Deref())->ToDouble();

                SchemeNumberPtr secondNum;
                {
                    SchemeValue rest   = SchemePair_CdrChecked(chances);
                    SchemeValue numVal = SchemePair_Car(rest);
                    secondNum          = SchemeNumberPtr(numVal);
                }
                value.mMafiaPeaceChance =
                    static_cast<SchemeNumber*>(secondNum.Deref())->ToDouble();
            }
        }
    }

    gVrIdentityRegistry.push_back(value);
}

// Секция names.sch: элементы списка, не являющиеся парами, пропускаются.
static void LoadVrIdentities() {
    gVrIdentityRegistry.clear();

    SchemeValue port  = SchemeConfig_OpenFile("names.sch", 2780);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue list;
    list = datum;

    while ((uint8)list.mTag == kSchemeTagPair) {
        bool isPair;
        {
            SchemeValue head = SchemePair_Car(list);
            isPair           = ((uint8)head.mTag == kSchemeTagPair);
        }
        if (isPair) {
            SchemePairPtr entry;
            {
                SchemeValue head = SchemePair_Car(list);
                entry            = SchemePairPtr(head);
            }
            ParseVrIdentityEntry(entry);
        }

        list = SchemePair_Cdr(list);
    }
}

// 0x40D2E0
void LoadAiSchemeFiles() {
    LoadValueTable(gAiMessages, "ms.sch", 2750);
    LoadValueTable(gAiVehicles, "vd.sch", 2765);
    LoadVrIdentities();
}
