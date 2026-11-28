#pragma once
#include "core/common.h"
#include "game/ai/EVehicle.h"
#include "game/ai/PlayerId.h" // PlayerId - псевдоним хендла игрока
#include "game/economy/ParkingData.h"
#include "game/economy/ParkingId.h"
#include "game/economy/ParkingPoint.h"
#include "game/scheme/SchemeValue.h"
#include "math/dVector3.h"

#include <stddef.h>
#include <vector>

// Парковка AI-мира - запись `parking` файлов ENV/mod_*.sch.
//
// Форма записи (оракул - расшифрованные mod_*.sch, tools/sch_tool):
//   ( parking  MARKET_AD  "Рынок"  0  ()
//       ( ( node "node_car_0000" ) ... ( node "node_car_0004" 4 "Магазин" ) )
//       10 )
//   ( parking  PARKING_AD_2  ""  -1  ()  ( ( node "hidden_car_ad_17" 8 ) ) )
// Позиционно: [1] ключ-символ -> mName, [2] отображаемое имя, [3] id,
// [4] пропускается, [5] список точек, [6] необязательное число -> mCarCount.
// У точки: [0] ключевое слово (не проверяется), [1] имя узла, [2] необязательные
// флаги, [3] необязательное имя места.
//
// Не путать с gTrashBoxes (точки спавна брошенной техники): это два разных
// массива с непересекающимися вызывателями.

inline std::vector<ParkingData*> gParkings; // 0x68CCB8

// Снимок точки стоянки и стоящей на ней техники. Наполняют GetParkingInfo (по
// парковке и точке) и GetPlayerParkingInfo (по игроку).
struct ParkingInfo {
    // Биты mFlags
    enum : uint32 {
        kFlagForSale           = 0x1, // точка с ParkingPoint::kFlagForSale
        kFlagForHire           = 0x2, // точка с ParkingPoint::kFlagForHire
        kFlagStolenTractor     = 0x4, // VehicleOrders::kFlagStolen у PVEH
        kFlagDiscountedTractor = 0x8  // VehicleOrders::kFlagDiscounted у PVEH
    };

    const char* mVehicleName {}; // EVehicle::mDisplayName техники PVEH; 0 без неё
    double mLoad {};             // грузоподъёмность (EVehicle_GetLoadAndVolume)
    double mPrice {};            // цена тягача за вычетом износа
    double mEnginePower {};      // EVehicle::mEnginePower
    PlayerId mOwner;             // игрок на точке
    int32 mNodeId {};            // ParkingPoint::mNodeId
    int32 mParkingId {};         // ParkingData::mId (только GetPlayerParkingInfo)
    int32 mPointId {};           // номер точки (только GetPlayerParkingInfo)
    double mPayRate {};          // ставка найма; 0.0 у точки на продажу
    uint32 mFlags {};
};

// 0x6F2DB8 - снимок стоянки рядом с машиной игрока: наполняет
// TaskTvCameraMonitor, читает правая панель HUD
extern ParkingInfo gParkingInfo;

// Вторая форма адресации парковки - итератор gParkings (указатель на ячейку
// массива). `ParkingId` - индекс (уходит в поля записей и в сейв), `ParkingIt`
// живёт только внутри подбора парковки. Переход между формами:
// `ParkingId(it - gParkings.begin())`.
typedef ParkingData** ParkingIt;

// 0x4104F0 - разбор одной записи `parking`, handle потребляется. Возвращает
// новую парковку; в реестр её кладёт вызыватель.
ParkingData* LoadParkingFromScheme(SchemeValue entry);

// 0x441D50 - снимок точки pointId парковки parking
// и стоящей на ней техники. Точки нет - фатальный ассерт. Возврат всегда 0.
int32 GetParkingInfo(ParkingId parking, int32 pointId, ParkingInfo* info);

// 0x441FE0 - снимок точки, на которой стоит запись player; -1, если
// записи нет на парковке или у точки нет флагов 1/2.
int32 GetPlayerParkingInfo(PlayerId player, ParkingInfo* info);
