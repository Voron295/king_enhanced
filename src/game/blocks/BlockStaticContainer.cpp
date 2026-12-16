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
    mOnSpace = gNamedResourceStorage.SetLink(name, &mAttachSpace);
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

    const bool relative  = mAttachSpace->GetMatrix(local, renderer->GetInstanceState());
    const int visibility = renderer->IsSphereVisible(mPos, local, relative);
    if (!visibility) {
        return 1;
    }
    const Renderer::SubtreeAcceptScope accept(renderer, visibility);
    renderer->SetupWorldTransform(&local, relative);
    RenderChildList(0, renderFlags, renderer);
    renderer->ResetWorldTransform();
    return 1;
}

void BlockStaticContainer::Collect(int renderFlags, RenderCollector& collector) {
    if (!BeginCollect(collector)) {
        return;
    }
    Matrix local;
    const bool relative  = mAttachSpace->GetMatrix(local, collector.GetInstanceState());
    const int visibility = collector.IsSphereVisible(mPos, local, relative);
    if (!visibility) {
        return;
    }
    const RenderCollector::SubtreeAcceptScope accept(collector, visibility);
    collector.PushWorld(local, relative);
    CollectChildList(0, renderFlags, collector);
    collector.PopWorld();
}

// 0x5F4360 - матрица запроса домножается на обратную матрицу пространства; восстанавливается только при промахе,
// при попадании контакт остаётся в системе пространства. С kColQueryGeometry коллизия делегируется прокси
// с kColQueryInProxy; при попадании ColPoint получает mCollisionOwner
int BlockStaticContainer::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }

    Matrix backup = point.mMatrix;

    mAttachSpace->EnterSpace(point.mMatrix, point.mInstanceState);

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
    const bool relative = mAttachSpace->GetMatrix(local, renderer->GetInstanceState());

    Matrix saved = *nodeMatrix;
    *nodeMatrix  = local * (*viewMatrix);

    renderer->SetupWorldTransform(&local, relative);
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    renderer->ResetWorldTransform();

    *nodeMatrix = saved;
    return 1;
}

// 0x5F0670
BlockBase* BlockStaticContainer::GetLinkedBlock() {
    return mCollisionProxy;
}
