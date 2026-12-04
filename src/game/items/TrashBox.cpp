#include "game/items/TrashBox.h"

#include "core/GameClock.h"
#include "core/Log.h" // WriteLogError
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/effects/AEffects.h"
#include "game/effects/particles/CrashDebrisParticle.h"
#include "game/effects/shadows/ContactShadow.h"
#include "game/items/MovingItem.h"
#include "game/items/TrashFactory.h" // TrashVrRecord, GetAONumberFromTech
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataAdd
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h" // gZeroVector
#include "math/Matrix.h"

#include <cmath>
#include <cstring>

// Порядок аргументов базы у всех четырёх: (game, poseRoot, carNode, boxMatrix, pose,
// nodeRadius, 100, rubber, 0.5f, name|netId, mode). Имя у хозяйского "@узлу" -
// mNodeName, у хозяйского "@матрице" - mClassName (у ветки без бокса оба берут
// mNodeName). mCluster у хозяйских ctor'ов строится с guest = 0, у гостевых - 1.

// 0x52B570 - хозяин, поза берётся у узла: poseRoot = 0, boxMatrix = mMatrixInv,
// pose = gIdentityMatrix, имя - mNodeName.
TrashBox::TrashBox(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode)
    : MovingBox(game, nullptr, carNode, gTechDataAdd[techId].mMatrixInv, gIdentityMatrix, gTechDataAdd[techId].mCollisionRadius, 100, gTechDataAdd[techId].mRubberCollisionCoeff, 0.5f, gTechDataAdd[techId].mNodeName, mode), mCluster(techId, 0) {
    InitFromTechData(techId, subNum);
}

// 0x52B740 - хозяин, поза матрицей: boxMatrix = mMatrixInv * (*pose), имя - mClassName.
TrashBox::TrashBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode)
    : MovingBox(game, poseRoot, carNode, gTechDataAdd[techId].mMatrixInv * *pose, *pose, gTechDataAdd[techId].mCollisionRadius, 100, gTechDataAdd[techId].mRubberCollisionCoeff, 0.5f, gTechDataAdd[techId].mClassName, mode), mCluster(techId, 0) {
    InitFromTechData(techId, subNum);
}

// 0x52B670 - гость, поза у узла: гостевой ctor MovingBox, netId вместо имени узла,
// гостевой mCluster.
TrashBox::TrashBox(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode)
    : MovingBox(game, nullptr, carNode, gTechDataAdd[techId].mMatrixInv, gIdentityMatrix, gTechDataAdd[techId].mCollisionRadius, 100, gTechDataAdd[techId].mRubberCollisionCoeff, 0.5f, netId, mode), mCluster(techId, 1) {
    InitFromTechData(techId, subNum);
}

// 0x52B820 - гость, поза матрицей
TrashBox::TrashBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode)
    : MovingBox(game, poseRoot, carNode, gTechDataAdd[techId].mMatrixInv * *pose, *pose, gTechDataAdd[techId].mCollisionRadius, 100, gTechDataAdd[techId].mRubberCollisionCoeff, 0.5f, netId, mode), mCluster(techId, 1) {
    InitFromTechData(techId, subNum);
}

// 0x52BAC0. Запись собирается, только если она уже есть в реестре (у ~TrashItem
// такого гейта нет). Поля записи не зануляются, в mNetId кладётся 0.
TrashBox::~TrashBox() {
    // id = mSubNum + 1000 * (aoNumber + 200)
    const int32 id = mSubNum + 1000 * (GetAONumberFromTech(mTechId) + 200);

    if (mGame->mModuleRegistry.GetById(id) != nullptr) {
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

        mGame->mModuleRegistry.SetObjData(
            id, static_cast<BlockAnmObj*>(this)->mModule->mModuleName, sizeof(rec), &rec);
    }
}

