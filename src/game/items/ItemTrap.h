#pragma once
#include "game/items/ItemNode.h"

class TheGame;

// База классов записей 1 и 2, 0x1A0.
class ItemTrap : public ItemNode {
public:
    // Значения mState
    enum : int32 {
        kTrapInactive  = 0,
        kTrapArmed     = 1,
        kTrapTriggered = 2,
        kTrapSpent     = 3
    };

    BlockBase* mKeyBlock {};     // 0x160 - ключевой узел ("MineKey"/"PinKey")
    int32 mRecordId {};          // 0x164 <- ItemSpawnRecord::mId
    int32 mIsOutsidePlayback {}; // 0x168 <- ItemSpawnRecord::mIsOutsidePlayback
    double mTriggerTime {};      // 0x170 - mTimePassed игры на первом тике мины
    char mKeyName[0x20] {};      // 0x178 <- ItemSpawnRecord::mKeyName (strcpy)

    int32 GetState() const { return mState; }
    // Состояние - номер списка ключевого узла; ключевой узел задаётся раньше состояния
    void SetState(int32 state) {
        mState = state;
        mModelState.SetList(mKeyBlock, state);
    }

    ItemTrap(TheGame* game, BlockBase* container, BlockBase* anmObj);

    // 0x573BA0 / 0x5739E0 - записать состояние в реестр модулей (0x4C байт).
    ~ItemTrap() override;

    // Блочный слот 12, 0x5738F0 - не рисовать при чите MINESOFF.
    int Render(int renderFlags, Renderer* renderer) override;
    void Collect(int renderFlags, RenderCollector& collector) override;
    // Блочный слот 13, 0x573940 - не сталкиваться при MINESOFF; попадание
    // кладёт id записи в mValues[0] формы.
    int ProcessColPoint(int flags, ColPoint& point) override;

private:
    int32 mState {}; // 0x198 <- ItemSpawnRecord::mState
};
