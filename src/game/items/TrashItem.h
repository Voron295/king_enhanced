#pragma once
#include "game/items/MovingItem.h"

class BlockBase;
class BlockContainer;
class Renderer;
class TheGame;

// Придорожный предмет без бокса - прямой наследник MovingItem. Промежуточный класс:
// живые объекты ветки - наследник TrashItemAnm. Свои поля кладёт с 0xDF0, где
// кончается MovingItem.
// Три vtable: Task-сторона 0x64F068 (56 слотов), блочная 0x64F01C (19),
// ListItem-сторона 0x64F018 (1); от таблиц MovingItem отличаются слотами 0, 5
// (OnPhysics) и блочным 12 (Render).
class TrashItem : public MovingItem {
public:
    // 0xDF0 - индекс записи gTechDataAdd. Своё поле ветки без бокса (не
    // MovingBox::mBoxKind); пишет его InitFromTechData.
    int32 mTechId {};
    // 0xDF4 - "subNum" фабрик; роль не установлена.
    int32 mSubNum {};

    // Пары "хозяин/гость" различаются одним лишним аргументом (netId), пары
    // "@матрице/@узлу" - наличием поймы и позы. Общий хвост: InitFromTechData(techId, subNum).

    // 0x52D8D0 - хозяин, поза приходит матрицей.
    TrashItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode);
    // 0x52DA90 - хозяин, поза берётся у узла (poseRoot = 0, pose = gIdentityMatrix).
    TrashItem(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode);
    // 0x52D9D0 - гость, поза матрицей.
    TrashItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode);
    // 0x52DB40 - гость, поза у узла.
    TrashItem(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode);

    // 0x52DE60 - собрать VR-запись состояния (0x9C байт) и отдать её в
    // ModuleRegistry::SetObjData, чтобы при следующей загрузке района TrashBoxLoadTB
    // воссоздал предмет там же и с теми же скоростями.
    ~TrashItem() override;

    // 0x52DBF0 - инициализация предмета из записи техданных: масса/инерция/радиус,
    // центр сферы столкновения в системе кузова, коэффициенты удара, поза из BlockSpace
    // узла и снимок состояния.
    void InitFromTechData(int32 techId, int32 subNum);

    // Слот 5, 0x52E000. Ведомый по сети предмет идёт через SlaveRun; иначе снимок кадра,
    // новая поза, при контакте угловая скорость гаснет как 0.95^(10*dt), затем шаг слотом
    // 20 и общий хвост MovingItem.
    void OnPhysics() override;

    // Блочный слот 12, 0x52E190 - форвардер в MovingItem::Render.
    int Render(int renderFlags, Renderer* renderer) override;
};
