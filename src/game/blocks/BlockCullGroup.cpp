#include "BlockCullGroup.h"

#include "io/GameFile.h"

#include <cmath>

BlockCullGroup::BlockCullGroup(const char* name)
    : BlockContainer(name, BlockType::CullGroup, 1) {
    mSphereRadius = 0.0f;
}

// 0x5FA2F0
// Формат: bounding-сфера блока, три вектора (первый отбрасывается,
// далее min и max углы AABB), бюджет детей
int BlockCullGroup::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    Vector3 unused {};
    Vector3 minCorner {};
    Vector3 maxCorner {};
    ReadVectorFromFile(unused, f);
    ReadVectorFromFile(minCorner, f);
    ReadVectorFromFile(maxCorner, f);

    mSphereCenter.x = (maxCorner.x + minCorner.x) * 0.5f;
    mSphereCenter.y = (maxCorner.y + minCorner.y) * 0.5f;
    mSphereCenter.z = (maxCorner.z + minCorner.z) * 0.5f;

    float dx      = maxCorner.x - minCorner.x;
    float dy      = maxCorner.y - minCorner.y;
    float dz      = maxCorner.z - minCorner.z;
    mSphereRadius = (float)(sqrt(dx * (double)dx + dy * (double)dy + dz * (double)dz) * 0.5);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5FA440
int BlockCullGroup::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    RenderChildList(0, renderFlags, renderer);
    return 1;
}

void BlockCullGroup::Collect(int renderFlags, RenderCollector& collector) {
    if (BeginCollect(collector)) {
        CollectChildList(0, renderFlags, collector);
    }
}

// 0x5F3D10
int BlockCullGroup::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5FCBE0
int BlockCullGroup::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}
