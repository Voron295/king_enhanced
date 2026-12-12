#include "game/blocks/model/BlockModel7.h"

#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/model/ModelElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"

// mFormatFlag = 1 - маркер "читать формат из файла" (файловый тип 37)
BlockModel7::BlockModel7(const char* name, int32 hasFormat)
    : BlockContainer(name, BlockType::Model7, 1) {
    mVerticesCount  = 0;
    mVertices       = nullptr;
    mVertexNormals  = nullptr;
    mLinkedBlock    = nullptr;
    mFormatFlag     = hasFormat;
    mCollisionOwner = nullptr;
}

// 0x5A7270
BlockModel7::~BlockModel7() {
    delete[] mVertices;
    delete[] mVertexNormals;
}

// 0x5F2D90 - обёртка запекателя меша
void BlockModel7::BuildRenderData(RenderBuildContext* ctx) {
    BuildMeshRenderData(&mPrimData, &mFormatFlag, ctx, mVerticesCount, mVertices, mVertexNormals);
}

// 0x5F27C0
// Формат: bounding-сфера, имя прокси коллизии, [packed-формат если mFormatFlag],
// вершины, бюджет детей. Детям через data1/data2 передаются вершины и нормали!
int BlockModel7::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mLinkedBlock);

    if (mFormatFlag) {
        mFormatFlag = ReadIntFromFile(f);
    }
    ReadMeshVertices(f, mFormatFlag, mVerticesCount, mVertices, mVertexNormals);
    mFormatFlag &= kMeshNormalModeMask;

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, mVertices, mVertexNormals);
}

// 0x5F2660 - рендер без пространства (геометрия в координатах родителя). Видимость проверяется один раз:
// до списка детей матрица и сфера не меняются. При ранних выходах gCurrentRenderingBlockContainer
// остаётся выставленным
int BlockModel7::Render(int renderFlags, Renderer* renderer) {
    gCurrentRenderingBlockContainer = this;
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    const int visibility = renderer->IsPointVisible(&mPos);
    if (!visibility) {
        return 0;
    }
    const Renderer::SubtreeAcceptScope accept(renderer, visibility);
    RenderMesh(renderFlags, renderer);
    gCurrentRenderingBlockContainer = nullptr;
    return 1;
}

int BlockModel7::RenderListed(int renderFlags, Renderer* renderer) {
    gCurrentRenderingBlockContainer = this;
    RenderMesh(renderFlags, renderer);
    gCurrentRenderingBlockContainer = nullptr;
    return 1;
}

void BlockModel7::RenderMesh(int renderFlags, Renderer* renderer) {
    gPrimNormalMode = mFormatFlag;
    gPrimVertsCount = mVerticesCount;
    if (mFormatFlag == kMeshNormals || mFormatFlag == kMeshVertexColors || mFormatFlag == kMeshIntensity) {
        gPrimData = &mPrimData;
    } else {
        gPrimData = nullptr;
    }
    RenderChildList(0, renderFlags, renderer);
    gPrimVertsCount = 0;
    gPrimNormalMode = 0;
    gPrimData       = nullptr;
}

int BlockModel7::GetViewVisibility(RenderCollector& collector) {
    return IsRenderable() ? collector.IsPointVisible(&mPos) : 0;
}

// 0x5F2DC0 - без трансформации матрицы: с kColQueryGeometry коллизия делегируется прокси mLinkedBlock
// (с kColQueryInProxy), при попадании ColPoint получает mCollisionOwner
int BlockModel7::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if (colFlags & kColQueryInProxy) {
        return ProcessColPointChildList(0, colFlags, point);
    }
    if (!mLinkedBlock || !(colFlags & kColQueryGeometry)) {
        return ProcessColPointChildList(0, colFlags, point);
    }

    int r = mLinkedBlock->ProcessColPoint(colFlags | kColQueryInProxy, point);
    if (r & kColHit) {
        point.mHitOwner = mCollisionOwner;
    }
    return r;
}

// 0x5F2750
int BlockModel7::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}

// 0x5A7260
BlockBase* BlockModel7::GetLinkedBlock() {
    return mLinkedBlock;
}
