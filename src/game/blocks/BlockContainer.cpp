#include "BlockContainer.h"

#include "core/Log.h"
#include "game/blocks/BlockLoad.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/RoomRoad.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"
#include "platform/Platform.h"

#include <cmath>
#include <cstdio>
#include <cstring>

class GameModule;

// 0x5F1970
BlockContainer::BlockContainer(const char* name, BlockType type, int childCount)
    : BlockBase(name, type) {
    mChildrenCount = childCount;
    if (childCount) {
        mChildren = new BlockBase*[childCount];
    } else {
        mChildren = nullptr;
    }

    for (int i = 0; i < mChildrenCount; ++i) {
        mChildren[i] = nullptr;
    }
}

// 0x5F1A30
// Удаляет все списки детей и массив слотов
BlockContainer::~BlockContainer() {
    for (int i = 0; i < mChildrenCount; ++i) {
        BlockBase* head = mChildren[i];
        if (!head) {
            continue;
        }

        while (head->mNext) {
            BlockBase* node = static_cast<BlockBase*>(head->mNext);
            node->DoubleLinkedNode::Remove();
            delete node;
        }
        delete head;
    }
    delete[] mChildren;
}

// 0x5F1C80
int BlockContainer::AddBlock(int id, BlockBase* block) {
    if (id >= mChildrenCount) {
        return 0;
    }

    block->mParentBlock = this;
    block->mModule      = mModule;

    BlockBase* head = mChildren[id];
    if (head) {
        // Вставка в голову списка
        block->mNext  = head;
        block->mPrev  = nullptr;
        head->mPrev   = block;
        mChildren[id] = block;
    } else {
        mChildren[id] = block;
        block->mNext  = nullptr;
        block->mPrev  = nullptr;
    }
    return 1;
}

// 0x5F1CE0
BlockBase* BlockContainer::InsertBlock(int id, BlockBase* block, BlockBase* insertAfter) {
    if (id >= mChildrenCount) {
        return nullptr;
    }

    if (insertAfter) {
        block->mParentBlock = insertAfter->mParentBlock;
        block->InsertAfter(insertAfter);
        block->mModule = insertAfter->mModule;
        return block;
    }

    block->mParentBlock = this;
    block->mModule      = mModule;

    BlockBase* tail = mChildren[id];
    if (tail) {
        // Вставка в хвост списка
        while (tail->mNext) {
            tail = static_cast<BlockBase*>(tail->mNext);
        }
        block->InsertAfter(tail);
        return block;
    }

    mChildren[id] = block;
    block->mNext  = nullptr;
    block->mPrev  = nullptr;
    return block;
}

// 0x5F1AE0
// callback возвращает id списка детей для обхода, либо отрицательное значение - обход всех списков
int BlockContainer::TraverseTree(BlockVisitCallback callback, void* data) {
    int listId = callback(this, data);
    if (listId < 0) {
        for (int i = 0; i < mChildrenCount; ++i) {
            BlockBase* child = mChildren[i];
            while (child) {
                BlockBase* next = static_cast<BlockBase*>(child->mNext);
                child->TraverseTree(callback, data);
                if (child->IsFlagSet(BlockFlag::PendingDelete)) {
                    child->Remove();
                    delete child;
                }
                child = next;
            }
        }
    } else {
        // Границы listId не проверяются
        BlockBase* child = mChildren[listId];
        while (child) {
            BlockBase* next = static_cast<BlockBase*>(child->mNext);
            child->TraverseTree(callback, data);
            if (child->IsFlagSet(BlockFlag::PendingDelete)) {
                child->Remove();
                delete child;
            }
            child = next;
        }
    }
    return listId;
}

// 0x4B9CC0
int BlockContainer::GetSubBlocksCount() {
    return mChildrenCount;
}

// 0x4B9CD0
BlockBase* BlockContainer::GetSubBlockAt(int id) {
    if (id >= mChildrenCount) {
        return 0;
    }

    return mChildren[id];
}

// 0x5F1BA0
void BlockContainer::UpdateBoundingSphere() {
    for (int i = 0; i < mChildrenCount; ++i) {
        for (BlockBase* child = mChildren[i]; child; child = static_cast<BlockBase*>(child->mNext)) {
            child->UpdateBoundingSphere();

            if (i == 0 && child == mChildren[0]) {
                // Первый блок первого списка - сфера инициализируется им
                mPos = child->mPos;
            } else {
                mPos.MergeBoundingSphere(child->mPos);
            }
        }
    }
}

