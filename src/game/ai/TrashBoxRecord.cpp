#include "game/ai/TrashBoxRecord.h"

#include "game/ai/Player.h"          // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/SchemeConfigLoad.h"
#include "game/scheme/SchemeError.h" // Scheme_AssertType
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"         // SchemeSymbol_NameEquals
#include "game/vehicle/tech/TechData.h"       // TechDataAdd::mNodeName
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataAdd, gTechDataAddCount

#include <string.h>

// 0x42F250 - одна запись; возвращает новую запись, уже добавленную в реестр.
static TrashBoxRecord* ParseTrashBoxRecord(SchemePairPtr entry) {
    TrashBoxRecord* rec = new TrashBoxRecord();

    // Первый элемент - ключевое слово `vehicle`.
    entry = SchemePair_CdrChecked(entry);

    // <scheme-имя> - присваивание с требованием Identifier. Старое значение
    // всегда пустое: запись только что создана.
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        SchemeValue& dst = rec->mSchemeName;
        if (dst.mObj) {
            SchemeItem* old = dst.mObj;
            if (old->DecRef() == 0 && !dst.Equals(head)) {
                delete old;
            }
        }
        if (!head.mObj) {
            dst.mObj = 0;
            dst.mTag = 0;
            dst.mAux = 0;
        } else if (head.mObj->TypeTag() == kSchemeTagSymbol) {
            dst.mObj = head.mObj;
            dst.mTag = head.mTag;
            dst.mObj->AddRef();
            dst.mAux = 0;
        } else {
            Scheme_AssertType(2, 1, head.mObj->ToString(), "Identifier");
        }
    }

    entry = SchemePair_CdrChecked(entry);

    // <имя узла>. Тег не проверяется: не-строка читается как строка.
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        rec->mTechName   = static_cast<SchemeString*>(head.mObj)->mText;
    }

    entry = SchemePair_CdrChecked(entry);

    // <вариант окраски>. Тег не проверяется: не-число читается как число.
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        rec->mColorId    = (int32) static_cast<SchemeNumber*>(head.mObj)->ToInt64();
    }

    entry = SchemePair_CdrChecked(entry);

    // <род> - цепочка сравнений символов; неизвестный род фатален.
    {
        static const struct {
            const char* mName;
            int32 mKind;
        } kKinds[] = {
            {"parked", TrashBoxRecord::kParked},
            {"fuel", TrashBoxRecord::kFuel},
            {"container", TrashBoxRecord::kContainer},
            {"roadwork", TrashBoxRecord::kRoadwork},
        };
        bool matched = false;
        for (size_t i = 0; i < ARRAY_SIZE(kKinds) && !matched; ++i) {
            SchemeValue head = SchemePair_CarChecked(entry);
            matched          = SchemeSymbol_NameEquals(&head, kKinds[i].mName);
            if (matched) {
                rec->mKind = kKinds[i].mKind;
            }
        }
        if (!matched) {
            SchemeValue head = SchemePair_CarChecked(entry);
            PrintAimsLog(4, 100, kAiMainFile, kAiMainId, 12279, "Unsupported type", static_cast<SchemeSymbol*>(head.mObj)->GetName(), "");
        }
    }

    gTrashBoxes.push_back(rec);

    return rec;
}

// 0x42F720
void LoadTrashBoxesFromScheme() {
    // Реестр - единственный владелец записей: презенты держат только индекс.
    for (TrashBoxRecord* rec : gTrashBoxes) {
        delete rec;
    }
    gTrashBoxes.clear();

    SchemeValue port;
    // Файл необязателен: без него нет и диагностики.
    if (SchemeConfig_OpenFileOptional(port, "etrashboxes.sch")) {
        SchemeValue datum = SchemeConfig_ReadDatum(port);

        SchemeValue cur = datum;
        while ((uint8)cur.mTag == kSchemeTagPair) {
            SchemeValue item = SchemePair_Car(cur);
            if ((uint8)item.mTag != kSchemeTagPair) {
                PrintAimsLog(45, 1, kAiMainFile, kAiMainId, 12307, "Incorrect resource format", "", "");
            }

            TrashBoxRecord* rec;
            {
                SchemePairPtr arg(item);
                rec = ParseTrashBoxRecord(arg);
            }

            // Имя узла записи: car(cdr(cdr(item))).
            SchemeStringPtr techName;
            {
                SchemeValue a = SchemePair_Cdr(item);
                SchemeValue b = SchemePair_Cdr(a);
                SchemeValue c = SchemePair_Car(b);
                techName      = SchemeStringPtr(c);
            }

            int32 techIdx = 0;
            if (gTechDataAddCount > 0) {
                while (strcmp(static_cast<SchemeString*>(techName.Deref())->GetText(),
                           gTechDataAdd[techIdx].mNodeName) != 0) {
                    ++techIdx;
                    if (techIdx >= gTechDataAddCount) {
                        break;
                    }
                }
                if (techIdx < gTechDataAddCount) {
                    // Индекс вписывается и в s-выражение вместо <варианта
                    // окраски>; mColorId к этому моменту уже прочитан.
                    SchemePairPtr slot;
                    {
                        SchemeValue a = SchemePair_Cdr(item);
                        SchemeValue b = SchemePair_Cdr(a);
                        SchemeValue c = SchemePair_Cdr(b);
                        slot          = SchemePairPtr(c);
                    }
                    int isLiteral                                = 0;
                    SchemeValue num                              = Scheme_makeNumberFromInt(0, &isLiteral, &techIdx);
                    static_cast<SchemePair*>(slot.Deref())->mCar = num;
                    rec->mTechIndex                              = techIdx;
                }
            }
            if (techIdx == gTechDataAddCount) {
                // severity 100 - фатально (объект из конфига отсутствует в .tch).
                PrintAimsLog(43, 100, kAiMainFile, kAiMainId, 12325, "No such trashbox in tech file:", static_cast<SchemeString*>(techName.Deref())->GetText(), "");
            }

            cur = SchemePair_Cdr(cur);
        }
    }
}
