#pragma once
#include "core/common.h"
#include "game/ai/VehicleId.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// evehicles.sch - реестр типов техники, которую спавнит AI. Запись связывает
// scheme-имя (FIAT_1, RENAULT_TRACTOR1, ...) с gTechData по имени узла машины:
//     ( vehicle <scheme-имя> "<имя узла техники>" <вариант> <род> <роли>
//       <цена> <мощность> ( <совместимые полуприцепы> ) [<цистерна>] )
// <роли> - символ или список символов. Последний элемент есть только у цистерн.
class EVehicle {
public:
    // Род техники (mKind).
    enum Kind {
        kCar         = 1, // car
        kLorry       = 2, // lorry
        kTractor     = 3, // tractor
        kSemitrailer = 4, // semitrailer
    };

    // Код роли в mRoles.
    enum Role {
        kRoleNone    = 0, // none
        kRoleTrucker = 2, // trucker
        kRolePolice  = 5, // police
        kRoleMafia   = 6, // mafia
        kRoleDumb    = 7, // dumb    (фоновый трафик)
        kRoleGhost   = 8, // ghost
        kRoleDealer  = 9, // dealer
    };

    EVehicle() = default;

    int32 mIndex {-1}; // 0x00  собственный индекс записи в реестре
    // Ставится только у цистерн (необязательный последний элемент записи).
    int32 mIsTank {};            // 0x04
    SchemeValue mSchemeName;     // 0x08  символ-идентификатор (FIAT_1, ...)
    std::vector<char> mTechName; // 0x14  имя узла техники ("Fiat") - ключ поиска
                                 //       в gTechData[].mCarNode
    int32 mKind {-1};            // 0x20  Kind
    std::vector<int32> mRoles;   // 0x24  коды Role (список либо один элемент)
    double mPrice {};            // 0x30
    // Мощность двигателя (л.с.). У полуприцепов в конфиге заполнитель 101.
    double mEnginePower {};         // 0x38
    int32 mTechIndex {-1};          // 0x40  индекс записи gTechData (проставляет
                                    //       загрузчик по совпадению mTechName)
    int32 mColorId {-1};            // 0x44  номер варианта окраски (пара
                                    //       (mTechName, mColorId) уникальна)
    std::vector<char> mDisplayName; // 0x48  отображаемое имя из vd.sch
    SchemePairPtr mTrailerNames;    // 0x54  scheme-имена совместимых полуприцепов
                                    //       как есть (cons-дерево)
    std::vector<int32> mTrailerIds; // 0x60  они же в индексах реестра
    // Счётчик зарегистрированных игроков с этой техникой.
    int32 mSpawnCount {}; // 0x6C
    // Множитель веса при случайном выборе полуприцепа для раскладки по миру:
    // домножается на 0.75 при каждом выборе типа, чтобы мир не заполнялся
    // одинаковыми прицепами.
    double mSpawnWeight {1.0}; // 0x70
};

inline std::vector<EVehicle*> gEVehicles; // 0x68CFF8

// Параллельный реестру флаг "техника ещё свободна для гоночного жребия",
// индекс - EVehicle::mIndex. Взводится на старте гонки или trial.
inline std::vector<uint8> gVehicleAvailableForRace; // 0x68A880

// Средняя удельная грузоподъёмность парка (т/м³).
inline double gAverageLoadPerVolume = 0.0; // 0x68D1A0

// 0x42EC50 - прочитать evehicles.sch каталога уровня.
void LoadEVehiclesFromScheme();

// 0x430490 - mTrailerNames каждой записи в индексы реестра mTrailerIds.
// Вызывается после разбора всех конфигов уровня.
void EVehicle_ResolveTrailerIds();

// 0x4306E0 - посчитать gAverageLoadPerVolume.
void EVehicle_ComputeAverageLoadPerVolume();

// 0x41BB10 - грузоподъёмность и объём кузова записи реестра. index == -1 -
// нули.
void EVehicle_GetLoadAndVolume(int32 index, double* outLoad, double* outVolume);

// 0x41BAA0 - прибавляет к выходам: у не-полуприцепа грузоподъёмность, у
// не-тягача объём кузова.
void EVehicle_AccumLoadAndVolume(int32 index, double* outLoad, double* outVolume);
