#pragma once
#include "core/common.h"
#include "game/effects/drops/DropZoneList.h"
#include "math/Vector3.h"

class TheGame;

// 0x64C67C - морское кольцо точек
class DropZoneSea : public DropZoneList {
public:
    // 0x4C23A0
    explicit DropZoneSea(class MarineNode* marine);

    // 0x4C23E0 - точка + джиттер, Z из волны. Высота волны сэмплируется в точке
    // (p.x + rx, p.x + ry) - X вместо Y, а капля ставится в (p.x + rx, p.y + ry)
    int Sample(int32 idx, Vector3* outPos, Vector3* outNormal) override;

    // 0x4C24B0 - вне "мастер-моря" не строит ничего
    void Refill(TheGame* game) override;

    class MarineNode* mMarine;
    Vector3 mPoints[50];
};
