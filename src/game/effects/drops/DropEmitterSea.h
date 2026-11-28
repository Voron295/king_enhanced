#pragma once
#include "game/effects/drops/DropEmitter.h"

class DropZoneSea;
class MarineNode;

// Брызги по водной поверхности: драйвер выбирает его вместо DropEmitterLand,
// когда MarineNode::GetMasterMode() ненулевой. Advance каждый кадр пересэмплирует
// высоту волны, поэтому капли едут вверх-вниз вместе с волной
class DropEmitterSea final : public DropEmitter {
public:
    explicit DropEmitterSea(TheGame* game);
    ~DropEmitterSea() override;

    // 0x4C3940
    int Advance(DropParticle* p, float dt) override;
    // 0x4C3990
    int Spawn(DropParticle* p) override;
    // 0x4C3A70
    void PrepareFrame() override;
    // 0x4C3A40
    void SetEnabled(int on) override;

    DropZoneSea* mZone;
    MarineNode* mMarine; // снимок gMarineNode на момент создания задачи
};
