#include "graphics/frame/HeadlightSettings.h"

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
    beam.range       = std::clamp(beam.range, 5.0f, 1000.0f);
    beam.falloff     = std::clamp(beam.falloff, 0.1f, 1000.0f);
    beam.aim         = std::clamp(beam.aim, 0.0f, beam.range);
    beam.hotWidth    = std::clamp(beam.hotWidth, 0.1f, 20.0f);
    beam.hotStrength = std::clamp(beam.hotStrength, 1.0f, 1000.0f);
    beam.width       = std::clamp(beam.width, 1.0f, 80.0f);
    beam.height      = std::clamp(beam.height, 1.0f, 60.0f);
    beam.tilt        = std::clamp(beam.tilt, -10.0f, 20.0f);
    beam.start       = std::clamp(beam.start, 0.0f, beam.range * 0.5f);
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

LowBeamSettings HeadlightSettings::DefaultLowBeam() {
    LowBeamSettings low;
    low.brightness  = 1.0f;
    low.color       = {1.0f, 0.93f, 0.82f};
    low.range       = 120.0f;
    low.falloff     = 30.0f;
    low.aim         = 20.0f;
    low.width       = 60.0f;
    low.height      = 60.0f;
    low.tilt        = 1.0f;
    low.hotWidth    = 4.0f;
    low.hotStrength = 4.0f;
    low.start       = kBeamDefaultStart;
    low.cutTop      = true;
    low.cutHeight   = 2.0f;
    low.rightStep   = true;
    return low;
}

BeamSettings HeadlightSettings::DefaultHighBeam() {
    BeamSettings high = DefaultLowBeam();
    high.brightness   = 20.0f;
    high.range        = 250.0f;
    high.falloff      = 70.0f;
    high.aim          = 90.0f;
    high.width        = 25.0f;
    high.height       = 40.0f;
    high.tilt         = 0.6f;
    high.hotWidth     = 2.5f;
    high.hotStrength  = 8.0f;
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
    lowBeam.cutHeight = std::clamp(lowBeam.cutHeight, -10.0f, 10.0f);
    SanitizeTail(stop);
    SanitizeTail(reverse);
    SanitizePoint(headlightPoint);
    SanitizePoint(tailLightPoint);
    gain        = std::clamp(gain, 0.0f, 10.0f);
    maxDistance = std::clamp(maxDistance, 10.0f, 2000.0f);
}

BeamShape HeadlightSettings::Shape(bool high) const {
    return high ? BeamShape::From(highBeam) : BeamShape::From(lowBeam);
}
