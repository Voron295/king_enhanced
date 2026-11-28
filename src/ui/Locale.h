#pragma once

#include "core/common.h"

// Индексы строк mess.txt; имена - по тексту строки
enum LocaleStringId : int32 {
    kStrInternalError         = 0,
    kStrInstallRequired       = 1,
    kStrSetupRequired         = 2,
    kStrLapsPassed            = 3, // "Пройдено кругов : %d из %d."
    kStrRouteOrderBroken      = 4,
    kStrStartOver             = 5,
    kStrCheckpoint            = 6,
    kStrWaitClientsLoad       = 7,
    kStrWaitServerLoad        = 8,
    kStrCallFee               = 9,  // "ПЛАТА ЗА ВЫЗОВ $%d"
    kStrRepairFee             = 10, // "ПЛАТА ЗА РЕМОНТ $%d"
    kStrRefuelFee             = 11, // "ПЛАТА ЗА ЗАПРАВКУ $%d"
    kStrNotEnoughMoney        = 12,
    kStrDisk1NotFound         = 13,
    kStrOnRoad                = 14,
    kStrHelp                  = 16,
    kStrReturn                = 17,
    kStrBuy                   = 18,
    kStrInfo                  = 19,
    kStrRating                = 20,
    kStrMapZoomHide           = 21,
    kStrCamFar                = 22,
    kStrCamNear               = 23,
    kStrCamRight              = 24,
    kStrCamLeft               = 25,
    kStrOutsideCamera         = 26,
    kStrWipers                = 29,
    kStrHorn                  = 30,
    kStrFullThrottle          = 31,
    kStrReverseGear           = 32,
    kStrGearDown              = 35,
    kStrGearUp                = 36,
    kStrHandbrake             = 37,
    kStrBrake                 = 38,
    kStrAccel                 = 39,
    kStrSteerRight            = 40,
    kStrSteerLeft             = 41,
    kStrCrashed               = 43, // "Произошел сбой."
    kStrResolutionUnsupported = 44,
    kStrSetMode1024           = 45,
    kStrNoTextureMemory       = 46,
    kStrNoTextureMemory2      = 47, // "на вашем видео-адаптере"
    kStrDriver                = 48,
    kStrUnlicensed            = 49, // "У ВАС НЕ ЛИЦЕНЗИОННАЯ"
    kStrUnlicensed2           = 50, // " ВЕРСИЯ ИГРЫ "
    kStrStopVehicleNow        = 54,
    kStrStopOrWeShoot         = 55,
    kStrUnloading             = 56,
    kStrLoadUnloadHint        = 57, // "Для загрузки/выгрузки используйте плюс/минус"
    kStrBuyHint               = 58, // "Для покупки нажмите плюс"
    kStrLoadingWarehouse      = 60,
    kStrLights                = 62,
    kStrIgnition              = 63,
    kStrSemitrailer           = 64,
    kStrPager                 = 65,
    kStrMyCompany             = 66,
    kStrServerNotFound        = 67,
    kStrConnectionError       = 68,
    kStrWeightTons            = 70, // "%.2fт"
    kStrVolumeM3              = 71, // "%.2fм3"
    kStrHireHint              = 72, // "Для найма нажмите плюс"
    kStrStopNeedTalk          = 73,
    kStrPleaseWait            = 74,
    kStrConnectedPleaseWait   = 75,
    kStrWaitAllPlayers        = 76,
    kStrEnterServerAddress1   = 77,
    kStrEnterServerAddress2   = 78,
    kStrEnterServerAddress3   = 79,
    kStrEnterServerPhone      = 80,
    kStrMovie                 = 81, // "фильм"
    kStrHighLowBeam           = 84,
    kStrEmpty                 = 85, // "ПУСТО"
    kStrYourSum               = 86, // "ВАША СУММА $%d"
    kStrForbiddenZone         = 87,
    kStrRing                  = 88, // "Кольцо"
    kStrPosition              = 89,
    kStrTimeLeft              = 90,
    kStrAutoGearbox           = 91, // "АКПП  %c"
    kStrManualGearbox         = 92, // "КПП  %c"
    kStrKmh                   = 93,
    kStrRpm100                = 94, // "x100 об/м"
    kStrOf                    = 95, // "из"
    kStrChangePlayerName      = 96,
    kStrGearKeysHint          = 97, // "N 1-9 скор."
    kStrReady                 = 98,
    kStrNotReady              = 99,
    kStrFireSystem            = 100,
    kStrLicenses              = 101,
    kStrMonitorToggle         = 102,
    kStrQuickSaveName         = 103, // "Б.СОХР"
    kStrQuickSave             = 104,
    kStrQuickLoad             = 105,
    kStrRadio                 = 106,
    kStrPhoto                 = 107,
    kStrPause                 = 108,
    kStrStolen                = 109,
    kStrUsed                  = 110,
    kStrNobody                = 111, // "НИКОГО НЕТ"
    kStrRadioPolice           = 112, // далее мафия, соперник, продавец, другой водитель
    kStrOutOfFuel             = 117,
    kStrPressSpaceIgnition    = 118,
    kStrSoldUsedCar           = 119, // "Вам продали подержанную машину"
    kStrVideoModeWarn1        = 120,
    kStrVideoModeWarn2        = 121,
    kStrVideoModeWarn3        = 122,
    kStrVideoModeSet          = 123,
    kStrSaveQuestion          = 124,
    kStrRestoreIn             = 125, // "Восстановление через %d сек."
    kStrIgnoreChange          = 126,
    kStrClickToRebind         = 170,
    kStrStopForService        = 306,
    kStrConnectionLost        = 309,
};

// 0x5D2DC0 - локализованная строка по индексу; вне [0, 1000) - nullptr
const char* GetLocaleString(int id);

// 0x7200A0 - строка версии игры
extern char gGameVersion[0x40];

// 0x5D2E30 - запомнить строку версии игры в глобальный буфер
void SetGameVersion(const char* version);
