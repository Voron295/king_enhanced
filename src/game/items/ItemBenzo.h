#pragma once
#include "game/items/ItemNode.h"

class TheGame;

// Класс записи 4 - канистра, 0x1A8. Таблицы 0x64FF70 / 0x64FF24.
class ItemBenzo : public ItemNode {
public:
    BlockBase* mKeyBlock {};  // 0x160 - "BenzoKey"  внутри "AnmObj0004"
    BlockBase* mKey0Block {}; // 0x164 - "Benzo0Key" внутри "AnmObj0004"
    BlockBase* mKey1Block {}; // 0x168 - "Benzo1Key" внутри "AnmObj0004"
    BlockBase* mKey2Block {}; // 0x16C - "Benzo2Key" внутри "AnmObj0004"
    int32 mRecordId {};       // 0x170 <- ItemSpawnRecord::mId
    char mKeyName[0x20] {};   // 0x180 <- ItemSpawnRecord::mKeyName (strcpy)
    // Поля mBlownMask: по kPumpBits бит на колонку 0..2
    enum : int32 {
        kPumpBits  = 2,
        kPumpMask  = 0x3,
        kPumpBlown = 1,
        kPumpBurnt = 2,
        kPump0Mask = kPumpMask,
        kPump1Mask = kPumpMask << kPumpBits,
        kPump2Mask = kPumpMask << (2 * kPumpBits),
    };
    int32 mBlownMask {}; // 0x1A0 <- ItemSpawnRecord::mState

    ItemBenzo(TheGame* game, BlockBase* container, BlockBase* anmObj);

    // Заправка записи реестра модулей; nullptr, пока её модуль выгружен
    static ItemBenzo* FromVrIndex(int32 vrIndex);

    // 0x573690 - записать состояние в реестр модулей (0x4C байт).
    ~ItemBenzo() override;

    // Слот 5, 0x573660 - только перепланировать себя.
    void Process() override;
    // Блочный слот 8, 0x5735C0 - выставить списки узлов по маске и отдать
    // колбэку только себя.
    int TraverseTree(BlockVisitCallback callback, void* data) override;
    // Блочный слот 12, 0x573520.
    int Render(int renderFlags, Renderer* renderer) override;

    // Списки четырёх ключевых узлов по mBlownMask (общая часть слотов 8 и 12).
    void ApplyBlownMask();
};
