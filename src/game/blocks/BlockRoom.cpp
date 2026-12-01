#include "BlockRoom.h"

#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/world/RoomRoad.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cstring>

// 0x5FC650
BlockRoom::BlockRoom(const char* name)
    : BlockContainer(name, BlockType::Room, 1) {}

// 0x5FCC30. Освобождается только голова списка дорог: сами RoomRoad и их массивы не удаляются нигде.
// RoadList должен оставаться с тривиальным деструктором (static_assert в RoomRoad.h)
BlockRoom::~BlockRoom() {
    delete mRoads;
}

// 0x5FCA60 - динамический блок уходит в список 0 комнаты
int BlockRoom::PushBlock(BlockBase* block) {
    AddBlock(0, block);
    return 1;
}

// 0x5FC990
int BlockRoom::ReadFromFile(FILE* f, void* data1, void* data2) {
    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5FCB10 - рендер комнаты: ovl-кластер, затем дети
int BlockRoom::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    // Узел оверлея переключает активный кластер модуля (выгружает прежний)
    if (mOvlRoom && !renderer->IsSideEffectFree()) {
        renderer->RenderOvlNode(mOvlRoom);
    }

    RenderChildList(0, renderFlags, renderer);
    return 1;
}

// 0x5FCC90 - тонкая обертка над списком 0
int BlockRoom::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5FCBE0
int BlockRoom::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}

namespace {

struct BoundsBox {
    Vector3 mMin {1.0e30f, 1.0e30f, 1.0e30f};
    Vector3 mMax {-1.0e30f, -1.0e30f, -1.0e30f};
    bool mAny {};
    // Блок на подвижном пространстве (паром, мост): сфера по позиции первого
    // запроса устарела бы, комната сферы не получает
    bool mMoving {};

    void Add(const Vector3& center, float radius) {
        mMin = {std::min(mMin.x, center.x - radius), std::min(mMin.y, center.y - radius), std::min(mMin.z, center.z - radius)};
        mMax = {std::max(mMax.x, center.x + radius), std::max(mMax.y, center.y + radius), std::max(mMax.z, center.z + radius)};
        mAny = true;
    }
};

// Сфера блока - в мире, кроме блоков на пространстве: у них она в системе
// пространства и движется с ним. Блок со сферой покрывает своих детей
void AddStaticBounds(BlockBase* block, BoundsBox& box) {
    switch (block->mType) {
        case BlockType::AnmObj:
        case BlockType::Glow:
        case BlockType::RoomDesc:
        case BlockType::Room:
        case BlockType::Space:
        case BlockType::Sound:
        case BlockType::GlowingDots:
        case BlockType::CollisionShape:
        case BlockType::Base:
            return;
        case BlockType::Model6: {
            BlockModel6* model = static_cast<BlockModel6*>(block);
            if (model->mSpace) {
                box.mMoving = true;
                return;
            }
            if (model->mPos.radius > 0.0f) {
                box.Add(model->mPos.center, model->mPos.radius);
                return;
            }
            break;
        }
        case BlockType::ContainerStatic: {
            BlockStaticContainer* container = static_cast<BlockStaticContainer*>(block);
            if (container->mAttachSpace) {
                box.mMoving = true;
                return;
            }
            if (container->mPos.radius > 0.0f) {
                box.Add(container->mPos.center, container->mPos.radius);
                return;
            }
            break;
        }
        // Радиус лампы - дальность её света
        case BlockType::Lamp:
            break;
        default:
            if (block->mPos.radius > 0.0f) {
                box.Add(block->mPos.center, block->mPos.radius);
                return;
            }
            break;
    }
    const int32 count = block->GetSubBlocksCount();
    for (int32 i = 0; i < count; ++i) {
        for (BlockBase* child = block->GetSubBlockAt(i); child; child = static_cast<BlockBase*>(child->mNext)) {
            AddStaticBounds(child, box);
        }
    }
}

} // namespace

const BoundSphere& BlockRoom::GetContentBounds() {
    if (mContentBoundsReady) {
        return mContentBounds;
    }
    mContentBoundsReady = true;
    BoundsBox box;
    for (BlockBase* child = GetChildListHead(0); child; child = static_cast<BlockBase*>(child->mNext)) {
        AddStaticBounds(child, box);
    }
    if (box.mAny && !box.mMoving) {
        mContentBounds.center = (box.mMin + box.mMax) * 0.5f;
        mContentBounds.radius = static_cast<float>((box.mMax - box.mMin).Length() * 0.5);
    }
    return mContentBounds;
}

// 0x5FC9C0
// Лайтмапы комнаты (границы проекции и номера материалов) читаются и не используются
int BlockRoom::LoadFromFile(FILE* f, void* data1, void* data2) {
    for (int32 i = 0; i < 4; ++i) {
        ReadFloatFromFile(f);
    }
    const int32 lightmapCount = ReadIntFromFile(f);
    for (int32 i = 0; i < lightmapCount; ++i) {
        ReadIntFromFile(f);
    }

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}
