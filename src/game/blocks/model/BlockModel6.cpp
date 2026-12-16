#include "game/blocks/model/BlockModel6.h"

#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/blocks/model/ModelElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

// mFormatFlag = 1 - маркер "читать формат из файла" (файловый тип 36)
BlockModel6::BlockModel6(const char* name, int32 hasFormat)
    : BlockContainer(name, BlockType::Model6, 1) {
    mLinkedBlock    = nullptr;
    mVerticesCount  = 0;
    mVertices       = nullptr;
    mVertexNormals  = nullptr;
    mFormatFlag     = hasFormat;
    mSpace          = nullptr;
    mCollisionOwner = nullptr;
}

// 0x5F0680
BlockModel6::~BlockModel6() {
    delete[] mVertices;
    delete[] mVertexNormals;
}

// 0x5F33A0 - обёртка запекателя меша (аргументы: кэш примитива, режим формата
// как IN/OUT, ctx, вершины/нормали блока)
void BlockModel6::BuildRenderData(RenderBuildContext* ctx) {
    BuildMeshRenderData(&mPrimData, &mFormatFlag, ctx, mVerticesCount, mVertices, mVertexNormals);
}

// 0x5F2E30 - позиция (центр bounding-сферы) через матрицу пространства. mSpace не проверяется на null
bool BlockModel6::GetPos(Vector3& pos) {
    Matrix m;
    mSpace->GetMatrix(m);
    pos = m.TransformPoint(mPos.center);
    return true;
}

// 0x5F3150
// Формат: bounding-сфера, имя пространства, имя прокси коллизии,
// [packed-формат если mFormatFlag], вершины, бюджет детей.
// Детям через data1/data2 передаются массивы вершин и нормалей!
int BlockModel6::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    mOnSpace = gNamedResourceStorage.SetLink(name, &mSpace);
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

// 0x5F2F00 - мировая матрица из mSpace в стек трансформов, публикация контекста меша в глобалы, отрисовка
// детей, очистка контекста. При раннем выходе gCurrentRenderingBlockContainer остаётся выставленным
int BlockModel6::Render(int renderFlags, Renderer* renderer) {
    Matrix local;
    gCurrentRenderingBlockContainer = this;
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    const bool relative = mSpace->GetMatrix(local, renderer->GetInstanceState());
    if (const int visibility = renderer->IsSphereVisible(mPos, local, relative)) {
        const Renderer::SubtreeAcceptScope accept(renderer, visibility);
        renderer->SetupWorldTransform(&local, relative);
        RenderMesh(renderFlags, renderer);
        renderer->ResetWorldTransform();
    }
    gCurrentRenderingBlockContainer = nullptr;
    return 1;
}

int BlockModel6::RenderListed(int renderFlags, Renderer* renderer) {
    Matrix local;
    gCurrentRenderingBlockContainer = this;
    const bool relative             = mSpace->GetMatrix(local, renderer->GetInstanceState());
    renderer->SetupWorldTransform(&local, relative);
    RenderMesh(renderFlags, renderer);
    gCurrentRenderingBlockContainer = nullptr;
    renderer->ResetWorldTransform();
    return 1;
}

void BlockModel6::RenderMesh(int renderFlags, Renderer* renderer) {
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

int BlockModel6::GetViewVisibility(RenderCollector& collector) {
    if (!IsRenderable()) {
        return 0;
    }
    Matrix local;
    const bool relative = mSpace->GetMatrix(local, collector.GetInstanceState());
    return collector.IsSphereVisible(mPos, local, relative);
}

// 0x5F33D0 - обратная матрица mSpace, прокси mLinkedBlock при kColQueryGeometry (ColPoint получает
// mCollisionOwner), восстановление матрицы только при промахе
int BlockModel6::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }

    Matrix backup = point.mMatrix;

    mSpace->EnterSpace(point.mMatrix, point.mInstanceState);

    int r;
    if (colFlags & kColQueryInProxy) {
        r = ProcessColPointChildList(0, colFlags, point);
    } else if (mLinkedBlock && (colFlags & kColQueryGeometry)) {
        r = mLinkedBlock->ProcessColPoint(colFlags | kColQueryInProxy, point);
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

// 0x5F3020 - обход списка 0 через матрицу пространства mSpace
int BlockModel6::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }

    Matrix local;
    const bool relative = mSpace->GetMatrix(local, renderer->GetInstanceState());

    Matrix saved = *nodeMatrix;
    *nodeMatrix  = local * (*viewMatrix);

    renderer->SetupWorldTransform(&local, relative);
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    renderer->ResetWorldTransform();

    *nodeMatrix = saved;
    return 1;
}

// 0x5F0670
BlockBase* BlockModel6::GetLinkedBlock() {
    return mLinkedBlock;
}