// 0x52B060. Все три трансформа точки матрицей mBodyMatrixInv (центр, габарит, тень)
// группируют слагаемые по-разному от компоненты к компоненте; в циклах y держится
// в double, z и x роняются во float. Порядок сложения float важен для совпадения
// чисел физики, к общему виду не приводить.
void TrashBox::InitFromTechData(int32 techId, int32 subNum) {
    mSubNum = subNum;
    // Перезаписывает -1, положенный конструктором TBCluster.
    mCluster.mOwnerNetId = mNetMessageId;
    mBoxKind             = kBoxKindTrash;

    SetBoxFlag(kBoxSettleAtRest);
    ClearBoxFlag(kBoxAutoDetail);
    SetBoxCollisionDetail(kBoxDetailBox);

    mTechId = techId;

    const TechDataAdd& add = gTechDataAdd[techId];
    const Matrix& m        = mBodyMatrixInv;
    mMass                  = add.mMass;

    mBoxCenter = m.TransformPoint(add.mCollisionCenter);

    mRadius     = add.mCollisionRadius;
    mInertia    = add.mInertia;
    mBoxInertia = add.mInertia;

    // Точки габарита -> точки столкновения бокса (corner = 0, kind = 0).
    for (int32 i = 0; i < add.mCornerMarkCount; ++i) {
        const Vector3 pt = m.TransformPoint(add.mCornerMark[i]);
        AddBoxPoint(0, &pt, 0);
    }

    // Квад тени -> основания лучей ProbeObstacles (corner = 1, kind = 0).
    for (int32 i = 0; i < add.mShadowQuadCount; ++i) {
        const Vector3 pt = m.TransformPoint(add.mShadowQuad[i]);
        AddBoxPoint(1, &pt, 0);
    }

    // Плоскости столкновения записи -> mColPlanes (шаг источника 0x10, приёмника 0x1C).
    int32 planeCount = 0;
    for (; planeCount < add.mCollisionPlaneCount; ++planeCount) {
        SetColPlane(mColPlanes[planeCount], add.mCollisionPlane[planeCount]);
    }

    Sub58D230(); // в релизе пустая
    mColPlaneCount = planeCount;
    UpdateBoxBounds();
    mPointWalkMode = kWalkColPoints;

    BlockAnmObj* const block = this;
    mBlockA                  = block->GetRoot();

    Matrix spaceMatrix;
    BlockSpaceGetTheMatrix(block->mSpace, &spaceMatrix);

    mPosMatrixA   = mBodyMatrix * spaceMatrix;
    mPosMatrixInv = mPosMatrixA.GetInverse();

    DropOnGround(1);

    mVelocity        = gZeroVector;
    mAngularVelocity = gZeroVector;
    mAngularMomentum = gZeroVector;

    // Слот 13 зовётся виртуально: у наследников TrashBoxWear/TreeBox диспатч должен
    // идти через фактическую таблицу объекта.
    SavePrevState();

    SpreadMassBlock(&mBoxMass);
    MakeOut1();
}

void TrashBox::OnPhysics() {
    RunBoxStep("_TrashBox::run#1", "_TrashBox::run#2", "_TrashBox::run#3");
}

void TrashBox::RunBoxStep(const char* tagEnter, const char* tagStep, const char* tagExit) {
    TestAM(&mPosMatrixA, tagEnter, 0);
    if (mIsGuest != 0) {
        SlaveRun();
        return;
    }
    SavePrevState();
    CheckBoxModes();
    MakeNewBoxPos(0.0f);
    if (mContactFlags != 0) {
        const float decay = static_cast<float>(std::pow(0.95, GetClampedFrameDt() * 10.0));
        mAngularVelocity  = mAngularVelocity * decay;
        mAngularMomentum  = mPosMatrixA.TransformDir(mAngularVelocity * mInertia);
    }
    mPointWalkMode = kWalkColPoints;
    mHadContact    = mContactFlags;
    mContactFlags &= ~(kContactHit | kContactAnchor);
    const float dt = static_cast<float>(GetClampedFrameDt());
    int32 dtBits;
    std::memcpy(&dtBits, &dt, sizeof(dtBits));
    RunStep(dtBits, 0);
    mHadContact         = (mHadContact != 0 || mContactFlags != 0) ? 1 : 0;
    mSyncedContactFlags = mContactFlags;
    TestAM(&mPosMatrixA, tagStep, 0);
    MovingItem::OnPhysics();
    TestAM(&mPosMatrixA, tagExit, 0);
}