template <class Visit>
void BlockContainer::VisitChildList(int id, int renderFlags, Visit visit) {
    if (id >= mChildrenCount || id < 0) {
        return;
    }

    BlockBase* child = mChildren[id];
    if (!child) {
        return;
    }
    if (renderFlags & kDrawReverse) {
        // Обратный порядок: от хвоста к голове
        while (child->mNext) {
            child = static_cast<BlockBase*>(child->mNext);
        }
        for (; child; child = static_cast<BlockBase*>(child->mPrev)) {
            visit(child);
        }
    } else {
        for (; child; child = static_cast<BlockBase*>(child->mNext)) {
            visit(child);
        }
    }
}

// 0x5F2040
void BlockContainer::RenderChildList(int id, int renderFlags, Renderer* data) {
    VisitChildList(id, renderFlags, [&](BlockBase* block) { block->Render(renderFlags, data); });
}

void BlockContainer::CollectChildList(int id, int renderFlags, RenderCollector& collector) {
    VisitChildList(id, renderFlags, [&](BlockBase* block) { block->Collect(renderFlags, collector); });
}

// 0x5F21A0 - обход списка детей id виртуальным ProcessColPoint. При kColQueryNearest обходятся все дети
// с выбором ближайшего попадания (точка контакта переводится обратной матрицей в систему запроса, расстояние
// меряется до начала сегмента; каждый ребёнок видит нетронутую копию запроса); иначе - выход на первом ненулевом
int BlockContainer::ProcessColPointChildList(int id, int colFlags, ColPoint& point) {
    if (id >= mChildrenCount || id < 0) {
        return 0;
    }

    if (!point.mDepthCounter) {
        point.mConvexFaceCount = 0;
    }
    ++point.mDepthCounter;

    int result = 0;
    if (colFlags & kColQueryNearest) {
        ColPoint save   = point;
        ColPoint best   = point;
        int bestFlags   = 0;
        double bestDist = 1000000.0;

        for (BlockBase* child = mChildren[id]; child; child = static_cast<BlockBase*>(child->mNext)) {
            int r = child->ProcessColPoint(colFlags, point);

            if (r & kColHit) {
                Matrix inv;
                inv           = point.mMatrix.GetInverse();
                Vector3 local = inv.TransformPoint(point.mHitPoint);
                Vector3 d {point.mSegStart.x - local.x, point.mSegStart.y - local.y, point.mSegStart.z - local.z};
                double dist = sqrt(d.x * (double)d.x + d.y * (double)d.y + d.z * (double)d.z);
                if (!(bestFlags & kColHit) || dist < bestDist) {
                    bestDist  = dist;
                    bestFlags = r;
                    best      = point;
                }
            }
            if (r & kColHitRoom) {
                // Найденная комната фиксируется всегда
                bestFlags = r;
                best      = point;
            }
            point = save;
        }
        point  = best;
        result = bestFlags;
    } else {
        for (BlockBase* child = mChildren[id]; child; child = static_cast<BlockBase*>(child->mNext)) {
            int r = child->ProcessColPoint(colFlags, point);
            if (r) {
                result = r;
                break;
            }
        }
    }

    if (!--point.mDepthCounter) {
        gColFacesTested += point.mConvexFaceCount;
    }
    return result;
}

// 0x5F20C0
void BlockContainer::PreRenderChildList(int id, int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (id >= mChildrenCount || id < 0) {
        return;
    }

    BlockBase* child = mChildren[id];
    if (!child) {
        return;
    }

    if (renderFlags & kDrawReverse) {
        // Обратный порядок: от хвоста к голове
        while (child->mNext) {
            child = static_cast<BlockBase*>(child->mNext);
        }
        for (; child; child = static_cast<BlockBase*>(child->mPrev)) {
            child->PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
        }
    } else {
        for (; child; child = static_cast<BlockBase*>(child->mNext)) {
            child->PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
        }
    }
}

// 0x5EF2C0. Все пути возвращают -1, и после совпадения тоже: обход не прерывается досрочно, и в found
// остаётся последнее совпадение по порядку дерева, а не первое
int FindBlockByNameCallback(BlockBase* block, void* data) {
    BlockSearchData* search = static_cast<BlockSearchData*>(data);
    if (search->name && block->mName) {
        if (search->len > 0) {
            if (!strncmp(search->name, block->mName, search->len)) {
                search->found = block;
            }
        } else if (!strcmp(search->name, block->mName)) {
            search->found = block;
            return -1;
        }
    }
    return -1; // полный обход всех списков детей
}

