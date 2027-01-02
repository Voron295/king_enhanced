#pragma once
#include "game/items/ItemNode.h"

class TheGame;

// Класс записи 3 - радар, 0x1A0. Таблицы 0x64FFEC / 0x64FFA0. Состояние при
// создании всегда kRadarIdle.
class ItemRadar : public ItemNode {
public:
    // Значения mState
    enum : int32 {
        kRadarIdle  = 0,
        kRadarAlarm = 1
    };

    BlockBase* mKeyBlock {}; // 0x160 - узел "RadarKey" внутри "AnmObj0003"
    int32 mRecordId {};      // 0x164 <- RadarSpawnRecord::mId
    double mAlarmTime {};    // 0x170 - момент срабатывания (mTimePassed игры), пишет HandleGameplayEvent
    char mKeyName[0x20] {};  // 0x178 <- RadarSpawnRecord::mKeyName (strcpy)
    // Последнее разосланное состояние: OnWorld шлёт idle в реплей и сеть один раз за переход
    int32 mSentState {kRadarIdle};

    ItemRadar(TheGame* game, BlockBase* container, BlockBase* anmObj);

    // 0x573820 - записать состояние в реестр модулей (0x48 байт).
    ~ItemRadar() override;

    // Слот 5, 0x5737A0 - через 3 с после срабатывания сбросить радар.
    void OnWorld() override;

    int32 GetState() const { return mState; }
    // Состояние - номер списка ключевого узла; ключевой узел задаётся раньше состояния
    void SetState(int32 state) {
        mState = state;
        mModelState.SetList(mKeyBlock, state);
    }

private:
    int32 mState {}; // 0x198 - kRadarAlarm ставит HandleGameplayEvent
};
