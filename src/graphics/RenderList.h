#pragma once
#include "core/common.h"
#include "math/Matrix.h"

#include <vector>

class BlockBase;
class BlockLamp;
class BoundSphere;
class GameModule;
struct LightData;

// Список отрисовки вида. Обход дерева в режиме сбора проходит контейнеры (комнаты,
// порталы, группы, ключи, LOD) и вместо рисования корня отрисовки кладёт его сюда
// вместе с контекстом - состоянием рендерера, в котором обход до него дошёл. Затем
// список проигрывается в порядке обхода: контекст восстанавливается при смене, у
// корня зовётся обычный Render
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
        int32 mMaterialPassSkip;
        int32 mFogColorIndex;
        uint32 mTransformStamp;
        // Поправки флагов области: туман BlockEnv и группа "noz"
        uint32 mRegionOn;
        uint32 mRegionOff;
        uint32 mFadeAlpha;
        GameModule* mModule;
        double mFogStart;
        double mFogEnd;
        double mAmbientR;
        double mAmbientG;
        double mAmbientB;
    };
    struct Context {
        Key mKey;
        // Уровни стеков со второго: mLevels[mLevelBegin .. mLevelBegin + mLevelCount)
        uint32 mLevelBegin {};
        uint32 mLevelCount {};
    };
    // Запись исполняется в порядке обхода: переключение кластера и свет лампы
    // действуют на всё, что нарисовано после них
    enum class Kind : uint8 {
        Root,
        OvlNode,
        LightPush,
        LightPop,
    };
    struct Entry {
        Kind mKind {};
        uint32 mContext {};
        BlockBase* mBlock {};
        void* mOvlNode {};
        // Лампа поддерева: аргументы Renderer::ApplyLight
        LightData* mLight {};
        const BoundSphere* mSubtree {};
        const BlockLamp* mSource {};
    };

    void Clear() {
        mLevels.clear();
        mContexts.clear();
        mEntries.clear();
        mCulled = 0;
    }

    std::vector<Level> mLevels;
    std::vector<Context> mContexts;
    std::vector<Entry> mEntries;
    // Корни, отсечённые при сборе
    uint32 mCulled {};
};
