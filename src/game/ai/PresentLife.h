#pragma once
#include "core/common.h"
#include "game/ai/Present.h"

// Снятие презентов. Job'ы планировщика:
//   expirePresentOrders      (1 с) - у "миссии" истёк заказ -> она становится
//                                    обычным полуприцепом;
//   destroyStraySemitrailers       - пустой полуприцеп старше 1200 с и дальше
//                                    5000 от игрока;
//   expireParkedCars               - припаркованная машина старше 900 с и дальше
//                                    2000 от игрока.

// 0x41EFC0 - освободить узел дорожной сети, уменьшить счётчик своего рода и
// выбросить запись из реестра. Сам Present не удаляется и утекает.
int DestroyPresentSilently(PresentId id);

// 0x41F170 - то же с уведомлением gRacePlayerCallback(kPresentEventRemove).
int RemovePresent(PresentId id);

void ExpirePresentOrders();      // 0x42A370
void DestroyStraySemitrailers(); // 0x42A410
void ExpireParkedCars();         // 0x42A510
