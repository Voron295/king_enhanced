#include "TaskMotion.h"

#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Material.h"

#include <cmath>

// Десятичный литерал 3.1415926, не M_PI: значения расходятся на ~4e-8
static const double kPi = 3.1415926;
// Множитель внешней пары точек контура (и высоты столба, когда элементов больше одного)
static const double kOuterScale = 1.5;
// Множитель смещения точки вдоль нормали билборда в многоэлементном режиме
static const double kOffsetScale = -0.9;

// 0x5A4800
TaskMotion::TaskMotion(TheGame* game, BlockBase* host, Vector3 pos, float width, float height, const char* materialName, int32 frameCount, int32 atlasColumns, int32 atlasRows, float frameDuration, float lifeTime, int32 taskId, int32 elementCount)
    : Task(taskId, "motion"), BlockGlow(nullptr) {
    // Оба параметра приходят float, поэтому 0.1f/0.7f вызывателя дают не ровно 0.1/0.7
    mFrameDuration = frameDuration;
    mLifeTime      = lifeTime;
    mInvColumns    = 1.0 / (double)atlasColumns;

    mTheGame      = game;
    mHostBlock    = host;
    mAnimFlags    = 0;
    mFrameCount   = frameCount;
    mAtlasColumns = atlasColumns;
    mAtlasRows    = atlasRows;
    mElementCount = elementCount;
    mInvRows      = 1.0 / (double)atlasRows;

    if (elementCount > 1) {
        height = (float)((double)height * kOuterScale);
    }
    const float radius    = (float)((double)width * 0.5);
    const float angleStep = (float)(kPi / (double)elementCount);

    BlockGlowElement* elements = new BlockGlowElement[elementCount];

    mPosition = pos;
    mMaterial = NamedResourceStorage::GetByName<Material>(materialName);

    for (int32 e = 0; e < elementCount; ++e) {
        BlockGlowElement& el = elements[e];
        el.mFlags            = BlockGlowElement::kGlowHasRing;
        el.mPointCount       = 4;

        // --- UV квада для кадра 0 атласа (кадры 1..N переставит Process) ---
        // Делитель считается как (1/columns)/count, в Process группировка другая
        const double uStep = mInvColumns / (double)elementCount;
        const double eNext = (double)(e + 1);
        el.mRingU          = new float[4];
        el.mRingU[0]       = (float)(uStep * (double)e);
        el.mRingU[1]       = (float)(eNext * uStep);
        el.mRingU[3]       = (float)((double)e * uStep);
        el.mRingU[2]       = (float)(uStep * eNext);

        el.mRingV    = new float[4];
        el.mRingV[0] = (float)mInvRows;
        el.mRingV[1] = (float)mInvRows;
        el.mRingV[2] = 0.0f;
        el.mRingV[3] = 0.0f;

        // --- контур: пара точек на полуокружности радиуса radius ---
        // Угол первой точки округляется до float до косинуса, угол второй - нет
        const float angleE         = (float)((double)e * (double)angleStep);
        const double angleNextFull = eNext * (double)angleStep;
        const float angleNext      = (float)angleNextFull;

        el.mPointsX = new float[4];
        if (elementCount > 1) {
            el.mPointsX[0] = (float)(cos((double)angleE) * -(double)radius);
            el.mPointsX[1] = (float)(cos(angleNextFull) * -(double)radius);
            el.mPointsX[2] = (float)((double)el.mPointsX[1] * kOuterScale);
            el.mPointsX[3] = (float)((double)el.mPointsX[0] * kOuterScale);

            el.mPointOffsets    = new float[4];
            el.mPointOffsets[0] = (float)(sin((double)angleE) * (double)radius * kOffsetScale);
            el.mPointOffsets[1] = (float)(sin((double)angleNext) * (double)radius * kOffsetScale);
            el.mPointOffsets[2] = (float)((double)el.mPointOffsets[1] * kOuterScale);
            el.mPointOffsets[3] = (float)((double)el.mPointOffsets[0] * kOuterScale);
        } else {
            el.mPointsX[0] = (float)(cos((double)angleE) * -(double)radius);
            el.mPointsX[1] = (float)(cos(angleNextFull) * -(double)radius);
            // Одноэлементный режим копирует внешнюю пару без множителя 1.5
            el.mPointsX[2] = el.mPointsX[1];
            el.mPointsX[3] = el.mPointsX[0];

            el.mPointOffsets = new float[4];
            // ...и берёт смещение с обратным знаком радиуса вместо -0.9*radius
            el.mPointOffsets[0] = (float)(sin((double)angleE) * -(double)radius);
            el.mPointOffsets[1] = (float)(sin((double)angleNext) * -(double)radius);
            el.mPointOffsets[2] = el.mPointOffsets[1];
            el.mPointOffsets[3] = el.mPointOffsets[0];
        }

        el.mPointsY    = new float[4];
        el.mPointsY[0] = 0.0f;
        el.mPointsY[1] = 0.0f;
        el.mPointsY[2] = height;
        el.mPointsY[3] = height;

        el.mMaterialOverride = mMaterial;
    }

    SetElements(elements, mElementCount);
    BlockGlow::UpdateBoundingSphere();

    // Блок цепляется к родителю: у объекта переднего плана - в список 0, у остальных - в конец
    if (mHostBlock == static_cast<BlockBase*>(game->mForegroundObject)) {
        mHostBlock->AddBlock(0, this);
    } else {
        mHostBlock->PushBlock(this);
    }

    mTheGame->mTaskManager.Add(this);
    // Блок рождается спрятанным, показывает его первый прогон Process
    SetFlag(BlockFlag::Hidden);
    mElapsed    = 0.0;
    mFrameIndex = 0;
}

