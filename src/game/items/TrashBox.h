#pragma once
#include "game/items/MovingBox.h"
#include "game/items/TBCluster.h"

#include <stddef.h>

class BlockBase;
class BlockContainer;
class ColPoint;
class Renderer;
class TheGame;

// Придорожный объект с боксом - "_TrashBox": бочки, столбы, знаки и прочая
// придорожная мелочь. Фабрики CreateHostTrash / CreateGuestTrash строят его одним
// из четырёх ctor'ов (два хозяйских, два гостевых).
// Три vtable: Task-сторона 0x64EC88 (59 слотов), блочная 0x64EC3C (19),
// ListItem-сторона 0x64EC38 (1); от таблиц MovingBox отличаются слотами 0, 5
// (OnPhysics), 41 (ApplyImpulse), 49 (ReceiveNetMessage) и блочным 12 (Render).
// Наследники: TrashBoxWear (износ, тот же размер 0x2550) и TreeBox (гнущийся, 0x2580).
class TrashBox : public MovingBox {
public:
    // 0x2538 - учёт ссылок на разделяемый ресурс LOD
    TBCluster mCluster;
    // 0x2548 - индекс записи gTechDataAdd (дублирует mCluster.mTechId)
    int32 mTechId {};
    // 0x254C - "subNum" фабрик (имя из их диагностики "createHostTrash #2: SubType(=%d)
    // (subNum=%d)"); роль не установлена.
    int32 mSubNum {};

    // Пары "хозяин/гость" различаются одним лишним аргументом (netId), пары
    // "@матрице/@узлу" - наличием поймы и позы. Общий хвост всех четырёх:
    // InitFromTechData(techId, subNum).

    // 0x52B570 - хозяин, поза берётся у узла.
    TrashBox(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode);
    // 0x52B740 - хозяин, поза приходит матрицей.
    TrashBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode);
    // 0x52B670 - гость, поза у узла.
    TrashBox(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode);
    // 0x52B820 - гость, поза матрицей.
    TrashBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode);

    // 0x52BAC0 - собрать VR-запись состояния (TrashVrRecord) и отдать её в
    // ModuleRegistry::SetObjData.
    ~TrashBox() override;

    // 0x52B060 - инициализация придорожного объекта из записи техданных: режимы бокса,
    // масса/инерция/радиус, центр сферы столкновения, точки габарита и квад тени,
    // плоскости столкновения, поза из BlockSpace узла и снимок состояния.
    void InitFromTechData(int32 techId, int32 subNum);

    // Слот 5, 0x52B900
    void OnPhysics() override;

    // Слот 41, 0x52BCA0 - приём импульса удара: износ зон по кривой разрушения и
    // вылет осколков через aeffects.
    void ApplyImpulse(Vector3* dir, Vector3* impulse) override;

    // Слот 49, 0x52B510 - базовый приёмник, затем собственный тип сообщения 13
    // ("сменить LOD").
    int ReceiveNetMessage(void* msg) override;

    // Блочный слот 12, 0x52C0A0 - MovingBox::Render и тень по точкам контакта бокса.
    int Render(int renderFlags, Renderer* renderer) override;
    // Тень по точкам контакта строится в Render и видна, когда сам ящик вне вида
    bool IsOutOfView(Renderer* renderer) override { return false; }

protected:
    // Тело OnPhysics ящика и дерева; строки - теги диагностики TestAM.
    void RunBoxStep(const char* tagEnter, const char* tagStep, const char* tagExit);
};
