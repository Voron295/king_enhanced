#pragma once
#include "game/items/TaskTouch.h"
#include "math/Matrix.h"

#include <stddef.h>

class BlockBase;
class BlockSpace;
class ColPoint;
class TheGame;

// Пространственная задача-предмет (0x100, vtable 0x6512E4, 10 слотов).
// ctor вызывает Init и сразу затирает mGeometrySpace/mPosPtr нулями: при создании
// через сам ItemBase эти поля всегда пусты, значения в них кладёт повторный Init
// из ItemNode::ItemNode.
class ItemBase : public TaskTouch {
public:
    // 0x28 - множитель смещения вдоль нормали в PushOutAlongNormal; у цепочки
    // MovingBox - радиус узла.
    float mCollisionRadius;
    // 0x30 - пространство геометрии привязанного блока по его типу: BlockModel6::mSpace
    // (тип 2), BlockStaticContainer::mAttachSpace (тип 4), BlockAnmObj::mSpace (тип 17);
    // у остальных типов nullptr
    BlockSpace* mGeometrySpace {};
    // 0x34 - позиция для fallback-матрицы, когда mGeometrySpace пуст
    // (Init берёт её у блока-модели типа 11 как block+0x38)
    Vector3* mPosPtr {};
    // 0x38 - корень цепочки mParentBlock от mAttachBlock
    BlockBase* mRootBlock {};
    // 0x3C - мировая матрица предмета: Init берёт её у mGeometrySpace
    // (BlockSpace::GetMatrix), иначе строит трансляцией от *mPosPtr
    Matrix mMatrix;
    // 0x6C - копия mMatrix, снятая в конце Init
    Matrix mMatrixSnapshot;
    // 0xA0..0xCF - разложение mMatrix через Matrix::GetPosAndRot: позиция + углы Эйлера
    double mPosX {};
    double mPosY {};
    double mPosZ {};
    double mRotX {};
    double mRotY {};
    double mRotZ {};

    // 0x5A40A0
    // attachBlock у единственного вызывателя - nullptr, поэтому AttachBlock и Init
    // внутри ctor'а ничего не делают. Пятый аргумент не используется.
    ItemBase(TheGame* game, uint32 phases, BlockBase* attachBlock, float field28, int32 unused);

    // 0x5A41D0 - привязать блок и снять с него мировую матрицу: пространство
    // геометрии по типу блока, корень цепочки родителей, матрица (BlockSpace::GetMatrix
    // либо трансляция от *mPosPtr), разложение в шесть double и снимок.
    void Init(BlockBase* block);
    // mRootBlock по нынешнему месту привязанного блока в дереве
    void UpdateRootBlock();

    // Слот 9, 0x5A42F0 - сдвигает pose вдоль нормали контакта и отдаёт её в ApplyPoseMatrix.
    virtual void PushOutAlongNormal(const Matrix* from, Matrix* pose, const ColPoint* contact);

    // 0x5A3FB0 - положить позу в пространство геометрии, а без него - перенести её
    // позицию в *mPosPtr и в центр сферы привязанного блока.
    void ApplyPoseMatrix(Matrix* pose);

    // 0x5A3F50 - мировая матрица: из mGeometrySpace (BlockSpace::GetMatrix), иначе
    // трансляция от *mPosPtr.
    Matrix* GetMatrix(Matrix* out);
};
