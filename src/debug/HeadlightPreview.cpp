#include "debug/HeadlightPreview.h"

#include "debug/DebugUi.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/CollisionQuery.h"
#include "graphics/frame/BeamAxes.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/VehicleLight.h"
#include "math/Angles.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

HeadlightPreview gHeadlightPreview;

namespace {

// Сетка проб земли: ряды по расстоянию от фар (у машины гуще), столбцы по углу
constexpr int32 kSpotRows        = 28;
constexpr int32 kSpotColumns     = 25;
constexpr float kSpotNear        = 1.0f;
constexpr float kRowSpacingPower = 1.6f;
// Размер сетки идёт шагами с запасом: ползунки дальности и ширины не сбрасывают
// пробы на каждом движении
constexpr float kSpotRangeStep   = 20.0f;
constexpr float kSpotMaxRange    = 160.0f;
constexpr float kSpotAngleStep   = 10.0f;
constexpr float kSpotAngleMargin = 8.0f;
constexpr float kSpotMaxAngle    = 85.0f;
constexpr int32 kProbesPerFrame  = 160;
// Отрезок пробы от уровня фар вверх и вниз, м
constexpr float kProbeAbove = 2.0f;
constexpr float kProbeBelow = 15.0f;
// Отрезок поиска комнаты: от машины к точке впереди и выше, м
constexpr float kRoomProbeAhead  = 20.0f;
constexpr float kRoomProbeHeight = 30.0f;
constexpr float kContourLift     = 0.05f;
constexpr float kLevelHalf       = 0.5f;
constexpr float kLevelTenth      = 0.1f;
constexpr float kWidthDistance   = 20.0f;
constexpr float kRingDistances[] = {10.0f, 20.0f, 30.0f};
// Точек на сторону контура сечения луча
constexpr int32 kEdgeSteps    = 8;
constexpr int32 kOutlineCount = 4 * kEdgeSteps + 1;
constexpr float kLabelHeight  = 1.5f;
// Метка точки выхода света: полуразмер крестика и радиус сферы, м
constexpr float kPointCross  = 0.15f;
constexpr float kPointSphere = 0.05f;

constexpr uint32 kColorEdge    = 0xFF40E0FF;
constexpr uint32 kColorRing    = 0xFFC0A060;
constexpr uint32 kColorAxis    = 0xFF808080;
constexpr uint32 kColorCut     = 0xFF2080FF;
constexpr uint32 kColorHalf    = 0xFF80FF80;
constexpr uint32 kColorTenth   = 0xFF4060FF;
constexpr uint32 kColorStop    = 0xFF3030FF;
constexpr uint32 kColorReverse = 0xFFFFFFFF;
constexpr uint32 kColorLabel   = 0xFFFFFFFF;
constexpr uint32 kColorPoint   = 0xFFFF40FF;
constexpr uint32 kColorStart   = 0xFFFFFF00;

float RowDistance(float range, int32 row) {
    const float t = static_cast<float>(row) / static_cast<float>(kSpotRows - 1);
    return kSpotNear + (range - kSpotNear) * std::pow(t, kRowSpacingPower);
}

// Радианы, минус - влево
float ColumnAngle(float angle, int32 column) {
    const float t = static_cast<float>(column) / static_cast<float>(kSpotColumns - 1);
    return (2.0f * t - 1.0f) * angle * kDegToRad;
}

Vector3 Horizontal(const Vector3& v, const Vector3& up) {
    return v - up * v.Dot(up);
}

Vector3 BeamPoint(const BeamAxes& axes, const Vector3& apex, float h, float v, float dist) {
    return apex + (axes.mAxis + axes.mRight * h + axes.mUp * v).Normalized() * dist;
}

// Верхний край луча, где сила спадает до нуля
float OuterTop(const BeamShape& s, float h) {
    return s.Top(h) + s.mCutoffSoftness;
}

// Сечение луча по краям, где сила спадает до нуля: низ, правый край, верх, левый
void BuildOutline(const BeamShape& s, float (*out)[2]) {
    const float w = s.mOuterWidth;
    const float b = -s.mBottomOuter;
    int32 n       = 0;
    for (int32 i = 0; i < kEdgeSteps; ++i) {
        const float t = static_cast<float>(i) / kEdgeSteps;
        out[n][0]     = -w + 2.0f * w * t;
        out[n++][1]   = b;
    }
    for (int32 i = 0; i < kEdgeSteps; ++i) {
        const float t = static_cast<float>(i) / kEdgeSteps;
        out[n][0]     = w;
        out[n++][1]   = b + (OuterTop(s, w) - b) * t;
    }
    for (int32 i = 0; i < kEdgeSteps; ++i) {
        const float h = w - 2.0f * w * static_cast<float>(i) / kEdgeSteps;
        out[n][0]     = h;
        out[n++][1]   = OuterTop(s, h);
    }
    for (int32 i = 0; i <= kEdgeSteps; ++i) {
        const float t = static_cast<float>(i) / kEdgeSteps;
        out[n][0]     = -w;
        out[n++][1]   = OuterTop(s, -w) + (b - OuterTop(s, -w)) * t;
    }
}

void DrawOutline(const BeamAxes& axes, const Vector3& apex, const float (*outline)[2], float dist, uint32 color) {
    Vector3 previous = BeamPoint(axes, apex, outline[0][0], outline[0][1], dist);
    for (int32 i = 1; i < kOutlineCount; ++i) {
        const Vector3 point = BeamPoint(axes, apex, outline[i][0], outline[i][1], dist);
        DebugDrawLine(previous, point, color);
        previous = point;
    }
}

// Линия среза на расстоянии dist поперёк всей ширины
void DrawCutLine(const BeamAxes& axes, const Vector3& apex, const BeamShape& s, float dist) {
    constexpr int32 kSteps = 2 * kEdgeSteps;
    Vector3 previous       = BeamPoint(axes, apex, -s.mOuterWidth, s.Top(-s.mOuterWidth), dist);
    for (int32 i = 1; i <= kSteps; ++i) {
        const float h       = -s.mOuterWidth + 2.0f * s.mOuterWidth * static_cast<float>(i) / kSteps;
        const Vector3 point = BeamPoint(axes, apex, h, s.Top(h), dist);
        DebugDrawLine(previous, point, kColorCut);
        previous = point;
    }
}

void DrawPoint(const Vector3& point, const Vector3& forward, const Vector3& right, const Vector3& up) {
    DebugDrawLine(point - forward * kPointCross, point + forward * kPointCross, kColorPoint);
    DebugDrawLine(point - right * kPointCross, point + right * kPointCross, kColorPoint);
    DebugDrawLine(point - up * kPointCross, point + up * kPointCross, kColorPoint);
    DebugDrawSphere(point, kPointSphere, kColorPoint);
}

void DrawBeam(const VehicleLight& light, const BeamShape& s, bool ringLabels) {
    const BeamAxes axes = BeamAxes::From(light, s.mTilt);
    const Vector3& apex = light.mPosition;
    const float w       = s.mOuterWidth;
    const float b       = -s.mBottomOuter;
    float outline[kOutlineCount][2];
    BuildOutline(s, outline);
    char text[32];
    DrawPoint(apex, axes.mAxis, axes.mRight, axes.mUp);
    if (s.mStart > 0.0f && s.mStart < s.mRange) {
        DrawOutline(axes, apex, outline, s.mStart, kColorStart);
        if (ringLabels) {
            std::snprintf(text, sizeof(text), "начало %.1f м", s.mStart);
            DebugDrawText(BeamPoint(axes, apex, 0.0f, OuterTop(s, 0.0f), s.mStart), kColorStart, text);
        }
    }
    for (const float dist : kRingDistances) {
        if (dist >= s.mRange) {
            continue;
        }
        DrawOutline(axes, apex, outline, dist, kColorRing);
        if (s.mCutTop) {
            DrawCutLine(axes, apex, s, dist);
        }
        if (ringLabels) {
            std::snprintf(text, sizeof(text), "%.0f м", dist);
            DebugDrawText(BeamPoint(axes, apex, 0.0f, b, dist), kColorRing, text);
        }
    }
    DrawOutline(axes, apex, outline, s.mRange, kColorEdge);
    const float rays[][2] = {{-w, b}, {w, b}, {0.0f, b}, {w, OuterTop(s, w)}, {-w, OuterTop(s, -w)}, {0.0f, OuterTop(s, 0.0f)}};
    for (const auto& ray : rays) {
        DebugDrawLine(apex, BeamPoint(axes, apex, ray[0], ray[1], s.mRange), kColorEdge);
    }
    DebugDrawLine(apex, apex + axes.mAxis * s.mRange, kColorAxis);
    if (!s.mCutTop) {
        return;
    }
    DrawCutLine(axes, apex, s, s.mRange);
    const float cutRays[]   = {-w, -0.5f * w, 0.0f, 0.5f * w, w, s.mRightRaiseWidth};
    const int32 cutRayCount = s.mRightRaise > 0.0f && s.mRightRaiseWidth < w ? 6 : 5;
    for (int32 i = 0; i < cutRayCount; ++i) {
        DebugDrawLine(apex, BeamPoint(axes, apex, cutRays[i], s.Top(cutRays[i]), s.mRange), kColorCut);
    }
}

// Протяжённость пятна выше уровня: ближний и дальний край вперёд от фар и
// ширина на kWidthDistance
struct SpotExtent {
    bool mLit {};
    float mNear {};
    float mFar {};
    float mWidth {};
};

// Ширина ряда выше уровня; values < 0 - пробы нет
float RowWidth(const float* values, float range, float angle, int32 row, float level) {
    const float* const v = values + row * kSpotColumns;
    const float r        = RowDistance(range, row);
    int32 first          = 0;
    while (first < kSpotColumns && !(v[first] >= level)) {
        ++first;
    }
    if (first == kSpotColumns) {
        return 0.0f;
    }
    int32 last = kSpotColumns - 1;
    while (!(v[last] >= level)) {
        --last;
    }
    float left = ColumnAngle(angle, first);
    if (first > 0 && v[first - 1] >= 0.0f) {
        left = ColumnAngle(angle, first - 1) + (left - ColumnAngle(angle, first - 1)) * (level - v[first - 1]) / (v[first] - v[first - 1]);
    }
    float right = ColumnAngle(angle, last);
    if (last + 1 < kSpotColumns && v[last + 1] >= 0.0f) {
        right = right + (ColumnAngle(angle, last + 1) - right) * (v[last] - level) / (v[last] - v[last + 1]);
    }
    return r * (std::sin(right) - std::sin(left));
}

SpotExtent Measure(const float* values, float range, float angle, float level) {
    SpotExtent ext;
    ext.mNear = range;
    for (int32 col = 0; col < kSpotColumns; ++col) {
        const float c = std::cos(ColumnAngle(angle, col));
        int32 row     = 0;
        while (row < kSpotRows && !(values[row * kSpotColumns + col] >= level)) {
            ++row;
        }
        if (row == kSpotRows) {
            continue;
        }
        ext.mLit      = true;
        const float a = values[row * kSpotColumns + col];
        float nearR   = RowDistance(range, row);
        if (row > 0 && values[(row - 1) * kSpotColumns + col] >= 0.0f) {
            const float p = values[(row - 1) * kSpotColumns + col];
            nearR         = RowDistance(range, row - 1) + (nearR - RowDistance(range, row - 1)) * (level - p) / (a - p);
        }
        ext.mNear = std::min(ext.mNear, nearR * c);
        row       = kSpotRows - 1;
        while (!(values[row * kSpotColumns + col] >= level)) {
            --row;
        }
        const float z = values[row * kSpotColumns + col];
        float farR    = RowDistance(range, row);
        if (row + 1 < kSpotRows && values[(row + 1) * kSpotColumns + col] >= 0.0f) {
            const float n = values[(row + 1) * kSpotColumns + col];
            farR          = farR + (RowDistance(range, row + 1) - farR) * (z - level) / (z - n);
        }
        ext.mFar = std::max(ext.mFar, farR * c);
    }
    if (!ext.mLit || range <= kWidthDistance) {
        return ext;
    }
    int32 row = 0;
    while (row + 2 < kSpotRows && RowDistance(range, row + 1) <= kWidthDistance) {
        ++row;
    }
    const float r0 = RowDistance(range, row);
    const float r1 = RowDistance(range, row + 1);
    const float t  = std::clamp((kWidthDistance - r0) / (r1 - r0), 0.0f, 1.0f);
    ext.mWidth     = RowWidth(values, range, angle, row, level) * (1.0f - t) + RowWidth(values, range, angle, row + 1, level) * t;
    return ext;
}

// Контур уровня по клеткам сетки (квадраты с пересечениями рёбер), клетки без
// пробы в каком-либо углу пропускаются
void DrawContour(const float* values, const Vector3* points, float level, uint32 color) {
    // Рёбра клетки: 0 - c0-c1, 1 - c1-c2, 2 - c2-c3, 3 - c3-c0; по биту на угол выше уровня
    static const int8 kSegments[16][4] = {
        {-1, -1, -1, -1},
        {3, 0, -1, -1},
        {0, 1, -1, -1},
        {3, 1, -1, -1},
        {1, 2, -1, -1},
        {3, 0, 1, 2},
        {0, 2, -1, -1},
        {3, 2, -1, -1},
        {2, 3, -1, -1},
        {0, 2, -1, -1},
        {0, 1, 2, 3},
        {1, 2, -1, -1},
        {1, 3, -1, -1},
        {0, 1, -1, -1},
        {0, 3, -1, -1},
        {-1, -1, -1, -1},
    };
    for (int32 row = 0; row + 1 < kSpotRows; ++row) {
        for (int32 col = 0; col + 1 < kSpotColumns; ++col) {
            const int32 corner[4] = {row * kSpotColumns + col, row * kSpotColumns + col + 1, (row + 1) * kSpotColumns + col + 1, (row + 1) * kSpotColumns + col};
            int32 mask            = 0;
            bool valid            = true;
            for (int32 i = 0; i < 4; ++i) {
                valid = valid && values[corner[i]] >= 0.0f;
                mask |= values[corner[i]] >= level ? 1 << i : 0;
            }
            if (!valid) {
                continue;
            }
            const auto edgePoint = [&](int32 edge) {
                const int32 a = corner[edge];
                const int32 b = corner[(edge + 1) & 3];
                const float t = (level - values[a]) / (values[b] - values[a]);
                return points[a] + (points[b] - points[a]) * t;
            };
            const int8* const segments = kSegments[mask];
            for (int32 i = 0; i < 4 && segments[i] >= 0; i += 2) {
                DebugDrawLine(edgePoint(segments[i]), edgePoint(segments[i + 1]), color);
            }
        }
    }
}

int32 AppendExtent(char* out, size_t size, const char* name, const SpotExtent& ext) {
    if (!ext.mLit) {
        return std::snprintf(out, size, "\n%s: нет", name);
    }
    return std::snprintf(out, size, "\n%s: %.0f-%.0f м, ширина на %.0f м %.1f м", name, ext.mNear, ext.mFar, kWidthDistance, ext.mWidth);
}

} // namespace

