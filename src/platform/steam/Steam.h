#pragma once
#include "core/IntTypes.h"

// Steam: библиотека steam_api из каталога исполняемого файла подгружается при старте.
// Без библиотеки или клиента Steam вызовы ничего не делают.
namespace steam {

// Порог статистики: при значении не ниже mValue открывается mAchievement
struct StatThreshold {
    int32 mValue;
    const char* mAchievement;
};

// false - Steam недоступен (нет библиотеки, клиент не запущен, игра не куплена)
bool Init();
void Shutdown();
// Раз в кадр: колбэки Steam и операции, ждущие статистику пользователя
void RunFrame();
bool IsActive();

// Имена и таблицы порогов в вызовах ниже - статические: операция может ждать статистику
// несколько кадров и хранит указатели
void UnlockAchievement(const char* id);
// Статистика name увеличивается на delta; по новому значению открываются достижения порогов
void AddToStat(const char* name, int32 delta, const StatThreshold* thresholds, uint32 thresholdCount);
// Статистика name поднимается до value, если она меньше
void RaiseStat(const char* name, int32 value);

} // namespace steam
