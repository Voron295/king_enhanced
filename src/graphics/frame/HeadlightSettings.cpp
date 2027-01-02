#include "graphics/frame/HeadlightSettings.h"

#include "graphics/frame/LightPatterns.h"

#include <algorithm>

HeadlightSettings gHeadlightSettings;

namespace {

void SanitizeColor(LightColor& color) {
    for (float& channel : color) {
        channel = std::clamp(channel, 0.0f, 10.0f);
    }
}

void SanitizeBeam(BeamSettings& beam) {
    beam.brightness = std::clamp(beam.brightness, 0.0f, 1000000.0f);
    SanitizeColor(beam.color);
    beam.falloff   = std::clamp(beam.falloff, 0.1f, 1000.0f);
    beam.range     = std::clamp(beam.range, 5.0f, 1000.0f);
    beam.angle     = std::clamp(beam.angle, 5.0f, 75.0f);
    beam.tilt      = std::clamp(beam.tilt, -45.0f, 45.0f);
    beam.start     = std::clamp(beam.start, 0.0f, beam.range * 0.5f);
    beam.cutHeight = std::clamp(beam.cutHeight, -5.0f, 100.0f);
    beam.cutFade   = std::clamp(beam.cutFade, 0.01f, 100.0f);
}

void SanitizeTail(TailLightSettings& tail) {
    tail.brightness = std::clamp(tail.brightness, 0.0f, 100.0f);
    SanitizeColor(tail.color);
    tail.range = std::clamp(tail.range, 0.5f, 100.0f);
}

void SanitizePoint(LightPointOffset& point) {
    point.along   = std::clamp(point.along, -2.0f, 2.0f);
    point.up      = std::clamp(point.up, -2.0f, 2.0f);
    point.outward = std::clamp(point.outward, -2.0f, 2.0f);
}

} // namespace

BeamSettings HeadlightSettings::DefaultLowBeam() {
    BeamSettings low;
    low.brightness = 4.0f;
    low.color      = {1.0f, 0.93f, 0.82f};
    low.range      = 28.0f;
    low.falloff    = 7.0f;
    low.angle      = 60.0f;
    low.tilt       = 3.0f;
    low.start      = kBeamDefaultStart;
    low.cutHeight  = 0.5f;
    low.cutFade    = 0.5f;
    return low;
}

BeamSettings HeadlightSettings::DefaultHighBeam() {
    BeamSettings high = DefaultLowBeam();
    high.brightness   = 4.5f;
    high.range        = 100.0f;
    high.falloff      = 12.0f;
    high.cut          = false;
    high.tilt         = 5.0f;
    high.cutHeight    = 3.0f;
    high.cutFade      = 2.0f;
    return high;
}

TailLightSettings HeadlightSettings::DefaultStop() {
    TailLightSettings stop;
    stop.brightness = 0.6f;
    stop.color      = {1.0f, 0.033f, 0.02f};
    stop.range      = 6.0f;
    return stop;
}

TailLightSettings HeadlightSettings::DefaultReverse() {
    TailLightSettings reverse;
    reverse.brightness = 0.5f;
    reverse.color      = {1.0f, 1.0f, 1.0f};
    reverse.range      = 7.0f;
    return reverse;
}

void HeadlightSettings::Sanitize() {
    SanitizeBeam(lowBeam);
    SanitizeBeam(highBeam);
    SanitizeTail(stop);
    SanitizeTail(reverse);
    SanitizePoint(headlightPoint);
    SanitizePoint(tailLightPoint);
    gain        = std::clamp(gain, 0.0f, 10.0f);
    maxDistance = std::clamp(maxDistance, 10.0f, 2000.0f);
}

BeamShape HeadlightSettings::Shape(bool high) const {
    const BeamSettings& beam = high ? highBeam : lowBeam;
    const int32 picture      = high ? LightPatterns::kHighBeam : LightPatterns::kLowBeam;
    return BeamShape::From(beam, beam.pattern ? picture : LightPatterns::kPlain);
}
