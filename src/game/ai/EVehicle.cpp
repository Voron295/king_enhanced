#include "game/ai/EVehicle.h"

#include "core/GameHeap.h"           // gPoolFreeListsText
#include "game/ai/AiSchemeLoad.h"    // gAiVehicles (vd.sch)
#include "game/ai/Player.h"          // PrintAimsLog
#include "game/config/SchemeConfigLoad.h"
#include "game/scheme/SchemeError.h" // Scheme_AssertType
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"         // SchemeSymbol_NameEquals
#include "game/vehicle/VehicleGlobals.h"      // gTechData
#include "game/vehicle/tech/TechData.h"       // TechData::mCarNode
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataCount

#include <string.h>

// 0x66DDE8 - предупреждение о старом формате записи, байты cp1251
// ("Возьми новый evehicles.sch !!!!!")
static const char* const kOldFormatMsg = "\xC2\xEE\xE7\xFC\xEC\xE8 \xED\xEE\xE2\xFB\xE9 evehicles.sch !!!!!";

// Запись таблицы vd.sch - пара, чей car совпадает с ключом либо является
// символом с именем ключа.
static bool IsAiVehicleEntry(SchemeValue& entry, SchemeValue& key) {
    if (static_cast<uint8>(entry.mTag) != kSchemeTagPair) {
        return false;
    }
    SchemeValue car = SchemePair_Car(entry);
    if (car.Equals(key)) {
        return true;
    }
    return SchemeSymbol_NameEquals(&car, static_cast<SchemeSymbol*>(key.Deref())->GetName());
}

// 0x40E790 - строка описания техники из gAiVehicles (vd.sch) по scheme-имени.
// Промах - сообщение severity 1, оно завершает игру. Указатель живёт, пока
// строку держит таблица.
static std::vector<char>* FindAiVehicleDescription(SchemeValue id) {
    auto it = gAiVehicles.begin();
    for (; it != gAiVehicles.end(); ++it) {
        if (IsAiVehicleEntry(*it, id)) {
            break;
        }
    }
    if (it == gAiVehicles.end()) {
        PrintAimsLog(35, 1, kAiMainFile, kAiMainId, 2914, "Cannot find vehicle with id", static_cast<SchemeSymbol*>(id.Deref())->GetName(), gPoolFreeListsText);
    }
    SchemeStringPtr text(SchemePair_Cdr(*it));
    return &static_cast<SchemeString*>(text.Deref())->mText;
}

// 0x42DE50 - поле <роли>: один символ либо список символов (разбирается
// рекурсивно). Число, строка или nil дают пустой список без диагностики.
static void ParseEVehicleRoles(std::vector<int32>& out, SchemeValue value) {
    if ((uint8)value.mTag == kSchemeTagSymbol) {
        static const struct {
            const char* mName;
            int32 mCode;
        } kRoles[] = {
            {"dumb", EVehicle::kRoleDumb},
            {"ghost", EVehicle::kRoleGhost},
            {"dealer", EVehicle::kRoleDealer},
            {"trucker", EVehicle::kRoleTrucker},
            {"police", EVehicle::kRolePolice},
            {"mafia", EVehicle::kRoleMafia},
            {"none", EVehicle::kRoleNone},
        };
        bool matched = false;
        for (size_t i = 0; i < ARRAY_SIZE(kRoles) && !matched; ++i) {
            if (SchemeSymbol_NameEquals(&value, kRoles[i].mName)) {
                out.push_back(kRoles[i].mCode);
                matched = true;
            }
        }
        if (!matched) {
            // severity 100 - фатально: игра завершается на первом же неизвестном
            // роде.
            PrintAimsLog(4, 100, kAiMainFile, kAiMainId, 12083, "Unsupported type", static_cast<SchemeSymbol*>(value.mObj)->GetName(), "");
        }
    } else if ((uint8)value.mTag == kSchemeTagPair) {
        do {
            SchemeValue head = SchemePair_Car(value);

            std::vector<int32> sub;
            ParseEVehicleRoles(sub, head);
            out.insert(out.end(), sub.begin(), sub.end());

            value = SchemePair_Cdr(value);
        } while ((uint8)value.mTag == kSchemeTagPair);
    }
}

