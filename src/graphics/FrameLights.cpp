#include "graphics/FrameLights.h"

#include <algorithm>
#include <functional>

FrameLights gFrameLights;

namespace {

// Тот же экземпляр лампы: расхождение позиций прохода света и обхода отрисовки, м
constexpr float kSameLampDistance = 0.05f;

bool LessLamp(const BlockLamp* a, const BlockLamp* b) {
    return std::less<const BlockLamp*>()(a, b);
}

} // namespace

void FrameLights::Begin() {
    for (std::vector<Global>& stage : mGlobals) {
        stage.clear();
    }
    mListed.clear();
    mStage = Stage::Background;
}

void FrameLights::Finish() {
    std::stable_sort(mListed.begin(), mListed.end(), [](const Listed& a, const Listed& b) { return LessLamp(a.mSource, b.mSource); });
}

void FrameLights::AddGlobal(LightData* data, const RenderLight& light, const BlockLamp* source, const Vector3& position, const Vector3& direction) {
    mGlobals[static_cast<uint32>(mStage)].push_back({data, light, source, position, direction});
}

void FrameLights::AddListed(const BlockLamp* source, const Vector3& position, int32 scopedId) {
    mListed.push_back({source, position, scopedId});
}

bool FrameLights::FindListed(const BlockLamp* source, const Vector3& position, int32& scopedId) const {
    auto it = std::lower_bound(mListed.begin(), mListed.end(), source, [](const Listed& listed, const BlockLamp* key) { return LessLamp(listed.mSource, key); });
    for (; it != mListed.end() && it->mSource == source; ++it) {
        if ((it->mPosition - position).LengthSq() < kSameLampDistance * kSameLampDistance) {
            scopedId = it->mScopedId;
            return true;
        }
    }
    return false;
}
