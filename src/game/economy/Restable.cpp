#include "game/economy/Restable.h"

#include "core/GameHeap.h"  // gPoolFreeListsText
#include "game/ai/Player.h" // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/SchemeConfigLoad.h"
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"

// 0x40C7B0 - разбор одной системы прайса, handle `entry` потребляется:
//   (<ключ> (<имя-варианта> <цена>) (<имя-варианта> <цена>) ...)
// Имя и цена берутся из подсписка через Nth 0/1, поэтому лишние элементы
// подсписка молча игнорируются.
static void ParseRestableRecord(RestableSystem& out, SchemeValue& entry) {
    // Ключ системы = car(записи).
    {
        SchemeValue key = SchemePair_Car(entry);
        out.mKey        = key;
    }

    // Хвост = cdr(записи) - список вариантов (copy-ctor: старого значения нет).
    SchemeValue tail = SchemePair_Cdr(entry);

    while ((uint8)tail.mTag == kSchemeTagPair) {
        SchemeValue item = SchemePair_Car(tail);

        // Каждому Nth отдаётся своя копия handle'а.
        SchemeStringPtr nameStr;
        {
            SchemeValue elem = Scheme_Nth(0, item);
            nameStr          = SchemeStringPtr(elem);
        }
        SchemeNumberPtr priceNum;
        {
            SchemeValue elem = Scheme_Nth(1, item);
            priceNum         = SchemeNumberPtr(elem);
        }

        {
            double price       = static_cast<SchemeNumber*>(priceNum.Deref())->ToDouble();
            SchemeString* name = static_cast<SchemeString*>(nameStr.Deref());
            RestableVariant variant(name->mText, price);
            out.mVariants.push_back(variant);
        }

        Scheme_AdvanceCdr(tail);
    }
}

void LoadRestable() {
    gRestable.clear();

    SchemeValue port  = SchemeConfig_OpenFile("restable.sch", 2732);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue cur = datum;
    while ((uint8)cur.mTag == kSchemeTagPair) {
        {
            SchemeValue item = SchemePair_Car(cur);

            RestableSystem record;
            ParseRestableRecord(record, item);
            gRestable.push_back(record);
        }

        cur = SchemePair_Cdr(cur);
    }

    // Потребители таблицы индексируют все системы техники и читают вариант 0
    // без проверок. severity 100 завершает игру.
    bool complete = gRestable.size() >= kVehicleSystemCount;
    for (const RestableSystem& system : gRestable) {
        if (system.mVariants.empty()) {
            complete = false;
        }
    }
    if (!complete) {
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 0, "Restable: bad systems table", gPoolFreeListsText, gPoolFreeListsText);
    }
}
