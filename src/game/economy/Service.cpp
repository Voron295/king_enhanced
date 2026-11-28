#include "game/economy/Service.h"

#include "core/Log.h"                  // WriteLogError
#include "game/ai/AiWorldStart.h"      // SearchForNodeId
#include "game/ai/Player.h"            // PrintAimsLog, kAiMainFile/kAiMainId
#include "game/config/GameCnfLoad.h"   // gAiActivityCenter (пишет game.cnf)
#include "game/economy/Restable.h"
#include "game/items/LevelItemState.h" // RecoverLevelObject
#include "game/road/Road.h"            // dNode
#include "game/road/RoadGlobals.h"     // gNodes
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h" // SchemePair_Car/Cdr, Scheme_Nth
#include "game/scheme/SchemeString.h"
#include "game/scheme/SchemeSymbol.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h" // CarVBase - кривые отклика физики
#include "game/vehicle/carv/ResponseCurve.h"

#include <cmath>
#include <cstdio>

// Аксессоры сервисного экрана

// Первый id узла: 0 при непустом реестре, иначе ServiceId(-1).
ServiceId GetFirstServiceId() {
    if (gServices.size() != 0) {
        return ServiceId(0);
    }
    return ServiceId(-1);
}

// Сравнение беззнаковое: отрицательный serviceId уводит сумму в верхнюю
// половину диапазона, и гейт не проходит.
ServiceId GetNextServiceId(ServiceId serviceId) {
    const uint32 next = serviceId + 1u;
    if (next < gServices.size()) {
        return ServiceId(next);
    }
    return ServiceId(-1);
}

// Имя тела в state-dump'е печатается дважды (после маркера START и после COMPL).
static const char* const kGetServiceInfoName =
    "getServiceInfo(ServiceId service, ServiceInfo & si)";

// Границы serviceId не проверяются.
void GetServiceInfo(ServiceId serviceId, ServiceInfo* si) {
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kGetServiceInfoName);

    ServiceNode* const node = gServices[serviceId];
    // Координаты снимка - float.
    si->mPosX = static_cast<float>(node->mPos.x);
    si->mPosY = static_cast<float>(node->mPos.y);
    si->mPosZ = static_cast<float>(node->mPos.z);
    si->mId   = node->mNodeId;
    for (int32 i = 0; i < 19; ++i) {
        si->mCoeffs[i] = node->mCoeffs[i];
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kGetServiceInfoName);
}

// Без PVEH возврат -1, буфер не трогается. Блок техники перечитывается на
// каждой итерации.
int GetVehicleSystemsState(PlayerId p, VehCoeff* out19) {
    if (!p->mTractorOrders) {
        return -1;
    }
    for (int32 i = 0; i < 19; ++i) {
        out19[i] = p->mTractorOrders->mCoeffs[i];
    }
    return 0;
}

// Зеркало GetVehicleSystemsState.
int SetVehicleSystemsState(PlayerId p, const VehCoeff* in19) {
    if (!p->mTractorOrders) {
        return -1;
    }
    for (int32 i = 0; i < 19; ++i) {
        p->mTractorOrders->mCoeffs[i] = in19[i];
    }
    return 0;
}

// Системы или варианта нет в таблице - 0.0.
double GetRepairPrice(int sysIdx, int variant) {
    if (sysIdx < 0 || static_cast<size_t>(sysIdx) >= gRestable.size()) {
        return 0.0;
    }
    const std::vector<RestableVariant>& variants = gRestable[static_cast<size_t>(sysIdx)].mVariants;
    if (variant < 0 || static_cast<size_t>(variant) >= variants.size()) {
        return 0.0;
    }
    return variants[static_cast<size_t>(variant)].mPrice;
}

// 0x4EB530 - перевести кривую отклика на вариант апгрейда upgrade; курсор
// ставится по mUpgradeMode, в режиме kUpgradeKeepValue - с клампом [0, 1].
// Плохой номер завершает игру (WriteLogError). При нулевом (или NaN) размахе
// нового сегмента курсор не трогается; 1.0f - только при f > 1 по
// неокруглённому значению; перечитанное поле < 0 или NaN уходит в 0.0f.
// Разности и деление - в double до одного сохранения.
static void SetCurveUpgrade(ResponseCurve* curve, int32 upgrade) {
    if (upgrade < 0 || upgrade >= 3 || upgrade > curve->mSegmentCount) {
        char buf[0xC8];
        std::sprintf(buf, "TechSystem::set_upgrade  new upgrade=%d, when upgrade total number =%d", upgrade, curve->mSegmentCount);
        WriteLogError(buf);
    }

    const int32 old = curve->mIndex;
    if (upgrade == old) {
        return;
    }

    const float* const k = curve->mKnots;
    switch (curve->mUpgradeMode) {
        case ResponseCurve::kUpgradeCursorFull:
            curve->mIndex    = upgrade;
            curve->mFraction = 1.0f;
            return;
        case ResponseCurve::kUpgradeCursorEmpty:
            curve->mIndex    = upgrade;
            curve->mFraction = 0.0f;
            return;
        case ResponseCurve::kUpgradeKeepValue: {
            const double range = static_cast<double>(k[upgrade + 3]) - k[upgrade];
            if (!(range < 0.0 || range > 0.0)) {
                break;
            }
            const double value = (static_cast<double>(k[old + 3]) - k[old]) * curve->mFraction + k[old] - k[upgrade];
            const double f     = value / range;
            curve->mFraction   = static_cast<float>(f);
            if (f > 1.0) {
                curve->mFraction = 1.0f;
            }
            if (!(curve->mFraction >= 0.0f)) {
                curve->mIndex    = upgrade;
                curve->mFraction = 0.0f;
                return;
            }
            break;
        }
        default:
            break;
    }
    curve->mIndex = upgrade;
}

