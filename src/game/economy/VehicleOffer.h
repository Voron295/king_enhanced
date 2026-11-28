#pragma once
#include "core/common.h"
#include "game/economy/Parking.h" // ParkingPoint/ParkingId - типы полей ниже

#include <vector>

// Ответ дилера на запрос по одной модели техники. Пишет queryVehicleOffer,
// читают витрина радио (имя, мощность, грузоподъёмность, цена, мигающая строка
// дилера) и orderVehicle (цена списания и адрес точки парковки). При коде
// возврата 3 ("дилер вообще не торгует") не пишется ничего - витрина рисует
// значения по умолчанию.

struct VehicleOfferInfo {
    // Назначение не установлено: ни один потребитель вектор не наполняет, на всех
    // живых путях он пуст.
    std::vector<char> mUnusedVec;
    const char* mDisplayName {}; // имя модели из записи реестра техники
    // Дальше три числа витрины - все из записи реестра техники, кладёт их
    // queryVehicleOffer сразу после поиска модели по имени.
    double mLoadCapacity {};      // грузоподъёмность (EVehicle_GetLoadAndVolume,
                                  // первый выход); третья строка табло
    double mBasePrice {};         // каталожная цена EVehicle::mPrice; нигде не
                                  // используется - сумму сделки несёт mPrice
    double mEnginePower {};       // л.с., EVehicle::mEnginePower;
                                  // вторая строка табло
    double mPrice {};             // цена сделки: последняя строка табло и
                                  // сумма списания в orderVehicle. Считается
                                  // по-разному: у мафии формулой от удалённости,
                                  // у дилеров 7/9 - внутри getAssortment
    const char* mLocationName {}; // ParkingPoint::mLocationName выбранной точки
                                  // (мигающая строка витрины)
    // Id узла точки парковки: orderVehicle кладёт его в PositionId::mNodeId при
    // спавне машины.
    int32 mSlotNodeId {-1};
    // mParkingId и mParkingPointId orderVehicle копирует в AI_Player::mParkingId /
    // mParkingPointId, оттуда они идут в сейв.
    ParkingId mParkingId;           // парковка (индекс в gParkings)
    ParkingPoint* mParkingPoint {}; // сама точка; orderVehicle
                                    // читает у неё mPlayer, чтобы снести
                                    // стоящую там машину
    int32 mParkingPointId {-1};     // индекс точки в ParkingData::mPoints
    uint8 mIsUsed {};               // машина б/у: ParkingPoint::kFlagUsedLot.
                                    // orderVehicle раскладывает его в kFlagDiscounted
                                    // VehicleOrders::mFlags
};

// 0x4338C0 - что дилер предлагает по модели `model`: заполняет
// out и возвращает 0, если предложение есть; 1 - этой модели у дилера нет
// (вызыватель крутит перебор дальше); 3 - дилер вообще не торгует.
int queryVehicleOffer(PlayerId player, PlayerId dealer, const char* model, VehicleOfferInfo* out);
