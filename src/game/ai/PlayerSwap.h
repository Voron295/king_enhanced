#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

// 0x473BC0 - обмен машинами между игроками a и b: разница стоимости
// тягачей переходит деньгами, заказы конфискуются (без бита 0 во flags), записи
// меняются маршрутами, целями, позицией, VR-матрицей и VR-слотом, техникой и
// состоянием движения; после - пересчёт груза и флагов и праймер стримера.
// Возврат 0, -1 / -2 - не хватает денег у a / b (с сообщением NOT_ENOUGH_MONEY).
int32 SwapPlayerVehicles(PlayerId a, PlayerId b, int32 flags);

// 0x472430 - снимок состава соревнования в активный заказ записи
// (DeliveryOrder::SnapshotCompetitors); без заказа - ничего
void SnapshotOrderCompetitors(PlayerId p);