void HeadlightPreview::Draw(Vehicle* vehicle, uint32 slot, BeamPreviewMode mode, bool spot) {
    if (!vehicle || slot >= kSlotCount) {
        return;
    }
    // Показывается только то, что машина подаёт в кадр
    const Vector3 labelAt = vehicle->GetTask()->mPosMatrixA.pos + gWorldUp * kLabelHeight;
    if (!vehicle->IsInDeferredLightRange()) {
        DebugDrawText(labelAt, kColorLabel, "Огни не подаются в кадр: машина дальше отбора или вертолёт");
        return;
    }
    const bool beamsFed = vehicle->HasDeferredBeams();
    int32 beamMode      = vehicle->mHeadlightMode;
    if (mode == BeamPreviewMode::Low) {
        beamMode = Vehicle::kHeadlightsLow;
    } else if (mode == BeamPreviewMode::High) {
        beamMode = Vehicle::kHeadlightsHigh;
    }
    const HeadlightSettings& setup = gHeadlightSettings;
    const bool high                = beamMode == Vehicle::kHeadlightsHigh;
    const BeamShape shape          = setup.Shape(high);
    VehicleLight lights[Vehicle::kMaxLights];
    VehicleLight beams[Vehicle::kMaxLights];
    int32 beamCount   = 0;
    const int32 count = vehicle->GatherLights(beamsFed ? beamMode : Vehicle::kHeadlightsOff, lights);
    for (int32 i = 0; i < count; ++i) {
        const VehicleLight& light = lights[i];
        if (light.mKind == VehicleLight::Kind::Stop || light.mKind == VehicleLight::Kind::Reverse) {
            const bool stop = light.mKind == VehicleLight::Kind::Stop;
            DrawPoint(light.mPosition, light.mDirection.Normalized(), light.mRight, light.mUp);
            DebugDrawSphere(light.mPosition, stop ? setup.stop.range : setup.reverse.range, stop ? kColorStop : kColorReverse);
        } else if ((light.mKind == VehicleLight::Kind::HighBeam) == high) {
            // Превью показывает луч выбранного режима; ближний под дальним не рисуется
            DrawBeam(light, shape, beamCount == 0);
            beams[beamCount++] = light;
        }
    }
    const char* const modeName = high ? "Дальний свет" : "Ближний свет";
    if (beamCount == 0) {
        const char* text = "Лучей фар нет: фары разбиты или нет в техданных";
        if (!beamsFed) {
            text = "Лучи фар чужих машин не подаются: выключены в настройках эффектов";
        } else if (beamMode == Vehicle::kHeadlightsOff) {
            text = "Фары выключены";
        }
        DebugDrawText(labelAt, kColorLabel, text);
        return;
    }
    if (spot) {
        DrawSpot(vehicle, mGrids[slot], beams, beamCount, shape, modeName);
    } else {
        DebugDrawText(beams[0].mPosition + gWorldUp * kLabelHeight, kColorLabel, modeName);
    }
}

