#include "game/blocks/collision/BlockBspNode.h"

#include "game/blocks/collision/ColPoint.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

BlockBspNode::BlockBspNode(const char* name)
    : BlockContainer(name, BlockType::Container2, kListCount) {
    mSplitPlane = {};
}

// 0x5F44C0. Блок уходит в kListFront (перед плоскостью или на ней) или kListBack (целиком за ней) по стороне
// своей сферы
int BlockBspNode::PushBlock(BlockBase* block) {
    Vector3 pos {};
    block->GetPos(pos);
    BoundSphere sphere = block->mPos;
    const float side   = mSplitPlane.SignedDistance(pos);

    int32 list = kListFront;
    // NaN уходит в kListBack
    if (!(side - sphere.radius > 0.0f) && !(side + sphere.radius >= 0.0f)) {
        list = kListBack;
    }
    PushIntoList(list, block);
    return 1;
}

void BlockBspNode::PushIntoList(int32 id, BlockBase* block) {
    for (BlockBase* child = GetChildListHead(id); child; child = static_cast<BlockBase*>(child->mNext)) {
        if (child->PushBlock(block)) {
            return;
        }
    }
    AddBlock(id, block);
}

// 0x5F48F0
// Формат: bounding-сфера, плоскость (Vector4), бюджет детей
// (слот 1 в файле отсутствует)
int BlockBspNode::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);
    ReadVector4FromFile(mSplitPlane, f);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, kListCount, data1, data2);
}

// 0x5F4810 - painter's algorithm: дальняя от камеры сторона первой, потом
// ближняя, список 1 (coplanar) - последним; kDrawReverse инвертирует выбор
int BlockBspNode::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    VisitOrdered(renderFlags, renderer->IsCameraFrontOfPlane(&mSplitPlane), [&](int list) { RenderChildList(list, renderFlags, renderer); });
    return 1;
}

void BlockBspNode::Collect(int renderFlags, RenderCollector& collector) {
    if (BeginCollect(collector)) {
        VisitOrdered(renderFlags, collector.IsCameraFrontOfPlane(&mSplitPlane), [&](int list) { CollectChildList(list, renderFlags, collector); });
    }
}

template <class Visit>
void BlockBspNode::VisitOrdered(int renderFlags, int cameraFront, Visit visit) {
    int farList, nearList;
    if ((renderFlags & kDrawReverse) != cameraFront) {
        farList  = kListFront;
        nearList = kListBack;
    } else {
        farList  = kListBack;
        nearList = kListFront;
    }
    visit(farList);
    visit(nearList);
    visit(kListCoplanar);
}

// 0x5F4930 - всегда сначала список 1 (coplanar), затем оба полупространства:
// порядок по знаку dot(plane, мировое начало сегмента), выход на первом попадании
int BlockBspNode::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }

    int r = ProcessColPointChildList(kListCoplanar, colFlags, point);
    if (r) {
        return r;
    }

    Vector3 p  = point.mMatrix.TransformPoint(point.mSegStart);
    float side = mSplitPlane.normal.x * p.x + mSplitPlane.normal.y * p.y + mSplitPlane.normal.z * p.z + mSplitPlane.dist;
    if (side <= 0.0f) {
        r = ProcessColPointChildList(kListBack, colFlags, point);
        if (!r) {
            r = ProcessColPointChildList(kListFront, colFlags, point);
        }
    } else {
        r = ProcessColPointChildList(kListFront, colFlags, point);
        if (!r) {
            r = ProcessColPointChildList(kListBack, colFlags, point);
        }
    }
    return r;
}

// 0x5F4880 - обход всех трех списков по порядку (выбора стороны по плоскости
// в этом проходе нет - он только в Render/ProcessColPoint)
int BlockBspNode::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(kListFront, renderFlags, nodeMatrix, viewMatrix, renderer);
    PreRenderChildList(kListCoplanar, renderFlags, nodeMatrix, viewMatrix, renderer);
    PreRenderChildList(kListBack, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}
