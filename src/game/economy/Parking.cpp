#include "game/economy/Parking.h"

#include "core/GameHeap.h"          // gPoolFreeListsText
#include "game/ai/AiWorldStart.h"   // GetNodeName
#include "game/ai/EVehicle.h"       // gEVehicles, EVehicle_GetLoadAndVolume
#include "game/ai/Player.h"         // PrintAimsLog, gPlayersPool
#include "game/economy/AiCompany.h" // GetPlayerNetTractorValue, GetPlayerPayRate
#include "game/economy/VehicleOrders.h"
#include "game/road/Road.h"         // dNode
#include "game/road/RoadGlobals.h"  // gNodes, FindRoadNodeByName
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemeNumber.h"
#include "game/scheme/SchemePair.h" // SchemePair_Car/Cdr, Scheme_AdvanceCdr
#include "game/scheme/SchemeString.h"

#include <cstdio>

// На точке никого: владелец - конец пула игроков, идентификаторы -1
ParkingInfo gParkingInfo {nullptr, 0.0, 0.0, 0.0, gPlayersPool.end(), -1, -1, -1, 0.0, 0};

// Отличия от разбора города: ключевое слово точки не проверяется; узел ищется
// линейным поиском по gNodes со своей диагностикой, ненайденный узел - точка не
// добавляется; флаги точки - число; ключ записи кладётся как есть, без
// требования тега 9.

// Одна точка: ( <ключевое слово> "<имя узла>" [<флаги>] [<имя места>] ).
// Ненайденный узел - фатальный ассерт.
static void ParseParkingPoint(ParkingPoint& point, SchemeValue& item) {
    // Ключевое слово точки не проверяется - просто пропускается.
    Scheme_AdvanceCdr(item);

    SchemeStringPtr nodeName;
    {
        SchemeValue head = SchemePair_Car(item);
        nodeName         = SchemeStringPtr(head);
    }

    dNode** const nodesEnd = gNodes.data() + gNodes.size();
    dNode** const found    = FindRoadNodeByName(
        gNodes.data(), nodesEnd, static_cast<SchemeString*>(nodeName.Deref())->GetText());
    if (found == nodesEnd) {
        AimsFatal(90, 1, kAiMainFile, kAiMainId, 3114, "Can not find node named", static_cast<SchemeString*>(nodeName.Deref())->GetText(), "");
    }

    point.mNodeId = static_cast<int32>(found - gNodes.data());

    Scheme_AdvanceCdr(item);
    if (static_cast<uint8>(item.mTag) == kSchemeTagPair) {
        // Необязательные флаги - число (nil пропускается).
        SchemeNumberPtr flags;
        {
            SchemeValue head = SchemePair_Car(item);
            flags            = SchemeNumberPtr(head);
        }
        if (flags.mTag || flags.mObj) {
            point.mFlags = static_cast<int32>(
                static_cast<SchemeNumber*>(flags.Deref())->ToInt64());
        }

        Scheme_AdvanceCdr(item);
        if (static_cast<uint8>(item.mTag) == kSchemeTagPair) {
            // Необязательное имя места - строка (nil пропускается).
            SchemeStringPtr location;
            {
                SchemeValue head = SchemePair_Car(item);
                location         = SchemeStringPtr(head);
            }
            if (location.mTag || location.mObj) {
                point.mLocationName = static_cast<SchemeString*>(location.Deref())->mText;
            }
        }

        // kFlagShop требует имени места.
        if (point.mLocationName.empty() && (point.mFlags & ParkingPoint::kFlagShop) != 0) {
            PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 3137, "Location name not provided", GetNodeName(point.mNodeId), "");
        }
    }
}

ParkingData* LoadParkingFromScheme(SchemeValue entry) {
    ParkingData* parking = new ParkingData();

    // [0] - ключевое слово `parking`.
    Scheme_AdvanceCdr(entry);

    // [1] - ключ записи. Кладётся как есть, тег не проверяется.
    {
        SchemeValue head = SchemePair_Car(entry);
        parking->mName   = head;
    }
    Scheme_AdvanceCdr(entry);

    // [2] - отображаемое имя, без проверки тега.
    {
        SchemeValue head      = SchemePair_Car(entry);
        parking->mDisplayName = static_cast<SchemeString*>(head.mObj)->mText;
    }
    Scheme_AdvanceCdr(entry);

    // [3] - id парковки, тоже без проверки тега.
    {
        SchemeValue head = SchemePair_Car(entry);
        parking->mId     = static_cast<int32>(
            static_cast<SchemeNumber*>(head.mObj)->ToInt64());
    }

    Scheme_AdvanceCdr(entry); // -> [4], слот целиком пропускается
    Scheme_AdvanceCdr(entry); // -> [5]

    // [5] - список точек. Первый шаг - operator= по занулённому курсору.
    SchemeValue list;
    {
        SchemeValue head = SchemePair_Car(entry);
        list             = head;
    }
    while (static_cast<uint8>(list.mTag) == kSchemeTagPair) {
        {
            // Точка строится в локали и копируется в вектор глубокой копией.
            ParkingPoint point;

            SchemeValue item = SchemePair_Car(list);
            ParseParkingPoint(point, item);
            parking->mPoints.push_back(point);
        }
        Scheme_AdvanceCdr(list);
    }

    Scheme_AdvanceCdr(entry); // -> [6]

    // Класс парковки: 4.0 ставится всегда, необязательный последний элемент
    // перекрывает.
    parking->mCarCount = 4.0;
    if (static_cast<uint8>(entry.mTag) == kSchemeTagPair) {
        SchemeNumberPtr number;
        {
            SchemeValue head = SchemePair_Car(entry);
            number           = SchemeNumberPtr(head);
        }
        if (number.mTag || number.mObj) {
            parking->mCarCount = static_cast<SchemeNumber*>(number.Deref())->ToDouble();
        }
    }

    // Позиция парковки = координаты узла первой точки.
    if (!parking->mPoints.empty()) {
        parking->mPos = gNodes[static_cast<size_t>(parking->mPoints.front().mNodeId)]->mPos;
    }

    return parking;
}

