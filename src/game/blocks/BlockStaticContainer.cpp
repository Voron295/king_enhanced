#include "BlockStaticContainer.h"

#include "BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

BlockStaticContainer::BlockStaticContainer(const char* name)
    : BlockContainer(name, BlockType::ContainerStatic, 1) {
    mCollisionProxy = nullptr;
    mAttachSpace    = nullptr;
    mCollisionOwner = nullptr;
}

// 0x5F4030 - позиция (центр bounding-сферы) через матрицу mAttachSpace. mAttachSpace не проверяется на null
bool BlockStaticContainer::GetPos(Vector3& pos) {
    Matrix m;
    mAttachSpace->GetMatrix(m);
    pos = m.TransformPoint(mPos.center);
    return true;
}

// 0x5F42D0
// Формат: bounding-сфера, имя пространства, имя прокси коллизии, бюджет детей
int BlockStaticContainer::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mAttachSpace);
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mCollisionProxy);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5F4100 - мировая матрица из mAttachSpace в стек трансформов,
// список 0 при видимой bounding-сфере
int BlockStaticContainer::Render(int renderFlags, Renderer* renderer) {
    Matrix local;
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    Matrix* world = mAttachSpace->GetMatrix(local);
    renderer->SetupWorldTransform(&local, world);
    if (renderer->IsPointVisible(&mPos)) {
        RenderChildList(0, renderFlags, renderer);
    }
    renderer->ResetWorldTransform();
    return 1;
}

// 0x5F4360 - матрица запроса домножается на обратную матрицу пространства; восстанавливается только при промахе,
// при попадании контакт остаётся в системе пространства. С kColQueryGeometry коллизия делегируется прокси
// с kColQueryInProxy; при попадании ColPoint получает mCollisionOwner
int BlockStaticContainer::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }

    Matrix backup = point.mMatrix;

    // Матрица пространства стартует нулевой: режим >= 3 оставит её нулевой, не identity
    Matrix spaceM(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    int mode = (int)(intptr_t)mAttachSpace->GetMatrix(spaceM);
    Matrix inv;
    inv = spaceM.GetInverse();
    if (mode == 1) {
        point.mMatrix = point.mMatrix * inv;
    } else if (mode == 0) {
        point.mMatrix = inv;
    }

    int r;
    if (colFlags & kColQueryInProxy) {
        r = ProcessColPointChildList(0, colFlags, point);
    } else if (mCollisionProxy && (colFlags & kColQueryGeometry)) {
        r = mCollisionProxy->ProcessColPoint(colFlags | kColQueryInProxy, point);
        if (r & kColHit) {
            point.mHitOwner = mCollisionOwner;
        }
    } else {
        r = ProcessColPointChildList(0, colFlags, point);
    }

    if (!(r & kColHit)) {
        point.mMatrix = backup;
    }
    return r;
}

// 0x5F41A0 - обход списка 0 через матрицу пространства mAttachSpace:
// nodeMatrix (model->view текущего узла) подменяется на localMatrix * viewMatrix (камера),
// трансформ проталкивается в стек Renderer, после обхода все
// восстанавливается
int BlockStaticContainer::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }

    Matrix local;
    Matrix* result = mAttachSpace->GetMatrix(local);

    Matrix saved = *nodeMatrix;
    *nodeMatrix  = local * (*viewMatrix);

    renderer->SetupWorldTransform(&local, result);
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    renderer->ResetWorldTransform();

    *nodeMatrix = saved;
    return 1;
}

// 0x5F0670
BlockBase* BlockStaticContainer::GetLinkedBlock() {
    return mCollisionProxy;
}
