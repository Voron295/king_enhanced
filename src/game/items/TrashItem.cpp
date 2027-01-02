#include "game/items/TrashItem.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/core/GameBase.h"
#include "game/items/TrashFactory.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstring>

// Порядок аргументов базы у всех четырёх: (game, poseRoot, carNode, boxMatrix, pose,
// nodeRadius, 500, name|netId, mode); у хозяина name - mNodeName записи техданных.
// vtable уровня TrashItem стоит до InitFromTechData, поэтому её виртуальный слот 13
// диспатчится по таблице TrashItem.

// 0x52D8D0 - хозяин, поза матрицей: boxMatrix = mMatrixInv * (*pose).
TrashItem::TrashItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode)
    : MovingItem(game, poseRoot, carNode, gTechDataAdd[techId].mMatrixInv * *pose, *pose, gTechDataAdd[techId].mCollisionRadius, 500, gTechDataAdd[techId].mNodeName, mode) {
    InitFromTechData(techId, subNum);
}

// 0x52DA90 - хозяин, поза берётся у узла: poseRoot = 0, boxMatrix = mMatrixInv,
// pose = gIdentityMatrix.
TrashItem::TrashItem(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode)
    : MovingItem(game, nullptr, carNode, gTechDataAdd[techId].mMatrixInv, gIdentityMatrix, gTechDataAdd[techId].mCollisionRadius, 500, gTechDataAdd[techId].mNodeName, mode) {
    InitFromTechData(techId, subNum);
}

// 0x52D9D0 - гость, поза матрицей: гостевой ctor MovingItem и netId вместо имени узла.
TrashItem::TrashItem(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode)
    : MovingItem(game, poseRoot, carNode, gTechDataAdd[techId].mMatrixInv * *pose, *pose, gTechDataAdd[techId].mCollisionRadius, 500, netId, mode) {
    InitFromTechData(techId, subNum);
}

// 0x52DB40 - гость, поза у узла
TrashItem::TrashItem(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode)
    : MovingItem(game, nullptr, carNode, gTechDataAdd[techId].mMatrixInv, gIdentityMatrix, gTechDataAdd[techId].mCollisionRadius, 500, netId, mode) {
    InitFromTechData(techId, subNum);
}

// 0x52DE60. Поля записи не зануляются, а strncpy(..., 31) не дописывает терминатор
// при длинном имени. В mNetId кладётся 0, хотя загрузчик читает поле как netId
// гостевого предмета: предмет без бокса после перезагрузки района теряет сетевой номер.
TrashItem::~TrashItem() {
    BlockBase* const model = static_cast<BlockAnmObj*>(this)->mModel;
    char* const nodeName   = model->mName;
    char* const roomName   = GetBlock()->mName;
    const int32 activate   = mIsAwake;
    const int32 guestFlag  = mIsGuest;
    const int32 subNum     = mSubNum;

    TrashVrRecord rec;

    rec.mAoNumberTech    = GetAONumberFromTech(mTechId);
    rec.mSubNum          = subNum;
    rec.mVelocity        = mVelocity;
    rec.mAngularVelocity = mAngularVelocity;
    rec.mPose            = mPosMatrixA;

    strncpy(rec.mRoomName, roomName, 0x1F);
    strncpy(rec.mNodeName, nodeName, 0x1F);

    rec.mGuest    = guestFlag;
    rec.mActivate = activate;
    rec.mNetId    = 0;

    // id = mSubNum + 1000 * (aoNumber + 200)
    const int32 id = mSubNum + 1000 * (GetAONumberFromTech(mTechId) + 200);

    mGame->mModuleRegistry.SetObjData(
        id, static_cast<BlockAnmObj*>(this)->mModule->mModuleName, sizeof(rec), &rec);
}

// 0x52DBF0. Компоненты mBoxCenter считаются в double с одним округлением во float,
// слагаемые группируются по-своему в каждой компоненте; OffsetPoint (во float-локалях)
// дал бы другие числа.
void TrashItem::InitFromTechData(int32 techId, int32 subNum) {
    mTechId    = techId;
    mShapeKind = kShapeBall;
    mSubNum    = subNum;

    const TechDataAdd& add = gTechDataAdd[techId];
    mMass                  = add.mMass;

    {
        const Matrix& m   = mBodyMatrixInv;
        const Vector3& cc = add.mCollisionCenter;
        const float x     = (float)((((double)m.up.x * cc.z + (double)m.front.x * cc.y) + (double)cc.x * m.right.x) + m.pos.x);
        const float y     = (float)((((double)m.up.y * cc.z + (double)m.right.y * cc.x) + (double)m.front.y * cc.y) + m.pos.y);
        const float z     = (float)((((double)m.up.z * cc.z + (double)m.right.z * cc.x) + (double)m.front.z * cc.y) + m.pos.z);
        mBoxCenter.x      = x;
        mBoxCenter.y      = y;
        mBoxCenter.z      = z;
    }

    mRadius     = add.mCollisionRadius;
    mInertia    = add.mInertia;
    mBoxInertia = add.mInertia;
    // Оба коэффициента удара берутся из mRubberCollisionCoeff: отдельного "slide" у
    // TechDataAdd нет (у машин сюда кладётся 0.5f).
    mRubberCollisionCoeff = add.mRubberCollisionCoeff;
    mSlideCollisionCoeff  = add.mRubberCollisionCoeff;

    BlockAnmObj* const block = this;
    mBlockA                  = block->GetRoot();

    Matrix spaceMatrix;
    BlockSpaceGetTheMatrix(block->mSpace, &spaceMatrix);

    mPosMatrixA   = mBodyMatrix * spaceMatrix;
    mPosMatrixInv = mPosMatrixA.GetInverse();

    mVelocity        = gZeroVector;
    mAngularVelocity = gZeroVector;
    mAngularMomentum = gZeroVector;

    // Слот 13 зовётся виртуально.
    SavePrevState();

    SpreadMassBlock(&mBoxMass);
    MakeOut1();
}

void TrashItem::OnPhysics() {
    if (mIsGuest != 0) {
        SlaveRun();
        return;
    }
    SavePrevState();
    MakeNewPos();
    if (mContactFlags != 0) {
        const float decay = static_cast<float>(std::pow(0.95, GetClampedFrameDt() * 10.0));
        mAngularVelocity  = mAngularVelocity * decay;
        mAngularMomentum  = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);
    }
    mHadContact = mContactFlags;
    mContactFlags &= ~(kContactHit | kContactAnchor);
    const float dt = static_cast<float>(GetClampedFrameDt());
    int32 dtBits;
    std::memcpy(&dtBits, &dt, sizeof(dtBits));
    RunStep(dtBits, 0);
    mHadContact         = (mHadContact != 0 || mContactFlags != 0) ? 1 : 0;
    mSyncedContactFlags = mContactFlags;
    MovingItem::OnPhysics();
}

// Блочный слот 12, 0x52E190
int TrashItem::Render(int renderFlags, Renderer* renderer) {
    return MovingItem::Render(renderFlags, renderer);
}