void HeadlightPreview::Probe(Vehicle* vehicle, SpotGrid& grid, const SpotFrame& frame) {
    BlockBase* const block = vehicle->GetTaskBlock();
    if (!block) {
        return;
    }
    BlockContainer* const root = static_cast<BlockContainer*>(block);
    char transition[256]       = {};
    Vector3 from               = vehicle->GetTask()->mPosMatrixA.pos;
    Vector3 to                 = frame.mOrigin + frame.mForward * kRoomProbeAhead + frame.mUp * kRoomProbeHeight;
    BlockContainer* room       = FindRoomForSegment(root, &from, &to, transition);
    if (transition[0] != 0 || !room) {
        room = root;
    }
    const uint32 total  = static_cast<uint32>(grid.mSamples.size());
    const uint32 budget = std::min(static_cast<uint32>(kProbesPerFrame), total);
    for (uint32 i = 0; i < budget; ++i) {
        const uint32 index   = grid.mNextProbe;
        grid.mNextProbe      = (index + 1) % total;
        const int32 row      = static_cast<int32>(index) / kSpotColumns;
        const int32 col      = static_cast<int32>(index) % kSpotColumns;
        const float r        = RowDistance(grid.mRange, row);
        const float a        = ColumnAngle(grid.mAngle, col);
        const Vector3 base   = frame.mOrigin + frame.mForward * (r * std::cos(a)) + frame.mRight * (r * std::sin(a));
        const Vector3 top    = base + frame.mUp * kProbeAbove;
        const Vector3 bottom = base - frame.mUp * kProbeBelow;
        ColPoint hit;
        Sample& sample = grid.mSamples[index];
        sample.mValid  = ProbeSceneSegment(room, &top, &bottom, &hit) != 0;
        if (sample.mValid) {
            const Vector3& n = hit.mHitNormal;
            sample.mHeight   = (hit.mHitPoint - frame.mOrigin).Dot(frame.mUp);
            sample.mNormal   = {n.Dot(frame.mForward), n.Dot(frame.mRight), n.Dot(frame.mUp)};
        }
    }
    grid.mProbed = std::min(grid.mProbed + budget, total);
}