// 0x42E250 - одна запись техники; возвращает новую запись, уже добавленную в
// реестр. Каждый шаг требует пару: nil посреди записи - фатальная ошибка конфига.
static EVehicle* ParseEVehicleRecord(SchemePairPtr entry) {
    EVehicle* rec = new EVehicle();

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

    // <имя узла техники>. Тег не проверяется: не-строка читается как строка.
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
            {"car", EVehicle::kCar},
            {"lorry", EVehicle::kLorry},
            {"tractor", EVehicle::kTractor},
            {"semitrailer", EVehicle::kSemitrailer},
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
            PrintAimsLog(4, 100, kAiMainFile, kAiMainId, 12164, "Unsupported type", static_cast<SchemeSymbol*>(head.mObj)->GetName(), "");
        }
    }

    entry = SchemePair_CdrChecked(entry);

    // <роли>
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        std::vector<int32> roles;
        ParseEVehicleRoles(roles, head);
        rec->mRoles = roles;
    }

    entry = SchemePair_CdrChecked(entry);

    // <цена>
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        rec->mPrice      = static_cast<SchemeNumber*>(head.mObj)->ToDouble();
    }

    entry = SchemePair_CdrChecked(entry);

    // <мощность>. Не-число - старый формат файла, фатальная диагностика.
    {
        SchemeValue head = SchemePair_CarChecked(entry);
        bool notNumber   = ((uint8)head.mTag != kSchemeTagNumber);
        if (notNumber) {
            PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 12177, kOldFormatMsg, "", "");
        }
    }
    {
        SchemeValue head  = SchemePair_CarChecked(entry);
        rec->mEnginePower = static_cast<SchemeNumber*>(head.mObj)->ToDouble();
    }

    entry = SchemePair_CdrChecked(entry);

    // <список совместимых полуприцепов> - как есть; пустой список () - nil.
    {
        SchemeValue head   = SchemePair_CarChecked(entry);
        rec->mTrailerNames = head;
    }

    entry = SchemePair_CdrChecked(entry);

    // Необязательный хвост <цистерна>. Три проверки подряд: список не кончился,
    // голова не nil, голова - число.
    if (entry.mTag || entry.mObj) {
        bool present;
        {
            SchemeValue head = SchemePair_CarChecked(entry);
            present          = (head.mTag != 0 || head.mObj != 0);
        }
        if (present) {
            bool isNumber;
            {
                SchemeValue head = SchemePair_CarChecked(entry);
                isNumber         = ((uint8)head.mTag == kSchemeTagNumber);
            }
            if (isNumber) {
                SchemeValue head = SchemePair_CarChecked(entry);
                rec->mIsTank     = (int32) static_cast<SchemeNumber*>(head.mObj)->ToInt64();
            }
        }
    }

    // Отображаемое имя из vd.sch по scheme-имени.
    {
        std::vector<char>* text = FindAiVehicleDescription(rec->mSchemeName);
        rec->mDisplayName       = *text;
    }

    rec->mIndex = (int32)gEVehicles.size();
    gEVehicles.push_back(rec);

    return rec;
}

// 0x40E630 - индекс записи реестра по scheme-имени; не нашёл - сообщение
// severity 1, оно завершает игру.
static int32 FindEVehicleIndexBySchemeName(SchemeValue name) {
    size_t index = 0;
    for (; index < gEVehicles.size(); ++index) {
        if (gEVehicles[index]->mSchemeName.KeyEquals(name)) {
            break;
        }
    }
    if (index == gEVehicles.size()) {
        PrintAimsLog(35, 1, kAiMainFile, kAiMainId, 2906, "Cannot find vehicle with id", static_cast<SchemeSymbol*>(name.Deref())->GetName(), gPoolFreeListsText);
    }
    return static_cast<int32>(index);
}

// 0x430490. mTrailerIds не очищается: записи создаются заново на каждой
// загрузке уровня, вектор всегда пуст.
void EVehicle_ResolveTrailerIds() {
    for (EVehicle* rec : gEVehicles) {
        SchemePairPtr cur;
        cur = rec->mTrailerNames;

        while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
            SchemeValue head = SchemePair_CarChecked(cur);

            // Не-символ - ассерт типа (severity 1), он завершает игру.
            SchemeSymbolPtr name(head);

            rec->mTrailerIds.push_back(FindEVehicleIndexBySchemeName(name));

            cur = SchemePair_CdrChecked(cur);
        }
    }
}

// 0x41BAA0
void EVehicle_AccumLoadAndVolume(int32 index, double* outLoad, double* outVolume) {
    if (static_cast<uint32>(index) >= gEVehicles.size()) {
        return;
    }
    const EVehicle* rec = gEVehicles[static_cast<size_t>(index)];
    const int32 techIdx = rec->mTechIndex;

    if (rec->mKind != EVehicle::kSemitrailer) {
        *outLoad = static_cast<double>(gTechData[techIdx].mCargoPickLoad) + *outLoad;
    }
    if (gEVehicles[static_cast<size_t>(index)]->mKind != EVehicle::kTractor) {
        *outVolume = static_cast<double>(gTechData[techIdx].mBodySquare) * gTechData[techIdx].mBodyHeight + *outVolume;
    }
}

