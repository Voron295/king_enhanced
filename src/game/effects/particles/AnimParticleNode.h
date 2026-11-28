#pragma once
#include "game/blocks/BlockGlow.h"
#include "game/effects/particles/NodePool.h"

#include <stddef.h>

class BlockContainer;
class TheGame;
struct EffectMaterialOverride;

// Общий фундамент анимированных частиц-билбордов: пыль, брызги, дым, осколки.
// PoolNode обязан быть первой базой: драйвер TaskUnManager получает this внешнего объекта,
// а внешняя vtable лежит по смещению 0
class AnimParticleNode : public PoolNode, public BlockGlow {
public:
    TheGame* mGame {};
    BlockContainer* mSortNode {}; // контейнер-сортировщик "__ThatSortNode"
    float mFrameDuration {};      // длительность одного кадра атласа
    float mLifetime {};
    float mAge {};
    int32 mFrameIndex {};
    int32 mFrameCount {};
    // Целочисленное смещение номера кадра
    int32 mFrameBias {};
    Material** mFrames {}; // таблица материалов кадров
    // Инкрементится каждый кадр; ноль - частица ещё не обновлялась
    int32 mTickCounter {};
    // Бит 0: номер кадра клампится в [0, count-1] вместо взятия по модулю; у пыли взведён всегда
    int32 mFlags {};

    // Узел буфера пула (Preallocate)
    AnimParticleNode();
    // 0x59A710
    AnimParticleNode(TheGame* game, BlockContainer* sortNode, Vector3 position, float width, float height, Material** frames, int32 frameCount, float frameDuration, float lifetime);
    // 0x59AA20
    ~AnimParticleNode() override;

    // 0x59A9A0 - шаг анимации кадра и старение
    void Update() override;
    // 0x59A930
    int Render(int renderFlags, Renderer* renderer) override;

protected:
    // Тело Render: прозрачность, флаги и цвет кадра - параметрами отрисовки
    int RenderParticle(int renderFlags, Renderer* renderer, const EffectMaterialOverride* effect);
};

// Вторая база должна лежать по +0x14