void HeadlightPreview::DrawSpot(Vehicle* vehicle, SpotGrid& grid, const VehicleLight* beams, int32 beamCount, const BeamShape& shape, const char* modeName) {
    SpotFrame frame;
    for (int32 i = 0; i < beamCount; ++i) {
        frame.mOrigin += beams[i].mPosition;
    }
    frame.mOrigin       = frame.mOrigin / static_cast<float>(beamCount);
    frame.mUp           = gWorldUp;
    const Vector3 ahead = Horizontal(vehicle->GetTask()->mPosMatrixA.TransformDir(gWorldFront), frame.mUp);
    if (ahead.LengthSq() < 0.01) {
        return;
    }
    frame.mForward = ahead.Normalized();
    frame.mRight   = frame.mForward.Cross(frame.mUp);

    const float range = std::min(std::ceil(shape.mRange / kSpotRangeStep) * kSpotRangeStep, kSpotMaxRange);
    const float angle = std::min(std::ceil((std::atan(shape.mOuterWidth) * kRadToDeg + kSpotAngleMargin) / kSpotAngleStep) * kSpotAngleStep, kSpotMaxAngle);
    if (grid.mVehicle != vehicle || grid.mRange != range || grid.mAngle != angle) {
        grid.mVehicle = vehicle;
        grid.mRange   = range;
        grid.mAngle   = angle;
        grid.mSamples.assign(kSpotRows * kSpotColumns, Sample {});
        grid.mNextProbe = 0;
        grid.mProbed    = 0;
    }
    Probe(vehicle, grid, frame);

    BeamAxes axes[Vehicle::kMaxLights];
    for (int32 i = 0; i < beamCount; ++i) {
        axes[i] = BeamAxes::From(beams[i], shape.mTilt);
    }
    const size_t total = grid.mSamples.size();
    mLevels.assign(total, -1.0f);
    mPoints.assign(total, Vector3 {});
    float peak = 0.0f;
    for (size_t index = 0; index < total; ++index) {
        const Sample& sample = grid.mSamples[index];
        if (!sample.mValid) {
            continue;
        }
        const float r        = RowDistance(range, static_cast<int32>(index) / kSpotColumns);
        const float a        = ColumnAngle(angle, static_cast<int32>(index) % kSpotColumns);
        const Vector3 ground = frame.mOrigin + frame.mForward * (r * std::cos(a)) + frame.mRight * (r * std::sin(a)) + frame.mUp * sample.mHeight;
        const Vector3 normal = frame.mForward * sample.mNormal.x + frame.mRight * sample.mNormal.y + frame.mUp * sample.mNormal.z;
        float sum            = 0.0f;
        for (int32 i = 0; i < beamCount; ++i) {
            const Vector3 delta = ground - beams[i].mPosition;
            const float dist    = static_cast<float>(delta.Length());
            const float along   = delta.Dot(axes[i].mAxis);
            if (dist >= shape.mRange || along <= shape.mStart) {
                continue;
            }
            const float h       = delta.Dot(axes[i].mRight) / along;
            const float v       = delta.Dot(axes[i].mUp) / along;
            const float lambert = (-normal.Dot(delta) / dist + shape.mWrap) / (1.0f + shape.mWrap);
            if (lambert <= 0.0f) {
                continue;
            }
            sum += shape.Falloff(dist) * shape.Profile(h, v) * shape.Onset(along) * lambert;
        }
        mLevels[index] = sum;
        mPoints[index] = ground + frame.mUp * kContourLift;
        peak           = std::max(peak, sum);
    }

    char label[384];
    int32 length      = std::snprintf(label, sizeof(label), "%s", modeName);
    const auto append = [&](int32 written) {
        if (written > 0) {
            length = std::min(length + written, static_cast<int32>(sizeof(label)) - 1);
        }
    };
    const float luminance = 0.2126f * shape.mColor[0] + 0.7152f * shape.mColor[1] + 0.0722f * shape.mColor[2];
    const float scale     = shape.mIntensity * luminance * gHeadlightSettings.gain;
    float labelDistance   = shape.mAim;
    if (peak > 0.0f) {
        DrawContour(mLevels.data(), mPoints.data(), peak * kLevelTenth, kColorTenth);
        DrawContour(mLevels.data(), mPoints.data(), peak * kLevelHalf, kColorHalf);
        const SpotExtent tenth = Measure(mLevels.data(), range, angle, peak * kLevelTenth);
        const SpotExtent half  = Measure(mLevels.data(), range, angle, peak * kLevelHalf);
        append(std::snprintf(label + length, sizeof(label) - length, "\nосвещённость земли до %.2f (1 - полная)", peak * scale));
        append(AppendExtent(label + length, sizeof(label) - length, "пятно 50%", half));
        append(AppendExtent(label + length, sizeof(label) - length, "пятно 10%", tenth));
        if (tenth.mLit) {
            labelDistance = tenth.mFar;
        }
    } else {
        append(std::snprintf(label + length, sizeof(label) - length, "\nпятна на земле нет"));
    }
    if (grid.mProbed < total) {
        append(std::snprintf(label + length, sizeof(label) - length, "\nпробы земли %u из %u", grid.mProbed, static_cast<uint32>(total)));
    }
    DebugDrawText(frame.mOrigin + frame.mForward * labelDistance + frame.mUp * kLabelHeight, kColorLabel, label);
}
