#include "graphics/frame/BeamShape.h"

#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/LightPatterns.h"
#include "math/Angles.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr float kBeamWrap = 0.5f;
// Выше любой точки луча: среза нет
constexpr float kNoCutHeight = 1000000.0f;
// Значение повторено в DeferredLighting.slang
constexpr float kPlainRim = 0.5f;

float SmoothStep(float edge0, float edge1, float x) {
    const float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

} // namespace

BeamShape BeamShape::From(const BeamSettings& beam, int32 pattern) {
    BeamShape s;
    s.mIntensity = beam.brightness;
    for (int32 i = 0; i < 3; ++i) {
        s.mColor[i] = beam.color[i];
    }
    s.mRange       = beam.range;
    s.mAttenuation = 1.0f / (beam.falloff * beam.falloff);
    s.mStart       = beam.start;
    s.mStartFade   = sqrtf(s.mStart * kBeamStartFadeScale);
    s.mWrap        = kBeamWrap;
    s.mTilt        = beam.tilt * kDegToRad;
    s.mTangent     = tanf(beam.angle * kDegToRad);
    s.mPattern     = pattern;
    s.mCutHeight   = beam.cut ? beam.cutHeight : kNoCutHeight;
    s.mCutFade     = beam.cutFade;
    return s;
}

float BeamShape::Profile(int32 pattern, float radius) {
    return 1.0f - SmoothStep(pattern == LightPatterns::kPlain ? kPlainRim : 0.0f, 1.0f, radius);
}

float BeamShape::Onset(float along) const {
    if (along <= mStart) {
        return 0.0f;
    }
    return mStartFade > 0.0f ? SmoothStep(mStart, mStart + mStartFade, along) : 1.0f;
}

float BeamShape::Cut(float along, float v) const {
    const float height = along * (v * cosf(mTilt) - sinf(mTilt));
    return 1.0f - SmoothStep(mCutHeight - mCutFade, mCutHeight, height);
}

float BeamShape::Falloff(float dist) const {
    if (dist >= mRange) {
        return 0.0f;
    }
    const float ratio  = dist / mRange;
    const float window = std::clamp(1.0f - ratio * ratio * ratio * ratio, 0.0f, 1.0f);
    return window * window / (1.0f + mAttenuation * dist * dist);
}
