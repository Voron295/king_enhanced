#include "AiCompany.h"

#include "core/GameHeap.h"           // gPoolFreeLists
#include "game/ai/AiPick.h"          // PickRandomIf (жребий свободного водителя)
#include "game/ai/AiSchemeLoad.h"    // FindAiMessage, gAiMessages
#include "game/ai/EVehicle.h"        // gEVehicles
#include "game/ai/Player.h"
#include "game/config/GameCnfLoad.h" // gAiTypeCounts, gCarsForHireCount
#include "game/core/Ran3.h"          // gWorldRan3
#include "game/economy/Restable.h"   // gRestable - стоимость систем тягача
#include "game/economy/VehicleOrders.h"
#include "game/scheme/SchemePair.h"
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "ui/menu/ingame/InGameMenu.h" // ShowSomeMessageToPlayer

#include <algorithm>                   // std::stable_sort - лицензии
#include <cfloat>                      // DBL_MAX - стартовое значение поиска минимума
#include <functional>

// ---------------------------------------------------------------------------
//  Стоимость тягача
// ---------------------------------------------------------------------------

// 0x476CD0 - стоимость систем техники: по 19 системам
// gRestable цена установленного варианта, умноженная на его состояние.
// Система с номером варианта вне прайса в сумму не входит.
static double GetInstalledSystemsValue(const VehicleOrders& veh) {
    double sum = 0.0;
    for (size_t i = 0; i < kVehicleSystemCount; ++i) {
        const VehCoeff& coeff                        = veh.mCoeffs[i];
        const std::vector<RestableVariant>& variants = gRestable[i].mVariants;
        if (coeff.mId < 0 || static_cast<size_t>(coeff.mId) >= variants.size()) {
            continue;
        }
        sum = sum + variants[static_cast<size_t>(coeff.mId)].mPrice * coeff.mCoeff;
    }
    return sum;
}

// 0x473900 - цена тягача PVEH с уценкой
// (kFlagDiscounted - б/у, kFlagStolen - краденый, множители перемножаются) плюс
// стоимость его систем; без PVEH - 0.0.
static double GetTractorValue(const AI_Player& ai) {
    const VehicleOrders* const veh = ai.mTractorOrders;
    if (!veh || veh->mId == VehicleId()) {
        return 0.0;
    }
    double value = gEVehicles[veh->mId]->mPrice;
    if ((veh->mFlags & VehicleOrders::kFlagDiscounted) != 0) {
        value = value * gDiscountedTractorPriceFactor;
    }
    if ((veh->mFlags & VehicleOrders::kFlagStolen) != 0) {
        value = gStolenTractorPriceFactor * value;
    }
    return GetInstalledSystemsValue(*veh) + value;
}

double GetPlayerTractorValue(PlayerId player) {
    return GetTractorValue(*player);
}

// 0x473980 - стоимость тягача минус суммарный износ VR-машины * 5000
static double GetTractorValueMinusWear(const AI_Player& ai) {
    const double wear = ai.mVrId == -1 ? 0.0 : GetVrModuleTotalWear(ai.mVrId);
    return GetTractorValue(ai) - wear * 5000.0;
}

double GetPlayerNetTractorValue(PlayerId player) {
    return GetTractorValueMinusWear(*player);
}

// ---------------------------------------------------------------------------
//  Наём
// ---------------------------------------------------------------------------

// 0x477730 - израсходовать лицензию с ближайшим истечением: отметки
// упорядочиваются по убыванию, хвост снимается.
static void ConsumeLicence(AI_Player& ai) {
    if (ai.mLicenceExpiries.empty()) {
        return;
    }
    SortLicenceExpiriesDescending(ai.mLicenceExpiries);
    ai.mLicenceExpiries.pop_back();
}

