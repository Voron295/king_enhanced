#include "game/effects/glow/TwinNode.h"

#include "graphics/Renderer.h"

namespace {

// Двойник рисует второй список детей источника
const int32 kTwinRefList = 1;

} // namespace

// 0x4C4BF0
TwinNode::TwinNode()
    : BlockAnmObj("vrNodeCallN") {}

// 0x4C4CC0
bool TwinNode::GetPos(Vector3& pos) {
    pos = mTransform.TransformPoint(mPos.center);
    return false;
}

// 0x4C4C60 - рисует модель второй раз: кадр 1 источника - подменой списка в рендерере,
// мировая матрица - снимком; затем всё откатывает
int TwinNode::Render(int renderFlags, Renderer* renderer) {
    rhi::CountEffectDraw(rhi::kEffectTwin, 0);
    renderer->ForceRefList(mAnimSource, kTwinRefList);
    renderer->SetupWorldTransform(&mTransform, false);
    const int result = BlockAnmObj::Render(renderFlags, renderer);
    renderer->ResetWorldTransform();
    renderer->ForceRefList(nullptr, 0);
    return result;
}

void TwinNode::Collect(int renderFlags, RenderCollector& collector) {
    rhi::CountEffectDraw(rhi::kEffectTwin, 0);
    collector.ForceRefList(mAnimSource, kTwinRefList);
    collector.PushWorld(mTransform, false);
    BlockAnmObj::Collect(renderFlags, collector);
    collector.PopWorld();
    collector.ForceRefList(nullptr, 0);
}
