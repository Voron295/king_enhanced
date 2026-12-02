#include "game/world/PaintedLamps.h"

#include "core/UserSettings.h"
#include "game/blocks/model/FaceWalk.h"
#include "game/blocks/model/ModelElement.h"
#include "game/tasks/viewer/Viewer.h"
#include "graphics/LightManager.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/TunnelLampSettings.h"
#include "graphics/frame/TunnelLampTextures.h"
#include "graphics/rhi/FrameCounters.h"

#include <algorithm>
#include <cmath>

PaintedLamps gPaintedLamps;

namespace {

// Лампы ближе этого сливаются в одну, м
constexpr float kMergeDistance = 7.0f;
// Точки ламп одного элемента ближе этого - одна лампа (общее ребро граней), м
constexpr float kElementMergeDistance = 0.5f;
// Развёртка грани шире этого числа повторов текстуры не проверяется
constexpr float kMaxUvSpan = 64.0f;
// Предел списка: отбор перебирает все лампы каждый кадр; лишние лампы не запоминаются
constexpr size_t kMaxLamps = 50000;
// Треугольник с площадью развёртки меньше этого (вырожденный) не проверяется
constexpr float kMinUvArea = 1e-9f;
// Треугольник с квадратом удвоенной площади меньше этого (вырожденный) не проверяется, м^4
constexpr float kMinNormalLengthSq = 1e-12f;
// Допуск барицентрических координат: центр лампы на ребре достаётся обоим треугольникам
constexpr float kEdgeSlack = 1e-4f;
// Номер ячейки сетки ламп по оси - 21 бит, три оси в одном ключе
constexpr int32 kCellBits = 21;
constexpr int64 kCellMask = (int64 {1} << kCellBits) - 1;
// Самая короткая доля дальности отбора, на которой лампы разгораются, м
constexpr float kMinFadeLength = 1.0f;
// Хеш FNV-1a экземпляра элемента
constexpr uint64 kFnvOffset = 1469598103934665603ull;
constexpr uint64 kFnvPrime  = 1099511628211ull;

// Текстура материала с нарисованными лампами; nullptr - у материала их нет
const TunnelLampTexture* FindMaterialLamps(const Material& material) {
    if (!(material.mFlags & MATERIAL_HAS_TEXTURE)) {
        return nullptr;
    }
    const TunnelLampTexture* lamps = FindTunnelLampTexture(material.mTexture);
    return lamps && !lamps->mLamps.empty() ? lamps : nullptr;
}

// Треугольник грани: где его развёртка покрывает центр лампы (или его повтор),
// там точка лампы в осях модели
void ScanTriangle(const Vector3* p, const TunnelLampUv* t, const TunnelLampTexture& lamps, std::vector<PaintedLampPoint>& out) {
    const float det = (t[1].v - t[2].v) * (t[0].u - t[2].u) + (t[2].u - t[1].u) * (t[0].v - t[2].v);
    if (std::fabs(det) < kMinUvArea) {
        return;
    }
    Vector3 normal = (p[1] - p[0]).Cross(p[2] - p[0]);
    if (normal.LengthSq() < kMinNormalLengthSq) {
        return;
    }
    normal         = normal.Normalized();
    const float u0 = std::min({t[0].u, t[1].u, t[2].u});
    const float u1 = std::max({t[0].u, t[1].u, t[2].u});
    const float v0 = std::min({t[0].v, t[1].v, t[2].v});
    const float v1 = std::max({t[0].v, t[1].v, t[2].v});
    if (u1 - u0 > kMaxUvSpan || v1 - v0 > kMaxUvSpan) {
        return;
    }
    for (const TunnelLampUv& lamp : lamps.mLamps) {
        for (float iu = std::floor(u0 - lamp.u); iu <= std::ceil(u1 - lamp.u); iu += 1.0f) {
            for (float iv = std::floor(v0 - lamp.v); iv <= std::ceil(v1 - lamp.v); iv += 1.0f) {
                const float u  = lamp.u + iu;
                const float v  = lamp.v + iv;
                const float l0 = ((t[1].v - t[2].v) * (u - t[2].u) + (t[2].u - t[1].u) * (v - t[2].v)) / det;
                const float l1 = ((t[2].v - t[0].v) * (u - t[2].u) + (t[0].u - t[2].u) * (v - t[2].v)) / det;
                const float l2 = 1.0f - l0 - l1;
                if (l0 < -kEdgeSlack || l1 < -kEdgeSlack || l2 < -kEdgeSlack) {
                    continue;
                }
                const Vector3 point = p[0] * l0 + p[1] * l1 + p[2] * l2;
                const bool known    = std::any_of(out.begin(), out.end(), [&](const PaintedLampPoint& q) {
                    return (q.mPos - point).LengthSq() < kElementMergeDistance * kElementMergeDistance;
                });
                if (!known) {
                    out.push_back({point, normal});
                }
            }
        }
    }
}

// Экземпляр элемента: сам элемент и мировая матрица его рисунка
uint64 InstanceKey(const ModelElement& element, const Matrix& world) {
    uint64 hash    = kFnvOffset;
    const auto mix = [&](const void* data, size_t size) {
        const uint8* bytes = static_cast<const uint8*>(data);
        for (size_t i = 0; i < size; ++i) {
            hash = (hash ^ bytes[i]) * kFnvPrime;
        }
    };
    const ModelElement* self = &element;
    mix(&self, sizeof(self));
    mix(&world, sizeof(world));
    return hash;
}

} // namespace