// Номер шага цикла и номер системы не совпадают; шаги 8, 14, 15, 17 и 19
// пустые, система 9 обслуживает два шага (материал кузова: вариант 1 ставит
// шаг 9, вариант 2 - шаг 10, иначе оба ставят 0). Буфер систем: mId = 0,
// mCoeff = 1.0. mCarData перечитывается на каждом шаге.
void ApplyPlayerUpgradesToVehicle(Vehicle* veh) {
    VehCoeff systems[19];
    for (int32 i = 0; i < 19; ++i) {
        systems[i].mCoeff = 1.0;
        systems[i].mId    = 0;
    }

    const PlayerId owner = veh->mPlayerId;
    if (owner == gPlayersPool.end()) {
        return;
    }
    GetVehicleSystemsState(owner, systems);

    for (int32 step = 0; step < 20; ++step) {
        switch (step) {
            case 0:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveSuspension], systems[kSystemAdjustableSuspension].mId);
                break;
            case 1:
                SetCurveUpgrade(&veh->mCarData->mBrakeDamageCurve, systems[kSystemBrakes].mId);
                break;
            case 2:
                SetCurveUpgrade(&veh->mCarData->mDragThrottleCurve, systems[kSystemEngineBrake].mId);
                break;
            case 3:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveReinforcedChassis], systems[kSystemReinforcedChassis].mId);
                break;
            case 4:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveBulletproofGlass], systems[kSystemBulletproofGlass].mId);
                break;
            case 5:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveHeadlightProtection], systems[kSystemHeadlightProtection].mId);
                break;
            case 6:
                SetCurveUpgrade(&veh->mCarData->mRotMomentumCurve, systems[kSystemForcedEngine].mId);
                break;
            case 7:
                SetCurveUpgrade(&veh->mCarData->mTorqueScaleCurve, systems[kSystemOilAdditive].mId);
                break;
            case 9:
                if (systems[kSystemTires].mId == kTiresHighway) {
                    SetCurveUpgrade(&veh->mCarData->mMaterialCurve, kTiresHighway);
                } else if (systems[kSystemTires].mId != kTiresOffRoad) {
                    SetCurveUpgrade(&veh->mCarData->mMaterialCurve, kTiresRegular);
                }
                break;
            case 10:
                if (systems[kSystemTires].mId == kTiresOffRoad) {
                    SetCurveUpgrade(&veh->mCarData->mMaterialCurve, kTiresOffRoad);
                } else if (systems[kSystemTires].mId != kTiresHighway) {
                    SetCurveUpgrade(&veh->mCarData->mMaterialCurve, kTiresRegular);
                }
                break;
            case 11:
                SetCurveUpgrade(&veh->mCarData->mFuelCurve, systems[kSystemExtraTank].mId);
                break;
            case 12:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveAbs], systems[kSystemAbs].mId);
                break;
            case 13:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveAntiRadar], systems[kSystemAntiRadar].mId);
                break;
            case 16: {
                ResponseCurve& extinguisher = veh->mResponseCurves[Vehicle::kCurveExtinguisher];
                SetCurveUpgrade(&extinguisher, systems[kSystemFireProtection].mId);
                // Заряды в кривой не сохраняются, запас системы (минус 0.25 за пожар) - да:
                // заряды восстанавливаются по запасу
                if (systems[kSystemFireProtection].mId) {
                    extinguisher.SetFractionClamped(static_cast<float>(systems[kSystemFireProtection].mCoeff));
                }
                break;
            }
            case 18:
                SetCurveUpgrade(&veh->mResponseCurves[Vehicle::kCurveHorn], systems[kSystemHorn].mId);
                break;
            default:
                break;
        }
    }
}