void TrashBox::ApplyImpulse(Vector3* dir, Vector3* impulse) {
    if (mIsGuest != 0 || !mWearRecords || !mWearRecordCount) {
        return;
    }
    double load = impulse->Length() / mMass;
    // Слабый удар и NaN не ломают
    if (!(load >= 2.0f)) {
        return;
    }
    load -= 2.0f;
    // Кривая разрушения: гауссов провал вокруг load = 10 и рост к насыщению.
    const double bell    = (load - 10.0f) * 0.04f;
    const float severity = static_cast<float>((1.0 - std::exp(-(bell * bell)) * 0.96) * (load * 15.0f / (load + 5.0f) + 1.0f) * load);

    const Vector3 local = mPosMatrixInv.TransformPoint(*dir);
    const Vector3 n     = local.Normalized();
    // Удар строго снизу (обе горизонтальные составляющие меньше z) пропускается
    if (!(std::fabs(local.y) >= local.z) && !(std::fabs(local.x) >= local.z)) {
        return;
    }

    int32 changed   = 0;
    int32 completed = 0;
    if (n.y > 0.0f) {
        const float amount = static_cast<float>(n.y * n.y * severity);
        ApplyWearDamage(kWearZoneFrontCenter, amount, &changed, &completed);
        ApplyWearDamage(kWearZoneFrontRight, amount, &changed, &completed);
        ApplyWearDamage(kWearZoneFrontLeft, amount, &changed, &completed);
    }
    const double diagonal = (n.x + n.y) * static_cast<double>(0.707f);
    if (diagonal > 0.0f) {
        ApplyWearDamage(kWearZoneFrontRight, static_cast<float>(diagonal * diagonal * severity), &changed, &completed);
    }
    if (changed == 0) {
        return;
    }

    Vector3 debrisVelocity = mPosMatrixA.TransformDir(mAngularVelocity.Cross(local)) + mVelocity;
    int32 pieces           = changed >= 2 ? (changed >= 3 ? 10 : 7) : 4;
    if (completed) {
        pieces *= 2;
    }
    float pieceSize = 0.15f;
    float speed     = static_cast<float>(debrisVelocity.Length());
    if (completed) {
        pieceSize = 0.225f;
        speed     = static_cast<float>((std::sqrt(static_cast<double>(completed)) + 1.0) * speed);
    }
    debrisVelocity *= 0.5f;
    const double minRise = speed * 0.1;
    // NaN-вертикаль тоже поднимается до минимума
    if (!(debrisVelocity.z >= minRise)) {
        debrisVelocity.z = static_cast<float>(minRise);
    }
    EmitCrashDebris(dir, &mLastContact.mHitNormal, &debrisVelocity, speed, pieces, pieceSize, 1);
}

// Слот 49, 0x52B510. Сообщение - массив dword'ов: [0] - netId отправителя, [1] - тип,
// [2] - подтип, [3] - номер LOD. Расхождение netId только пишется в лог, обработка
// продолжается.
int TrashBox::ReceiveNetMessage(void* msg) {
    if (MovingItem::ReceiveNetMessage(msg) != 0) {
        return 1;
    }

    const int32* const words = static_cast<const int32*>(msg);
    if (words[0] != mNetMessageId) {
        WriteLogError("_TrashBox::receiveNetMessage():receivednetid!=netID");
    }
    if (words[1] != kItemMsgClusterLod) {
        return 0;
    }
    if (words[2] != 1) {
        return 1;
    }
    mCluster.SetLod(words[3]);
    return 1;
}

namespace {

int32 QuerySegmentContact(MovingItem* owner, BlockBase* room, const Vector3* from, const Vector3* to, ColPoint* col) {
    return QueryItemSegmentContact(owner, room, from, to, col);
}

} // namespace