// 0x5F1D70
int BlockContainer::LoadChildren(FILE* f, int32 expectedCount, int32 realCount, void* data1, void* data2) {
    if (realCount != mChildrenCount) {
        // Пересоздание массива слотов
        mChildrenCount = realCount;
        delete[] mChildren;
        mChildren = new BlockBase*[mChildrenCount];
        for (int32 i = 0; i < mChildrenCount; ++i) {
            mChildren[i] = nullptr;
        }
    }

    int32 slot = 0;
    for (; slot < mChildrenCount; ++slot) {
        BlockBase* prev = nullptr;

        // У контейнеров типа Container2 (файловый тип 2) слот 1 в файле отсутствует
        if (mType == BlockType::Container2 && slot == 1) {
            continue;
        }

        bool listClosed = false;
        while (true) {
            if (!expectedCount && slot == mChildrenCount - 1) {
                // Бюджет детей исчерпан на последнем слоте - закрывающего kB3dListEnd не будет
                listClosed = true;
                break;
            }

            int32 marker = ReadIntFromFile(f);
            if (marker != GameModule::kB3dBlockBegin) {
                listClosed = (marker == GameModule::kB3dListEnd);
                break;
            }

            int32 fileType   = 0;
            BlockBase* block = LoadBlock(f, mModule, &fileType, data1, data2, nullptr);
            if (!block) {
                return 0;
            }

            BlockCollisionShape* shape = static_cast<BlockCollisionShape*>(block);

            // Спец-случай: way-блок (примитив с полилинией, имя "way*") - это дорога.
            // Из временного блока строится объект дороги в списке корневой комнаты,
            // сам блок в дерево не попадает и удаляется
            if (block->mType == BlockType::CollisionShape && block->mName && !strncmp(block->mName, "way", 3) && shape->mShape.mType == ShapeData::kShapePolyline) {
                --expectedCount;
                if (ReadIntFromFile(f) != GameModule::kB3dBlockEnd) {
                    return 0;
                }

                BlockBase* root = GetRoot();
                if (root->mType != BlockType::Room) {
                    char msg[80];
                    sprintf(msg, "Road(%s) must be placed in room", block->mName);
                    LogError(msg);
                }

                // mRoads пишется в корень как в BlockRoom, даже если корень не Room
                BlockRoom* room = static_cast<BlockRoom*>(root);
                RoadList* roads = room->mRoads;
                if (!roads) {
                    roads        = new RoadList;
                    room->mRoads = roads;
                }

                // Конструктор ставит только vptr и зануляет узел списка; остальные поля заполнит InitFromWayBlock
                RoomRoad* road = new RoomRoad;
                // Ширина дороги - первое значение параметров way-блока, иначе 10.0
                float width          = shape->mParams.mValueCount != 0
                                           ? *(float*)shape->mParams.mValues
                                           : 10.0f;
                RoomRoad* initedRoad = road->InitFromWayBlock(
                    shape->mShape.mCount, (Vector3*)shape->mShape.mData, shape->mParams.mFlags, width);
                roads->AddRoad(initedRoad);
                delete block;
                continue;
            }

            --expectedCount;
            if (ReadIntFromFile(f) != GameModule::kB3dBlockEnd) {
                return 0;
            }

            // "Пустой" контейнер типа Model6 (без единого ребенка в слоте 0) отбрасывается
            if (block->mType == BlockType::Model6 && !((BlockContainer*)block)->mChildren[0]) {
                delete block;
                continue;
            }

            if (prev) {
                block->mParentBlock = prev->mParentBlock;
                block->InsertAfter(prev);
                block->mModule = prev->mModule;
                prev           = block;
            } else {
                // Первый блок слота - через виртуальный AddBlock
                AddBlock(slot, block);
                prev = block;
            }
        }

        if (!listClosed) {
            return 0;
        }
    }

    if (slot != mChildrenCount) {
        return 0;
    }
    return expectedCount == 0;
}

// 0x5EF260
BlockBase* BlockContainer::FindBlockByName(BlockContainer* container, const char* name) {
    if (!container) {
        void* found = nullptr;
        gNamedResourceStorage.Get(name, &found);
        return static_cast<BlockBase*>(found);
    }

    BlockSearchData search {name, -1, nullptr};
    container->TraverseTree(FindBlockByNameCallback, &search);
    return search.found;
}
