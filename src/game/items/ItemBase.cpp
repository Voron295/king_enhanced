#include "game/items/ItemBase.h"

#include "core/Log.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockGlow.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/core/TheGame.h"
#include "math/dVector3.h"

#include <cmath>
#include <stddef.h>

namespace {

// 0x5E1A40 - самый верхний предок mParentBlock блока; без родителя - nullptr
// (сам блок не возвращается). Аргумент не проверяется на nullptr.
BlockBase* ParentChainRoot(BlockBase* block) {
    BlockBase* root = block->mParentBlock;
    if (!root) {
        return root;
    }
    for (BlockBase* p = root->mParentBlock; p != nullptr; p = p->mParentBlock) {
        root = p;
    }
    return root;
}

} // namespace

// 0x5A40A0
// Init вызывается до обнуления mGeometrySpace/mPosPtr, поэтому после ctor'а оба
// поля пусты; осмысленные значения в них кладёт повторный Init из ItemNode.
ItemBase::ItemBase(TheGame* game, uint32 phases, BlockBase* attachBlock, float field28, int32 /*unused*/)
    : TaskTouch(game, phases, attachBlock) {
    mCollisionRadius = field28;

    Init(attachBlock);

    mGeometrySpace = nullptr;
    mPosPtr        = nullptr;
}

// 0x5A41D0
void ItemBase::Init(BlockBase* block) {
    if (!block) {
        return;
    }
    AttachBlock(block);

    // Пространство геометрии ищется по типу блока. Все три поля-источника - это
    // "пространство-аниматор" своего класса.
    switch (block->mType) {
        case BlockType::Model6: // 2
            mGeometrySpace = static_cast<BlockModel6*>(block)->mSpace;
            break;
        case BlockType::ContainerStatic: // 4
            mGeometrySpace = static_cast<BlockStaticContainer*>(block)->mAttachSpace;
            break;
        case BlockType::AnmObj: { // 17
            BlockAnmObj* const anm = static_cast<BlockAnmObj*>(block);
            mGeometrySpace         = anm->mSpace;
            if (!mGeometrySpace) {
                // Без пространства позиция берётся у блока-модели, и только
                // если та - Glow (тип 11): +0x38 = BlockGlow::mPosition.
                // Модель не проверяется на nullptr.
                BlockBase* const model = anm->mModel;
                if (model->mType == BlockType::Glow) {
                    mPosPtr = &static_cast<BlockGlow*>(model)->mPosition;
                } else {
                    LogError("Illegel type of node for _MotionObject");
                }
            }
            break;
        }
        default:
            mGeometrySpace = nullptr;
            break;
    }

    // Корень берётся от поля mAttachBlock: у блока неизвестного типа AttachBlock
    // только что обнулил его.
    mRootBlock = ParentChainRoot(mAttachBlock);

    if (mGeometrySpace) {
        mGeometrySpace->GetMatrix(mMatrix);
    } else {
        mMatrix = Matrix::Translation(mPosPtr->x, mPosPtr->y, mPosPtr->z);
    }

    mMatrix.GetPosAndRot(&mPosX, &mPosY, &mPosZ, &mRotX, &mRotY, &mRotZ);
    mMatrixSnapshot = mMatrix;
}

void ItemBase::UpdateRootBlock() {
    if (mAttachBlock) {
        mRootBlock = ParentChainRoot(mAttachBlock);
    }
}

Matrix ItemBase::GetMatrix() const {
    if (mGeometrySpace) {
        Matrix matrix;
        mGeometrySpace->GetMatrix(matrix);
        return matrix;
    }
    return Matrix::Translation(mPosPtr->x, mPosPtr->y, mPosPtr->z);
}

void ItemBase::ApplyPoseMatrix(Matrix* pose) {
    if (mGeometrySpace) {
        mGeometrySpace->MultiplyMatrix(pose, BlockSpace::kMatrixSet);
        return;
    }
    *mPosPtr                  = pose->pos;
    mAttachBlock->mPos.center = *mPosPtr;
}

void ItemBase::PushOutAlongNormal(const Matrix* from, Matrix* pose, const ColPoint* contact) {
    const dVector3 n(contact->mHitNormal);
    const double along = std::fabs((dVector3(pose->pos) - dVector3(from->pos)).Dot(n));
    Vector3 shift;
    // NaN уходит в ветку малого сдвига.
    if (along > 0.1) {
        shift = (n * along).ToVector3();
    } else {
        shift = contact->mHitNormal * 0.1f * mCollisionRadius;
    }
    pose->MultiplyInPlace(Matrix::Translation(shift.x, shift.y, shift.z));
    ApplyPoseMatrix(pose);
}
