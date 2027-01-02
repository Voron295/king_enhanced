#include "BlockAnmObj.h"

#include "BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <optional>

BlockAnmObj::BlockAnmObj(const char* name)
    : BlockBase(name, BlockType::AnmObj) {
    mModel          = nullptr;
    mSpace          = nullptr;
    mCollisionOwner = nullptr;
}

// 0x5518B0 - рантайм-конструктор: модель задаётся сразу, пространства нет
BlockAnmObj::BlockAnmObj(const char* name, BlockBase* model)
    : BlockAnmObj(name) {
    mModel = model;
}

// 0x5F96F0 - позиция блока (центр bounding-сферы), прогнанная через матрицу
// пространства; без mSpace возвращает локальную позицию
bool BlockAnmObj::GetPos(Vector3& pos) {
    if (!mSpace) {
        pos = mPos.center;
        return true;
    }

    Matrix m;
    mSpace->GetMatrix(m);
    pos.x = m.up.x * mPos.center.z + m.front.x * mPos.center.y + m.right.x * mPos.center.x + m.pos.x;
    pos.y = m.up.y * mPos.center.z + m.front.y * mPos.center.y + m.right.y * mPos.center.x + m.pos.y;
    pos.z = m.up.z * mPos.center.z + m.front.z * mPos.center.y + m.right.z * mPos.center.x + m.pos.z;
    return true;
}

// 0x5F97E0
// Формат: bounding-сфера, имя пространства (32 байта), имя модели (32 байта)
int BlockAnmObj::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char name[64];
    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mSpace);

    ReadNameFromFile(name, f);
    gNamedResourceStorage.SetLink(name, &mModel);
    return 1;
}

// 0x5F9850 - рендер модели через матрицу пространства (SetupWorldTransform),
// переключение GameModule
int BlockAnmObj::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    // Ссылка на модель без пары в ресурсах остаётся пустой; обход комнат без порталов доходит и до таких блоков
    if (!mModel) {
        return 1;
    }
    Matrix spaceMatrix;
    const bool relative = mSpace && mSpace->GetMatrix(spaceMatrix, renderer->GetInstanceState());
    // Сфера проверяется до входа в пространство объекта: невидимому стек матриц не нужен
    const int visibility = mSpace ? renderer->IsSphereVisible(mPos, spaceMatrix, relative) : renderer->IsPointVisible(&mPos);
    if (!visibility) {
        return 1;
    }
    const Renderer::SubtreeAcceptScope accept(renderer, visibility);
    if (mSpace) {
        renderer->SetupWorldTransform(&spaceMatrix, relative);
    }
    if (mModel->mModule != mModule) {
        renderer->SetupFromGameModule(mModel->mModule);
    }
    {
        std::optional<Renderer::PortalWindowsIgnoredScope> fullView;
        if (PartsIgnorePortalWindows()) {
            fullView.emplace(renderer);
        }

        const Renderer::InstanceStateScope instance(renderer, GetModelState());
        mModel->Render(renderFlags, renderer);
    }
    if (mModel->mModule != mModule) {
        renderer->SetupFromGameModule(mModule);
    }
    if (mSpace) {
        renderer->ResetWorldTransform();
    }
    return 1;
}

void BlockAnmObj::Collect(int renderFlags, RenderCollector& collector) {
    if (!BeginCollect(collector) || !mModel) {
        return;
    }
    Matrix spaceMatrix;
    const bool relative  = mSpace && mSpace->GetMatrix(spaceMatrix, collector.GetInstanceState());
    const int visibility = mSpace ? collector.IsSphereVisible(mPos, spaceMatrix, relative) : collector.IsPointVisible(&mPos);
    if (!visibility) {
        return;
    }
    const RenderCollector::SubtreeAcceptScope accept(collector, visibility);
    if (mSpace) {
        collector.PushWorld(spaceMatrix, relative);
    }
    const bool fullView = PartsIgnorePortalWindows();
    if (fullView) {
        collector.BeginPortalWindowsIgnored();
    }
    const ModelInstanceState* const outer = collector.GetInstanceState();
    if (const ModelInstanceState* const state = GetModelState()) {
        collector.SetInstanceState(state);
    }
    mModel->Collect(renderFlags, collector);
    collector.SetInstanceState(outer);
    if (fullView) {
        collector.EndPortalWindowsIgnored();
    }
    if (mSpace) {
        collector.PopWorld();
    }
}

// 0x5F9A90 - коллизия модели через обратную матрицу пространства.
// Отсутствие kColQueryGeometry отсекает. mCollisionOwner сравнивается
// с владельцем запроса (self-ignore): при совпадении - полный откат.
// При попадании ColPoint получает cookie как mHitOwner;
// матрица восстанавливается только при промахе/откате
int BlockAnmObj::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if (!(colFlags & kColQueryGeometry)) {
        return 0;
    }
    if (!mModel) {
        return 0;
    }

    Matrix backup      = point.mMatrix;
    Vector3 savedStart = point.mSegStart;
    Vector3 savedEnd   = point.mSegEnd;

    if (mSpace) {
        mSpace->EnterSpace(point.mMatrix, point.mInstanceState);
    }

    const ColPoint::InstanceStateScope instance(point, GetModelState());
    int r = mModel->ProcessColPoint(colFlags, point);
    if (!r) {
        point.mMatrix = backup;
        return 0;
    }

    if (mCollisionOwner && mCollisionOwner == point.mQueryObject) {
        point.mSegStart = savedStart;
        point.mMatrix   = backup;
        point.mSegEnd   = savedEnd;
        return 0;
    }

    point.mHitOwner = mCollisionOwner;
    return r;
}

// 0x5F9CB0 - делегирование PreRender модели через матрицу пространства
// (без mModel - выход 0; без mSpace трансформ не проталкивается);
// возвращает результат PreRender модели
int BlockAnmObj::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    if (!mModel) {
        return 0;
    }

    Matrix saved = *nodeMatrix;

    Matrix local;
    if (mSpace) {
        renderer->SetupWorldTransform(&local, mSpace->GetMatrix(local, renderer->GetInstanceState()));
        *nodeMatrix = local * (*viewMatrix);
    }

    const Renderer::InstanceStateScope instance(renderer, GetModelState());
    int r = mModel->PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);

    if (mSpace) {
        renderer->ResetWorldTransform();
    }
    *nodeMatrix = saved;
    return r;
}
