#pragma once
#include "core/common.h"
#include "graphics/ModelPiece.h"
#include "graphics/OpaqueQueue.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/Matrix.h"

#include <algorithm>
#include <iterator>
#include <vector>

class BlockBase;
class BlockLamp;
class ModelInstanceState;
class BoundSphere;
struct LightData;

// Список отрисовки вида. Обход дерева в режиме сбора проходит контейнеры (комнаты,
// порталы, группы, ключи, LOD) и вместо рисования корня отрисовки кладёт его сюда
// вместе с контекстом - состоянием рендерера, в котором обход до него дошёл. Модель кладёт
// видимые куски. Затем список проигрывается: контекст восстанавливается при смене, куски
// рисуются сразу, у корня зовётся Render
struct RenderList {
    // Уровень стеков рендерера выше базового: окно портала или пространство объекта
    struct Level {
        Matrix mFull;
        Matrix mFullInv;
        Matrix mProj;
        Matrix mWorld;
        int32 mViewportX {};
        int32 mViewportY {};
        int32 mViewportHalfW {};
        int32 mViewportHalfH {};
    };
    // Состояние, по которому контексты различаются; сравнивается побайтно
    struct Key {
        int32 mFullTop;
        int32 mProjTop;
        int32 mWorldTop;
        int32 mViewportDepth;
        int32 mWorldOverflowDepth;
        int32 mViewportX;
        int32 mViewportY;
        int32 mViewportHalfW;
        int32 mViewportHalfH;
        int32 mMirrorRoomDepth;
        uint32 mTransformStamp;
        // Поправки флагов области: группа "noz"
        uint32 mRegionOn;
        uint32 mRegionOff;
        // Проверка видимости без окон порталов (машина, торчащая из комнаты)
        int32 mPortalWindowsIgnored;
        // Состояние экземпляра, чья модель обходилась
        const ModelInstanceState* mInstanceState;
        // Поддерево принято контейнером целиком в виде
        int32 mAccepted;
    };
    struct Context {
        Key mKey;
        // Уровни стеков со второго: mLevels[mLevelBegin .. mLevelBegin + mLevelCount)
        uint32 mLevelBegin {};
        uint32 mLevelCount {};
    };
    // Записи исполняются в порядке обхода: свет лампы действует на всё, что нарисовано
    // после него. Непрозрачные куски моделей собираются в блоки очереди mOpaque: блок рисуется на
    // месте своего первого куска, поэтому кусок может только подняться к нему. Блок не выходит за
    // пределы света одной лампы и кончается на том, что рисуется без проверки глубины
    enum class Kind : uint8 {
        Root,
        // Прочие куски модели mBlock: mPieces[mPieceBegin .. mPieceBegin + mPieceCount)
        Model,
        // Блок mPieceBegin очереди mOpaque
        Opaque,
        LightPush,
        LightPop,
        // Отладочный оверлей блока (BlockBase::RenderOverlay)
        Overlay,
    };
    struct Entry {
        Kind mKind {};
        uint32 mContext {};
        BlockBase* mBlock {};
        // Прозрачность уровня плавного LOD, на котором обход дошёл до корня
        uint8 mFadeAlpha {0xFF};
        // Корень целиком в виде: его части проверку видимости не проходят
        bool mInside {};
        uint32 mPieceBegin {};
        uint32 mPieceCount {};
        // Лампа поддерева: аргументы Renderer::ApplyLight
        LightData* mLight {};
        const BoundSphere* mSubtree {};
        const BlockLamp* mSource {};
    };

    void Clear() {
        mLevels.clear();
        mContexts.clear();
        mEntries.clear();
        mPieces.clear();
        mOpaque.Clear();
        mModelStats = {};
        mPrepared.clear();
        mCulled      = 0;
        mBlockVisits = 0;
        std::fill(std::begin(mEffectDraws), std::end(mEffectDraws), 0u);
    }

    std::vector<Level> mLevels;
    std::vector<Context> mContexts;
    std::vector<Entry> mEntries;
    std::vector<ModelPiece> mPieces;
    OpaqueQueue mOpaque;
    ModelStats mModelStats;
    // Номера записей корней, которые до отрисовки вида выпускают в сцену своё
    // (BlockBase::PrepareListed): свечения и двойники
    std::vector<uint32> mPrepared;
    // Корни, отсечённые при сборе
    uint32 mCulled {};
    // Вызовы обхода блоков при сборе: отладочный счётчик
    uint32 mBlockVisits {};
    // Эффекты, учтённые при сборе: проигрывание добавляет их в счётчики кадра
    uint32 mEffectDraws[rhi::kEffectPathCount] {};
};