// 0x52C0A0 - модель, а вблизи камеры ещё и тень по точкам контакта бокса.
int TrashBox::Render(int renderFlags, Renderer* renderer) {
    const int result   = MovingBox::Render(renderFlags, renderer);
    const Matrix& pose = mPosMatrixA;
    // NaN проходит
    if ((gCameraPos - pose.pos).LengthSq() > 1000.0f) {
        return result;
    }

    ColPoint contacts[20];
    for (ColPoint& c : contacts) {
        c.mHitPoint       = gZeroVector;
        c.mHitNormal      = gWorldUp;
        c.mHitShapeParams = nullptr;
        c.mHitShapeData   = nullptr;
    }

    // Квад тени - грань габарита техданных поперёк оси, ближайшей к вертикали
    // (проверки по позе: up.z, затем front.y, затем front.x); середина габарита
    // по этой оси. treeShadow - у круглой тени ось совпала с вертикалью.
    const TechDataAdd& tech = gTechDataAdd[mTechId];
    const Vector3& hi       = tech.mBoundMax;
    const Vector3& lo       = tech.mBoundMin;
    const Matrix toWorld    = mBodyMatrixInv * pose;
    Vector3 corners[4]      = {};
    auto setQuad            = [&](const Vector3& c0, const Vector3& c1, const Vector3& c2, const Vector3& c3) {
        corners[0] = toWorld.TransformPoint(c0);
        corners[1] = toWorld.TransformPoint(c1);
        corners[2] = toWorld.TransformPoint(c2);
        corners[3] = toWorld.TransformPoint(c3);
    };
    int32 treeShadow = 0;
    // NaN уходит в ветку "вниз головой"
    if (pose.up.z > 0.7) {
        const float mid = (float)(((double)hi.z + lo.z) * 0.5);
        setQuad({lo.x, hi.y, mid}, {hi.x, hi.y, mid}, {lo.x, lo.y, mid}, {hi.x, lo.y, mid});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowZ) {
            treeShadow = 1;
        }
    } else if (!(pose.up.z >= -0.7)) {
        const float mid = (float)(((double)hi.z + lo.z) * 0.5);
        setQuad({hi.x, lo.y, mid}, {lo.x, lo.y, mid}, {hi.x, hi.y, mid}, {lo.x, hi.y, mid});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowZ) {
            treeShadow = 1;
        }
    } else if (!(pose.front.y >= -0.7)) {
        const float mid = (float)(((double)lo.y + hi.y) * 0.5);
        setQuad({hi.x, mid, lo.z}, {lo.x, mid, lo.z}, {hi.x, mid, hi.z}, {lo.x, mid, hi.z});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowY) {
            treeShadow = 2;
        }
    } else if (pose.front.y > 0.7) {
        const float mid = (float)(((double)lo.y + hi.y) * 0.5);
        setQuad({hi.x, mid, hi.z}, {lo.x, mid, hi.z}, {hi.x, mid, lo.z}, {lo.x, mid, lo.z});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowY) {
            treeShadow = 2;
        }
    } else if (pose.front.x > 0.7) {
        const float mid = (float)(((double)hi.x + lo.x) * 0.5);
        setQuad({mid, hi.y, hi.z}, {mid, hi.y, lo.z}, {mid, lo.y, hi.z}, {mid, lo.y, lo.z});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowX) {
            treeShadow = 1;
        }
    } else {
        const float mid = (float)(((double)hi.x + lo.x) * 0.5);
        setQuad({mid, lo.y, lo.z}, {mid, lo.y, hi.z}, {mid, hi.y, lo.z}, {mid, hi.y, hi.z});
        if (tech.mCircularShadow == TechDataAdd::kCircularShadowX) {
            treeShadow = 1;
        }
    }

    // Опоры - попадания запросов коллизии бокса не дальше 5 от своей точки.
    // Запрос берётся по курсору обхода: в режиме оснований лучей это номер
    // основания - по нему же запрос кладёт сбор контактов бокса.
    int32 count = 0;
    Vector3 point;
    for (int32 cursor = NextBoxPoint(&point); cursor != 0; cursor = NextBoxPoint(&point)) {
        const ColPoint& query = mColQueries[cursor - 1];
        const Vector3 offset  = query.mHitPoint - pose.TransformPoint(point);
        // NaN проходит
        if (query.mHitOwner == nullptr && !(offset.DotD(offset) >= 25.0)) {
            contacts[count] = query;
            ++count;
        }
    }
    if (count == 0) {
        const Vector3 base = pose.TransformPoint(mBodyMatrixInv.pos - gWorldUp * mBodyMatrixInv.pos.z);
        Vector3 top        = base + gWorldUp * 10.0f;
        Vector3 bottom     = base - gWorldUp * 10.0f;
        ColPoint hit;
        BlockRoom* const room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(mBlockA), &pose.pos, &top);
        if ((QuerySegmentContact(this, room, &top, &bottom, &hit) & kColHit) != 0 && hit.mHitOwner == nullptr) {
            count       = 1;
            contacts[0] = hit;
        }
    }
    if (!renderer->IsSideEffectFree()) {
        RenderContactShadow(contacts, count, corners, tech.mBodySize.z, treeShadow != 0 ? 1 : 0, *renderer->GetWorldCameraPos());
    }
    return result;
}