// 0x41BB10
void EVehicle_GetLoadAndVolume(int32 index, double* outLoad, double* outVolume) {
    *outLoad   = 0.0;
    *outVolume = 0.0;
    EVehicle_AccumLoadAndVolume(index, outLoad, outVolume);
}

// NaN считается нулём.
static bool IsOrderedNonZero(double v) {
    return v < 0.0 || v > 0.0;
}

// NaN проходит в накопитель и портит среднее.
static bool RatioAccepted(double ratio) {
    return !(ratio >= 2000.0);
}

// 0x4306E0 - средняя удельная грузоподъёмность парка (т/м³). Проход 1: техника
// с грузом и кузовом (по факту только lorry). Проход 2: тягачи - грузоподъёмность
// делится на объём кузова первого совместимого полуприцепа.
void EVehicle_ComputeAverageLoadPerVolume() {
    gAverageLoadPerVolume = 0.0;
    int32 count           = 0;

    for (size_t i = 0; i < gEVehicles.size(); ++i) {
        double load   = 0.0;
        double volume = 0.0;
        EVehicle_GetLoadAndVolume(static_cast<int32>(i), &load, &volume);
        if (!IsOrderedNonZero(load) || !IsOrderedNonZero(volume)) {
            continue;
        }
        const int32 kind = gEVehicles[i]->mKind;
        if (kind == EVehicle::kTractor || kind == EVehicle::kCar) {
            continue;
        }
        const double ratio = load / volume;
        if (RatioAccepted(ratio)) {
            gAverageLoadPerVolume = gAverageLoadPerVolume + ratio;
            ++count;
        }
    }

    for (size_t i = 0; i < gEVehicles.size(); ++i) {
        EVehicle* rec = gEVehicles[i];
        if (rec->mKind != EVehicle::kTractor) {
            continue;
        }
        if (rec->mTrailerIds.empty()) {
            continue;
        }
        double load   = 0.0;
        double unused = 0.0;
        EVehicle_GetLoadAndVolume(static_cast<int32>(i), &load, &unused);

        // Объём полуприцепа не проверяется на ноль: при нулевой грузоподъёмности
        // тягача 0/0 даёт NaN, и он попадает в среднее.
        double unused2       = 0.0;
        double trailerVolume = 0.0;
        EVehicle_GetLoadAndVolume(*rec->mTrailerIds.begin(), &unused2, &trailerVolume);

        const double ratio = load / trailerVolume;
        if (RatioAccepted(ratio)) {
            gAverageLoadPerVolume = gAverageLoadPerVolume + ratio;
            ++count;
        }
    }

    if (count) {
        gAverageLoadPerVolume = gAverageLoadPerVolume / static_cast<double>(count);
    }
}

// 0x42EC50
void LoadEVehiclesFromScheme() {
    // Записи не удаляются: на каждой смене уровня старый реестр утекает.
    gEVehicles.clear();

    SchemeValue port  = SchemeConfig_OpenFile("evehicles.sch", 12217);
    SchemeValue datum = SchemeConfig_ReadDatum(port);

    SchemeValue cur = datum;
    while ((uint8)cur.mTag == kSchemeTagPair) {
        SchemeValue item = SchemePair_Car(cur);
        if ((uint8)item.mTag != kSchemeTagPair) {
            PrintAimsLog(45, 1, kAiMainFile, kAiMainId, 12229, "Incorrect resource format", "", "");
        }

        EVehicle* rec;
        {
            SchemePairPtr arg(item);
            rec = ParseEVehicleRecord(arg);
        }

        // Имя узла техники записи: car(cdr(cdr(item))).
        SchemeStringPtr techName;
        {
            SchemeValue a = SchemePair_Cdr(item);
            SchemeValue b = SchemePair_Cdr(a);
            SchemeValue c = SchemePair_Car(b);
            techName      = SchemeStringPtr(c);
        }

        int32 techIdx = 0;
        if (gTechDataCount > 0) {
            while (strcmp(static_cast<SchemeString*>(techName.Deref())->GetText(),
                       gTechData[techIdx].mCarNode) != 0) {
                ++techIdx;
                if (techIdx >= gTechDataCount) {
                    break;
                }
            }
            if (techIdx < gTechDataCount) {
                // Индекс вписывается и в s-выражение вместо <варианта окраски>;
                // mColorId к этому моменту уже прочитан.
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
        if (techIdx == gTechDataCount) {
            // severity 100 - фатально (техника из конфига отсутствует в .tch).
            PrintAimsLog(43, 100, kAiMainFile, kAiMainId, 12247, "No such vehicle in tech file:", static_cast<SchemeString*>(techName.Deref())->GetText(), "");
        }

        cur = SchemePair_Cdr(cur);
    }
}