// 0x5A4E10 - собственная часть деструктора: снятие блока из дерева
TaskMotion::~TaskMotion() {
    BlockBase::Remove();
}

// 0x5A4C20
void TaskMotion::Process() {
    if (mRunCount == 0) {
        ClearFlag(BlockFlag::Hidden);
        mElapsed = 0.0;
    }

    // Усечение к нулю
    const double phase = mElapsed / mFrameDuration;
    if (mAnimFlags & 1) {
        const int32 frame = (int32)phase;
        mFrameIndex       = frame;
        if (frame >= mFrameCount) {
            mFrameIndex = mFrameCount - 1;
        }
    } else {
        mFrameIndex = (int32)phase % mFrameCount;
    }

    const int32 row = mFrameIndex / mAtlasColumns;
    const int32 col = mFrameIndex % mAtlasColumns;

    if (mElementCount > 0) {
        const double dCol  = (double)col;
        const double dRow  = (double)row;
        const double dRow1 = (double)(row + 1);
        for (int32 i = 0; i < mElementCount; ++i) {
            BlockGlowElement& el = mElements[i];
            const double di      = (double)i;
            const double di1     = (double)(i + 1);
            // Сперва i*(1/columns), потом деление на число элементов
            el.mRingU[0] = (float)((di * mInvColumns) / (double)mElementCount + dCol * mInvColumns);
            el.mRingU[1] =
                (float)((di1 * mInvColumns) / (double)mElementCount + dCol * mInvColumns);
            el.mRingU[3] = (float)((di * mInvColumns) / (double)mElementCount + dCol * mInvColumns);
            el.mRingU[2] =
                (float)((di1 * mInvColumns) / (double)mElementCount + dCol * mInvColumns);
            el.mRingV[0] = (float)(dRow1 * mInvRows);
            el.mRingV[1] = (float)(dRow1 * mInvRows);
            el.mRingV[2] = (float)(dRow * mInvRows);
            el.mRingV[3] = (float)(dRow * mInvRows);
        }
    }

    // NaN уводит задачу в ветку перепланирования, то есть делает её бессмертной
    if (mLifeTime > 0.0 && mElapsed > mLifeTime) {
        CreateNode(1); // снять задачу с расписания
        return;
    }
    mElapsed = mTheGame->mGlobalRate + mElapsed;
    AddNodeToManager(1);
}
