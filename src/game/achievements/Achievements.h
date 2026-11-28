#pragma once
#include "game/ai/PlayerId.h"

class Vehicle;

// Достижения Steam. Каждая функция - игровое событие; условия выдачи собраны в
// Achievements.cpp. Без Steam и при просмотре реплея события ничего не делают.
// Поездка - отрезок от погрузки главного игрока до сдачи груза или потери заказа.
namespace achievements {

// Груз погружен (заказ города или груз-презент)
void OnCargoLoaded(PlayerId player);
// Груз в кузове повреждён ударом
void OnCargoDamaged(PlayerId player);
// Соперник по соревнованию сдал груз
void OnCompetitorArrived();
// Баннер события TaskMess::kBanner*: штрафы считаются нарушениями поездки
void OnEventBanner(int32 bannerId);
// Поездка оборвалась без сдачи: неустойка, просрочка, конфискация
void OnTripAborted(PlayerId player);
// Заказ разбит; soleCargoMerchId - груз, если заказ был единственным в кузове, иначе -1
void OnOrderLost(PlayerId player, int32 soleCargoMerchId);
// Груз сдан: earnings - выручка сдачи, integrityPercent - наименьшая целость
// сданных заказов в целых процентах
void OnDelivery(PlayerId player, double earnings, int32 integrityPercent);
// Пересчитано состояние загрузки - повод проверить наличные
void OnLoadStateChanged(PlayerId player);
// Запись прошла узел дорожной сети
void OnNodePass(PlayerId player, int32 node);
// Скорость машины на спидометре, м/с
void OnSpeedometer(const Vehicle* vehicle, double speed);
// Загорелась цистерна
void OnTankExplosion(const Vehicle* vehicle);
// Оплата сервиса показала "Вам продали подержанную машину"
void OnUsedCarServiced();
// Куплена машина с витрины
void OnVehiclePurchased(const Vehicle* vehicle);
// Главный игрок первым финишировал в кольцевой гонке карьеры
void OnRaceWon();
// Карьера выиграна
void OnCareerWon();
// Сделка offerBribe прошла
void OnBribePaid(PlayerId giver, PlayerId taker, uint32 flags);

} // namespace achievements
