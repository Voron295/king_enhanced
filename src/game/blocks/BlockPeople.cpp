#include "BlockPeople.h"

#include "BlockGenerator.h"
#include "core/Log.h"
#include "game/world/GameModule.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cstdio>

// 0x69621C - синглтон блока людей. Пишут фабрика Create и Destroy; читает
// наполнитель PeopleResourceCallback, чтобы дотянуться до буфера
static BlockPeople* gBlockPeople = nullptr;

// Сколько dword'ов лежит в mParams.mValues у блока человека - единственный признак, по которому
// наполнитель отличает свой дескриптор от чужого: загрузчик b3d читает значения сырым fread без типа
static const int32 kPeopleValueCount = 22;

// Контейнер типа 5 с одним списком детей
BlockPeople::BlockPeople()
    : BlockEffectGroup("PeopleNode") {}

// 0x4CCB50 - сперва снятие из дерева, потом обнуление счётчика
BlockPeople::~BlockPeople() {
    BlockBase::Remove();
    mCount = 0;
}

// 0x4CC960. Переполнение проверяется на равенство: счётчик, перескочивший 100, писал бы за границу массива
void BlockPeople::AddQuad(const EffectVertex* quad, Material* material) {
    if (mCount == kMaxQuads) {
        return;
    }
    memcpy(&mVertices[4 * mCount], quad, 4 * sizeof(EffectVertex));
    mMaterials[mCount] = material;
    ++mCount;
}

// 0x4CC9B0. При parent == nullptr глобал зануляется, но блок всё равно создаётся и parent разыменовывается;
// единственный вызыватель (AEffectsInit) всегда передаёт живой контейнер
int BlockPeople::Create(BlockBase* parent) {
    if (!parent) {
        gBlockPeople = nullptr;
    }

    BlockPeople* block = new BlockPeople();
    gBlockPeople       = block;
    return parent->AddBlock(0, block);
}

// 0x4CCBB0 - зовётся с выгрузки уровня (AEffectsShutdown <- TheGame::EndLevel)
void BlockPeople::Destroy() {
    if (gBlockPeople) {
        delete gBlockPeople;
        gBlockPeople = nullptr;
    }
}

// 0x4CCA50. Материал у квадов свой, подряд идущие квады одного материала - одна отрисовка. Квады копятся
// в мире и переводятся в пространство блока. Счётчик обнуляется на всех путях, включая ранний выход, -
// иначе кадр без отрисовки оставил бы позади старые квады
int BlockPeople::Render(int renderFlags, Renderer* renderer) {
    // Квады копит и обнуляет главный вид
    if (renderer->IsSideEffectFree()) {
        return 0;
    }
    if (!BlockEffectGroup::Render(renderFlags, renderer) || mCount == 0) {
        mCount = 0;
        return 0;
    }

    const Matrix toLocal = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop].GetInverse();
    for (int32 i = 0; i < 4 * mCount; ++i) {
        EffectVertex& vertex = mVertices[i];
        vertex.pos           = toLocal.TransformPoint(vertex.pos);
        vertex.normal        = toLocal.TransformDir(vertex.normal);
    }

    for (int32 first = 0; first < mCount;) {
        int32 end = first + 1;
        while (end < mCount && mMaterials[end] == mMaterials[first]) {
            ++end;
        }
        scene3d::MaterialDesc material;
        if (renderer->DescribeMaterial(mMaterials[first], 1, &material)) {
            const uint32 quads = static_cast<uint32>(end - first);
            scene3d::DynamicDraw draw;
            draw.mFormat      = scene3d::VertexFormat::Lit1;
            draw.mVertices    = &mVertices[4 * first];
            draw.mVertexCount = 4 * quads;
            draw.mIndexBuffer = gScene3D.GetIndexPattern(scene3d::IndexPattern::Quads);
            draw.mIndexCount  = 6 * quads;
            draw.mCull        = scene3d::CullOverride::None;
            rhi::CountEffectDraw(rhi::kEffectPeople, draw.mVertexCount);
            gScene3D.DrawDynamic(material, draw);
        }
        first = end;
    }

    mCount = 0;
    return 1;
}

// 0x4CC130 - наполнитель "$$People". Зовёт его BlockGenerator::Render через mRenderCallback раз за кадр
// на каждого человека; люди статичны, поэтому вся работа - развернуть готовый квад к камере и сдать его
// блоку-накопителю. renderFlags не используется
int PeopleResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block) {
    (void)renderFlags;

    if (!block || !renderer || !gBlockPeople || gMenuControls->GetRecordPlayState() == kReplayPlayback) {
        return 0;
    }
    // Проход без побочных эффектов накопитель не рисует и не обнуляет: его квады, развёрнутые к
    // камере тени или пробы, ушли бы в следующий главный вид
    if (renderer->IsSideEffectFree()) {
        return 0;
    }

    ShapeParams* params = &block->mParams;
    if (!params || params->mValueCount != kPeopleValueCount) {
        return 0;
    }
    PeopleQuadDesc* desc = reinterpret_cast<PeopleQuadDesc*>(params->mValues);

    // Опорная точка квада - центр bounding-сферы блока
    Vector3 basePos = block->mPos.center;

    Material* material = block->mCachedMaterial;
    if (!material) {
        char name[48];
        sprintf(name, "people%d", desc->mTextureIndex);
        int index = 0;
        material  = FindModuleMaterial(name, block->mModule, &index);
        if (!material) {
            DebugLogOnce("people: material %s not found in module %s", name, block->mModule ? block->mModule->mModuleName : "-");
            return 0;
        }
        block->mCachedMaterial = material;
    }

    // Направление на камеру в локальном пространстве блока: forward камерного пространства через
    // inverse(world * view)
    Matrix inv = (renderer->mWorldMatrixStack[renderer->mWorldMatrixTop] * renderer->mViewMatrix)
                     .GetInverse();
    Vector3 t {
        gWorldFront.z * inv.up.x + gWorldFront.y * inv.front.x + gWorldFront.x * inv.right.x,
        gWorldFront.z * inv.up.y + gWorldFront.y * inv.front.y + gWorldFront.x * inv.right.y,
        gWorldFront.z * inv.up.z + gWorldFront.y * inv.front.z + gWorldFront.x * inv.right.z};
    Vector3 viewDir = t.Normalized();

    // side = cross(viewDir, gWorldUp). При вырождении (камера смотрит вдоль вертикали) берётся мировая ось X
    // без нормализации
    Vector3 side {gWorldUp.z * viewDir.y - gWorldUp.y * viewDir.z,
        gWorldUp.x * viewDir.z - gWorldUp.z * viewDir.x,
        gWorldUp.y * viewDir.x - gWorldUp.x * viewDir.y};
    if (side.Length() >= 0.00001) {
        side = side.Normalized();
    } else {
        side = gWorldRight;
    }

    Vector3 normal = -viewDir;

    // Квад уходит блоку в мировых координатах: блок рисуется в своём пространстве
    const Matrix& toWorld = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop];
    EffectVertex quad[4];
    for (int32 i = 0; i < 4; ++i) {
        const PeopleQuadCorner& c = desc->mCorners[i];
        // Группировка сложений: ((side*a + viewDir*b) + up*c) + base
        Vector3 pos = side * c.mSide + viewDir * c.mView + gWorldUp * c.mUp + basePos;
        quad[i].Set(toWorld.TransformPoint(pos), toWorld.TransformDir(normal), c.mU, c.mV);
    }

    gBlockPeople->AddQuad(quad, material);
    return 1;
}
