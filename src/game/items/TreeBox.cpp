#include "game/items/TreeBox.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockGenerator.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/CollisionQuery.h"
#include "game/world/GameModule.h"
#include "math/EngineAxes.h"

#include <cstring>  // memcpy блока mValues
#include <stdint.h> // uintptr_t

// 0x52D5E0
TreeBox::TreeBox(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 a7, int32 a8, float a9, int32 mode)
    : TrashBox(game, poseRoot, carNode, pose, techId, subNum, mode) {
    (void)a7; // не используются
    (void)a8;
    (void)a9;

    mSpawnPose = *pose;
    mBoxKind   = kBoxKindTree;
}

void TreeBox::Process() {
    RunBoxStep("_FTree::run#1", "_FTree::run#2", "_FTree::run#3");
}

// Слот 42, 0x52D8A0. Ни MovingBox, ни TrashBox слот 42 не переопределяют.
void TreeBox::ReceiveHit(ColPoint* col, MovingItem* other, float force, Matrix* poseMatrix, Vector3* a5, Vector3* a6) {
    MovingItem::ReceiveHit(col, other, force, poseMatrix, a5, a6);
}

// Слот 43, 0x52D880
void TreeBox::ReceiveHitLocal(ColPoint* col, MovingItem* other, float force) {
    MovingItem::ReceiveHitLocal(col, other, force);
}

// Блочный слот 12, 0x52D6A0 - MovingBox::Render, без тени придорожного кластера.
int TreeBox::Render(int renderFlags, Renderer* renderer) {
    return MovingBox::Render(renderFlags, renderer);
}

