#include "graphics/scene3d/LateDrawList.h"

#include <cstring>

namespace scene3d {

void LateDrawList::Clear() {
    mDraws.clear();
    mViews.clear();
    mEnvironments.clear();
    mBytes.clear();
}

uint32 LateDrawList::AddView(const rhi::SceneViewConstants& view) {
    if (mViews.empty() || memcmp(&mViews.back(), &view, sizeof(view)) != 0) {
        mViews.push_back(view);
    }
    return static_cast<uint32>(mViews.size() - 1);
}

uint32 LateDrawList::AddEnvironment(const rhi::SceneEnvironmentConstants& environment) {
    if (mEnvironments.empty() || memcmp(&mEnvironments.back(), &environment, sizeof(environment)) != 0) {
        mEnvironments.push_back(environment);
    }
    return static_cast<uint32>(mEnvironments.size() - 1);
}

uint32 LateDrawList::AddBytes(const void* data, uint32 size) {
    const uint32 offset = (static_cast<uint32>(mBytes.size()) + 3u) & ~3u;
    mBytes.resize(offset + size);
    memcpy(mBytes.data() + offset, data, size);
    return offset;
}

} // namespace scene3d