// Поиск системы прайса по ключу-символу, handle потребляется. Возвращает индекс
// системы либо gRestable.size(), если не нашлось.
static size_t FindRestableSystem(SchemeValue key) {
    size_t slot = 0;
    while (slot < gRestable.size() && !gRestable[slot].mKey.KeyEquals(key)) {
        ++slot;
    }
    return slot;
}

// Список предложений узла: ( ( <ключ системы> <маска вариантов> ) ... ).
// Элементы-не-пары молча пропускаются.
static void ParseServiceOffers(ServiceNode* node, SchemeValue& list) {
    while (static_cast<uint8>(list.mTag) == kSchemeTagPair) {
        SchemeValue item = SchemePair_Car(list);

        if (static_cast<uint8>(item.mTag) == kSchemeTagPair) {
            SchemeSymbolPtr key;
            {
                SchemeValue head = SchemePair_Car(item);
                key              = SchemeSymbolPtr(head);
            }

            // Маска вариантов - элемент 1 записи.
            SchemeNumberPtr mask;
            {
                SchemeValue nth = Scheme_Nth(1, item);
                mask            = SchemeNumberPtr(nth);
            }

            const size_t slot = FindRestableSystem(key);
            if (slot == gRestable.size()) {
                // severity 1 завершает игру.
                PrintAimsLog(356, 1, kAiMainFile, kAiMainId, 3061, "Resource not found", static_cast<SchemeSymbol*>(key.Deref())->GetName(), "");
            }

            if (slot < ARRAY_SIZE(node->mCoeffs)) {
                node->mCoeffs[slot].mId |= static_cast<int32>(
                    static_cast<SchemeNumber*>(mask.Deref())->ToInt64());
            }
        }

        Scheme_AdvanceCdr(list);
    }
}

ServiceNode* LoadServiceFromScheme(SchemeValue entry) {
    ServiceNode* node = new ServiceNode();

    // [0] - ключевое слово `service`.
    Scheme_AdvanceCdr(entry);

    // [1] - ключ записи. Кладётся как есть, тег не проверяется.
    {
        SchemeValue head = SchemePair_Car(entry);
        node->mName      = head;
    }
    Scheme_AdvanceCdr(entry);

    // [2] - отображаемое имя, без проверки тега.
    {
        SchemeValue head   = SchemePair_Car(entry);
        node->mDisplayName = static_cast<SchemeString*>(head.mObj)->mText;
    }
    Scheme_AdvanceCdr(entry);

    // [3] - число записи, тоже без проверки тега.
    {
        SchemeValue head = SchemePair_Car(entry);
        node->mKind      = static_cast<int32>(
            static_cast<SchemeNumber*>(head.mObj)->ToInt64());
    }
    Scheme_AdvanceCdr(entry);

    // [4] - имя узла, без проверки тега; отсутствие узла фатально.
    {
        SchemeValue head = SchemePair_Car(entry);
        node->mNodeId =
            SearchForNodeId(static_cast<SchemeString*>(head.mObj)->GetText());
    }
    if (node->mNodeId == -1) {
        // car берётся заново ради текста сообщения. severity 100 - фатально.
        SchemeValue head = SchemePair_Car(entry);
        PrintAimsLog(0, 100, kAiMainFile, kAiMainId, 3043, "Node not found", static_cast<SchemeString*>(head.mObj)->GetText(), "");
    } else {
        node->mPos = gNodes[static_cast<size_t>(node->mNodeId)]->mPos;
    }

    Scheme_AdvanceCdr(entry);

    // [5] - список предложений.
    SchemeValue list;
    {
        SchemeValue head = SchemePair_Car(entry);
        list             = head;
    }
    ParseServiceOffers(node, list);

    Scheme_AdvanceCdr(entry);

    // [6] - необязательный список чисел.
    if (entry.mTag || entry.mObj) {
        SchemeValue tail = SchemePair_Car(entry);
        if (static_cast<uint8>(tail.mTag) == kSchemeTagPair) {
            SchemeValue cur;
            cur = tail;
            while (static_cast<uint8>(cur.mTag) == kSchemeTagPair) {
                SchemeValue item = SchemePair_Car(cur);
                if (static_cast<uint8>(item.mTag) == kSchemeTagNumber) {
                    SchemeNumberPtr number(item);
                    node->mNumbers.push_back(static_cast<int32>(
                        static_cast<SchemeNumber*>(number.Deref())->ToInt64()));
                }
                Scheme_AdvanceCdr(cur);
            }
        }
    }
    return node;
}

void recoverServices() {
    for (ServiceNode* node : gServices) {
        const double dist = Distance(gAiActivityCenter, node->mPos);

        // NaN тоже попадает сюда.
        if (!(1000.0 >= dist)) {
            for (const int32 id : node->mNumbers) {
                RecoverLevelObject(static_cast<uint32>(id) % 1000u);
            }
        }
    }
}
