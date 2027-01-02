#pragma once
#include "core/DoubleLinkedNode.h"
#include "game/items/ItemNode.h"

class TheGame;

// Предмет, о рождении которого объявлено по сети (0x178). Собственных виртуалов не
// добавляет: обе таблицы (Task-сторона 0x651C34, блочная 0x651BE8) отличаются от
// таблиц ItemNode только слотом 0.
class NetItem : public ItemNode {
public:
    // 0x160 - узел, которым предмет зарегистрирован в списке записей игры (у хозяина -
    // SyncGame+0x206C, у гостя - SyncGame+0x1F28); род записи 1, данные - BlockAnmObj::mSpace
    DoubleLinkedNode* mSpaceSyncNode {};
    // 0x164 - второй узел того же списка, с колбэком: у хозяина payload 0x14 байт
    // (генерирует), у гостя 0x40 (применяет)
    DoubleLinkedNode* mRoomSyncNode {};
    // 0x168 - у хозяина пуст, у гостя - третий узел списка (род 2, данные - сам предмет)
    DoubleLinkedNode* mGuestItemNode {};
    // 0x16C - сетевой идентификатор предмета: у хозяина либо "серверный" из mVrIndex,
    // либо свежий из пула игры; у гостя - пришедший снаружи
    int32 mNetId {};
    // 0x170 - счётчик выданных номеров узлов: Vehicle::SetupFromTechData
    // забирает текущее значение в mNetVehIn.mNetRecordId и инкрементирует
    int32 mNextSyncId {};
    // 0x174 - 0 = состоянием предмета правит локальная физика,
    // != 0 = оно приходит извне (сетевой пир либо реплей)
    int32 mIsGuest {};

    // 0x5C5F20 - база ItemNode, при mode == 1 подмена контейнера и матрицы (корень
    // дерева блока и матрица его BlockSpace), затем RegisterOnNet с кодом пакета 900
    // либо 903. taskId - номер, который уходит в пакет рождения предмета.
    NetItem(TheGame* game, BlockBase* container, BlockBase* anmObj, uint32 phases, int32 taskId, float nodeRadius, int32 a7, Matrix pose, const char* name, int32 mode);

    // 0x5C6130 - гостевой конструктор предмета, о котором объявили извне (сетевой пир
    // либо реплей): без подмены контейнера и позы и без пакетов "предмет родился",
    // вместо RegisterOnNet - RegisterAsGuest. На месте имени у хозяйского ctor'а здесь
    // netId.
    NetItem(TheGame* game, BlockBase* container, BlockBase* anmObj, uint32 phases, int32 taskId, float nodeRadius, int32 a7, Matrix pose, int32 netId, int32 mode);

    // 0x5C5BF0 - сетевая регистрация предмета: выдача netId, два узла в списке
    // SyncGame+0x206C и пара пакетов "предмет родился" (немедленный + отложенный).
    // Заполняет mVrIndex базы и поля 0x160..0x177. a7 и name не используются.
    void RegisterOnNet(TheGame* game, BlockBase* container, BlockBase* anmObj, int32 taskId, float nodeRadius, int32 a7, Matrix pose, const char* name, int32 blockType);

    // 0x5C6040 - регистрация гостевого предмета. Отличия от RegisterOnNet:
    //   * netId приходит аргументом;
    //   * гейта живости нет - тело отрабатывает всегда;
    //   * узлов три, и все идут в SyncGame::mNetSyncRegistry;
    //   * колбэк узла применяет присланный payload (размер 0x40);
    //   * mIsGuest = 1, пакетов "предмет родился" нет.
    // На выходе mNextSyncId == netId + 3, как у RegisterOnNet: от этого зависит
    // mNetVehIn.mNetRecordId в Vehicle::SetupFromTechData.
    void RegisterAsGuest(TheGame* game, int32 netId);

    // 0x5C61D0 - снос трёх регистрационных узлов и объявление "предмет умер" по сети
    // (два пакета).
    ~NetItem() override;
};
