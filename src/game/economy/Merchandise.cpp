#include "game/economy/Merchandise.h"

#include "core/GameHeap.h"       // gPoolFreeListsText
#include "game/ai/AiPick.h"      // PickRandomIf / PickWeighted (жребии груза)
#include "game/ai/Player.h"      // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/SchemeConfigLoad.h"
#include "game/core/Ran3.h"      // gAiRan3 (жребий груза)
#include "game/economy/AiTown.h" // AI_Town::mMerchIds
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h" // SchemeSymbol_NameEquals

#include <cstdio>

// Число из головы списка. Ни тип, ни null не проверяются: nil уронит игру,
// не-число даст мусор.
static double HeadAsDouble(SchemeValue& cur) {
    SchemeValue head = SchemePair_Car(cur);
    return static_cast<SchemeNumber*>(head.mObj)->ToDouble();
}

// 0x40B5D0 - маска флагов груза, handle потребляется:
//   - число  -> маска берётся как есть (усечение int64 -> int);
//   - список -> перебор символов, каждый добавляет свой бит;
//   - иначе  -> 0.
// Неизвестный символ - предупреждение в aims-лог (severity 1: фатально).
static int32 ParseMerchandiseFlags(SchemeValue value) {
    if ((uint8)value.mTag == kSchemeTagNumber) {
        return (int32) static_cast<SchemeNumber*>(value.mObj)->ToInt64();
    }

    int32 mask = 0;
    if ((uint8)value.mTag == kSchemeTagPair) {
        do {
            // Каждая проверка берёт car заново, своим временным handle'ом.
            bool matched = false;
            static const struct {
                const char* mName;
                int32 mBit;
            } kFlags[] = {
                {"formafia", Merchandise::kForMafia},
                {"fuel", Merchandise::kFuel},
                {"illegal", Merchandise::kIllegal},
                {"cars", Merchandise::kCars},
                {"trucks", Merchandise::kTrucks},
            };
            for (size_t i = 0; i < ARRAY_SIZE(kFlags) && !matched; ++i) {
                SchemeValue head = SchemePair_Car(value);
                matched          = SchemeSymbol_NameEquals(&head, kFlags[i].mName);
                if (matched) {
                    mask |= kFlags[i].mBit;
                }
            }
            if (!matched) {
                // Имя печатается, только если элемент действительно символ
                // (тег 8 бит == 9); иначе в лог уходит пустая строка.
                SchemeValue head = SchemePair_Car(value);
                const char* name = "";
                SchemeValue named;
                bool isSymbol = ((uint8)head.mTag == kSchemeTagSymbol);
                if (isSymbol) {
                    named = SchemePair_Car(value);
                    name  = static_cast<SchemeSymbol*>(named.mObj)->GetName();
                }
                PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 2648, "Undefined merchandise flag (see merchandise.sch):", name, "");
            }
            Scheme_AdvanceCdr(value);
        } while ((uint8)value.mTag == kSchemeTagPair);
    }

    return mask;
}

// 0x40BA50 - разбор одной записи груза, handle `entry` потребляется.
//
// Форма записи (позиционная, без ключей):
//   (<ключ> <пропуск> <f10> <f18> (<пропуск> <f28> <f20> [<флаги> [<f50>]])
//    <f40> <f48> <имя>)
static void ParseMerchandiseRecord(Merchandise& out, SchemeValue& entry) {
    // Ключ груза.
    {
        SchemeValue key = SchemePair_Car(entry);
        out.mKey        = key;
    }

    Scheme_AdvanceCdr(entry); // <упаковка> (CRATE/TON/KILO/...) пропускается
    Scheme_AdvanceCdr(entry);
    out.mUnitWeight = HeadAsDouble(entry);
    Scheme_AdvanceCdr(entry);
    out.mUnitVolume = HeadAsDouble(entry);
    Scheme_AdvanceCdr(entry);

    // Подсписок.
    {
        SchemeValue sub = SchemePair_Car(entry);
        Scheme_AdvanceCdr(sub); // <цена> пропускается
        out.mValueScale = HeadAsDouble(sub);
        Scheme_AdvanceCdr(sub);
        out.mRewardDiscount = HeadAsDouble(sub);
        Scheme_AdvanceCdr(sub);
        if ((uint8)sub.mTag == kSchemeTagPair) {
            SchemeValue flags = SchemePair_Car(sub);
            out.mFlags        = ParseMerchandiseFlags(flags);
            Scheme_AdvanceCdr(sub);
            if ((uint8)sub.mTag == kSchemeTagPair) {
                out.mIllegalFineScale = HeadAsDouble(sub);
            }
        }
    }

    Scheme_AdvanceCdr(entry);
    out.mDurability = HeadAsDouble(entry);
    Scheme_AdvanceCdr(entry);
    {
        SchemeValue head = SchemePair_Car(entry);
        out.mIconIndex   = (int32) static_cast<SchemeNumber*>(head.mObj)->ToInt64();
    }
    Scheme_AdvanceCdr(entry);
    {
        SchemeValue head = SchemePair_Car(entry);
        // Строка берётся без проверки тега.
        SchemeString* str = static_cast<SchemeString*>(head.mObj);
        out.mName         = str->mText;
    }
}