// 0x476D80 - у фирмы появился первый работник: плюс одна фирма и, если
// слота логотипа ещё нет, случайный свободный из восьми (жребий gAiRan3, до 100
// попыток).
static void AllocateCompanyLogo(AI_Player& ai) {
    ++gDword68D1AC;
    if (ai.mSlotIndex != -1) {
        return;
    }
    int32 misses = 0;
    for (;;) {
        const uint32 slot = gAiRan3.Next() & 7u;
        if ((gCompanyLogoSlots[slot] & kLogoSlotTaken) == 0) {
            gCompanyLogoSlots[slot] |= kLogoSlotTaken;
            ai.mSlotIndex = static_cast<int32>(slot);
            break;
        }
        if (++misses >= 100) {
            break;
        }
    }
    // Запасной перебор недостижим (без слота промахов ровно 100) и проверяет
    // только слот 0
    if (ai.mSlotIndex == -1 && misses < 8) {
        while ((gCompanyLogoSlots[0] & kLogoSlotTaken) != 0) {
            if (++misses >= 8) {
                break;
            }
        }
        if (misses < 8) {
            gCompanyLogoSlots[0] |= kLogoSlotTaken;
            ai.mSlotIndex = 0;
        }
    }
    if (ai.mSlotIndex == -1) {
        PrintAimsLog(0, 256, kAiPlayFile, kAiPlayId, 1318, "Can not allocate a logo", gPoolFreeListsText, gPoolFreeListsText);
    }
}

// 0x47C190 - есть ли в бригаде запись с хендлом player
static bool HasCrewMember(const AI_Player& ai, PlayerId player) {
    for (const CompanyMember& member : ai.mCrew) {
        if (member.mPlayer == player) {
            return true;
        }
    }
    return false;
}

int32 HirePlayer(PlayerId employer, PlayerId employee) {
    if (employer == employee) {
        return -5;
    }
    AI_Player& worker = *employee;
    if (worker.mEmployer != gPlayersPool.end()) {
        return -4;
    }
    AI_Player& boss = *employer;
    if (boss.mEmployer != gPlayersPool.end()) {
        return -12;
    }
    if (HasCrewMember(boss, employee)) {
        return -1;
    }
    if (HasCrewMember(worker, employer)) {
        return -2;
    }
    if (boss.mLicenceExpiries.empty()) {
        if (boss.mRole == kRoleHuman) {
            ShowSomeMessageToPlayer(FindAiMessage("NO_LICENCES"));
        }
        return -3;
    }

    worker.mPayRate      = GetPlayerPayRate(worker);
    const double tractor = GetPlayerTractorValue(employee);
    const double cost    = worker.mPayRate * 10.0 + tractor;
    // NaN-стоимость проходит в наём
    if (cost >= boss.mMoney) {
        if (IsLocalHuman(employer) && boss.mRole == kRoleHuman) {
            ShowSomeMessageToPlayer(FindAiMessage("NO_MONEY_TO_HIRE"));
        }
        return -6;
    }
    boss.mMoney            = boss.mMoney - cost;
    worker.mMoney          = (worker.mPayRate * 10.0 + worker.mMoney) + tractor;
    worker.mAdvanceBalance = worker.mPayRate * 10.0 + worker.mAdvanceBalance;

    boss.mCrew.push_back(CompanyMember(employee));
    ConsumeLicence(boss);
    worker.mEmployer          = employer;
    worker.mSavedEmployerName = std::vector<char>();
    if (worker.mActivity == AI_Player::kActivityForHire) {
        CancelSellingOrHiring(employee);
    }
    worker.mEmployeeProfit = 0.0;
    RefreshPlayerFlags(employer);
    RefreshPlayerFlags(employee);

    boss.mCrewCursor = boss.mCrew.data();
    if (boss.mCrew.size() == 1) {
        AllocateCompanyLogo(boss);
    }
    return 0;
}

