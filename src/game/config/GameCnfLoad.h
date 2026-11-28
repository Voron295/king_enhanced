#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h" // элемент gAiTypeDescriptors
#include "math/dVector3.h"

#include <vector>

// game.cnf - конфиг сценария уровня, лежит в каталоге уровня рядом с mod_*.sch;
// в поставке их три: ENV (кампания), MENV (гонки), MTR (trial).
// Файл - один список секций вида (<ключ> <значения>):
//   ((playertypes (live 1 "ZilR" 1) (aitruck 50) (police 15) (mafia 8) (dumb 70) (ghost 25))
//    (startposition -3020 -4625 20)
//    (forsale 25) (forsale_stolen 5) (forsale_used 5) (forhire 20)
//    (missions 10) (fuel 10) (semitrailers 28) (containers 10) (parkings 40)
//    (scenario races))

// 0x409460
void LoadGameCnf();

// Глобалы, которые пишет game.cnf; сбрасывает их ResetAllGameArrays.

// (startposition x y z) - точка появления игрока на уровне.
inline dVector3 gLevelStartPos = {-2.25e+03, 0.0, 0.0}; // 0x68B9C0

// Лимиты числа игроков по роли (индекс - код роли: 1 live, 2 aitruck, 5 police, 6 mafia,
// 7 dumb, 8 ghost, 9 dealer) из секции (playertypes ...); с ними сверяется спавн.
inline std::vector<int32> gAiTypeCounts; // 0x68CF48

// Скриптовые дескрипторы тех же ролей (индекс тот же) из секции (playertypes ...);
// читает scheme-фабрика createNewPlayer.
inline std::vector<SchemePairPtr> gAiTypeDescriptors; // 0x68A860

// Опорная точка активности AI: changeLanes трогает только машины ближе 100 ед.
// game.cnf кладёт сюда стартовую позицию, дальше точку двигает updateWorld.
inline dVector3 gAiActivityCenter = {0.0, 0.0, 0.0}; // 0x68BAD0

// (scenario races|trial): 0 карьера (секции нет), 1 races, 2 trial.
inline int32 gGameMode = 0; // 0x68D1A8

enum : int32 {
    kGameModeCareer = 0,
    kGameModeRaces  = 1,
    kGameModeTrial  = 2
};

// Витрины дилеров: новые, б/у, краденые; лимиты кладёт game.cnf.
struct DealerStock {
    int32 mKind;   // 0x00 - 0 новые, 1 б/у, 2 краденые
    int32 mOnSale; // 0x04 - сколько записей рода 9 сейчас выставлено
    int32 mLimit;  // 0x08 - сколько выставлять (секции game.cnf)
    int32 mTotal;  // 0x0C - счётчик выставленных за сессию
};

VALIDATE_SIZE(DealerStock, 0x10);

enum DealerStockKind {
    kDealerStockNew    = 0,
    kDealerStockUsed   = 1,
    kDealerStockStolen = 2
};

inline DealerStock gDealerStocks[3] = {{-1, 0, 0, 0}, {-1, 0, 0, 0}, {-1, 0, 0, 0}}; // 0x68CEF0

// Лимиты витрин, их пишет загрузчик game.cnf.
static int32& gCarsForSaleCount       = gDealerStocks[kDealerStockNew].mLimit;
static int32& gCarsForSaleCountUsed   = gDealerStocks[kDealerStockUsed].mLimit;
static int32& gCarsForSaleCountStolen = gDealerStocks[kDealerStockStolen].mLimit;

// Аренда - отдельный глобал, к массиву витрин НЕ относится.
inline int32 gCarsForHireCount = 0; // 0x68D170

// (live <кол-во> "<техника>" <id>): техника главного игрока, если override-имя пусто.
inline char gLivePlayerVehicleName[0x80] = "RenaultL"; // 0x66C60C
inline int32 gLivePlayerVehicleId        = 0;          // 0x68D168

// Квоты наполнения мира: сколько штук разложить по pos-узлам (не текущие счётчики).
inline int32 gSpawnCountFuel         = 0; // 0x68A9AC
inline int32 gSpawnCountContainers   = 0; // 0x68A984
inline int32 gSpawnCountSemitrailers = 0; // 0x68CF74
inline int32 gSpawnCountMissions     = 0; // 0x68D0C0
inline int32 gSpawnCountParkings     = 0; // 0x68BB74
