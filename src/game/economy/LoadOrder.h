#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"
#include "game/ai/Present.h" // PresentId

#include <stddef.h>
#include <vector>

struct AI_Player;
struct DeliveryOrder;
struct TownNode;
struct TownOrder;
class Merchandise;

// Погрузка и сдача заказов: loadOrder по презенту, loadOrder по доске города,
// playerCanUnload и их листья.

// Аргумент kVrMsgRaceFinish колбэку сессии (итог заезда или сдачи груза);
// читает его RacePlayerEventHandler_. Байты 0x0C..0x0F - нули.
struct RaceResultMessage {
    int32 mFlags;        // 0x00 - биты RaceFinishReport::kFlag*
    int32 mArrivalCount; // 0x04 - AI_Player::mWinStreak после инкремента
    int32 mBonus;        // 0x08 - min((int)sqrt(n + 1), 3), столько же лицензий
    double mPrize;       // 0x10 - 360..719, срок лицензий
    double mRaceTime;    // 0x18 - AI_Player::mRaceElapsedTime
    double mEarnings;    // 0x20 - выручка за сданные заказы
    double mIntegrity;   // 0x28 - сохранность груза последнего сданного заказа (1.0)
    double mReward;      // 0x30 - награда последнего заказа (outReward GetOrderProfit)
    double mDamage;      // 0x38 - вычет за порчу последнего заказа (outDamage)
};

// Активный блок заказов записи: вторая техника mTrailerOrders, при её
// отсутствии - основная mTractorOrders. Без обоих блоков ассерт "Internal error
// 9012" завершает игру.
std::vector<DeliveryOrder>* GetActiveOrders(AI_Player& ai);

// 0x441B80 - основная техника записи - грузовик или тягач.
uint8 IsFreightVehiclePlayer(AI_Player* ai);

// Слот заказа узла города под технику записи: у грузовика/тягача - первый,
// иначе второй. Без записи - nullptr.
TownOrder* PickTownOrderSlot(PlayerId player, const TownNode& node);

// 0x41BC10 - признак цистерны техники записи (SVEH
// перекрывает PVEH).
int32 GetPlayerTankFlag(PlayerId player);

// 0x41BD40 - масса и объём груза во всех активных заказах записи.
void CalcCargoWeightAndVolume(PlayerId player, double* outWeight, double* outVolume);

// 0x41BCC0 - сколько груза merch увезёт техника записи: масса и объём
// кузова урезаются друг о друга через плотность упаковки, берётся 0.85,
// *outCount = *outLoad / mUnitWeight.
void CalcPlayerCargoCapacity(PlayerId player, double* outLoad, double* outVolume, double* outCount, const Merchandise* merch);

// 0x443D30 - у записи есть заказ в город townConfigId.
uint8 PlayerCanUnload(PlayerId player, int32 townConfigId);

// 0x443080 - взять груз контейнера-презента. Коды: 0 - готово (или
// презент не контейнер), -3/-4 - кузов полон по массе/объёму, -10/-11 -
// топливо без цистерны / цистерна без топлива. *playerOrderId - номер заказа,
// -1, если заказ обнулился.
int32 LoadPresentOrder(PlayerId player, PresentId present, int32* playerOrderId);

// 0x443FC0 - заказ orderId доски города townConfigId: на точке
// разгрузки при *quantity < 0 - сдать все заказы в этот город, иначе при
// *quantity > 0 - погрузить (в *quantity уходит фактическое число упаковок).
// Коды: 0, -1 (нет заказа/неверный знак), -3/-4/-8 (нет места), -10/-11.
int32 LoadTownOrder(PlayerId player, int32 townConfigId, int32 orderId, double* quantity, int32* playerOrderId);