// ---------------------------------------------------------------------------
//  Капитал и деньги фирм
// ---------------------------------------------------------------------------
double GetPlayerCapital(PlayerId player) {
    static const char* const kName = "getPlayerCapital(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai  = *player;
    double capital = ai.mMoney;
    if (ai.mEmployer == gPlayersPool.end()) {
        capital = GetPlayerNetTractorValue(player) + capital;
        for (CompanyMember& member : ai.mCrew) {
            capital = GetPlayerNetTractorValue(member.mPlayer) + capital;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return capital;
}

double GetPlayerVirtualCapital(PlayerId player) {
    static const char* const kName = "getPlayerVirtualCapital(PlayerId player)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai  = *player;
    double capital = ai.mMoney;
    if (ai.mEmployer == gPlayersPool.end()) {
        capital = GetPlayerTractorValue(player) + capital;
        for (CompanyMember& member : ai.mCrew) {
            capital = GetPlayerTractorValue(member.mPlayer) + capital;
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return capital;
}

double GetPlayerPayRate(const AI_Player& ai) {
    double scale              = 1.0;
    const PlayerId mainPlayer = GetMainPlayer();
    if (mainPlayer != gPlayersPool.end()) {
        scale = mainPlayer->mRatingShare * 4.0 + 1.0;
    }
    const VehicleOrders* const veh = ai.mTractorOrders;
    if (!veh || veh->mId == VehicleId()) {
        return 0.0;
    }
    return scale * gEVehicles[veh->mId]->mPrice * 0.0009765625;
}

// 0x476EA0 - фирма осталась без работников: минус одна фирма и, кроме
// главного игрока, освобождение слота логотипа.
static void ReleaseCompanyLogo(AI_Player& ai) {
    --gDword68D1AC;
    if (ai.mRole == kRoleHuman) {
        return;
    }
    if (ai.mSlotIndex == -1) {
        PrintAimsLog(0, 256, kAiPlayFile, kAiPlayId, 1333, "Internal error 569", gPoolFreeListsText, gPoolFreeListsText);
        return;
    }
    gCompanyLogoSlots[static_cast<size_t>(ai.mSlotIndex)] &= ~kLogoSlotTaken;
    ai.mSlotIndex = -1;
}

int32 FirePlayer(PlayerId employer, PlayerId employee, int32 flags) {
    if (employer == employee) {
        return -5;
    }
    AI_Player& boss = *employer;
    if (boss.mCrew.empty()) {
        return -8;
    }
    AI_Player& worker = *employee;
    if (worker.mEmployer == gPlayersPool.end()) {
        return -4;
    }
    size_t slot = 0;
    while (slot < boss.mCrew.size() && boss.mCrew[slot].mPlayer != employee) {
        ++slot;
    }
    if (slot == boss.mCrew.size()) {
        return -1;
    }
    boss.mCrew.erase(boss.mCrew.begin() + slot);

    worker.mEmployer          = gPlayersPool.end();
    worker.mSavedEmployerName = std::vector<char>();
    worker.mEmployeeProfit    = 0.0;

    if ((flags & kFireKeepTractorValue) == 0) {
        const double tractor = GetPlayerTractorValue(employee);
        worker.mMoney        = worker.mMoney - tractor;
        boss.mMoney          = GetPlayerTractorValue(employee) + boss.mMoney;
        // Долг работника (и NaN) списывается на фирму
        if (!(worker.mMoney >= 0.0)) {
            boss.mMoney   = boss.mMoney + worker.mMoney;
            worker.mMoney = 0.0;
        }
    }

    RefreshPlayerFlags(employer);
    RefreshPlayerFlags(employee);

    boss.mCrewCursor = boss.mCrew.data();
    if (boss.mCrew.empty()) {
        ReleaseCompanyLogo(boss);
    }
    return 0;
}

// ---------------------------------------------------------------------------
//  Тексты сообщений ms.sch
// ---------------------------------------------------------------------------

// 0x40E540 - запись таблицы - пара, чей car - символ key.
static bool IsAiMessageEntry(const char* key, SchemeValue& entry) {
    if (static_cast<uint8>(entry.mTag) != kSchemeTagPair) {
        return false;
    }
    SchemeValue car = SchemePair_Car(entry);
    return SchemeSymbol_NameEquals(&car, key);
}

// 0x40E3A0. Ключа нет - ассерт severity 1, он завершает игру.
const char* FindAiMessage(const char* key) {
    for (SchemeValue& entry : gAiMessages) {
        if (IsAiMessageEntry(key, entry)) {
            SchemeStringPtr text(SchemePair_Cdr(entry));
            return static_cast<SchemeString*>(text.Deref())->GetText();
        }
    }
    AimsFatal(35, 1, kAiMainFile, kAiMainId, 2859, "Cannot find message", key, gPoolFreeListsText);
}

// ---------------------------------------------------------------------------
//  Приватные хелперы updateCompanies
// ---------------------------------------------------------------------------

// 0x4295D0 - сколько записей засчитывается за "AI-фирму".
// Засчитывает и одиночку-наёмника чужой фирмы: считаются записи, а не фирмы,
// и квота ниже сравнивается именно с этим числом.
static int32 CountAiCompanies() {
    int32 count = 0;
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        const AI_Player& ai = *it;
        if (ai.mRole == kRoleTrucker && (!ai.mCrew.empty() || ai.mEmployer != gPlayersPool.end())) {
            ++count;
        }
    }
    return count;
}

// 0x66C758 - порог рампы квоты фирм, с
static const double kCompanyRampSeconds = 42000.0;

// 0x429590 - квота числа фирм: рампа по времени мира.
// NaN времени уходит в ветку масштабирования. n * (T / K) - одним выражением:
// частное не округляется до double.
static int32 GetAiCompanyQuota() {
    const int32 n = gAiTypeCounts[kRoleTrucker] - gCarsForHireCount;
    if (!(gDouble68D1B0 >= kCompanyRampSeconds)) {
        return static_cast<int32>(static_cast<double>(n) * (gDouble68D1B0 / kCompanyRampSeconds));
    }
    return n;
}

// 0x4299B0 - потолок числа фирм с поправкой на главного игрока.
// GetMainPlayer зовётся дважды с одним и тем же out-слотом; второй вызов избыточен.
static int32 GetAiCompanyCap() {
    PlayerId out = gPlayersPool.end();
    out          = GetMainPlayer();
    if (out == gPlayersPool.end()) {
        return gDword68D1AC;
    }
    out                 = GetMainPlayer();
    const AI_Player& me = *out;
    return me.mCrew.empty() ? gDword68D1AC : gDword68D1AC - 1;
}

// 0x4298E0 - фирма с минимальным капиталом. Обновление только при строгом
// best > cap: при равенстве остаётся первая, кандидат с NaN отвергается.
// Фильтр - mRole != kRoleHuman: под роспуск попадает запись любого рода,
// кроме главного игрока, лишь бы бригада была непуста.
static PlayerId FindPoorestCompany() {
    double best      = DBL_MAX;
    PlayerId poorest = gPlayersPool.end();
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        const AI_Player& ai = *it;
        if (ai.mRole != kRoleHuman && !ai.mCrew.empty()) {
            const double cap = GetPlayerCapital(it);
            if (best > cap) {
                best    = cap;
                poorest = it;
            }
        }
    }
    return poorest;
}

bool IsUnemployedDriverRec(const AI_Player& ai) {
    if (!ai.mTractorOrders) {
        return false;
    }
    if (ai.mEmployer != gPlayersPool.end()) {
        return false;
    }
    if (!ai.mCrew.empty()) {
        return false;
    }
    if (ai.mRole == kRoleHuman) {
        return false;
    }
    if (ai.mRole == kRoleTrucker) {
        return ai.mActivity != AI_Player::kActivityForHire;
    }
    return false;
}

// 0x419270 - то же по хендлу, с дополнительным фильтром рода. Род 0x101
// проверяется дважды - здесь и внутри IsUnemployedDriverRec.
static bool IsFreeHireableDriver(PlayerId player) {
    const int32 kind = player->mActivity;
    return kind != AI_Player::kActivityOnSale && kind != AI_Player::kActivityForHire && IsUnemployedDriverRec(*player);
}

// 0x45F1D0 - равновероятный свободный водитель диапазона пула; кандидатов нет -
// last. ran3 тянется всегда при непустом наборе.
static PlayerId PickRandomFreeDriver(PlayerId first, PlayerId last, Ran3State& gen) {
    return PickRandomIf(first, last, [](const AI_Player& ai) { return ai.mActivity != AI_Player::kActivityOnSale && ai.mActivity != AI_Player::kActivityForHire && IsUnemployedDriverRec(ai); }, gen);
}

// ---------------------------------------------------------------------------
//  Тело job'а
// ---------------------------------------------------------------------------
// Ассертов в теле нет; в state-dump пишет только GetPlayerCapital, на каждого
// кандидата при роспуске. Конец пула берётся заново на каждой итерации:
// Hire/FirePlayer могут его сдвинуть.
void updateCompanies() {
    // -- Фаза 1: растить ли компании ----------------------------------------
    if (CountAiCompanies() < GetAiCompanyQuota()) {
        // -- Фаза 2: найти "богатого" и нанять ему случайного водителя ------
        double acc      = 0.0;
        PlayerId winner = gPlayersPool.end();

        // Ниже потолка ищется одиночка под новую фирму, на потолке растёт
        // существующая: два цикла с противоположной проверкой бригады.
        const bool foundNewCompany = GetAiCompanyCap() < gMaxAiCompanies;

        for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
            const AI_Player& ai = *it;
            if (ai.mLicenceExpiries.empty()) {
                continue;
            }
            // Кандидат с NaN-деньгами выигрывает: при NaN условие отсева ложно.
            if (acc >= ai.mMoney) {
                continue;
            }
            if (ai.mRole != kRoleTrucker) {
                continue;
            }
            if (ai.mActivity == AI_Player::kActivityForHire) {
                continue;
            }
            if (foundNewCompany) {
                if (!ai.mCrew.empty()) {
                    continue;
                }
                if (ai.mEmployer != gPlayersPool.end()) {
                    continue;
                }
            } else {
                if (ai.mCrew.empty()) {
                    continue;
                }
            }
            acc    = ai.mMoney;
            winner = it;
        }

        if (winner != gPlayersPool.end()) {
            // Генератор здесь мировой (gWorldRan3), не gAiRan3.
            const PlayerId driver = PickRandomFreeDriver(
                gPlayersPool.begin(), gPlayersPool.end(), gWorldRan3);
            if (driver != gPlayersPool.end()) {
                HirePlayer(winner, driver);
            }
        }
    }

    // -- Фаза 3: сколько свободных водителей --------------------------------
    // Роспуск идёт только при 0 или 1 свободном водителе.
    int32 freeDrivers = 0;
    for (PlayerId it = gPlayersPool.begin(); it != gPlayersPool.end(); ++it) {
        if (IsFreeHireableDriver(it)) {
            ++freeDrivers;
        }
    }
    if (freeDrivers > 1) {
        return;
    }

    // -- Фаза 4: распустить беднейшую фирму ---------------------------------
    const PlayerId chosen = FindPoorestCompany();
    if (chosen == gPlayersPool.end()) {
        return;
    }
    AI_Player& ch = *chosen;

    // Снимок денег берётся до увольнений.
    const double moneySnapshot = ch.mMoney;

    if (ch.mEmployer == gPlayersPool.end()) {
        // Выбранный сам себе хозяин -> уволить всю бригаду, с конца.
        while (!ch.mCrew.empty()) {
            FirePlayer(chosen, ch.mCrew.back().mPlayer, 0);
        }
        if (ch.mRole == kRoleHuman) {
            ShowSomeMessageToPlayer(FindAiMessage("EMPLOYEES_QUIT"));
        }
        // Деньги откатываются на снимок после цикла увольнений: приход фирмы от
        // каждого FirePlayer стирается, у уволенных изменённые деньги остаются.
        ch.mMoney = moneySnapshot;
        // Счётчик только убывает и не уходит ниже 1.
        if (gMaxAiCompanies > 1) {
            --gMaxAiCompanies;
        }
    } else {
        FirePlayer(ch.mEmployer, chosen, 0);
        // mEmployer читается после увольнения, когда FirePlayer уже записал туда
        // end() пула: mRole читается из головы списка, и сообщение покажется лишь
        // при случайном совпадении с kRoleHuman.
        if (ch.mEmployer->mRole == kRoleHuman) {
            ShowSomeMessageToPlayer(FindAiMessage("EMPLOYEE_QUIT"));
        }
        // Ветка выходит без отката денег и без уменьшения счётчика фирм.
    }
}
