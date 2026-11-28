#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h" // PlayerId - псевдоним хендла игрока
#include "game/economy/ServiceNode.h"
#include "game/economy/VehicleOrders.h"
#include "game/scheme/SchemeValue.h"
#include "math/dVector3.h"

#include <stddef.h>
#include <vector>

class Vehicle;

// Сервисные узлы мира (СТО/АЗС/стоянки) и состояние систем машины игрока.
// Массив узлов заполняет диспетчер mod_*.sch (записи `service`).

inline std::vector<ServiceNode*> gServices; // 0x68CC08

// 0x40F9A0 - разбор одной записи `service`, handle потребляется. Возвращает
// новый узел; в реестр его кладёт вызыватель.
ServiceNode* LoadServiceFromScheme(SchemeValue entry);

// Снимок узла сервиса, заполняет GetServiceInfo.
struct ServiceInfo {
    int mId;              // id узла (снимок по умолчанию -1)
    float mPosX;          // позиция узла
    float mPosY;          // +0x0C
    float mPosZ;          // +0x10
    VehCoeff mCoeffs[19]; // какие апгрейды 19 систем предлагает этот узел
                          // (.mId != 0 - опция доступна; у системы 9 это
                          // битовая маска вариантов 1/2)
};

// Хендл сервисного узла - позиция в gServices (имя типа - из строк самой игры).
// Сентинела нет: оба -1 - явные записи.
struct ServiceId {
    int mId;

    explicit ServiceId(int id) { mId = id; }

    // Свободный выход в int: индексирование gServices.
    operator int() const { return mId; }
};

// 0x436570 - первый id сервисного узла (0, либо ServiceId(-1) при пустом массиве).
ServiceId GetFirstServiceId();

// 0x4365A0 - следующий id (serviceId + 1, либо ServiceId(-1) за концом массива).
ServiceId GetNextServiceId(ServiceId serviceId);

// 0x4421B0 - снимок узла сервиса по id.
void GetServiceInfo(ServiceId serviceId, ServiceInfo* si);

// 0x476C80 - скопировать состояние 19 систем техники игрока
// (PVEH->mCoeffs) в out19. Без PVEH возврат -1, буфер не трогается.
int GetVehicleSystemsState(PlayerId p, VehCoeff* out19);

// 0x476D30 - обратная запись 19 систем в PVEH->mCoeffs.
int SetVehicleSystemsState(PlayerId p, const VehCoeff* in19);

// 0x476D10 - цена варианта апгрейда системы из таблицы RESTABLE.SCH.
double GetRepairPrice(int sysIdx, int variant);

// 0x42A640 - периодический job "recoverServices" (27.1 с): у каждого узла
// сервиса, оказавшегося дальше 1000 от опорной точки активности AI, сбрасывает
// его объекты уровня в исходное состояние.
void recoverServices();

// 0x51FF90 - разослать состояние систем игрока в кривые отклика Car_V
// прикреплённой машины (то, что делает апгрейд "физически").
void ApplyPlayerUpgradesToVehicle(Vehicle* veh);
