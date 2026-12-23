#include "graphics/TreeCrown.h"

#include "game/blocks/BlockGenerator.h"
#include "graphics/TreeRender.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cstring>
#include <iterator>

namespace {

// Место пуфа на оси кроны (отрезок и доля на нём) и длина в отрезках
struct PuffPlace {
    uint32 mSegment;
    float mPart;
    float mLength;
};

constexpr PuffPlace kNarrowPuffs[CrownBuilder::kPuffCount] = {{2, 0.2f, 0.8f}, {1, 0.85f, 1.30625f}, {1, 0.3f, 1.5125f}, {0, 0.65f, 1.75625f}, {0, 0.1f, 1.9625f}};
constexpr PuffPlace kWidePuffs[CrownBuilder::kPuffCount]   = {{2, 0.0f, 1.5125f}, {1, 0.5f, 1.85625f}, {1, 0.0f, 1.9625f}, {0, 0.5f, 2.0f}, {0, 0.0f, 2.0f}};
// Подъём пуфа над осью кроны, метры
constexpr float kPuffRise = 0.5f;
// Пуфы узкой кроны у сбитого дерева
constexpr float kBrokenPuffScale = 1.2f;

// Крона по типу дерева: высота и подъём низа в долях высоты дерева, сдвиг низа и
// изгиб на отрезок в долях дрейфа ствола
struct CrownType {
    const PuffPlace* mPuffs;
    float mHeight;
    float mRise;
    float mDriftBase;
    float mDriftStep;
    float mPuffDivisor;
    float mDarkPart;
};

constexpr CrownType kCrownTypes[] = {
    {kNarrowPuffs, 1.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.2f},                     // kTreeCrossBillboard
    {kNarrowPuffs, 0.66666669f, 0.5f, 1.0f, 0.66666669f, 2.0f, 0.2f},       // kTreeTrunkBHighCrown
    {kNarrowPuffs, 1.0416666f, 0.20833333f, 0.5f, 0.83333331f, 2.0f, 0.3f}, // kTreeTrunkBMidCrown
    {kWidePuffs, 0.83333331f, 0.21666665f, 0.5f, 0.83333331f, 1.0f, 0.3f},  // kTreeTrunkAWideCrown
    {kWidePuffs, 0.89999998f, 0.0f, 0.0f, 1.0f, 1.0f, 0.3f},                // kTreeWideBillboard
    {kNarrowPuffs, 0.625f, 0.625f, 1.5f, 0.5f, 1.0f, 0.5f},                 // kTreeThickTrunkA
    {kWidePuffs, 0.75f, 0.3125f, 0.75f, 0.75f, 1.0f, 0.4f},                 // kTreeVeryThickTrunk
};

uint32 PackChannel(float value) {
    return static_cast<uint32>(std::clamp(value, 0.0f, 1.0f) * 255.0f);
}

uint32 PackLeafColor(const float* color, float ramp, float bright) {
    return 0xFF000000u | (PackChannel(color[0] * ramp + bright) << 16) | (PackChannel(color[1] * ramp + bright) << 8) | PackChannel(color[2] * ramp + bright);
}

// Яркость по высоте вершины: 0.35 внизу, 0.7 на границе тёмной части, 1 наверху
float LeafRamp(float height, float darkPart) {
    height = std::clamp(height, 0.0f, 1.0f);
    if (height >= darkPart) {
        return (height - darkPart) * 0.3f / (1.0f - darkPart) + 0.7f;
    }
    return height * 0.35f / darkPart + 0.35f;
}

constexpr float kWhite[3] = {1.0f, 1.0f, 1.0f};

} // namespace

// 0x5CCAE0, пуф - 0x5CCA20
void TreeCrown::Build(const BlockGenerator& gen, CrownBuilder& builder) {
    mLeafCount                = 0;
    const ShapeParams& params = gen.mParams;
    const uint32 typeIndex    = (static_cast<uint32>(params.mFlags) >> kTreeTypeShift) & kTreeTypeMask;
    if (typeIndex >= std::size(kCrownTypes) || !(gen.mPos.radius > 0.0f)) {
        return;
    }
    const CrownType& type = kCrownTypes[typeIndex];
    const float size      = gen.mPos.radius;
    // Дрейф ствола от ветра на отрезок; у сбитого дерева ветра нет
    Vector3 drift {};
    if (params.mValueCount == kTreeLiveValues) {
        float wind[8];
        memcpy(wind, params.mValues, sizeof(wind));
        drift.x = wind[0] / 3.0f;
        drift.y = wind[4] / 3.0f;
    }
    const float segment = size * type.mHeight / 3.0f;
    Vector3 spine[4];
    spine[0] = gen.mPos.center + gWorldUp * (size * type.mRise) + drift * type.mDriftBase;
    for (uint32 i = 1; i < 4; ++i) {
        spine[i] = spine[i - 1] + gWorldUp * segment + drift * (type.mDriftBase + type.mDriftStep * static_cast<float>(i));
    }
    mCenter = (spine[0] + spine[3]) * 0.5f;

    const CrownBuilder::Puff* const puffs = builder.GetPuffs();
    const float puffScale                 = IsTreeBroken(params) && type.mPuffs == kNarrowPuffs ? kBrokenPuffScale : 1.0f;
    for (uint32 i = 0; i < CrownBuilder::kPuffCount; ++i) {
        const PuffPlace& place = type.mPuffs[i];
        const float length     = segment * place.mLength * puffScale / type.mPuffDivisor;
        const Vector3 pos      = spine[place.mSegment] + (spine[place.mSegment + 1] - spine[place.mSegment]) * place.mPart + gWorldUp * kPuffRise;
        for (uint32 k = 0; k < puffs[i].mCount; ++k) {
            const CrownLeaf& leaf = puffs[i].mLeaves[k];
            const Vector3 bottom  = pos + leaf.mOffset * length;
            const Vector3 left    = bottom + leaf.mLeft * length;
            const Vector3 top     = bottom + leaf.mTop * length;
            const Vector3 right   = bottom + leaf.mRight * length;
            TreeVertex* const out = &mVertices[4 * mLeafCount];
            out[0]                = {bottom.x, bottom.y, bottom.z, 0, 1.0f, 0.0f};
            out[1]                = {left.x, left.y, left.z, 0, 0.0f, 0.0f};
            out[2]                = {top.x, top.y, top.z, 0, 0.0f, 1.0f};
            out[3]                = {right.x, right.y, right.z, 0, 1.0f, 1.0f};
            mBrights[mLeafCount]  = leaf.mBright;
            for (uint32 v = 0; v < 4; ++v) {
                const float ramp           = LeafRamp((out[v].z - spine[0].z) / (segment * 3.0f), type.mDarkPart);
                mRamps[4 * mLeafCount + v] = ramp;
                out[v].diffuse             = PackLeafColor(kWhite, ramp, leaf.mBright);
            }
            ++mLeafCount;
        }
    }
}

// 0x5CBC70
void TreeCrown::Colorize(const float* color, TreeVertex* out) const {
    const uint32 count = GetVertexCount();
    memcpy(out, mVertices, count * sizeof(TreeVertex));
    for (uint32 i = 0; i < count; ++i) {
        out[i].diffuse = PackLeafColor(color, mRamps[i], mBrights[i / 4]);
    }
}
