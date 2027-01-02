#pragma once
#include "game/items/TrashItem.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockBase;
class BlockContainer;
class ColPoint;
class Renderer;
class Sound;
class TheGame;
class Vehicle;

// Колбэк "сноса" придорожного предмета: начисление и рассылка по сети либо пустая
// заглушка, если фабрика прислала nullptr. Аргументы - машина, снёсшая предмет, и
// значение из параметров формы попадания.
using TrashSpawnCallback = void (*)(Vehicle*, double);

// Придорожный предмет без бокса, живой класс ветки (0xE48). Четыре конструктора -
// обёртки над ctor'ами TrashItem плюс общий хвост InitSpawn.
// Три vtable: Task-сторона 0x64F198, блочная 0x64F14C, ListItem-сторона 0x64F148;
// от таблиц TrashItem отличаются слотами 0, 5 (OnPhysics), 40 (OnContact), 44 (OnNetHit),
// 49 (ReceiveNetMessage) и блочным 12 (Render).
class TrashItemAnm : public TrashItem {
public:
    // 0xDF8 - машина, последней задевшая предмет (слот 40 запоминает её по кукам
    // контакта); при сносе она уходит в рассылку и колбэк, затем обнуляется.
    Vehicle* mKnocker {};
    // 0xDFC - комната спавна: InitSpawn кладёт mBlockA, OnPhysics отдаёт её в
    // SetPoseSafe вместе с mSpawnPose.
    BlockBase* mSpawnRoom {};
    // 0xE00 - поза спавна, поднятая на 10 единиц вдоль gWorldUp
    // (mPosMatrixA * Translation(gWorldUp * 10)).
    Matrix mSpawnPose;
    // Значения mSpawnState
    enum : int32 {
        kSpawnNone = 0,
        // Запрошен возврат на место спавна, слот 5 его исполняет
        kSpawnReturnPending = 1,
        kSpawnReturned      = 2,
    };
    // 0xE30 - состояние "сноса"; пока не kSpawnNone, сетевой удар игнорируется.
    int32 mSpawnState {kSpawnNone};
    // 0xE34 - звук "ovation1Sound" из реестра именованных ресурсов; ресурсом владеет
    // реестр, деструктор его не освобождает.
    Sound* mSound {};
    // 0xE38 - временный блок-эффект сноса; OnPhysics гасит его через 2 секунды и зануляет поле.
    BlockContainer* mEffect {};
    // 0xE3C - время постановки mEffect (gViewProvider->mTimePassed)
    float mEffectTime {};
    // 0xE40 - колбэк "снесли предмет"
    TrashSpawnCallback mSpawnCallback {};

    // Каждый ctor форвардит первые аргументы в парный ctor TrashItem и зовёт InitSpawn
    // с последним аргументом (колбэком).

    // 0x52E1C0 - хозяин, поза матрицей.
    TrashItemAnm(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode, TrashSpawnCallback callback);
    // 0x52E360 - хозяин, поза у узла.
    TrashItemAnm(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode, TrashSpawnCallback callback);
    // 0x52E2A0 - гость, поза матрицей.
    TrashItemAnm(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode, TrashSpawnCallback callback);
    // 0x52E410 - гость, поза у узла.
    TrashItemAnm(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode, TrashSpawnCallback callback);

    // Слот 5, 0x52E5D0 - возврат на место спавна по запросу, гашение эффекта сноса
    // через 2 секунды, шаг базы.
    void OnPhysics() override;

    // Блочный слот 12, 0x52E6B0 - форвардер в TrashItem::Render.
    int Render(int renderFlags, Renderer* renderer) override;

    // Слот 40, 0x52E910 - удар о форму с параметрами "снос" (2, 2, значение, имя
    // эффекта) при запомненной машине сносит предмет; удар о машину запоминает её.
    void OnContact(ColPoint* contact) override;

    // Слот 44 (сетевой приёмник удара), 0x52E690
    void OnNetHit(void* msg) override;

    // Слот 49 (приём сетевого сообщения), 0x52E8C0
    int ReceiveNetMessage(void* msg) override;

private:
    // 0x52E4F0 - общий хвост четырёх конструкторов: запомнить комнату и приподнятую
    // позу спавна, сбросить состояние, поднять звук из реестра ресурсов.
    void InitSpawn(TrashSpawnCallback callback);

    // 0x52E860 - снос по сети: {владелец машины, значение, длина имени, имя эффекта}.
    void ApplyNetHitBlock(void* data);

    // 0x52E760 - разослать снос: блок 0x78 {mNetMessageId, 10, владелец машины,
    // значение, длина имени, имя эффекта}.
    void BroadcastKnockdown(Vehicle* knocker, float value, const char* effectName);

    // 0x52E6E0 - снос на месте: колбэк для локальной машины, звук, блок эффекта
    // effectName и время его постановки.
    void ShowKnockdown(Vehicle* knocker, float value, const char* effectName);
};
