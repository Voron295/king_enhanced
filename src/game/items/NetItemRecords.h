#pragma once
#include "core/common.h"

#include <stddef.h>
#include <string.h>

// Сетевые записи кластера предметов: один формат на отправителя
// (NetItem::RegisterOnNet, ~NetItem) и приёмник (ItemSyncGame::ProcessNetMessage,
// типы блоков 900/903/904).

// Запись "предмет родился" (типы блоков 900/903), 250 байт.
// pack(1) обязателен: четыре хвостовых поля стоят по невыровненным смещениям
// 0x82/0x8C/0x96/0xA0. Дыры приёмник не читает, отправитель шлёт их нулями.
#pragma pack(push, 1)
struct NetItemBirthRecord {
    char mModuleName[24];    // +0x00  container->mModule->mModuleName -> первый аргумент слота 56/57
    char mContainerName[24]; // +0x18  container->mName -> второй аргумент
    char mNodeName[24];      // +0x30  anmObj->mName либо имя своего блока -> третий аргумент
    float mPose[12];         // +0x48  Matrix по значению, 12 float
    uint8 mGap78[10];        // +0x78  никем не пишется / не читается
    float mNodeRadius;       // +0x82
    uint8 mGap86[6];         // +0x86  никем не пишется / не читается
    int32 mTaskId;           // +0x8C
    uint8 mGap90[6];         // +0x90  никем не пишется / не читается
    int32 mVrIndex;          // +0x96
    uint8 mGap9A[6];         // +0x9A  никем не пишется / не читается
    int32 mNetId;            // +0xA0
    uint8 mGapA4[86];        // +0xA4  никем не пишется / не читается
};
#pragma pack(pop)

static_assert(sizeof(NetItemBirthRecord) == 250, "NetItemBirthRecord: ровно 250 байт");
static_assert(offsetof(NetItemBirthRecord, mPose) == 0x48, "NetItemBirthRecord::mPose");
static_assert(offsetof(NetItemBirthRecord, mNodeRadius) == 0x82,
    "NetItemBirthRecord::mNodeRadius - `fld dword [ebp+82h]` @0x5C59DB");
static_assert(offsetof(NetItemBirthRecord, mTaskId) == 0x8C,
    "NetItemBirthRecord::mTaskId - `mov eax,[ebp+8Ch]` @0x5C5A55");
static_assert(offsetof(NetItemBirthRecord, mVrIndex) == 0x96,
    "NetItemBirthRecord::mVrIndex - `mov ecx,[ebp+96h]` @0x5C5A5D");
static_assert(offsetof(NetItemBirthRecord, mNetId) == 0xA0,
    "NetItemBirthRecord::mNetId - `mov eax,[ebp+0A0h]` @0x5C5A3C");

// Запись состояния предмета (тип блока 904). В пакет уходит ровно 5 байт -
// хвостовой padding структуры не передаётся.
struct NetItemStateRecord {
    int32 mNetId; // +0x00
    uint8 mAlive; // +0x04
};

static_assert(offsetof(NetItemStateRecord, mAlive) == 4, "NetItemStateRecord::mAlive");

// Размер записи 904 в пакете
inline constexpr int32 kNetItemStateSize = 5;
// Payload узла "комната\0модуль\0" хозяйского предмета
inline constexpr uint32 kNetItemNamePayloadSize = 0x14;

// Имя из поля записи: копируется до нуля, но не дальше поля, результат завершён нулём
template <size_t N, size_t M>
inline void CopyNetName(char (&dst)[N], const char (&src)[M]) {
    static_assert(N > M);
    const size_t length = strnlen(src, M);
    memcpy(dst, src, length);
    dst[length] = '\0';
}
