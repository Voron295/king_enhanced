#pragma once

#include "core/common.h"
#include "game/ai/Player.h" // AI_Player - параметр IsUnemployedDriverRec

#include <vector>

// AI-фирмы: периодический job updateCompanies и его хелперы.

// Пишет фаза сброса ResetAllGameArrays, читает updateCompanies. Роль двух
// нейтрально названных глобалов выведена из одного места чтения.
inline int32 gMaxAiCompanies = 7;   // 0x66C700, сброс: 7
inline int32 gDword68D1AC    = 0;   // 0x68D1AC - сброс: 0
inline double gDouble68D1B0  = 0.0; // 0x68D1B0 - сброс: 0.0

// Восемь слотов логотипов фирм (kLogoSlotTaken), индекс слота фирмы -
// AI_Player::mSlotIndex. Слот занимает наём первого работника, освобождает
// увольнение последнего ("Can not allocate a logo" / "Internal error 569").
inline std::vector<int32> gCompanyLogoSlots; // 0x68CCA8

enum : int32 {
    kLogoSlotTaken = 0x1
};

// 0x429B80 - тело периодического job'а: держать число AI-фирм у квоты,
// нанимая водителя богатейшему кандидату, и распускать беднейшую фирму, когда
// свободных водителей не осталось.
void updateCompanies();

// 0x4191E0 - запись свободного наёмного водителя: есть PVEH-заказы,
// нанимателя нет, бригада пуста, род 2 и mActivity != 0x101.
bool IsUnemployedDriverRec(const AI_Player& ai);

// 0x429780 / 0x429620 - капитал игрока и его виртуальный
// капитал: наличные плюс, у самостоятельного игрока, стоимость тягачей его и
// всех работников (за вычетом износа / без вычета).
double GetPlayerCapital(PlayerId player);
double GetPlayerVirtualCapital(PlayerId player);

// 0x473970 - стоимость тягача игрока (цена PVEH с уценкой плюс стоимость систем).
double GetPlayerTractorValue(PlayerId player);
// 0x4739D0 - стоимость тягача минус износ * 5000.
double GetPlayerNetTractorValue(PlayerId player);

// 0x476F10 - нанять employee в фирму employer. Возврат: 0 - нанят;
// -5 (сам себя), -4 (у работника есть наниматель), -12 (наниматель сам наёмник),
// -1 (уже в бригаде), -2 (наниматель в бригаде работника), -3 (нет лицензий),
// -6 (не хватает денег на аванс и тягач).
int32 HirePlayer(PlayerId employer, PlayerId employee);

// 0x4776A0 - ставка оплаты наёмного
// водителя: цена его техники / 1024 с надбавкой за долю рынка главного игрока.
double GetPlayerPayRate(const AI_Player& ai);

// 0x4772C0 - уволить employee из фирмы employer. Возврат: 0 - успех,
// -5 (сам себя), -8 (бригада пуста), -4 (у работника нет нанимателя), -1 (не
// в этой бригаде). flags - kFire*.
enum : int32 {
    kFireKeepTractorValue = 0x1 // не переносить стоимость тягача между работником и фирмой
};
int32 FirePlayer(PlayerId employer, PlayerId employee, int32 flags);
