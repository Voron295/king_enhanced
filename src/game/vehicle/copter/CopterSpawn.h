#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <cstddef>

class TheGame;
class VrStateObj;

// Вход вертолётов и callback стриминга. ModuleRegistry держит одну пару mLoadCb/mUnloadCb,
// поэтому подсистемы выстраиваются в цепочку: каждая при установке сохраняет прежнюю пару
// и зовёт её первой строкой своего callback. На входе в сессию: PreLoadGame ставит CreateVehicle,
// InitCopterCallbacks - Copter_load (сохранив CreateVehicle), затем TrashBox_loadTB.
// Каждая запись реестра идёт TrashBox_loadTB -> Copter_load -> CreateVehicle: порванное звено
// ломает спавн всех машин, а не только вертолётов

// Тип обеих ссылок цепочки; результат callback читается
typedef int (*CopterStreamCallback)(VrStateObj*, int);

// 0x6EF26C / 0x6EF270 - прежняя пара callback, сохранённая InitCopterCallbacks (звено CreateVehicle)
inline CopterStreamCallback gCopterPrevLoadCb   = nullptr;
inline CopterStreamCallback gCopterPrevUnloadCb = nullptr;

// 0x6CF3C0 / 0x6CF3C4 - пара, которую сохранил себе TrashBox_loadTB / TrashBox_unloadTB
inline CopterStreamCallback gTrashBoxPrevLoadCb   = nullptr;
inline CopterStreamCallback gTrashBoxPrevUnloadCb = nullptr;

// 0x67B2B8 - счётчик заведённых вертолётных записей. InitCopterCallbacks и InitHelicopters
// обнуляют его, AddHelicopter получает текущее значение как index, TheGame::OnSessionEnd сбрасывает
inline int32 gHelicopterCount = -1;

// 0x6F2C64 / 0x6F2C68 - ресурсы "shootSound" / "hitgrndSound" из реестра именованных
// ресурсов; тип не установлен, читателя нет
inline void* gShootSound     = nullptr;
inline void* gHitGroundSound = nullptr;

// Запись реестра модулей для класса 300 (вертолёт). Пишут AddHelicopter (первичная заготовка)
// и Vehicle::~Vehicle (снимок при выгрузке), читает Copter_load
struct CopterStateRecord {
    // Индекс записи в gTechData: AddHelicopter кладёт первую запись класса HELICOPTERS
    // (либо 0), ~Vehicle - mTechId машины
    int32 mTechId;
    // Режим поведения вертолёта: AddHelicopter - 11, ~Vehicle - copter->mBehaviourState
    int32 mBehaviourState;
    // Владелец цели: AddHelicopter - 0 (любая разыскиваемая), ~Vehicle - copter->mTarget
    int32 mTargetOwnerId;
    // Гейт ветки Copter_load: 0 - локальный вертолёт (VehicleCopterData и Vehicle), != 0 - сетевой
    // (только Vehicle по узлу). Пишут AddHelicopter (netFlag) и ~Vehicle (task->mIsGuest)
    int32 mNetControlled;
    // Сетевой идентификатор: AddHelicopter (аргумент) и ~Vehicle (NetItem::mNetId)
    int32 mNetId;
    Vector3 mVelocity;        // линейная скорость (санитарный порог 1000)
    Vector3 mAngularVelocity; // угловая скорость (санитарный порог 100)
    Matrix mPose;
    // Радиус стриминга: уходит третьим аргументом ctor вертолёта в mStreamRadius
    float mStreamRadius;
    // Имя блока-комнаты: Copter_load ищет его и отдаёт ctor как mRoom
    char mBlockName[32];
    // Имя блока-модели ("k50" у заготовки); Copter_load его не читает
    char mBlockName2[32];
};
VALIDATE_SIZE(CopterStateRecord, 0xA0);

static_assert(offsetof(CopterStateRecord, mNetControlled) == 0x0C, "CopterStateRecord+0x0C");
static_assert(offsetof(CopterStateRecord, mVelocity) == 0x14, "CopterStateRecord+0x14");
static_assert(offsetof(CopterStateRecord, mAngularVelocity) == 0x20, "CopterStateRecord+0x20");
static_assert(offsetof(CopterStateRecord, mPose) == 0x2C, "CopterStateRecord+0x2C");
static_assert(offsetof(CopterStateRecord, mStreamRadius) == 0x5C, "CopterStateRecord+0x5C");
static_assert(offsetof(CopterStateRecord, mBlockName) == 0x60, "CopterStateRecord+0x60");
static_assert(offsetof(CopterStateRecord, mBlockName2) == 0x80, "CopterStateRecord+0x80");

// 0x5687C0 - завести вертолётную запись в реестре модулей: id = 300000 + index,
// вклад в бюджет видеопамяти - у ресурса "k50_car_cl". Пустое имя комнаты - вывести
// его из дорожных параметров точки
void AddHelicopter(TheGame* game, const char* roomName, const char* moduleName, float x, float y, float z, float memRadius, int32 index, int32 netFlag, int32 netId);

// 0x568AA0 - шесть жёстко прописанных точек вертолёта плюс пара звуковых ресурсов
void InitHelicopters(TheGame* game);

// 0x545170 - callback загрузки экземпляра: обрабатывает только записи класса 300
// (id/100000 == 3 и (id%100000)/1000 == 0), прочее отдаёт прежнему звену цепочки
int Copter_load(VrStateObj* obj, int flags);

// 0x545500 - callback выгрузки: удаляет порождённую машину
int Copter_unload(VrStateObj* obj, int flags);

// 0x4E06E0 - встроить вертолётное звено и звено TrashBox в цепочку callback реестра
// и, если это не мультиплеер и не проигрывание реплея, разложить шесть вертолётов
void InitCopterCallbacks(TheGame* game);
