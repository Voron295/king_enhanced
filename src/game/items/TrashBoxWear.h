#pragma once
#include "game/items/TrashBox.h"

// Придорожный объект с боксом и износом: после удара остаются следы повреждения.
// Фабрики выбирают его по классу техники [gTechAddClassFirst[4], gTechAddClassFirst[5]).
// Собственных полей нет, размер тот же 0x2550; класс существует ради vtable и
// таблицы зон повреждения (BuildWearRecords).
// Три vtable: Task-сторона 0x64EDF0, блочная 0x64EDA4, ListItem-сторона 0x64EDA0;
// от таблиц TrashBox отличаются слотами 0, 41 (ApplyImpulse), 58 (ApplyWearRecords)
// и блочными 12 (Render) и 13 (ProcessColPoint).
class TrashBoxWear : public TrashBox {
public:
    // Каждый ctor форвардит аргументы в парный ctor TrashBox и зовёт
    // BuildWearRecords(&mWearRecords, &mWearRecordCount).

    // 0x52D2D0 - хозяин, поза у узла.
    TrashBoxWear(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode);
    // 0x52D400 - хозяин, поза матрицей.
    TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode);
    // 0x52D370 - гость, поза у узла.
    TrashBoxWear(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode);
    // 0x52D4A0 - гость, поза матрицей.
    TrashBoxWear(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode);

    // Слот 41, 0x52D560 - вызов тела базы на том же this.
    void ApplyImpulse(Vector3* dir, Vector3* impulse) override;

    // Слот 58, 0x52D540 - износ отдан свободной функции модуля машин: база крутит цикл
    // по записям сама.
    void ApplyWearRecords() override;

    // Блочный слот 12, 0x52D5C0 - вызов тела базы.
    int Render(int renderFlags, Renderer* renderer) override;

    // Блочный слот 13, 0x52D580 - переключить "case" модели по строке таблицы кластера,
    // затем BlockAnmObj::ProcessColPoint.
    int ProcessColPoint(int flags, ColPoint& point) override;
};
