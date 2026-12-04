#pragma once
#include "game/items/TrashBox.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockContainer;
class BlockGenerator;

// TreeBox - придорожный объект, который гнётся от удара: деревья, гибкие столбы и
// знаки. Наследник TrashBox с одним своим полем - позой спавна; размер 0x2580.
// Три vtable: Task-сторона 0x64EF2C, блочная 0x64EEE0, ListItem-сторона 0x64EEDC;
// от таблиц TrashBox отличаются слотами 0, 5 (OnPhysics), 42 (ReceiveHit),
// 43 (ReceiveHitLocal) и блочным 12 (Render).
class TreeBox : public TrashBox {
public:
    // 0x2550 - поза спавна
    Matrix mSpawnPose;

    // 0x52D5E0 - форвардит аргументы 1-6 и 10 в ctor TrashBox "@матрице", копирует
    // позу спавна и ставит mBoxKind = 3. Аргументы 7-9 не используются (вызыватель шлёт
    // 0, 0 и 1.0f).
    TreeBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 a7, int32 a8, float a9, int32 mode);

    // Слот 5, 0x52D6C0
    void OnPhysics() override;

    // Слот 42, 0x52D8A0 - вызов MovingItem::ReceiveHit.
    void ReceiveHit(ColPoint* col, MovingItem* other, float force, Matrix* poseMatrix, Vector3* a5, Vector3* a6) override;
    // Слот 43, 0x52D880 - вызов MovingItem::ReceiveHitLocal.
    void ReceiveHitLocal(ColPoint* col, MovingItem* other, float force) override;

    // Блочный слот 12, 0x52D6A0 - вызов MovingBox::Render: тень придорожного объекта у
    // гнущегося не рисуется.
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x52EF20 - создать гнущийся придорожный объект и, если рядом есть движущийся
// предмет ближе 1000 единиц, толкнуть его скоростью и моментом: дерево "принимает"
// удар в момент рождения. Зовётся через gTreeBoxFactory при поломке генератора.
// Аргументы:
//   room    - корень поиска комнаты (он же poseRoot конструктора);
//   pose    - поза спавна;
//   treeBox - блок-контейнер самого дерева (carNode конструктора);
//   a4      - не используется (вызыватель шлёт (flags >> 8) & 0xF);
//   aux1/aux2 - блоки под снятие с дерева и удаление (у вызывателя aux2 всегда 0);
//   skip    - ненулевой -> ранний выход с nullptr, ничего не создаётся.
TreeBox* CreateHostTreeBox(BlockContainer* room, const Matrix* pose, BlockContainer* treeBox, int32 a4, BlockBase* aux1, BlockBase* aux2, int32 skip);

// 0x70EC10 - фабрика придорожных деревьев, ставится на старте сессии
inline decltype(&CreateHostTreeBox) gTreeBoxFactory = nullptr;

// Гнущийся генератор: копит изгиб дерева/столба и в нужный момент "ломает" блок,
// подменяя его физическим TreeBox через gTreeBoxFactory. Объект - BlockGenerator
// (ShapeParams на +0x3C). У "рабочего" генератора mValueCount == 12, в mValues пары
// [0]/[1] и [4]/[5] - "нагрузка/накопленный изгиб".

// 0x5C8290 - гейт слома: (a / b) > 15000.0f. b не проверяется на ноль.
int32 TreeBendRatioExceeded(float a, float b);

// 0x5C82B0 - накопить изгиб генератора от импульса.
void ApplyTreeBend(const Vector3* impulse, BlockGenerator* gen, int32 skip);

// 0x5C88F0 - сломать генератор: вынуть блок из дерева, обнулить его центр, ужать
// mValues до двух dword'ов и позвать gTreeBoxFactory. Возврат 1 - сломан, 0 - откат.
int32 BreakTreeGenerator(BlockGenerator* gen, int32 skip);