// Снимок точки парковки для HUD.

// 0x41BB40 - грузоподъёмность и объём основной техники записи; без
// неё - нули.
static void GetPlayerTractorLoadAndVolume(PlayerId player, double* outLoad, double* outVolume) {
    const VehicleOrders* const pveh = (*player).mTractorOrders;
    if (pveh) {
        EVehicle_GetLoadAndVolume(pveh->mId, outLoad, outVolume);
        return;
    }
    *outLoad   = 0.0;
    *outVolume = 0.0;
}

int32 GetParkingInfo(ParkingId parking, int32 pointId, ParkingInfo* info) {
    static const char* const kName = "getParkingInfo(ParkingId parking, int pointid, ParkingInfo & pi)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    info->mVehicleName      = nullptr;
    info->mFlags            = 0;
    ParkingData* const data = gParkings[parking];
    // Сравнение беззнаковое. severity 100 завершает игру.
    if (data->mPoints.size() <= static_cast<uint32>(pointId)) {
        char text[0x80];
        std::sprintf(text, " %d", pointId);
        PrintAimsLog(544, 100, kAiMainFile, kAiMainId, 17176, "There's no such parking place: ", text, gPoolFreeListsText);
    }

    const ParkingPoint& point = data->mPoints[static_cast<uint32>(pointId)];
    info->mNodeId             = point.mNodeId;
    if (point.mPlayer != gPlayersPool.end()) {
        info->mOwner     = point.mPlayer;
        AI_Player& owner = *point.mPlayer;
        if (owner.mTractorOrders && owner.mTractorOrders->mId != VehicleId()) {
            info->mPrice       = GetPlayerNetTractorValue(point.mPlayer);
            info->mVehicleName = gEVehicles[owner.mTractorOrders->mId]->mDisplayName.data();
            double volume      = 0.0;
            GetPlayerTractorLoadAndVolume(point.mPlayer, &info->mLoad, &volume);
            info->mEnginePower = gEVehicles[owner.mTractorOrders->mId]->mEnginePower;
            if ((point.mFlags & ParkingPoint::kFlagForSale) != 0) {
                info->mPayRate = 0.0;
                info->mFlags |= ParkingInfo::kFlagForSale;
            } else if ((point.mFlags & ParkingPoint::kFlagForHire) != 0) {
                info->mPayRate = GetPlayerPayRate(*info->mOwner);
                info->mFlags |= ParkingInfo::kFlagForHire;
            }
            if ((owner.mTractorOrders->mFlags & VehicleOrders::kFlagStolen) != 0) {
                info->mFlags |= ParkingInfo::kFlagStolenTractor;
            }
            if ((owner.mTractorOrders->mFlags & VehicleOrders::kFlagDiscounted) != 0) {
                info->mFlags |= ParkingInfo::kFlagDiscountedTractor;
            }
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}

int32 GetPlayerParkingInfo(PlayerId player, ParkingInfo* info) {
    static const char* const kName = "getParkingInfo(PlayerId player, ParkingInfo & pi)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    AI_Player& ai = *player;
    int32 result  = -1;
    if (ai.mParkingId >= 0 && static_cast<size_t>(ai.mParkingId) < gParkings.size()) {
        const ParkingData* const data = gParkings[ai.mParkingId];
        if (static_cast<uint32>(ai.mParkingPointId) < data->mPoints.size() &&
            (data->mPoints[static_cast<uint32>(ai.mParkingPointId)].mFlags & (ParkingPoint::kFlagForSale | ParkingPoint::kFlagForHire)) != 0) {
            info->mParkingId = data->mId;
            info->mPointId   = ai.mParkingPointId;
            result           = GetParkingInfo(ai.mParkingId, ai.mParkingPointId, info);
        }
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return result;
}
