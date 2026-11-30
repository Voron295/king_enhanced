#include "graphics/frame/BeamShape.h"

#include "graphics/frame/HeadlightSettings.h"
#include "math/Angles.h"

#include <algorithm>
#include <cmath>

namespace {

// Внутренние величины луча, общие для ближнего и дальнего
// Доли от ширины и высоты, до которых луч светит в полную силу
constexpr float kInnerWidthShare  = 1.0f / 3.0f;
constexpr float kInnerBottomShare = 0.6f;
// Верх луча без среза: середина края на половине высоты, мягкость - треть высоты
constexpr float kUncutTopShare      = 0.5f;
constexpr float kUncutSoftnessShare = 1.0f / 3.0f;
// Край среза ближнего света и ступенька справа, градусы
constexpr float kCutSoftness    = 1.15f;
constexpr float kRightStepRaise = 1.5f;
constexpr float kRightStepWidth = 7.4f;
// Горячая полоса: полуширина в градусах и во сколько раз она ярче остального луча
constexpr float kHotWidth    = 1.5f;
constexpr float kHotStrength = 20.0f;
constexpr float kBeamWrap    = 0.5f;

float TanDeg(float degrees) {
    return tanf(degrees * kDegToRad);
}

float SmoothStep(float edge0, float edge1, float x) {
    const float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

BeamShape MakeShape(const BeamSettings& beam, float cutoff, float softness, float raise) {
    BeamShape s;
    s.mIntensity = beam.brightness;
    for (int32 i = 0; i < 3; ++i) {
        s.mColor[i] = beam.color[i];
    }
    s.mRange           = beam.range;
    s.mAttenuation2    = kBeamAttenuation2 / (beam.falloff * beam.falloff);
    s.mStart           = beam.start;
    s.mStartFade       = sqrtf(s.mStart * kBeamStartFadeScale);
    s.mWrap            = kBeamWrap;
    s.mTilt            = beam.tilt * kDegToRad;
    s.mOuterWidth      = TanDeg(beam.width);
    s.mInnerWidth      = TanDeg(beam.width * kInnerWidthShare);
    s.mBottomOuter     = TanDeg(beam.height);
    s.mBottomInner     = TanDeg(beam.height * kInnerBottomShare);
    s.mCutoff          = TanDeg(cutoff);
    s.mCutoffSoftness  = TanDeg(softness);
    s.mRightRaise      = TanDeg(raise);
    s.mRightRaiseWidth = TanDeg(kRightStepWidth);
    // Горячая полоса - ниже оси луча на угол, под которым с высоты фары виден прицел (или доля дальности),
    // но не выше нижнего края верха; ось уже наклонена на tilt, поэтому на дорогу полоса ложится ближе прицела
    s.mAim          = beam.aim > 0.0f ? beam.aim : kBeamAimShare * beam.range;
    const float aim = -atanf(kBeamAimHeight / s.mAim) * kRadToDeg;
    s.mHotPosition  = TanDeg(std::min(aim, cutoff - softness));
    s.mHotWidth     = TanDeg(kHotWidth);
    s.mOutsideHot   = 1.0f / kHotStrength;
    return s;
}

} // namespace

BeamShape BeamShape::From(const BeamSettings& beam) {
    return MakeShape(beam, beam.height * kUncutTopShare, beam.height * kUncutSoftnessShare, 0.0f);
}

BeamShape BeamShape::From(const LowBeamSettings& beam) {
    if (!beam.cutTop) {
        return From(static_cast<const BeamSettings&>(beam));
    }
    BeamShape s = MakeShape(beam, beam.cutHeight, kCutSoftness, beam.rightStep ? kRightStepRaise : 0.0f);
    s.mCutTop   = true;
    return s;
}

float BeamShape::Top(float h) const {
    return mCutoff + mRightRaise * std::clamp(h / mRightRaiseWidth, 0.0f, 1.0f);
}

float BeamShape::Profile(float h, float v) const {
    const float side   = 1.0f - SmoothStep(mInnerWidth, mOuterWidth, std::fabs(h));
    const float cutoff = Top(h);
    const float top    = 1.0f - SmoothStep(cutoff - mCutoffSoftness, cutoff + mCutoffSoftness, v);
    const float bottom = 1.0f - SmoothStep(mBottomInner, mBottomOuter, -v);
    const float hot    = mHotWidth / std::max(std::fabs(v - mHotPosition), mHotWidth);
    return side * top * bottom * (mOutsideHot + (1.0f - mOutsideHot) * hot * hot);
}

float BeamShape::Onset(float along) const {
    if (along <= mStart) {
        return 0.0f;
    }
    return mStartFade > 0.0f ? SmoothStep(mStart, mStart + mStartFade, along) : 1.0f;
}

float BeamShape::Falloff(float dist) const {
    if (dist >= mRange) {
        return 0.0f;
    }
    const float ratio  = dist / mRange;
    const float window = std::clamp(1.0f - ratio * ratio * ratio * ratio, 0.0f, 1.0f);
    return window * window / (kBeamAttenuation0 + mAttenuation2 * dist * dist);
}
