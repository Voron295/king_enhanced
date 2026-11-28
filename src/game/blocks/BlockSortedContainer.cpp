#include "BlockSortedContainer.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <cmath>

// 0x5FB6D0 - позиция для сортировки: при flag != 0 точка дополнительно переводится верхней мировой матрицей рендера
static void SortTransformPos(Vector3& io, bool flag, Renderer* data) {
    if (flag) {
        data->mWorldMatrixStack[data->mWorldMatrixTop].OffsetPoint(io);
    }
}

static double DistTo(const Vector3& cam, const Vector3& p) {
    double dx = cam.x - p.x;
    double dy = cam.y - p.y;
    double dz = cam.z - p.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

BlockSortedContainer::BlockSortedContainer(const char* name)
    : BlockContainer(name, BlockType::Container3, 1) {
}

// 0x5FB490
int BlockSortedContainer::PushBlock(BlockBase* block) {
    return AddBlock(0, block);
}

// 0x5FB4A0
// Формат: bounding-сфера, бюджет детей
int BlockSortedContainer::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

// 0x5FB4E0 - покадровая пузырьковая сортировка списка 0 по дальности от мировой камеры (дальние всплывают
// к голове), затем отрисовка. Перестановка зовёт Remove базы напрямую, не виртуально: иначе AnmObj удалял бы
// свой прокси. Голова слота mChildren[0] при переносе головы не обновляется
int BlockSortedContainer::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    Vector3 cam = *renderer->GetWorldCameraPos();

    BlockBase* a = GetSubBlockAt(0);
    if (!a) {
        return 1;
    }
    // Перестановка меняет порядок попаданий коллизии: только видами кадра
    if (renderer->IsSideEffectFree()) {
        RenderChildList(0, renderFlags, renderer);
        return 1;
    }

    int guard = 0;
    while (true) {
        int changed = 0;

        Vector3 p {};
        const bool f = a->GetPos(p);
        SortTransformPos(p, f, renderer);
        double distA = DistTo(cam, p);

        for (BlockBase* b = static_cast<BlockBase*>(a->mNext); b;
             b            = static_cast<BlockBase*>(a->mNext)) {
            Vector3 q {};
            const bool fb = b->GetPos(q);
            SortTransformPos(q, fb, renderer);
            double distB = DistTo(cam, q);

            if (distA - 0.00001 <= distB) {
                // b дальше или равен - окно сдвигается на него
                distA = distB;
                a     = b;
            } else {
                // b ближе - a переносится за него
                a->BlockBase::Remove();
                a->mParentBlock = b->mParentBlock;
                a->InsertAfter(b);
                a->mModule = b->mModule;
                changed    = 1;
            }
        }

        if (guard++ > 10000 || !changed) {
            break;
        }
        a = GetSubBlockAt(0);
        if (!a) {
            return 1;
        }
    }

    RenderChildList(0, renderFlags, renderer);
    return 1;
}

// 0x5F3D10
int BlockSortedContainer::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5FCBE0
int BlockSortedContainer::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);
    return 1;
}
