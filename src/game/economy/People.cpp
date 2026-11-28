#include "game/economy/People.h"

#include "game/ai/AiWorldStart.h" // FindModuleIdByName
#include "game/ai/Player.h"       // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"

PeopleGroup::PeopleGroup() = default;

void LoadPeopleFromScheme(SchemeValue entry) {
    // [0] - ключевое слово `people`.
    Scheme_AdvanceCdr(entry);

    // [1] - модуль уровня, без проверки тега; id раздаётся всем группам записи.
    int32 moduleId;
    {
        SchemeValue head = SchemePair_Car(entry);
        moduleId         = FindModuleIdByName(
            static_cast<SchemeString*>(head.mObj)->GetText());
    }
    Scheme_AdvanceCdr(entry);

    // Дальше - произвольное число троек. Цикл прерывается и на конце списка, и
    // на первом элементе, который не пара.
    while (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
        bool isTriple;
        {
            SchemeValue head = SchemePair_Car(entry);
            isTriple         = (static_cast<uint8>(head.mTag) == kSchemeTagPair);
        }
        if (!isTriple) {
            break;
        }

        SchemeValue triple = SchemePair_Car(entry);

        PeopleGroup* group = new PeopleGroup();

        // <условие> - символ; каждое сравнение берёт car заново.
        static const struct {
            const char* mName;
            int32 mCode;
        } kConditions[] = {
            {"UNCONDITIONAL", PeopleGroup::kUnconditional},
            {"DAYONLY", PeopleGroup::kDayOnly},
            {"GOODWEATHER", PeopleGroup::kGoodWeather},
            {"DAYGW", PeopleGroup::kDayGoodWeather},
        };
        bool matched = false;
        for (size_t i = 0; i < ARRAY_SIZE(kConditions) && !matched; ++i) {
            SchemeValue head = SchemePair_Car(triple);
            matched          = SchemeSymbol_NameEquals(&head, kConditions[i].mName);
            if (matched) {
                group->mCondition = kConditions[i].mCode;
            }
        }
        if (!matched) {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 3283, "Undefined", "", "");
        }

        Scheme_AdvanceCdr(triple);

        // <ключ ресурса>: один и тот же слот копируется в два поля.
        {
            SchemeValue head = SchemePair_Car(triple);
            group->mKey      = static_cast<SchemeString*>(head.mObj)->mText;
        }
        {
            SchemeValue head = SchemePair_Car(triple);
            group->mKeyCopy  = static_cast<SchemeString*>(head.mObj)->mText;
        }

        Scheme_AdvanceCdr(triple);

        // <вероятность> - без проверки тега.
        {
            SchemeValue head = SchemePair_Car(triple);
            group->mChance   = static_cast<SchemeNumber*>(head.mObj)->ToDouble();
        }

        group->mModuleId = moduleId;
        gPeopleGroups.push_back(group);

        Scheme_AdvanceCdr(entry);
    }
}