void PaintedLamps::Scan(ModelElement& element, const Material* materials) {
    element.mPaintedLamps.clear();
    facewalk::ForEachTriangle(
        element, materials, [](const Material& material) { return FindMaterialLamps(material) != nullptr; }, [&](const Material& material, const facewalk::Corner(&corner)[3]) {
            const Vector3 p[3]       = {corner[0].pos, corner[1].pos, corner[2].pos};
            const TunnelLampUv t[3]  = {{corner[0].u, corner[0].v}, {corner[1].u, corner[1].v}, {corner[2].u, corner[2].v}};
            ScanTriangle(p, t, *FindMaterialLamps(material), element.mPaintedLamps); });
}

int64 PaintedLamps::CellKey(const Vector3& pos) {
    const int64 x = static_cast<int64>(std::floor(pos.x / kMergeDistance)) & kCellMask;
    const int64 y = static_cast<int64>(std::floor(pos.y / kMergeDistance)) & kCellMask;
    const int64 z = static_cast<int64>(std::floor(pos.z / kMergeDistance)) & kCellMask;
    return (x << (2 * kCellBits)) | (y << kCellBits) | z;
}

bool PaintedLamps::IsNearKnown(const Vector3& pos) const {
    for (int32 dx = -1; dx <= 1; ++dx) {
        for (int32 dy = -1; dy <= 1; ++dy) {
            for (int32 dz = -1; dz <= 1; ++dz) {
                const Vector3 probe {pos.x + dx * kMergeDistance, pos.y + dy * kMergeDistance, pos.z + dz * kMergeDistance};
                const auto it = mGrid.find(CellKey(probe));
                if (it == mGrid.end()) {
                    continue;
                }
                for (uint32 index : it->second) {
                    if ((mLamps[index].mPos - pos).LengthSq() < kMergeDistance * kMergeDistance) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void PaintedLamps::AddLamp(const Vector3& pos, const GameModule* module) {
    if (mLamps.size() >= kMaxLamps || IsNearKnown(pos)) {
        return;
    }
    mGrid[CellKey(pos)].push_back(static_cast<uint32>(mLamps.size()));
    mLamps.push_back({pos, module});
}

void PaintedLamps::NoteDrawn(const ModelElement& element, const Renderer& renderer) {
    // Лампа запоминается, когда её элемент впервые рисуется в главном виде: за поворотом свет появляется вместе с секцией
    if (!gGraphicsQuality.tunnelLamps || renderer.GetPassKind() != Renderer::PassKind::Main || gFrameRenderer.GetView() != FrameView::Main || gFrameRenderer.GetPhase() != FramePhase::Scene ||
        gFrameRenderer.InOffscreenView()) {
        return;
    }
    const Matrix& world = renderer.mWorldMatrixStack[renderer.mWorldMatrixTop];
    if (!mSeen.insert(InstanceKey(element, world)).second) {
        return;
    }
    for (const PaintedLampPoint& lamp : element.mPaintedLamps) {
        const Vector3 pos  = world.TransformPoint(lamp.mPos);
        const Vector3 face = world.TransformDir(lamp.mNormal).Normalized();
        // Лампа светит в сторону лицевой стороны грани: стены и потолок тоннеля обращены лицом внутрь, а не в сторону
        // камеры, которая увидела секцию первой (снаружи, сверху)
        AddLamp(pos + face * gTunnelLampSettings.lampOffset, element.mModule);
    }
}

void PaintedLamps::ForgetModule(const GameModule* module) {
    const size_t count = mLamps.size();
    std::erase_if(mLamps, [module](const Lamp& lamp) { return lamp.mModule == module; });
    // Адрес выгруженного элемента может достаться новому: экземпляры находятся заново
    mSeen.clear();
    if (mLamps.size() == count) {
        return;
    }
    mGrid.clear();
    for (uint32 i = 0; i < mLamps.size(); ++i) {
        mGrid[CellKey(mLamps[i].mPos)].push_back(i);
    }
}

void PaintedLamps::Reset() {
    mLamps.clear();
    mGrid.clear();
    mSeen.clear();
    mCandidates.clear();
    mLitCount = 0;
}

void PaintedLamps::Submit() {
    mLitCount = 0;
    if (!gGraphicsQuality.tunnelLamps || mLamps.empty() || !gFrameRenderer.IsDeferredLighting() || !gFrameRenderer.InGBufferPhase() ||
        gFrameRenderer.GetView() != FrameView::Main || gFrameRenderer.InOffscreenView()) {
        return;
    }
    const TunnelLampSettings& settings = gTunnelLampSettings;
    const Vector3 eye                  = gCameraPos;
    const Vector3 front                = gCameraMatrix.front;
    const float radius2                = settings.radius * settings.radius;
    // Лампа, вся сфера света которой позади камеры, в кадр не светит
    const float behind = -settings.range * static_cast<float>(std::sqrt(front.DotD(front)));

    std::vector<Candidate>& candidates = mCandidates;
    candidates.clear();
    for (uint32 i = 0; i < mLamps.size(); ++i) {
        const Vector3 d   = mLamps[i].mPos - eye;
        const float dist2 = static_cast<float>(d.DotD(d));
        if (dist2 >= radius2 || d.DotD(front) < behind) {
            continue;
        }
        candidates.push_back({dist2, i});
    }
    // Лампы разгораются к краю отбора: дальность отбора или расстояние первой
    // лампы сверх предела; этот край движется с камерой без скачка
    float reach           = settings.radius;
    const size_t maxLamps = static_cast<size_t>(std::max(settings.maxLamps, 0));
    if (candidates.size() > maxLamps) {
        std::nth_element(candidates.begin(), candidates.begin() + maxLamps, candidates.end(), [](const Candidate& a, const Candidate& b) { return a.mDistance2 < b.mDistance2; });
        reach = std::sqrt(candidates[maxLamps].mDistance2);
        candidates.resize(maxLamps);
    }
    const float fadeLength   = std::max(settings.fade * reach, kMinFadeLength);
    const float attenuation2 = 1.0f / (settings.falloff * settings.falloff);
    for (const Candidate& candidate : candidates) {
        float fade = std::min((reach - std::sqrt(candidate.mDistance2)) / fadeLength, 1.0f);
        if (fade <= 0.0f) {
            continue;
        }
        fade               = fade * fade * (3.0f - 2.0f * fade);
        const float k      = settings.brightness * fade;
        const Vector3& pos = mLamps[candidate.mIndex].mPos;
        RenderLight light {};
        light.mType         = rhi::kDeferredLightPoint;
        light.mDiffuse      = {settings.color[0] * k, settings.color[1] * k, settings.color[2] * k, 1.0f};
        light.mSpecular     = light.mDiffuse;
        light.mPosition     = {pos.x, pos.y, pos.z};
        light.mRange        = settings.range;
        light.mAttenuation0 = 1.0f;
        light.mAttenuation2 = attenuation2;
        gDeferredRenderer.AddLight(light, settings.range, false, false, false);
        ++mLitCount;
    }
    rhi::gFrameCounters.mDeferred.mPaintedLamps += mLitCount;
}
