#pragma once
#include "game/items/ItemBenzo.h"
#include "game/items/ItemMine.h"
#include "game/items/ItemNode.h"
#include "game/items/ItemPin.h"
#include "game/items/ItemRadar.h"
#include "game/items/ItemTrap.h"

class TheGame;

// Четыре предмета, которые CreateVehicle раскладывает по миру из записей реестра
// модулей: классы записей 1 (мина), 2 (шипы), 3 (радар) и 4 (канистра). Все -
// прямые наследники ItemNode, собственные поля заполняет CreateVehicle.
// Деструкторы пишут состояние предмета обратно в ту же запись реестра.
// ItemTrap - общая база мины и шипов.

// Дескриптор предмета (VrStateObj::mPayload классов 1, 2 и 4), 0x4C. Пишут
// регистрация anmobj-блока и деструкторы предметов (SetObjData).
struct ItemSpawnRecord {
    int32 mId;                // 0x00 - id записи
    int32 mState;             // 0x04 - состояние предмета (у канистры - маска колонок)
    int32 mIsOutsidePlayback; // 0x08 - 1, если не идёт воспроизведение реплея
    char mBlockName[0x20];    // 0x0C - имя блока-контейнера предмета (strncpy 31)
    char mKeyName[0x20];      // 0x2C - имя ключевого узла (оно же копируется в предмет)
};

// Дескриптор радара (класс 3): третьего поля нет, остальные сдвинуты на dword вниз
// относительно ItemSpawnRecord.
struct RadarSpawnRecord {
    int32 mId;                // 0x00 - id записи
    int32 mIsOutsidePlayback; // 0x04 - 1, если не идёт воспроизведение реплея
    char mBlockName[0x20];    // 0x08
    char mKeyName[0x20];      // 0x28
};

// 0x56F1A0 - маска взорванных колонок заправки по id модуля, -1 без объекта.
int32 GetBenzoBlownMask(int32 vrId);

// 0x6F3410 - чит MINESOFF: мины не срабатывают и не рисуются.
extern int32 gMinesOff;

// 0x569310 - записать состояние мины в реплей (блок 0x3BC).
void RecordMineState(int32 vrId, int32 state);
static_assert(offsetof(ItemSpawnRecord, mKeyName) == 0x2C, "ItemSpawnRecord::mKeyName");
static_assert(offsetof(RadarSpawnRecord, mKeyName) == 0x28, "RadarSpawnRecord::mKeyName");