// Ассерт индекса фатальный, раннего выхода после него нет.
void GetMerchandiseProperties(int32 merchId, MerchandiseProperties* out) {
    static const char* const kName = "getMerchandiseProperties(MerchandiseId id, MerchandiseProperties & mp)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    // Отрицательный индекс и индекс за концом
    if (merchId < 0 || static_cast<size_t>(merchId) >= gMerchandises.size()) {
        std::sprintf(gAimsIntIdScratch, "(%d)", merchId);
        PrintAimsLog(33, 100, kAiMainFile, kAiMainId, 16837, "Invalid id", "MerchandiseId", gAimsIntIdScratch);
    }

    const Merchandise& m = gMerchandises[static_cast<size_t>(merchId)];
    out->mFlags          = m.mFlags;
    out->mUnitWeight     = m.mUnitWeight;
    out->mUnitVolume     = m.mUnitVolume;
    out->mDurability     = m.mDurability;
    out->mIconIndex      = m.mIconIndex;
    out->mName           = m.mName.data();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

int32 FindMerchandiseIndexBySymbol(SchemeValue symbol) {
    for (size_t i = 0; i < gMerchandises.size(); ++i) {
        if (gMerchandises[i].mKey.KeyEquals(symbol)) {
            return static_cast<int32>(i);
        }
    }
    // Deref ассертит null/immediate
    AimsFatal(89, 100, kAiMainFile, kAiMainId, 1176, "Cannot find a merchandize class", static_cast<SchemeSymbol*>(symbol.Deref())->GetName(), gPoolFreeListsText);
}

void LoadMerchandiseTable() {
    gMerchandises.clear();

    SchemeValue port  = SchemeConfig_OpenFile("merchandise.sch", 2698);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue cur = datum;
    while ((uint8)cur.mTag == kSchemeTagPair) {
        {
            SchemeValue item = SchemePair_Car(cur);

            Merchandise record;
            ParseMerchandiseRecord(record, item);
            gMerchandises.push_back(record);
        }

        cur = SchemePair_Cdr(cur);
    }
}

// Жребий груза. Шаблона два: PickRandomIf тянет ran3 всегда, когда набор
// непуст; PickWeighted отсеивает вес 0.0 и при единственном кандидате ran3 не
// тянет. Разница наблюдаема - она сдвигает всю последовательность ran3.

// 0x456990 - равновероятный груз таблицы, у которого
// `flagsValue == (flagsMask & mFlags)` и не взведён бит kIllegal; набор пуст ->
// end. Сперва проверяется kIllegal, потом маска.
static std::vector<Merchandise>::iterator RandomMerchandiseIf(int32 flagsValue, int32 flagsMask) {
    return PickRandomIf(gMerchandises.begin(), gMerchandises.end(), [flagsValue, flagsMask](const Merchandise& m) {
                            if ((m.mFlags & Merchandise::kIllegal) != 0) {
                                return false;
                            }
                            return flagsValue == (m.mFlags & flagsMask); }, gAiRan3);
}

// 0x456CC0 - взвешенная рулетка над вектором индексов ассортимента города.
// Вес: 0.0 у нелегальных и у не прошедших маску, иначе 1.0, домноженная на
// 0.25 за каждый слот доски города, где этот груз уже заказан (два слота на
// точку) - повторы давятся, но не запрещаются. Вес - одним выражением.
static std::vector<int32>::iterator RandomTownMerchandiseIf(AI_Town* town, int32 flagsValue, int32 flagsMask) {
    return PickWeighted(
        town->mMerchIds.begin(), town->mMerchIds.end(), [town, flagsValue, flagsMask](int32 merchId) {
            const Merchandise& m = gMerchandises[merchId];
            if ((m.mFlags & Merchandise::kIllegal) != 0) {
                return 0.0;
            }
            if (flagsValue != (m.mFlags & flagsMask)) {
                return 0.0;
            }
            double w = 1.0;
            for (const TownNode& node : town->mNodes) {
                for (int32 s = 0; s < 2; ++s) {
                    const TownOrder* const order = node.mOrders[s];
                    if (order && order->mMerchId == merchId) {
                        w = w * 0.25;
                    }
                }
            }
            return w;
        },
        gAiRan3);
}

int32 PickMerchandiseByFlags(int32 flagsValue, int32 flagsMask) {
    const auto found = RandomMerchandiseIf(flagsValue, flagsMask);

    if (found == gMerchandises.end()) {
        // Буфер ровно 0x80 байт.
        char buf[0x80];
        std::sprintf(buf, "Can not find merchandise: %x %x", flagsValue, flagsMask);
        // severity 200 - не фатально, игра продолжается.
        PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 5689, buf, gPoolFreeListsText, gPoolFreeListsText);
        return -1;
    }
    return static_cast<int32>(found - gMerchandises.begin());
}

// 0x456B30 - равновероятный груз таблицы, у которого
// `flagsValue == (flagsMask & mFlags)`; бит kIllegal здесь не исключается.
static std::vector<Merchandise>::iterator RandomAnyMerchandiseIf(int32 flagsValue, int32 flagsMask) {
    return PickRandomIf(gMerchandises.begin(), gMerchandises.end(), [flagsValue, flagsMask](const Merchandise& m) { return flagsValue == (m.mFlags & flagsMask); }, gAiRan3);
}

int32 PickAnyMerchandiseByFlags(int32 flagsValue, int32 flagsMask) {
    const auto found = RandomAnyMerchandiseIf(flagsValue, flagsMask);

    if (found == gMerchandises.end()) {
        char buf[0x80];
        std::sprintf(buf, "Can not find merchandise: %x %x", flagsValue, flagsMask);
        PrintAimsLog(0, 200, kAiMainFile, kAiMainId, 5726, buf, gPoolFreeListsText, gPoolFreeListsText);
        return -1;
    }
    return static_cast<int32>(found - gMerchandises.begin());
}

// Возвращает сам индекс груза (элемент вектора), а не позицию в нём.
int32 PickTownMerchandise(AI_Town* town, int32 flagsValue, int32 flagsMask) {
    const auto found = RandomTownMerchandiseIf(town, flagsValue, flagsMask);

    if (found == town->mMerchIds.end()) {
        return -1;
    }
    return *found;
}
