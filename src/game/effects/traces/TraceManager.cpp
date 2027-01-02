#include "game/effects/traces/TraceManager.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/BlockTraceGroup.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/traces/TraceGround.h"
#include "game/effects/traces/TraceNode.h"
#include "game/tasks/TaskManager.h"
#include "game/world/GameModule.h"
#include "graphics/Material.h"

#include <cstdio>
#include <cstring>
#include <new>

// Минимальная длина сегмента следа
static const float kMinSegmentLen = 0.2f;
// Подъём вершин над землёй
static const float kTraceZLift = 0.1f;

// --- TraceManager ---

// 0x4BCDE0 - count беззнаковый
Material* TraceManager::FindMaterial(const char* name, GameModule* module) {
    const uint32 count = (uint32)module->mMaterialCount;
    for (uint32 i = 0; i < count; ++i) {
        Material* const mat = &module->mMaterials[i];
        if (!strcmp(mat->mName, name)) {
            return mat;
        }
    }
    return nullptr;
}

// 0x4BC7F0 - найденный материал не проверяется на null: без "trace0"/"shadow0"
// в модуле "common" - разыменование NULL. mBlock выставляет AttachToContainer
TraceManager::TraceManager(const char* prefix, TheGame* game, int32 capacity) {
    mGame           = game;
    mMaterialModule = mGame->FindGameModule("common");

    for (int32 i = 0; i < kLayerCount; ++i) {
        char name[256];
        sprintf(name, "%s%d", prefix, i);
        mMaterials[i] = FindMaterial(name, mMaterialModule);
        mMaterials[i]->mFlags |= MATERIAL_NOZWRITE;
    }

    mCapacity    = capacity;
    mState       = new int32[mCapacity];
    mLastFrame   = new int32[mCapacity];
    mSlots       = new TraceSlot[mCapacity];
    mSlotsUnused = new TraceSlot[mCapacity];

    for (int32 i = 0; i < mCapacity; ++i) {
        mState[i]     = kTraceNoPoint;
        mLastFrame[i] = 0;
    }
}

// 0x4BCD40 - узлы mNodes только зануляются: ими владеет дерево блоков,
// они умирают вместе с mBlock
TraceManager::~TraceManager() {
    delete[] mState;
    delete[] mLastFrame;
    delete[] mSlots;
    delete[] mSlotsUnused;

    if (mBlock) {
        mBlock->Remove();
        // Поле перечитывается: Remove может его обнулить
        if (mBlock) {
            delete mBlock;
        }
        mBlock = nullptr;
    }

    for (int32 i = 0; i < kNodeCount; ++i) {
        mNodes[i] = nullptr;
    }
    mNodeIndex = 0;
}

// 0x4BCAB0 - у нового блока обнуляется bounding-сфера и снимается Hidden уже после
// добавления в дерево родителя. Повторный вызов с тем же контейнером ничего не делает
void TraceManager::AttachToContainer(BlockContainer* parent) {
    if (mParent == parent) {
        return;
    }
    mParent = parent;

    mBlock = BlockContainer::FindBlockByName<BlockTraceGroup>(parent, "_TDTN");
    if (mBlock) {
        parent->AddBlock(0, mBlock);
        return;
    }

    BlockContainer* attachTo = mParent;

    BlockTraceGroup* block = new BlockTraceGroup();
    block->mModule         = mMaterialModule;

    if (attachTo) {
        attachTo->AddBlock(0, block);
    }

    block->ClearFlag(BlockFlag::Hidden);
    block->mPos.center = Vector3();
    block->mPos.radius = 0.0f;

    for (int32 layer = 0; layer < BlockTraceGroup::kLayerCount; ++layer) {
        block->mMaterials[layer]  = mMaterials[layer];
        block->mBatchCount[layer] = 0;
    }

    mBlock = block;
}

// 0x4BCE60 - конечный автомат пера на колесо. Граница слота проверяется как
// slot > mCapacity: slot == mCapacity пишет за конец всех трёх массивов
void TraceManager::AddPoint(const ColPoint* contact, float width, int32 slot, int32 layer) {
    if (slot > mCapacity || slot < 0) {
        return;
    }

    const int32 tick = mGame->mTaskManager.mTickCount;

    // Пропущен хотя бы один полный кадр -> след порван, перо начинается заново
    if (mLastFrame[slot] + 1 < tick) {
        mState[slot] = kTraceNoPoint;

        const int32 nodeIdx = (int32)((uint32)mNodeIndex % (uint32)kNodeCount);
        if (!mNodes[nodeIdx]) {
            TraceNode* const node = new TraceNode();
            // Узел публикуется в дерево до выдачи буферов
            mBlock->AddBlock(0, node);
            node->ClearFlag(BlockFlag::Hidden);
            node->mPos.center = Vector3();
            node->mPos.radius = 0.0f;

            for (int32 i = 0; i < TraceNode::kLayerCount; ++i) {
                node->mVerts[i]     = new EffectVertex[TraceNode::kVertCapacity];
                node->mVertCount[i] = 0;
            }
            mNodes[nodeIdx] = node;
        }
    }

    TraceSlot& pen = mSlots[slot];

    switch (mState[slot]) {
        case kTraceNoPoint: {
            // Первая точка: запомнить положение и привязку, полосы ещё нет
            mState[slot] = kTraceOnePoint;
            pen.mPos0    = contact->mHitPoint;

            TraceGroundRef ground;
            ground.SetFromContact(contact);
            pen.mGround0 = ground;
            pen.mWidth0  = width;
            break;
        }

        case kTraceOnePoint: {
            // Вторая точка: если отошли достаточно далеко - открыть полосу.
            // Порог меряется у настоящей дельты
            const Vector3 delta = pen.mPos0 - contact->mHitPoint;
            if (delta.Length() < kMinSegmentLen) {
                break;
            }

            pen.mPos1 = contact->mHitPoint;
            pen.mDir0 = (pen.mPos1 - pen.mPos0).Normalized();
            pen.mDir1 = pen.mDir0;

            TraceGroundRef ground;
            ground.SetFromContact(contact);
            pen.mGround1 = ground;
            pen.mWidth1  = width;

            const float dot = pen.mDir1.Dot(pen.mDir0);
            if (gTraceMinDirDot > dot) {
                mState[slot] = kTraceNoPoint;
            } else {
                EmitQuad(slot, layer);
                mState[slot] = kTraceStrip;
            }
            break;
        }

        case kTraceStrip: {
            // Продолжение полосы. Порог меряется у абсолютной мировой позиции, а не у дельты,
            // и mPos0 тут же затирается: фильтра по длине шага здесь фактически нет
            pen.mPos0 = contact->mHitPoint;
            if (pen.mPos0.Length() < kMinSegmentLen) {
                break;
            }

            pen.mPos0    = pen.mPos1;
            pen.mDir0    = pen.mDir1;
            pen.mGround0 = pen.mGround1;
            pen.mWidth0  = pen.mWidth1;

            pen.mPos1 = contact->mHitPoint;
            pen.mDir1 = (pen.mPos1 - pen.mPos0).Normalized();

            // Привязка собирается во временной и копируется целиком: при непригодном типе формы
            // в слот уезжают нули, а не прежнее содержимое
            TraceGroundRef ground;
            ground.SetFromContact(contact);
            pen.mGround1 = ground;
            pen.mWidth1  = width;

            const float dot = pen.mDir1.Dot(pen.mDir0);
            if (gTraceMinDirDot > dot) {
                mState[slot] = kTraceNoPoint;
            } else {
                EmitQuad(slot, layer);
            }
            break;
        }

        default:
            break;
    }

    mLastFrame[slot] = tick;
}

