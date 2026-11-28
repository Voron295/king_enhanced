#pragma once
#include "core/common.h"      // int32/uint8
#include "game/ai/PlayerId.h" // PlayerId - поле Waypoint и аргумент CalcOrderReward
#include "game/road/Road.h"   // PositionId (mPickupPos by value)

#include <stddef.h>
#include <vector>

class Merchandise; // аргумент CalcOrderCapacity
struct TownOrder;

// Экономическая подсистема: заказы на доставку. Job `formOrders` вертит только
// слотами доски города (TownOrder, срок жизни) и содержимого заказа не касается.

// Waypoint - элемент DeliveryOrder.mWaypoints (точка маршрута заказа): хендл
// игрока и его имя. Писатель берёт имя из AI_Player::mName записи по хендлу,
// загрузчик кладёт {end(), имя}.
// При загрузке mPlayer всегда становится end(): повторное сохранение
// загруженной игры пишет всем точкам маршрута пустое имя.
struct Waypoint {
    PlayerId mPlayer;        // хендл игрока (end() = "игрока нет")
    std::vector<char> mName; // имя игрока (заполняет только загрузчик)
};

// Активный заказ доставки, загруженный в технику игрока (элемент VehicleOrders.mOrders).
//
// Сериализатор пишет все поля, кроме mMafiaCoverRoll. Порядок в потоке не
// совпадает с порядком полей: mIntegrity пишется перед mDeadline, а
// mMerch2Id/mMerchSwapped - в самом конце, после вектора точек.
struct DeliveryOrder {
    // Значения mStatus - откуда взят заказ
    enum : int32 {
        kStatusNone         = 0,
        kStatusTownOrder    = 1, // заказ с доски города: соревнование и бонус за срок
        kStatusMission      = 2, // груз "миссии", разложенный по миру
        kStatusPresentCargo = 3  // груз, подобранный у презента (награда x4)
    };

    // Исход проверки прикрытия мафиозного груза в AccountForGuilt; бросается
    // лениво, один раз на заказ, и в сохранение не попадает.
    enum MafiaCoverRoll : int32 {
        kCoverNotRolled = -1,
        kCoverBlown     = 0, // груз считается контрабандой
        kCoverHolds     = 1, // мафиозный груз проходит
    };

    // 0x470F10
    DeliveryOrder();

    // 0x470FA0 - сериализация заказа в поток состояния (сейв/сеть), 112 байт
    // плюс блок точек маршрута.
    void WriteInetData(std::vector<char>* out);

    // 0x471F00 - счётчик точек маршрута, имя игрока у каждой точки и mCompetitorsOut.
    void WriteWaypoints(std::vector<char>* out);

    // 0x471230 - зеркальный ридер заказа из потока состояния: 20 чтений
    // (112 байт) плюс блок точек маршрута.
    void ReadInetData(char** data);

    // 0x472020 - зеркало WriteWaypoints: вектор точек маршрута, затем mCompetitorsOut.
    void ReadWaypoints(char** data);

    // 0x472050 - снять с соревнования всех игроков
    // пула, оставить в mWaypoints только живых участников с тем же грузом и
    // городом назначения, что у активного заказа owner (выбывших считать в
    // mCompetitorsOut), вернуть оставшихся в соревнование и опубликовать
    // счётчик в gCompetitionArrivals. Без активного заказа owner - только первое
    void SyncCompetitors(PlayerId owner);

    // 0x4722A0 - снимок соревнования: счётчик
    // gCompetitionArrivals и состав gCompetitionPlayers (по точке без имени на игрока)
    void SnapshotCompetitors();

    // 0x4716F0 - награда; при flag
    // и нулевом elapsed положительная награда заказа статуса 1 умножается на 1.5.
    double GetRewardWithBonus(double elapsed, uint8 flag) const;

    // 0x4715B0 - неустойка: sqrt(mValueScale * mQuantity) * 10.
    double GetForfeit() const;

    // 0x471580 - стоимость испорченной доли груза
    // (mIntegrity - сохранность, 1.0 = цел).
    double GetDamageCost() const;

    // 0x471730 - награда плюс
    // уцелевшая часть груза.
    double GetWorth(double elapsed, uint8 flag) const;

