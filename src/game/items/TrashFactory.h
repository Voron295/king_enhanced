#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <stddef.h>

class BlockBase;
class BlockContainer;
class TheGame;
class VrStateObj;

// Фабрики придорожных объектов и общие функции кластера для обеих веток (с боксом и
// без): разговор с VR-реестром и таблицей техданных.

// VR-запись придорожного объекта, 0x9C байт. Пишет деструктор предмета (~TrashItem,
// ~TrashBox) через ModuleRegistry::SetObjData, читает TrashBoxLoadTB и раздаёт поля
// в аргументы фабрик.
struct TrashVrRecord {
    int32 mAoNumberTech;      // +0x00 - "класс+номер" техники
    int32 mSubNum;            // +0x04
    int32 mGuest;             // +0x08 - NetItem::mIsGuest (1 = состояние извне)
    int32 mActivate;          // +0x0C - MovingItem::mIsAwake (загрузчик по нему зовёт Activate)
    int32 mNetId;             // +0x10 - ветка без бокса пишет 0, а загрузчик отдаёт поле гостю как netId
    Vector3 mVelocity;        // +0x14
    Vector3 mAngularVelocity; // +0x20
    Matrix mPose;             // +0x2C - копия mPosMatrixA
    char mRoomName[32];       // +0x5C - имя блока GetBlock() (strncpy 31 байт: хвост не инициализирован)
    char mNodeName[32];       // +0x7C - имя блока-модели встроенного BlockAnmObj
};
VALIDATE_SIZE(TrashVrRecord, 0x9C);
static_assert(offsetof(TrashVrRecord, mVelocity) == 0x14, "TrashVrRecord::mVelocity");
static_assert(offsetof(TrashVrRecord, mPose) == 0x2C, "TrashVrRecord::mPose");
static_assert(offsetof(TrashVrRecord, mRoomName) == 0x5C, "TrashVrRecord::mRoomName");
static_assert(offsetof(TrashVrRecord, mNodeName) == 0x7C, "TrashVrRecord::mNodeName");

// 0x52EAE0 - "класс+номер" техники -> индекс в gTechDataAdd. Шесть диапазонов по
// границам gTechAddClassFirst[0..5]: 1..30 -> [0], 31..40 -> [1], 41..50 -> [2],
// 51..60 -> [3], 61..80 -> [4], 81..90 -> [5]; всё остальное (в т.ч. <= 0) -> 0.
int32 GetNumberTechFromAO(int32 aoNumberTech);

// 0x52EA30 - обратное: индекс gTechDataAdd -> "класс+номер". Вне всех диапазонов - 0.
int32 GetAONumberFromTech(int32 techIndex);

// 0x4E1FB0 - создать придорожный объект по "классу+номеру" техники:
//   numberTech в [gTechAddClassFirst[0], [3])  -> TrashBox        (0x2550)
//   numberTech == gTechAddClassFirst[3]        -> TrashItemAnm    (0x0E48)
//   numberTech в [gTechAddClassFirst[4], [5])  -> TrashBoxWear    (0x2550)
//   иначе                                      -> ничего, только лог ошибки
// atNode == 1 -> ctor "@узлу" (поза берётся у узла), иначе -> ctor "@матрице".
// Возврат - новый объект либо nullptr (тогда пишется вторая диагностика).
void* CreateHostTrash(TheGame* game, BlockBase* poseRoot, BlockContainer* anmObj, const Matrix* pose, int32 aoNumberTech, int32 subNum, int32 atNode);

// 0x4E2260 - зеркало хозяйской фабрики для предмета, о рождении которого объявили
// извне: у каждого ctor'а один лишний аргумент (netId). Развилка по atNode
// трёхзначная: 1 -> "@узлу", 0 -> "@матрице", любое другое значение - диагностика и
// nullptr; у хозяина всё, что != 1, идёт "@матрице".
void* CreateGuestTrash(TheGame* game, BlockBase* poseRoot, BlockContainer* anmObj, const Matrix* pose, int32 aoNumberTech, int32 subNum, int32 netId, int32 atNode);

// 0x52EB60 - звено цепочки ModuleRegistry::mLoadCb для записей класса 2 (mId в
// [200000, 299999]) - придорожные объекты. Прежнее звено (gTrashBoxPrevLoadCb)
// получает запись первым. Возврат: 1 - запись обработана, 0 - не наша либо провален
// санитарный гейт, иначе - результат прежнего звена.
int TrashBoxLoadTB(VrStateObj* rec, int flags);
// 0x52EE10 - звено mUnloadCb для записей класса 2.
int TrashBoxUnloadTB(VrStateObj* rec, int flags);