// 0x4BD960 - четырёхугольник полосы между mPos0 и mPos1 двумя треугольниками в кольцевой
// буфер узла. Боковые векторы не нормализуются: на склонах полоса сужается пропорционально
// синусу угла; деление на mWidth1 без проверки на ноль
void TraceManager::EmitQuad(int32 slotIndex, int32 layer) {
    TraceSlot& pen = mSlots[slotIndex];

    // Боковой вектор в предыдущей точке - крест нормали земли и направления
    const Vector3 side0 = pen.mGround0.mHitNormal.Cross(pen.mDir0);
    const Vector3 side1 = pen.mGround1.mHitNormal.Cross(pen.mDir1);

    // V тянется пропорционально длине сегмента в ширинах следа; деление до округления до float
    const float ratio      = (float)((pen.mPos1 - pen.mPos0).Length() / pen.mWidth1);
    const float halfWidth0 = pen.mWidth0 * 0.5f;
    const float halfWidth1 = pen.mWidth1 * 0.5f;

    const Vector3 corner0 = pen.mPos0 - side0 * halfWidth0;
    const Vector3 corner1 = pen.mPos0 + side0 * halfWidth0;
    const Vector3 corner2 = pen.mPos1 - side1 * halfWidth1;
    const Vector3 corner3 = pen.mPos1 + side1 * halfWidth1;

    // Нормаль у всех вершин константная; диффузного цвета в этом FVF нет, затухание - на материале
    const Vector3 normal {0.0f, 0.0f, 1.0f};

    EffectVertex quad[4];
    quad[0] = {corner0, normal, 0.0f, 0.0f};
    quad[1] = {corner1, normal, 1.0f, 0.0f};
    quad[2] = {corner2, normal, 0.0f, ratio};
    quad[3] = {corner3, normal, 1.0f, ratio};

    // Драпировка по земле: Z каждой вершины берётся из привязок слота
    for (int32 i = 0; i < 4; ++i) {
        quad[i].pos.z = TraceSampleGroundPair(quad[i].pos.x, quad[i].pos.y, &pen.mGround1, &pen.mGround0);
    }

    // Фолбэк по сентинелу (и NaN). Ближняя кромка берёт высоту только предыдущей привязки,
    // дальняя - среднее двух
    if (!TraceGroundHit(quad[0].pos.z)) {
        quad[0].pos.z = pen.mGround0.mHitPoint.z;
    }
    if (!TraceGroundHit(quad[1].pos.z)) {
        quad[1].pos.z = pen.mGround0.mHitPoint.z;
    }
    if (!TraceGroundHit(quad[2].pos.z)) {
        quad[2].pos.z = (pen.mGround1.mHitPoint.z + pen.mGround0.mHitPoint.z) * 0.5f;
    }
    if (!TraceGroundHit(quad[3].pos.z)) {
        quad[3].pos.z = (pen.mGround1.mHitPoint.z + pen.mGround0.mHitPoint.z) * 0.5f;
    }

    for (int32 i = 0; i < 4; ++i) {
        quad[i].pos.z = kTraceZLift + quad[i].pos.z;
    }

    // Кольцо без клампа на элемент: от вылета за буфер спасает только то, что счётчик
    // растёт строго по 6, а kVertRing кратен 6
    TraceNode* const node   = mNodes[(uint32)mNodeIndex % (uint32)kNodeCount];
    const uint32 idx        = node->mVertCount[layer] % (uint32)TraceNode::kVertRing;
    EffectVertex* const buf = node->mVerts[layer];

    buf[idx + 0] = quad[1];
    buf[idx + 1] = quad[3];
    buf[idx + 2] = quad[2];
    buf[idx + 3] = quad[2];
    buf[idx + 4] = quad[1];
    buf[idx + 5] = quad[0];

    node->mVertCount[layer] += 6;
}