// 0x52EF20. Порядок округлений воспроизводит числа оригинала: длина скорости соседа
// сравнивается неокруглённой, а множителем идёт округлённая во float; кресты
// считаются в double и роняются во float в указанных местах. Вектор up после зонда
// держит нормаль земли, но блок масштабирования на 0.2 читает gWorldUp.
TreeBox* CreateHostTreeBox(BlockContainer* room, const Matrix* pose, BlockContainer* treeBox, int32 a4, BlockBase* aux1, BlockBase* aux2, int32 skip) {
    (void)a4; // не используется

    if (!treeBox || !room) {
        WriteLogError("createHostTreeBox(): treebox==NULL||room==NULL");
    }
    if (skip) {
        return nullptr;
    }

    // Первая запись класса "гнущихся".
    const int32 techId = gTechAddClassFirst[5];

    // poseRoot и carNode - разные аргументы фабрики (room и treeBox).
    TreeBox* box = new TreeBox(gViewProvider, room, treeBox, pose, techId, 0, 0, 0, 1.0f, 0);

    box->Activate(1);

    // --- вертикальный зонд [pos + 10*up -> pos - 10*up] по комнате ------------
    // X считается одной цепочкой в double, Y и Z сперва роняются во float.
    const float downY = gWorldUp.y * -10.0f;
    const float downZ = gWorldUp.z * -10.0f;
    Vector3 bottom;
    bottom.x = (float)((double)gWorldUp.x * -10.0f + pose->pos.x);
    bottom.y = downY + pose->pos.y;
    bottom.z = downZ + pose->pos.z;

    Vector3 groundPoint = pose->pos; // out-параметр зонда; дальше не читается

    const float topY = gWorldUp.y * 10.0f;
    const float topZ = gWorldUp.z * 10.0f;
    Vector3 top;
    top.x = (float)((double)gWorldUp.x * 10.0f + pose->pos.x);
    top.y = topY + pose->pos.y;
    top.z = topZ + pose->pos.z;

    Vector3 up = gWorldUp; // при попадании зонд перезапишет его нормалью земли
    ProbeSceneSegmentHit(room, &top, &bottom, &groundPoint, &up);

    // --- ближайший движущийся сосед ------------------------------------------
    // Пара массивов MovingItem: соседи (0xDB4) и дистанции до них (0xDCC), по
    // шесть слотов. Ищем первый занятый слот с дистанцией меньше 1000.
    int32 slot = 0;
    for (; slot < 6; ++slot) {
        // NaN тоже выходит.
        if (box->mNeighbours[slot] && !(box->mNeighbourDistSq[slot] >= 1000.0f)) {
            break;
        }
    }

    if (slot != 6) {
        // Скорость соседа за прошлый кадр.
        const Vector3 dir = box->mNeighbours[slot]->mPrevVelocity;

        // Сравнение - по точной длине, дальнейшие умножения - по округлённой во float.
        const double lenExact = dir.Length();
        const float len       = (float)lenExact;

        if (lenExact > 0.0) {
            // Крест (dir x up) - в double.
            const double cx = (double)dir.z * up.y - (double)up.z * dir.y;
            const double cy = (double)up.z * dir.x - (double)dir.z * up.x;
            const double cz = (double)dir.y * up.x - (double)up.y * dir.x;

            // Второй крест (первый x up) - каждая компонента роняется во float.
            Vector3 side;
            side.x = (float)(cy * up.z - cz * up.y);
            side.y = (float)(cz * up.x - (double)up.z * cx);
            // Уменьшаемое - up.y*cx, вычитаемое - cy*up.x: направление обратно соседним строкам.
            side.z = (float)((double)up.y * cx - cy * up.x);

            const Vector3 sideN = side.Normalized();

            // Здесь читается глобал gWorldUp, а не up.
            Vector3 upSmall;
            upSmall.x = gWorldUp.x * 0.2f;
            upSmall.y = gWorldUp.y * 0.2f;
            upSmall.z = gWorldUp.z * 0.2f;

            Vector3 sum;
            sum.x = upSmall.x + sideN.x;
            sum.y = upSmall.y + sideN.y;
            sum.z = upSmall.z + sideN.z;

            const Vector3 sumN = sum.Normalized();

            Vector3 scaled;
            scaled.x = len * sumN.x;
            scaled.y = len * sumN.y;
            scaled.z = len * sumN.z;

            // Снимок берётся до перезаписи вторым крестом.
            Vector3 linVelocity;
            linVelocity.x = scaled.x * 0.2f;
            linVelocity.y = scaled.y * 0.2f;
            linVelocity.z = scaled.z * 0.2f;

            // Крест (sideN x up) - ось изгиба.
            Vector3 axis;
            axis.x = (float)((double)sideN.y * up.z - (double)sideN.z * up.y);
            axis.y = (float)((double)sideN.z * up.x - (double)up.z * sideN.x);
            axis.z = (float)((double)up.y * sideN.x - (double)sideN.y * up.x);

            // Масштаб сперва на длину, затем на 0.01f.
            const Vector3 torque = (axis * len) * 0.01f;

            // Обратная матрица активного набора позы.
            const Matrix inv          = box->GetPoseInverse();
            const Vector3 angVelocity = inv.TransformDir(torque);

            box->SetV(&linVelocity, nullptr);
            box->SetIW(&angVelocity, nullptr);
        }
    }

    if (aux1) {
        aux1->Remove();
        delete aux1;
    }
    if (aux2) {
        aux2->Remove();
        delete aux2;
    }
    return box;
}

// Гнущийся генератор

// 0x5C8290. NaN (в том числе 0/0) даёт 0; деление на ноль не проверяется.
int32 TreeBendRatioExceeded(float a, float b) {
    return (static_cast<double>(a) / b) > 15000.0f ? 1 : 0;
}

