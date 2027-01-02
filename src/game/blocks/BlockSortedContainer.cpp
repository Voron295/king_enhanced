#include "BlockSortedContainer.h"

#include "graphics/Renderer.h"
#include "io/GameFile.h"

#include <algorithm>
#include <cmath>
#include <limits>

// 0x5FB6D0 - позиция для сортировки: при flag != 0 точка дополнительно переводится верхней мировой матрицей рендера
static void SortTransformPos(Vector3& io, bool flag, const Matrix& world) {
    if (flag) {
        world.OffsetPoint(io);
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

// 0x5FB4E0 - дети списка 0 рисуются по дальности от мировой камеры, ближние первыми (главный
// вид идёт с kDrawReverse, то есть от дальних к ближним). Порядок детей в дереве не меняется:
// от него зависит порядок попаданий коллизии. Равноудалённые идут в порядке дерева
int BlockSortedContainer::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    // В карту теней пишется только глубина: порядок не важен
    if (renderer->GetView().mPass == RenderPass::Shadow) {
        RenderChildList(0, renderFlags, renderer);
        return 1;
    }

    VisitSorted(renderer->GetSortBuffer(), renderFlags, *renderer->GetWorldCameraPos(), renderer->GetWorldMatrix(), [&](BlockBase* child) { child->Render(renderFlags, renderer); });
    return 1;
}

void BlockSortedContainer::Collect(int renderFlags, RenderCollector& collector) {
    if (!BeginCollect(collector)) {
        return;
    }
    const RenderView& view = collector.GetView();
    if (view.mPass == RenderPass::Shadow) {
        CollectChildList(0, renderFlags, collector);
        return;
    }
    VisitSorted(collector.GetSortBuffer(), renderFlags, view.mCameraToWorld.pos, collector.GetWorldMatrix(), [&](BlockBase* child) { child->Collect(renderFlags, collector); });
}

template <class Visit>
void BlockSortedContainer::VisitSorted(RenderCollector::SortBuffer& buffer, int renderFlags, const Vector3& cam, const Matrix& world, Visit visit) {
    const size_t begin = buffer.size();
    uint32 order       = 0;
    for (BlockBase* child = GetSubBlockAt(0); child; child = static_cast<BlockBase*>(child->mNext)) {
        Vector3 p {};
        const bool local = child->GetPos(p);
        SortTransformPos(p, local, world);
        const double dist = DistTo(cam, p);
        // NaN нарушил бы порядок сортировки: такой ребёнок считается дальним
        buffer.push_back({std::isnan(dist) ? std::numeric_limits<double>::infinity() : dist, order++, child});
    }
    RenderCollector::VisitSorted(buffer, begin, (renderFlags & kDrawReverse) != 0, visit);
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
