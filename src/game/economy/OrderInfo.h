#pragma once

#include "core/common.h"      // int32/uint8
#include "game/ai/PlayerId.h" // PlayerId - хендл записи игрока
#include "game/road/PositionId.h"

#include <stddef.h>
#include <vector>

// Снимок одного заказа игрока для UI/HUD: вызыватель заводит его локалью,
// наполняет GetOrderInfo и читает готовые строки/числа.
class OrderInfo {
public:
    int32 mMerchId {-1};             // индекс груза в gMerchandises
    double mCount {};                // число упаковок: множитель массы и объёма груза
    PositionId mPickupPos;           // позиция погрузки (копия DeliveryOrder::mPickupPos)
    int32 mDestTownIndex {-1};       // индекс в gTowns (источник mDestTownName)

    std::vector<char> mMerchName;    // имя груза (Merchandise::mName)
    std::vector<char> mMerchName2;   // имя второго груза; пусто, если его нет
    std::vector<char> mFromTownName; // GetOrderInfo только очищает его
    std::vector<char> mDestTownName; // имя города назначения по mDestTownIndex

    // Имена первого и второго груза для панели F3: при непустом
    // mMerchName2Text панель чередует их по секундам (чётную - mMerchNameText
    // шрифтом matrix1, нечётную - mMerchName2Text шрифтом matrix2).
    char* mMerchNameText {};
    char* mMerchName2Text {};
    char* mFromTownText {};  // начало mFromTownName (0 у пустой строки)
    char* mDestTownText {};  // вторая строка панели (под строкой груза)
    double mMoney {};        // деньги заказа; печатаются как "$%d" и служат
                             // знаменателем шкалы выполнения (ноль не проверяется)
    double mProgress {};     // числитель той же шкалы (умножается на 99.0)
    double mDeliveryTime {}; // время/дистанционная составляющая заказа
    double mWeight {};       // масса груза
    double mVolume {};       // объём груза
    double mTimeLeft {};     // остаток времени по заказу, клампится к 0.0
    uint8 mValid {};         // 1 после успешного GetOrderInfo

    OrderInfo() = default;

    // 0x461640 - копия владеет своими буферами текстов, и четыре указателя
    // нацелены на них (PublishTexts), а не на буферы источника.
    OrderInfo(const OrderInfo& other);
    OrderInfo& operator=(const OrderInfo& other);

    // 0x442A70 - выставить четыре указателя на тексты: начало
    // непустой строки либо 0.
    void PublishTexts();
};

// 0x4425C0 - снимок заказа с номером index у игрока p.
// Возврат 0 - заказ есть; -1 - индекса в списке нет (в этом случае из out
// тронуто только mValid = 0).
// Повторный вызов на уже заполненном объекте безопасен: строки
// переприсваиваются, на это опирается DrawMapAndEtc, читающая заказ 0 дважды в
// один OrderInfo.
int32 GetOrderInfo(PlayerId p, int32 index, OrderInfo* out);

// 0x441390 - снимок заказа orderId доски города
// townIndex (позиция в gTowns) под технику игрока. Коды: 0; -1 - нет такого
// узла; -2 - пустой слот; -27 - испорченный заказ (ассерт severity 200).
// player == gPlayersPool.end() - без пересчёта под игрока.
int32 GetTownOrderInfoAt(PlayerId player, int32 townIndex, int32 orderId, OrderInfo* out);

// 0x441BC0 - то же по конфиг-id города
// (номер 0 - разгрузка).
int32 GetTownOrderInfo(PlayerId player, int32 townConfigId, int32 orderId, OrderInfo* out);