// 0x5C82B0. Две независимые оси (пары mValues[0]/[1] и [4]/[5]) - затухающий
// осциллятор: [0]/[4] - жёсткость, [1]/[5] - текущее отклонение. Верхний кламп
// пропускает NaN нетронутым, нижний клампует и NaN. Во втором блоке гейт умножает
// на округлённый во float step, в первом - на неокруглённый. Второй блок питается
// результатом первого.
void ApplyTreeBend(const Vector3* impulse, BlockGenerator* gen, int32 skip) {
    if (gen == nullptr) {
        return;
    }
    if (gen->mParams.mValueCount != 12) {
        return;
    }
    if (gen->mParams.mValues == nullptr) {
        return;
    }
    if (skip != 0 && BreakTreeGenerator(gen, skip) != 0) {
        return;
    }

    // Радиус сферы блока
    const float radius = gen->mPos.radius;

    // Длина роняется во float
    const float len = static_cast<float>(impulse->Length());
    if (TreeBendRatioExceeded(len, radius) != 0) {
        if (BreakTreeGenerator(gen, skip) != 0) {
            return;
        }
    }

    // mValues - сырой блок dword'ов, здесь читается как float
    float* const p = reinterpret_cast<float*>(gen->mParams.mValues);

    const float limit    = static_cast<float>(static_cast<double>(radius) * 0.33333334f);
    const float negLimit = -limit;

    // --- ось X ---
    double x = impulse->x;
    if (x > limit) {
        x = limit;
    }
    if (!(x >= negLimit)) { // NaN уходит сюда
        x = negLimit;
    }

    const double stepX = (static_cast<double>(limit) * p[0]) * -1.5f - x * 0.1f;
    const float sumX   = static_cast<float>(stepX + x);
    float bendX;
    if ((stepX + x) * stepX >= 0.0f) {
        bendX = 0.0f;
    } else {
        bendX = sumX;
    }
    p[1] = static_cast<float>(static_cast<double>(bendX) + p[1]);

    // --- ось Y ---
    double y = impulse->y;
    if (y > limit) {
        y = limit;
    }
    if (!(y >= negLimit)) {
        y = negLimit;
    }

    const double stepY = (static_cast<double>(limit) * p[4]) * -1.5f - static_cast<double>(bendX) * 0.1f;
    const float stepYf = static_cast<float>(stepY);    // округлённый
    double bendY       = y + stepY;                    // неокруглённый stepY
    if (bendY * static_cast<double>(stepYf) >= 0.0f) { // округлённый множитель
        bendY = 0.0f;
    }
    p[5] = static_cast<float>(bendY + p[5]);
}

// 0x5C88F0. В ветке отказа центр сферы блока остаётся обнулённым: блок возвращается
// в дерево с потерянной позицией.
int32 BreakTreeGenerator(BlockGenerator* gen, int32 skip) {
    ShapeParams& params = gen->mParams;

    if (params.mValueCount != 12) {
        return 0;
    }
    if (gTreeBoxFactory == nullptr) {
        return 0;
    }

    int32* const saved = params.mValues;

    BlockBase* const aux1 = gen->mTreeSharpBlock;

    const Matrix pose = Matrix::Translation(gen->mPos.center.x, gen->mPos.center.y, gen->mPos.center.z);

    const int32 code = (params.mFlags >> 8) & 0xF;

    BlockBase* const root    = gen->GetRoot();
    GameModule* const module = gen->mModule;
    gen->Remove();

    const float radius = gen->mPos.radius;
    gen->mPos.center   = gZeroVector;
    gen->mPos.radius   = radius;

    module->AddBlockSpace(gen);

    params.mValueCount = 2; // ставится до operator new
    params.mValues     = new int32[2] {};

    TreeBox* const spawned = gTreeBoxFactory(static_cast<BlockContainer*>(root), &pose, reinterpret_cast<BlockContainer*>(gen), code, aux1, nullptr, skip);

    if (spawned == nullptr) {
        delete[] params.mValues;
        params.mValues     = saved;
        params.mValueCount = 12;
        root->AddBlock(0, gen);
        return 0;
    }

    if (gen->mTreeShadow != nullptr) {
        gen->mTreeShadow->Remove();
        delete gen->mTreeShadow;
        gen->mTreeShadow = nullptr;
    }
    gen->mTreeSharpBlock = nullptr;
    delete[] saved;
    params.mParam = 1;
    return 1;
}