    int32 mMerchId {-1};      // индекс груза (Merchandise)
    int32 mMerch2Id {-1};     // второй груз (-1 = нет)
    int32 mMerchSwapped {-1}; // легальное "прикрытие" при контрабанде
    int32 mDestTownId {-1};   // позиция города назначения в gTowns
    int32 mPickupTownId {-1}; // позиция города погрузки в gTowns
    PositionId mPickupPos;    // позиция погрузки
    double mQuantity {};      // число упаковок (накапливается в loadOrder)
    // Денежная награда за заказ; пишет CalcOrderReward.
    double mReward {};
    double mDeadline;   // ctor: GetAiGameTime() + 900.0
    double mCreateTime; // ctor: GetAiGameTime()
    // Время/дистанционная составляющая заказа: CalcOrderRouteValue кладёт сюда
    // 0.1 * длину маршрута, а спавн "миссии" домножает на 1.3. По умолчанию 900.0 -
    // то же окно, что у mDeadline. Имя - гипотеза: читателя вне спавна не найдено.
    double mDeliveryTime {900.0};
    double mIntegrity {1.0};          // сохранность груза, 1.0 = цел;
                                      //       убывает от ударов, идёт в GetDamageCost и сдачу заказа
    int32 mStatus {kStatusNone};
    double mRouteDistance {};         // длина маршрута
    std::vector<Waypoint> mWaypoints; // точки маршрута
    // Снимок gCompetitionArrivals: сколько участников соревнования выбыло
    // (финишировали либо сменили заказ); ctor 0
    int32 mCompetitorsOut {};
    MafiaCoverRoll mMafiaCoverRoll {kCoverNotRolled};
};

// Числа заказа: чистые функции над заказом и общими реестрами.

// 0x471910 - mDeliveryTime = 0.1 * длина маршрута от `from` до опорного узла города
// mDeliveryTime = 0.1 * длина маршрута от `from` до опорного узла города
// назначения.
void CalcOrderRouteValue(DeliveryOrder* order, PositionId from);

// 0x41BC50 - сколько этого груза увезёт техника
// evehIndex: грузоподъёмность и объём кузова урезаются друг о друга через
// плотность упаковки, от результата берётся 0.85, число упаковок =
// outLoad / mUnitWeight.
void CalcOrderCapacity(int32 evehIndex, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch);

// 0x471390 - денежная оценка
// заказа в mReward. Побочно досчитывает mRouteDistance, если та ещё нулевая.
// `player` == gPlayersPool.end() означает "считаем не для конкретного игрока".
void CalcOrderReward(PlayerId player, DeliveryOrder* order, uint8 statusBonus, uint8 deliveryBonus);

// 0x41BB80 - грузоподъёмность и объём кузова обеих машин игрока.
// Грузоподъёмность второй техники (SVEH) пишется в одноразовый локальный
// outLoad и наружу не идёт.
void GetPlayerCargoCapacity(PlayerId player, double* outLoad, double* outVolume);

// Урезать массу/объём под упаковку груза merch (коэффициент 0.85) и посчитать число упаковок
void FitCapacityToMerchandise(double* outLoad, double* outVolume, double* outCount, const Merchandise* merch);

// 0x41BE50 - сколько груза merch ещё увезёт техника игрока:
// свободные масса/объём (с поправкой на технику evehIndex, -1 = без неё)
// урезаются друг о друга, берётся 0.85, *outCount = *outLoad / mUnitWeight.
void CalcPlayerOrderCapacity(PlayerId player, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch, int32 evehIndex);

// 0x41BFF0 - пересчитать под игрока число упаковок и награду заказа,
// лежащего в технике evehIndex.
void RefreshOrderForPlayer(PlayerId player, DeliveryOrder* order, int32 evehIndex);

// 0x471780 - заполнить заказ по грузу: груз, города, позиция погрузки
// pos, число упаковок count, длина маршрута.
void InitOrderFromCargo(DeliveryOrder* order, const TownOrder* cargo, int32 pickupTownId, PositionId pos, double count);

// 0x4715E0 - награда с бонусом минус стоимость испорченной доли груза;
// outReward/outDamage необязательны.
double GetOrderProfit(const DeliveryOrder* order, double elapsed, uint8 flag, double* outReward, double* outDamage);

// 0x429F20 - удалить из вектора все заказы, у которых mDeadline уже
// позади, а сумму их неустоек прибавить к *ioPenalty. Возврат - "хоть один
// заказ удалён".
char ExpireOrders(std::vector<DeliveryOrder>* orders, double* ioPenalty);
