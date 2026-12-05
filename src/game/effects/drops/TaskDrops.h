#pragma once
#include "game/tasks/Task.h"

class BlockBase;
class BlockDropSplash;
class BlockDropStreak;
class DropEmitterLand;
class DropEmitterSea;
class DropEmitterSnow;
class DropEmitterSurface;
class Material;
class TheGame;

// Брызги и капли осадков по поверхностям (земля, вода); создаётся под гейтом
// gDropsEnabled > 0.5. Четыре узла-эмиттера сливают геометрию в два блока-батча:
// mSurfaceEmitter -> mSplashBlock (всегда), mSeaEmitter | mLandEmitter -> mSplashBlock
// (развилка по "мастер-морю"), mSnowEmitter -> mStreakBlock (через Publish)
class TaskDrops : public Task {
public:
    BlockDropSplash* mSplashBlock; // материал "drop"
    BlockDropStreak* mStreakBlock; // второй материал
    DropEmitterSurface* mSurfaceEmitter;
    DropEmitterSea* mSeaEmitter;
    DropEmitterLand* mLandEmitter;
    DropEmitterSnow* mSnowEmitter;
    Material* mDropMaterial;
    // "snow" при создании из AEffectsInit и "rain" из AEffectsRestart
    Material* mSecondMaterial;
    TheGame* mTheGame;
    // Блок-гейт "rain_key" (BlockRef): пока его активный список пуст, задача только сбрасывает счётчики вершин
    BlockBase* mGateBlock;

    // 0x4C0F40
    TaskDrops(TheGame* game, Material* drop, Material* second);
    // 0x4C46E0
    ~TaskDrops() override;

    // 0x4C42D0
    void OnPrepareFrame() override;
};
