#include "graphics/frame/DeferredRenderer.h"

#include "core/Log.h"
#include "graphics/LightManager.h"
#include "graphics/frame/BeamAxes.h"
#include "graphics/frame/EnvProbe.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/Puddles.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/ShadowMaps.h"
#include "graphics/frame/VehicleLight.h"
#include "graphics/rhi/ColorSpace.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Angles.h"
#include "math/SmoothStep.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>

DeferredRenderer gDeferredRenderer;

namespace {

// Дальность источника без конечной дальности (затухание без квадратичного члена)
constexpr float kMaxLightRange = 10000.0f;
// Наименьшая доля веса луча фары при отборе ламп прозрачного: профиль берётся по
// центру объекта, край сферы в луче не должен терять источник
constexpr float kBeamWeightFloor = 0.05f;
// Стоп-сигналы и задний ход: сила падает вдвое на этой доле дальности, конус с
// полной силой и его край (половины углов, градусы)
constexpr float kTailLightHalfShare  = 0.25f;
constexpr float kTailLightInnerAngle = 50.0f;
constexpr float kTailLightOuterAngle = 85.0f;
// Вес слоя отражения мокрой дороги при полном дожде, который задаёт погода: вес
// отражения куба - доля этого веса
constexpr float kFullWetLayer = 0.2f;
// Середина лужи: шероховатость GGX (почти зеркало), вес отражения (больше, чем у
// асфальта при полном дожде) и доля силы блика ламп асфальта под водой
constexpr float kPuddleRoughness  = 0.02f;
constexpr float kPuddleReflection = 1.25f;
constexpr float kPuddleSpecular   = 0.3f;
// Маска луж: шум 0..1 со средним kPuddleNoiseMean; доля площади a даёт порог
// mean + (0.5 - a) x spread (приближение распределения шума), край лужи - на
// столько долей шума
constexpr float kPuddleNoiseMean   = 0.5f;
constexpr float kPuddleNoiseSpread = 0.6f;
constexpr float kPuddleEdge        = 0.1f;
// Порог выше любого шума: луж нет
constexpr float kPuddleNone = 2.0f;
// Рябь от капель: ячейка с одной каплей, м; капель в секунду на ячейку; наклон
// кольца при puddleRipple = 1 и полном дожде
constexpr float kRippleCell  = 0.4f;
constexpr float kRippleRate  = 1.3f;
constexpr float kRippleSlope = 0.25f;
// Метка "куба нет" в SceneWaterConstants::probe[3]
constexpr float kWaterNoCube = -1.0f;
// Шероховатость лака, с которой шейдер размывает SSR краски сбором (kSsrSharpStart):
// ниже краску резкий проход SSR не прослеживает
constexpr float kSsrBlurRoughness = 0.06f;
// Шаг резкого прохода SSR в половинном разрешении: пикселей сцены на тексель
constexpr uint32 kSsrHalfStep = 2;

// Сфера кабины вокруг глаза, м: источник мира светит в кабину, если задевает её
constexpr float kCabReach = 3.0f;

// Профиль луча фары (BeamProfile шейдера) по смещению точки от вершины луча
float BeamProfileAt(const rhi::DeferredLightConstants& light, const float* offset) {
    const float* const dir = light.direction;
    const float* const up  = light.up;
    const float along      = offset[0] * dir[0] + offset[1] * dir[1] + offset[2] * dir[2];
    if (along <= light.attenuation[3]) {
        return 0.0f;
    }
    const float right[3] = {(dir[1] * up[2] - dir[2] * up[1]) * up[3], (dir[2] * up[0] - dir[0] * up[2]) * up[3], (dir[0] * up[1] - dir[1] * up[0]) * up[3]};
    const float h        = (offset[0] * right[0] + offset[1] * right[1] + offset[2] * right[2]) / along;
    const float v        = (offset[0] * up[0] + offset[1] * up[1] + offset[2] * up[2]) / along;
    const float side     = 1.0f - SmoothStep(light.shape[0], light.beam[0], std::fabs(h));
    const float cutoff   = light.beam[1] + light.beam[3] * std::clamp(h / light.shape[2], 0.0f, 1.0f);
    const float top      = 1.0f - SmoothStep(cutoff - light.spot[3], cutoff + light.spot[3], v);
    const float bottom   = 1.0f - SmoothStep(light.shape[1], light.beam[2], -v);
    const float hot      = light.spot[1] / std::max(std::fabs(v - light.spot[0]), light.spot[1]);
    return side * top * bottom * (light.shape[3] + (1.0f - light.shape[3]) * hot * hot);
}

// Строки матрицы вида: точка умножается слева
void TransformPoint(const RenderMatrix& m, const float* in, float* out) {
    out[0] = in[0] * m._11 + in[1] * m._21 + in[2] * m._31 + m._41;
    out[1] = in[0] * m._12 + in[1] * m._22 + in[2] * m._32 + m._42;
    out[2] = in[0] * m._13 + in[1] * m._23 + in[2] * m._33 + m._43;
}

// Вклад источника в точке на расстоянии dist: яркость цвета, затухание и окно спада
float LightWeight(const rhi::DeferredLightConstants& light, float dist) {
    const float luminance = 0.2126f * light.color[0] + 0.7152f * light.color[1] + 0.0722f * light.color[2];
    const float ratio     = dist / light.position[3];
    const float window    = std::clamp(1.0f - ratio * ratio * ratio * ratio, 0.0f, 1.0f);
    const float falloff   = light.attenuation[0] + light.attenuation[1] * dist + light.attenuation[2] * dist * dist;
    return luminance * window * window / std::max(falloff, 0.000001f);
}

void TransformDirection(const RenderMatrix& m, const float* in, float* out) {
    out[0]           = in[0] * m._11 + in[1] * m._21 + in[2] * m._31;
    out[1]           = in[0] * m._12 + in[1] * m._22 + in[2] * m._32;
    out[2]           = in[0] * m._13 + in[1] * m._23 + in[2] * m._33;
    const float size = sqrtf(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (size > 0.000001f) {
        out[0] /= size;
        out[1] /= size;
        out[2] /= size;
    }
}

// Знак определителя поворота вида: с ним правая сторона луча фары, заданная
// через векторное произведение, переходит в вид с тем же смыслом
float Handedness(const RenderMatrix& m) {
    const float det = m._11 * (m._22 * m._33 - m._23 * m._32) - m._12 * (m._21 * m._33 - m._23 * m._31) + m._13 * (m._21 * m._32 - m._22 * m._31);
    return det < 0.0f ? -1.0f : 1.0f;
}

void ToView(const RenderMatrix& view, float handedness, const rhi::DeferredLightConstants& world, rhi::DeferredLightConstants& out) {
    out = world;
    TransformPoint(view, world.position, out.position);
    TransformDirection(view, world.direction, out.direction);
    if (static_cast<uint32>(world.color[3]) == rhi::kDeferredLightBeam) {
        TransformDirection(view, world.up, out.up);
        out.up[3] = world.up[3] * handedness;
    }
}

// Вид записи отложенного прозрачного - вид главной камеры, для которого собраны
// матрицы теней (rhi::ShadowConstants)
bool SameView(const RenderMatrix& a, const RenderMatrix& b) {
    constexpr float kViewEpsilon = 0.0001f;
    const float* const pa        = &a._11;
    const float* const pb        = &b._11;
    for (uint32 i = 0; i < 16; ++i) {
        if (std::fabs(pa[i] - pb[i]) > kViewEpsilon * std::max(1.0f, std::fabs(pb[i]))) {
            return false;
        }
    }
    return true;
}

void SetVector(float* out, const Vector3& v) {
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

// Обратная к виду (точка умножается слева): строки 0..2 переводят направление вида в
// мир, строка 3 - камера в мире
void ViewToWorldRows(const RenderMatrix& m, float out[4][4]) {
    const float a[3][3] = {{m._11, m._12, m._13}, {m._21, m._22, m._23}, {m._31, m._32, m._33}};
    const float det     = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    memset(out, 0, sizeof(float) * 16);
    if (fabsf(det) < 0.000001f) {
        out[0][0] = 1.0f;
        out[1][1] = 1.0f;
        out[2][2] = 1.0f;
        return;
    }
    const float inv  = 1.0f / det;
    out[0][0]        = (a[1][1] * a[2][2] - a[1][2] * a[2][1]) * inv;
    out[0][1]        = (a[0][2] * a[2][1] - a[0][1] * a[2][2]) * inv;
    out[0][2]        = (a[0][1] * a[1][2] - a[0][2] * a[1][1]) * inv;
    out[1][0]        = (a[1][2] * a[2][0] - a[1][0] * a[2][2]) * inv;
    out[1][1]        = (a[0][0] * a[2][2] - a[0][2] * a[2][0]) * inv;
    out[1][2]        = (a[0][2] * a[1][0] - a[0][0] * a[1][2]) * inv;
    out[2][0]        = (a[1][0] * a[2][1] - a[1][1] * a[2][0]) * inv;
    out[2][1]        = (a[0][1] * a[2][0] - a[0][0] * a[2][1]) * inv;
    out[2][2]        = (a[0][0] * a[1][1] - a[0][1] * a[1][0]) * inv;
    const float t[3] = {m._41, m._42, m._43};
    for (uint32 j = 0; j < 3; ++j) {
        out[3][j] = -(t[0] * out[0][j] + t[1] * out[1][j] + t[2] * out[2][j]);
    }
}

// Дальний куб для промахов отражения: точка его съёмки и радиус сферы-посредника
// (0 - дальнего куба нет). Ошибка параллакса сферы радиуса 2D для дали от D до
// бесконечности - не больше h / D (h - высота точки над отражающей поверхностью)
void SetFarProbe(float* out) {
    constexpr float kFarSphereScale = 2.0f;
    const EnvProbeCapture& capture  = gEnvProbe.GetFarCapture();
    SetVector(out, capture.mPosition);
    out[3] = gEnvProbe.IsFarReadable() ? capture.mFarStart * kFarSphereScale : 0.0f;
}

// Отражающие поверхности прохода отражений и просмотра G-буфера: краска, мокрое, лужи
void SetReflectionParams(float* paint, float* wet, float* puddle, float* stretch) {
    const ReflectionSettings& s = gReflectionSettings;
    const bool puddles          = s.PuddlesActive();
    paint[0]                    = gReflectionUserSettings.paint ? s.paintF0 : 0.0f;
    paint[1]                    = s.ssrPaint ? 1.0f : 0.0f;
    paint[2]                    = s.paintRoughness;
    wet[0]                      = 1.0f / kFullWetLayer;
    wet[1]                      = s.wetF0;
    wet[2]                      = s.wet ? s.wetPower : 0.0f;
    wet[3]                      = s.wetGain;
    puddle[0]                   = puddles ? 1.0f : 0.0f;
    puddle[1]                   = s.wetRoughness;
    puddle[2]                   = kPuddleRoughness;
    puddle[3]                   = kPuddleReflection;
    stretch[0]                  = puddles ? s.wetStretch : 1.0f;
}

// Фара в осях вида внутри сферы кабины у глаза - своя
bool IsOwnBeam(const rhi::DeferredLightConstants& view) {
    const uint32 type = static_cast<uint32>(view.color[3]);
    const float dist  = sqrtf(view.position[0] * view.position[0] + view.position[1] * view.position[1] + view.position[2] * view.position[2]);
    return type == rhi::kDeferredLightBeam && dist < kCabReach;
}

// То, что отложенное освещение даёт источнику в глазу сверх затухания D3D7: окно спада у
// дальности, профиль и набор силы луча. Вершинный свет кабины их не знает:
// без этого встречная фара ниже отсечки светила бы капот и панель так, будто глаз в её ядре
float EyeFactor(const rhi::DeferredLightConstants& view) {
    const uint32 type = static_cast<uint32>(view.color[3]);
    if (type == rhi::kDeferredLightDirectional) {
        return 1.0f;
    }
    const float dist   = sqrtf(view.position[0] * view.position[0] + view.position[1] * view.position[1] + view.position[2] * view.position[2]);
    const float ratio  = dist / view.position[3];
    const float window = std::clamp(1.0f - ratio * ratio * ratio * ratio, 0.0f, 1.0f);
    float factor       = window * window;
    if (type != rhi::kDeferredLightBeam) {
        return factor;
    }
    const float offset[3] = {-view.position[0], -view.position[1], -view.position[2]};
    const float start     = view.attenuation[3];
    const float along     = offset[0] * view.direction[0] + offset[1] * view.direction[1] + offset[2] * view.direction[2];
    if (along <= start) {
        return 0.0f;
    }
    const float fade = sqrtf(start * kBeamStartFadeScale);
    factor *= fade > 0.0f ? SmoothStep(start, start + fade, along) : 1.0f;
    return factor * BeamProfileAt(view, offset);
}

// Источник списка вида в осях вида - источник D3D7 вершинного света: цвет в гамме, блик
// равен цвету, как у ламп оригинала; у луча - конус D3D7 по его краю
void ToForwardLight(const rhi::DeferredLightConstants& view, float share, rhi::LightConstants& out) {
    out = {};
    for (uint32 i = 0; i < 3; ++i) {
        out.diffuse[i]  = rhi::LinearToSrgb(view.color[i] * share);
        out.specular[i] = out.diffuse[i];
    }
    memcpy(out.position, view.position, sizeof(out.position));
    memcpy(out.direction, view.direction, sizeof(out.direction));
    out.attenuation[0] = view.attenuation[0];
    out.attenuation[1] = view.attenuation[1];
    out.attenuation[2] = view.attenuation[2];
    out.spot[0]        = view.spot[0];
    out.spot[1]        = view.spot[1];
    out.spot[2]        = 1.0f;
    uint32 type        = static_cast<uint32>(view.color[3]);
    if (type == rhi::kDeferredLightBeam) {
        // Тангенсы полуширины луча - косинусы конуса
        out.spot[0]      = 1.0f / sqrtf(1.0f + view.shape[0] * view.shape[0]);
        out.spot[1]      = 1.0f / sqrtf(1.0f + view.beam[0] * view.beam[0]);
        out.direction[3] = 1.0f;
        type             = rhi::kDeferredLightSpot;
    }
    out.attenuation[3] = static_cast<float>(type);
}

} // namespace

bool DeferredRenderer::Init(rhi::Device* device) {
    mDevice          = device;
    mImportPipeline  = CreatePipeline(rhi::ProgramId::DeferredImport, false);
    mLightPipeline   = CreatePipeline(rhi::ProgramId::DeferredLight, true);
    mResolvePipeline = CreatePipeline(rhi::ProgramId::DeferredResolve, false);
    rhi::SamplerDesc sampler;
    sampler.mMin     = rhi::Filter::Point;
    sampler.mMag     = rhi::Filter::Point;
    sampler.mMip     = rhi::Filter::Point;
    sampler.mMipmaps = false;
    mSampler         = device->CreateSampler(sampler);
    rhi::BufferDesc buffer;
    buffer.mSize    = sizeof(rhi::DeferredConstants);
    buffer.mBind    = rhi::BufferBind::Constant;
    buffer.mUsage   = rhi::BufferUsage::Dynamic;
    mConstants      = device->CreateBuffer(buffer, nullptr);
    mDebugPipeline  = CreatePipeline(rhi::ProgramId::DeferredDebug, false);
    buffer.mSize    = sizeof(rhi::DeferredDebugConstants);
    mDebugConstants = device->CreateBuffer(buffer, nullptr);
    if (gEnvProbe.Init(device)) {
        mReflectPipeline  = CreateReflectPipeline(rhi::ProgramId::DeferredReflect);
        buffer.mSize      = sizeof(rhi::DeferredReflectConstants);
        mReflectConstants = device->CreateBuffer(buffer, nullptr);
        buffer.mSize      = sizeof(rhi::SceneWaterConstants);
        mWaterConstants   = device->CreateBuffer(buffer, nullptr);
        buffer.mSize      = sizeof(rhi::ScenePuddleConstants);
        mPuddleConstants  = device->CreateBuffer(buffer, nullptr);
        if (!mReflectPipeline.IsValid() || !mReflectConstants.IsValid() || !mWaterConstants.IsValid() || !mPuddleConstants.IsValid()) {
            DebugLog("Reflections: reflection pass program is unavailable, reflections are off");
            for (rhi::Buffer* constants : {&mReflectConstants, &mWaterConstants, &mPuddleConstants}) {
                if (constants->IsValid()) {
                    device->DestroyBuffer(*constants);
                }
                *constants = {};
            }
            mReflectPipeline = {};
            // Без прохода куб не нужен, а мокрая дорога должна сохранить свой слой окружения
            gEnvProbe.Shutdown();
        } else {
            mSsrPipeline = CreatePipeline(rhi::ProgramId::DeferredSsrSource, false);
            if (!mSsrPipeline.IsValid()) {
                DebugLog("Reflections: screen-space reflection program is unavailable, ssr is off");
            }
            mSsrTracePipeline = CreatePipeline(rhi::ProgramId::DeferredSsrTrace, false);
            if (mSsrPipeline.IsValid() && !mSsrTracePipeline.IsValid()) {
                DebugLog("Reflections: screen-space reflection trace program is unavailable, rough reflections are not blurred");
            }
        }
    }
    rhi::TextureDesc data;
    data.mFlags         = rhi::kTextureSampled;
    data.mWidth         = rhi::kDeferredLightTexels;
    data.mHeight        = rhi::kDeferredMaxLights;
    data.mFormat        = rhi::Format::RGBA32F;
    mLightTexture       = device->CreateTexture(data);
    data.mWidth         = rhi::kDeferredLightWords;
    data.mHeight        = rhi::kDeferredMaxLightSets;
    data.mFormat        = rhi::Format::R32UI;
    mLightSetTexture    = device->CreateTexture(data);
    const bool clusters = mClusters.Init(device);
    if (!gShadowMaps.Init(device)) {
        DebugLog("Shadows: compare sampler or constants were not created, shadows are off");
    }
    if (!mImportPipeline.IsValid() || !mLightPipeline.IsValid() || !mResolvePipeline.IsValid() || !mSampler.IsValid() || !mConstants.IsValid() || !mLightTexture.IsValid() || !mLightSetTexture.IsValid() || !clusters) {
        Shutdown();
        DebugLog("Lighting: deferred programs are unavailable, the frame is drawn by the forward path");
        return false;
    }
    return true;
}

void DeferredRenderer::Shutdown() {
    ReleaseTargets();
    if (mDevice && mConstants.IsValid()) {
        mDevice->DestroyBuffer(mConstants);
    }
    if (mDevice && mDebugConstants.IsValid()) {
        mDevice->DestroyBuffer(mDebugConstants);
    }
    if (mDevice && mReflectConstants.IsValid()) {
        mDevice->DestroyBuffer(mReflectConstants);
    }
    if (mDevice && mWaterConstants.IsValid()) {
        mDevice->DestroyBuffer(mWaterConstants);
    }
    if (mDevice && mPuddleConstants.IsValid()) {
        mDevice->DestroyBuffer(mPuddleConstants);
    }
    gEnvProbe.Shutdown();
    if (mDevice) {
        for (rhi::Texture* texture : {&mLightTexture, &mLightSetTexture}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
            *texture = {};
        }
    }
    mClusters.Shutdown();
    gShadowMaps.Shutdown();
    mDevice           = nullptr;
    mImportPipeline   = {};
    mLightPipeline    = {};
    mResolvePipeline  = {};
    mDebugPipeline    = {};
    mReflectPipeline  = {};
    mSsrPipeline      = {};
    mSsrTracePipeline = {};
    mSampler          = {};
    mConstants        = {};
    mDebugConstants   = {};
    mReflectConstants = {};
    mWaterConstants   = {};
    mPuddleConstants  = {};
    mWaterUploaded    = false;
    mPuddlesUploaded  = false;
    mSsrFailed        = false;
    mSsrTraceFailed   = false;
    mLights.clear();
    mViewLights.clear();
}

rhi::Pipeline DeferredRenderer::CreatePipeline(rhi::ProgramId id, bool additive) {
    const rhi::Program program = mDevice->CreateProgram(id);
    if (!program.IsValid()) {
        return {};
    }
    rhi::PipelineDesc desc;
    desc.mProgram = program;
    if (additive) {
        // Свет прибавляется, туман смешивается: dst * доля без тумана + свет
        desc.mBlend.mEnable    = true;
        desc.mBlend.mSrcColor  = rhi::BlendFactor::One;
        desc.mBlend.mDstColor  = rhi::BlendFactor::SrcAlpha;
        desc.mBlend.mSrcAlpha  = rhi::BlendFactor::Zero;
        desc.mBlend.mDstAlpha  = rhi::BlendFactor::One;
        desc.mBlend.mWriteMask = rhi::kWriteRgb;
    }
    return mDevice->CreatePipeline(desc);
}

// Отражение прибавляется к цели света, а свет под ним ослабляется на альфу программы
rhi::Pipeline DeferredRenderer::CreateReflectPipeline(rhi::ProgramId id) {
    const rhi::Program program = mDevice->CreateProgram(id);
    if (!program.IsValid()) {
        return {};
    }
    rhi::PipelineDesc desc;
    desc.mProgram          = program;
    desc.mBlend.mEnable    = true;
    desc.mBlend.mSrcColor  = rhi::BlendFactor::One;
    desc.mBlend.mDstColor  = rhi::BlendFactor::InvSrcAlpha;
    desc.mBlend.mSrcAlpha  = rhi::BlendFactor::Zero;
    desc.mBlend.mDstAlpha  = rhi::BlendFactor::One;
    desc.mBlend.mWriteMask = rhi::kWriteRgb;
    return mDevice->CreatePipeline(desc);
}

bool DeferredRenderer::PrepareTargets(uint32 width, uint32 height) {
    if (!mDevice || width == 0 || height == 0) {
        return false;
    }
    if (mGBufferTarget.IsValid() && mWidth == width && mHeight == height) {
        return true;
    }
    ReleaseTargets();
    rhi::TextureDesc desc;
    desc.mWidth  = width;
    desc.mHeight = height;
    desc.mFlags  = rhi::kTextureSampled | rhi::kTextureRenderTarget;
    desc.mFormat = rhi::Format::RGBA8Srgb;
    mAlbedo      = mDevice->CreateTexture(desc);
    // Флаги и номер набора ламп - целым в альфе
    desc.mFormat = rhi::Format::RGBA16F;
    mNormal      = mDevice->CreateTexture(desc);
    desc.mFormat = rhi::Format::RGBA8;
    mFog         = mDevice->CreateTexture(desc);
    // Фон кадра переносится сюда же: у R11G11B10F на градиентах неба полосы
    desc.mFormat = rhi::Format::RGBA16F;
    mLight       = mDevice->CreateTexture(desc);
    desc.mFormat = rhi::Format::D32F;
    desc.mFlags  = rhi::kTextureSampled | rhi::kTextureDepth;
    mDepth       = mDevice->CreateTexture(desc);
    if (!mAlbedo.IsValid() || !mNormal.IsValid() || !mFog.IsValid() || !mLight.IsValid() || !mDepth.IsValid()) {
        DebugLog("Lighting: G-buffer %ux%u was not created", width, height);
        ReleaseTargets();
        return false;
    }
    rhi::RenderTargetDesc target;
    target.mColor[0] = mAlbedo;
    target.mColor[1] = mNormal;
    target.mColor[2] = mFog;
    target.mColor[3] = mLight;
    target.mDepth    = mDepth;
    mGBufferTarget   = mDevice->CreateRenderTarget(target);
    target           = {};
    target.mColor[0] = mLight;
    mLightTarget     = mDevice->CreateRenderTarget(target);
    target.mDepth    = mDepth;
    mLateTarget      = mDevice->CreateRenderTarget(target);
    mWidth           = width;
    mHeight          = height;
    return mGBufferTarget.IsValid() && mLightTarget.IsValid() && mLateTarget.IsValid();
}

void DeferredRenderer::ReleaseTargets() {
    ReleaseScreenReflections();
    mSsrFailed      = false;
    mSsrTraceFailed = false;
    if (mDevice) {
        for (rhi::RenderTarget* target : {&mGBufferTarget, &mLightTarget, &mLateTarget}) {
            if (target->IsValid()) {
                mDevice->DestroyRenderTarget(*target);
            }
            *target = {};
        }
        for (rhi::Texture* texture : {&mAlbedo, &mNormal, &mFog, &mLight, &mDepth}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
            *texture = {};
        }
    }
    mWidth  = 0;
    mHeight = 0;
}

void DeferredRenderer::BeginView() {
    ++mViewSerial;
    mLights.clear();
    mLightSets.assign(1, {});
    gScene3D.SetLightSet(0);
}

int32 DeferredRenderer::AddLight(const RenderLight& light, float range, bool subtree, bool limited, bool keepScoped) {
    rhi::DeferredCounters& counters = rhi::gFrameCounters.mDeferred;
    ++counters.mLights;
    counters.mSubtree += subtree ? 1 : 0;
    counters.mLimited += limited ? 1 : 0;
    if (mLights.size() >= rhi::kDeferredMaxLights) {
        ++counters.mDropped;
        return -1;
    }
    const bool scoped                = subtree && (!gDeferredGlobalLamps || keepScoped);
    const int32 index                = static_cast<int32>(mLights.size());
    rhi::DeferredLightConstants& out = NewLight();
    out.position[0]                  = light.mPosition.x;
    out.position[1]                  = light.mPosition.y;
    out.position[2]                  = light.mPosition.z;
    out.position[3]                  = std::isfinite(range) ? std::min(range, kMaxLightRange) : kMaxLightRange;
    out.color[0]                     = rhi::SrgbToLinear(light.mDiffuse.mR);
    out.color[1]                     = rhi::SrgbToLinear(light.mDiffuse.mG);
    out.color[2]                     = rhi::SrgbToLinear(light.mDiffuse.mB);
    out.color[3]                     = static_cast<float>(light.mType);
    out.direction[0]                 = light.mDirection.x;
    out.direction[1]                 = light.mDirection.y;
    out.direction[2]                 = light.mDirection.z;
    out.direction[3]                 = light.mFalloff;
    out.attenuation[0]               = light.mAttenuation0;
    out.attenuation[1]               = light.mAttenuation1;
    out.attenuation[2]               = light.mAttenuation2;
    out.spot[0]                      = cosf(light.mTheta * 0.5f);
    out.spot[1]                      = cosf(light.mPhi * 0.5f);
    out.spot[2]                      = scoped ? 1.0f : 0.0f;
    return scoped ? index : -1;
}

rhi::DeferredLightConstants& DeferredRenderer::NewLight() {
    rhi::DeferredLightConstants& light = mLights.emplace_back();
    light                              = {};
    return light;
}

int32 DeferredRenderer::AddVehicleLight(const VehicleLight& light) {
    rhi::DeferredCounters& counters = rhi::gFrameCounters.mDeferred;
    ++counters.mLights;
    ++counters.mVehicleLights;
    if (mLights.size() >= rhi::kDeferredMaxLights) {
        ++counters.mDropped;
        return -1;
    }
    const int32 index                = static_cast<int32>(mLights.size());
    rhi::DeferredLightConstants& out = NewLight();
    const HeadlightSettings& setup   = gHeadlightSettings;
    const float* color               = nullptr;
    float intensity                  = 1.0f;
    if (light.mKind == VehicleLight::Kind::LowBeam || light.mKind == VehicleLight::Kind::HighBeam) {
        const BeamShape s   = setup.Shape(light.mKind == VehicleLight::Kind::HighBeam);
        const BeamAxes axes = BeamAxes::From(light, s.mTilt);
        color               = s.mColor;
        intensity           = s.mIntensity;
        SetVector(out.position, light.mPosition);
        SetVector(out.direction, axes.mAxis);
        SetVector(out.up, axes.mUp);
        out.color[3]       = static_cast<float>(rhi::kDeferredLightBeam);
        out.position[3]    = s.mRange;
        out.direction[3]   = s.mWrap;
        out.attenuation[0] = kBeamAttenuation0;
        out.attenuation[2] = kBeamAttenuation2;
        out.attenuation[3] = s.mStart;
        out.spot[0]        = s.mHotPosition;
        out.spot[1]        = s.mHotWidth;
        out.spot[3]        = s.mCutoffSoftness;
        out.up[3]          = axes.mSide;
        out.beam[0]        = s.mOuterWidth;
        out.beam[1]        = s.mCutoff;
        out.beam[2]        = s.mBottomOuter;
        out.beam[3]        = s.mRightRaise;
        out.shape[0]       = s.mInnerWidth;
        out.shape[1]       = s.mBottomInner;
        out.shape[2]       = s.mRightRaiseWidth;
        out.shape[3]       = s.mOutsideHot;
    } else {
        // Широкий конус назад от фонаря
        const TailLightSettings& s = light.mKind == VehicleLight::Kind::Stop ? setup.stop : setup.reverse;
        const Vector3 axis         = light.mDirection.Normalized();
        color                      = s.color.data();
        intensity                  = s.brightness;
        SetVector(out.position, light.mPosition);
        SetVector(out.direction, axis);
        out.color[3]       = static_cast<float>(rhi::kDeferredLightSpot);
        out.position[3]    = s.range;
        out.attenuation[0] = 1.0f;
        const float half   = s.range * kTailLightHalfShare;
        out.attenuation[2] = 1.0f / (half * half);
        out.direction[3]   = 1.0f;
        out.spot[0]        = cosf(kTailLightInnerAngle * kDegToRad);
        out.spot[1]        = cosf(kTailLightOuterAngle * kDegToRad);
    }
    for (uint32 i = 0; i < 3; ++i) {
        out.color[i] = color[i] * intensity * setup.gain;
    }
    return index;
}

void DeferredRenderer::SetLightShadow(int32 index, int32 view, float strength, float normalOffset, float beamStart) {
    if (index < 0 || static_cast<size_t>(index) >= mLights.size() || view < 0) {
        return;
    }
    rhi::DeferredLightConstants& light = mLights[index];
    light.shadow[0]                    = static_cast<float>(view + 1);
    light.shadow[1]                    = strength;
    light.shadow[2]                    = normalOffset;
    light.shadow[3]                    = light.attenuation[3];
    if (static_cast<uint32>(light.color[3]) == rhi::kDeferredLightBeam) {
        light.attenuation[3] = beamStart;
    }
}

// Сверх предела наборов маски сливаются в последний: лишний свет лучше пропавшего
uint32 DeferredRenderer::FindLightSet(const uint32* mask) {
    std::array<uint32, rhi::kDeferredLightWords> key;
    memcpy(key.data(), mask, sizeof(key));
    for (size_t i = 0; i < mLightSets.size(); ++i) {
        if (mLightSets[i] == key) {
            return static_cast<uint32>(i);
        }
    }
    if (mLightSets.size() < rhi::kDeferredMaxLightSets) {
        mLightSets.push_back(key);
        ++rhi::gFrameCounters.mDeferred.mLightSets;
        return static_cast<uint32>(mLightSets.size() - 1);
    }
    ++rhi::gFrameCounters.mDeferred.mLightSetOverflow;
    std::array<uint32, rhi::kDeferredLightWords>& last = mLightSets.back();
    for (uint32 i = 0; i < rhi::kDeferredLightWords; ++i) {
        last[i] |= key[i];
    }
    return rhi::kDeferredMaxLightSets - 1;
}

bool DeferredRenderer::SelectObjectLights(const float* sphere, uint32 set, const RenderMatrix& view, rhi::SceneLightsConstants& out) {
    const float radius            = std::max(sphere[3], 0.0f);
    const uint32* const mask      = set < mLightSets.size() ? mLightSets[set].data() : nullptr;
    const float handedness        = Handedness(view);
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    const bool shadows            = base.mValid && SameView(view, base.mView);
    uint32 directional            = 0;
    uint32 count                  = 0;
    // Вне вида главной камеры тени нет: начало света луча - прежнее, без тени
    const auto emit = [&](const rhi::DeferredLightConstants& world) {
        rhi::DeferredLightConstants& light = out.lights[count++];
        ToView(view, handedness, world, light);
        if (world.shadow[0] > 0.0f && !shadows) {
            light.attenuation[3] = world.shadow[3];
            light.shadow[0]      = 0.0f;
            light.shadow[1]      = 0.0f;
        }
    };
    mCandidates.clear();
    for (uint32 k = 0; k < mLights.size(); ++k) {
        const rhi::DeferredLightConstants& light = mLights[k];
        if (light.spot[2] != 0.0f && (!mask || ((mask[k >> 5] >> (k & 31)) & 1u) == 0)) {
            continue;
        }
        const uint32 type = static_cast<uint32>(light.color[3]);
        if (type == rhi::kDeferredLightDirectional) {
            if (directional < rhi::kLateMaxDirectional) {
                ++directional;
                emit(light);
            }
            continue;
        }
        const float dx   = light.position[0] - sphere[0];
        const float dy   = light.position[1] - sphere[1];
        const float dz   = light.position[2] - sphere[2];
        const float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        const float near = std::max(dist - radius, 0.0f);
        if (near >= light.position[3]) {
            continue;
        }
        // Конус и луч - только объектам, чью сферу задевает их конус
        if (type == rhi::kDeferredLightSpot || type == rhi::kDeferredLightBeam) {
            if (!LightClusters::TouchesSphere(LightClusters::BoundsOf(light), sphere, radius)) {
                continue;
            }
        }
        float weight = LightWeight(light, near);
        if (type == rhi::kDeferredLightBeam) {
            const float offset[3] = {-dx, -dy, -dz};
            weight *= std::max(BeamProfileAt(light, offset), kBeamWeightFloor);
        }
        mCandidates.emplace_back(weight, k);
    }
    const bool fits = mCandidates.size() <= rhi::kLateMaxLights;
    if (!fits) {
        std::partial_sort(mCandidates.begin(), mCandidates.begin() + rhi::kLateMaxLights, mCandidates.end(), [](const auto& a, const auto& b) { return a.first > b.first || (a.first == b.first && a.second < b.second); });
        mCandidates.resize(rhi::kLateMaxLights);
    }
    for (const auto& [weight, index] : mCandidates) {
        emit(mLights[index]);
    }
    for (uint32 k = count; k < rhi::kLateMaxLights + rhi::kLateMaxDirectional; ++k) {
        out.lights[k] = {};
    }
    out.lightCount[0] = static_cast<int32>(count);
    return fits;
}

uint32 DeferredRenderer::SelectCabLights(const CabLightShares& shares, rhi::LightConstants* out, uint32 capacity) {
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    if (!base.mValid) {
        return 0;
    }
    const float handedness = Handedness(base.mView);
    const float eye[3]     = {};
    uint32 count           = 0;
    mCandidates.clear();
    for (uint32 k = 0; k < mLights.size(); ++k) {
        const rhi::DeferredLightConstants& light = mLights[k];
        const uint32 type                        = static_cast<uint32>(light.color[3]);
        rhi::DeferredLightConstants view;
        ToView(base.mView, handedness, light, view);
        if (type == rhi::kDeferredLightDirectional) {
            if (count < capacity) {
                ToForwardLight(view, shares.directional, out[count++]);
            }
            continue;
        }
        // Лампа поддерева светит только ему
        if (light.spot[2] != 0.0f) {
            continue;
        }
        const float dist = sqrtf(view.position[0] * view.position[0] + view.position[1] * view.position[1] + view.position[2] * view.position[2]);
        const float near = std::max(dist - kCabReach, 0.0f);
        if (near >= view.position[3]) {
            continue;
        }
        if (type == rhi::kDeferredLightSpot || type == rhi::kDeferredLightBeam) {
            if (!LightClusters::TouchesSphere(LightClusters::BoundsOf(view), eye, kCabReach)) {
                continue;
            }
        }
        float weight = LightWeight(view, near);
        if (type == rhi::kDeferredLightBeam) {
            const float offset[3] = {-view.position[0], -view.position[1], -view.position[2]};
            weight *= std::max(BeamProfileAt(view, offset), kBeamWeightFloor);
        }
        // Свои фары светят в кабину долей и не вытесняют лампы мира
        if (IsOwnBeam(view)) {
            weight *= shares.ownBeam;
        }
        mCandidates.emplace_back(weight, k);
    }
    const size_t room = capacity - count;
    if (mCandidates.size() > room) {
        std::partial_sort(mCandidates.begin(), mCandidates.begin() + room, mCandidates.end(), [](const auto& a, const auto& b) { return a.first > b.first || (a.first == b.first && a.second < b.second); });
        mCandidates.resize(room);
    }
    for (const auto& [weight, index] : mCandidates) {
        rhi::DeferredLightConstants view;
        ToView(base.mView, handedness, mLights[index], view);
        const uint32 type = static_cast<uint32>(view.color[3]);
        float share       = shares.ownBeam;
        if (!IsOwnBeam(view)) {
            const bool headlight = type == rhi::kDeferredLightBeam;
            share                = EyeFactor(view) * (headlight ? shares.otherBeam : shares.lamp);
        }
        ToForwardLight(view, share, out[count++]);
    }
    return count;
}

void DeferredRenderer::DrawFullscreen(rhi::Pipeline pipeline, const rhi::Texture* textures, uint32 count, const rhi::Sampler* samplers) {
    rhi::Sampler points[kFullscreenTextures];
    for (rhi::Sampler& sampler : points) {
        sampler = mSampler;
    }
    mDevice->SetPipeline(pipeline);
    mDevice->SetTextures(0, count, textures);
    mDevice->SetSamplers(0, count, samplers ? samplers : points);
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(3, 0);
    const rhi::Texture none[kFullscreenTextures] {};
    mDevice->SetTextures(0, count, none);
}

void DeferredRenderer::DrawImport(rhi::Texture sceneColor) {
    DrawFullscreen(mImportPipeline, &sceneColor, 1);
}

void DeferredRenderer::UploadLights(const RenderMatrix& view, const RenderMatrix& projection, rhi::DeferredConstants& c) {
    const uint32 count     = static_cast<uint32>(mLights.size());
    const float handedness = Handedness(view);
    mViewLights.resize(count);
    uint32 directional = 0;
    for (uint32 i = 0; i < count; ++i) {
        ToView(view, handedness, mLights[i], mViewLights[i]);
        if (static_cast<uint32>(mLights[i].color[3]) != rhi::kDeferredLightDirectional) {
            continue;
        }
        if (directional < rhi::kDeferredMaxDirectional) {
            c.directional[directional++] = static_cast<int32>(i);
        } else {
            ++rhi::gFrameCounters.mDeferred.mDropped;
        }
    }
    c.lightCount[0] = static_cast<int32>(directional);
    if (count > 0) {
        mDevice->UpdateTextureRegion(mLightTexture, 0, 0, rhi::kDeferredLightTexels, count, mViewLights.data(), sizeof(rhi::DeferredLightConstants));
    }
    const uint32 sets = static_cast<uint32>(mLightSets.size());
    if (sets > 0) {
        mDevice->UpdateTextureRegion(mLightSetTexture, 0, 0, rhi::kDeferredLightWords, sets, mLightSets.data(), sizeof(mLightSets[0]));
    }
    mClusters.Build(mViewLights.data(), count, projection);
    mClusters.Upload();
}

void DeferredRenderer::DrawLighting(float scaleX, float scaleY) {
    rhi::DeferredConstants c {};
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    c.targetSize[0]               = static_cast<float>(mWidth);
    c.targetSize[1]               = static_cast<float>(mHeight);
    c.tonemap[0]                  = gDeferredExposure;
    float x                       = 0.0f;
    float y                       = 0.0f;
    float width                   = static_cast<float>(mWidth);
    float height                  = static_cast<float>(mHeight);
    if (base.mValid && base.mViewport.right > base.mViewport.left && base.mViewport.bottom > base.mViewport.top) {
        x      = static_cast<float>(base.mViewport.left) * scaleX;
        y      = static_cast<float>(base.mViewport.top) * scaleY;
        width  = static_cast<float>(base.mViewport.right - base.mViewport.left) * scaleX;
        height = static_cast<float>(base.mViewport.bottom - base.mViewport.top) * scaleY;
    }
    c.viewport[0] = x;
    c.viewport[1] = y;
    c.viewport[2] = 1.0f / width;
    c.viewport[3] = 1.0f / height;
    if (base.mValid) {
        const RenderMatrix& proj = base.mProjection;
        c.projection[0]          = proj._11;
        c.projection[1]          = proj._22;
        c.projection[2]          = proj._31;
        c.projection[3]          = proj._32;
        c.depthParams[0]         = proj._33;
        c.depthParams[1]         = proj._43;
        ViewToWorldRows(base.mView, mViewToWorld);
        UploadLights(base.mView, proj, c);
        gShadowMaps.Upload(base.mView, true);
    } else {
        // Без вида источники не светят: списки кластеров пусты
        RenderMatrix identity {};
        identity._11 = 1.0f;
        identity._22 = 1.0f;
        identity._33 = 1.0f;
        identity._44 = 1.0f;
        mViewLights.clear();
        mClusters.Build(nullptr, 0, identity);
        mClusters.Upload();
        c.projection[0]  = 1.0f;
        c.projection[1]  = 1.0f;
        c.depthParams[0] = 0.0f;
        c.depthParams[1] = 1.0f;
        gShadowMaps.Upload(identity, false);
    }
    c.clusters[0] = mClusters.GetSliceScale();
    c.clusters[1] = mClusters.GetNear();
    c.wet[0]      = gReflectionSettings.wetSpecGain;
    c.wet[1]      = gReflectionSettings.wetPower;
    c.wet[2]      = gReflectionSettings.PuddlesActive() ? 1.0f : 0.0f;
    c.wet[3]      = kPuddleSpecular;
    memcpy(mViewportParams, c.viewport, sizeof(mViewportParams));
    memcpy(mProjectionParams, c.projection, sizeof(mProjectionParams));
    mClusterParams[0]  = c.clusters[0];
    mClusterParams[1]  = c.clusters[1];
    mDepthParams[0]    = c.depthParams[0];
    mDepthParams[1]    = c.depthParams[1];
    void* const mapped = mDevice->MapBuffer(mConstants, 0, sizeof(rhi::DeferredConstants), rhi::MapMode::Discard);
    if (!mapped) {
        return;
    }
    memcpy(mapped, &c, sizeof(c));
    mDevice->UnmapBuffer(mConstants);
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mConstants, 0, 0);
    mDevice->SetConstantBuffer(rhi::kStagePixel, rhi::kShadowConstantSlot, gShadowMaps.GetConstants(), 0, 0);
    const rhi::Texture textures[kFullscreenTextures] = {mAlbedo, mNormal, mFog, mDepth, mLightTexture, mClusters.GetHeaders(), mClusters.GetIndices(), mLightSetTexture, gShadowMaps.GetSampledAtlas(), gShadowMaps.GetSampledCascades()};
    rhi::Sampler samplers[kFullscreenTextures];
    for (rhi::Sampler& sampler : samplers) {
        sampler = mSampler;
    }
    samplers[rhi::kShadowAtlasSlot]   = gShadowMaps.GetCompareSampler();
    samplers[rhi::kShadowCascadeSlot] = gShadowMaps.GetCompareSampler();
    DrawFullscreen(mLightPipeline, textures, kFullscreenTextures, samplers);
    ++rhi::gFrameCounters.mDeferred.mFrames;
}

bool DeferredRenderer::ReflectionsActive() const {
    return mReflectPipeline.IsValid() && mReflectConstants.IsValid() && gReflectionUserSettings.enabled && gEnvProbe.IsReadable() && gScene3D.GetViewBase().mValid;
}

void DeferredRenderer::FillScreenReflection(rhi::SsrConstants& out, bool available) const {
    const ReflectionSettings& s = gReflectionSettings;
    out                         = mSsrView;
    out.target[3]               = available ? 1.0f : 0.0f;
    out.params[0]               = static_cast<float>(s.Active().ssrSteps);
    out.params[1]               = s.ssrThickness;
    out.params[2]               = s.Active().ssrMaxDistance;
    out.params[3]               = s.ssrRoughness;
    out.fade[0]                 = s.ssrEdge;
    out.fade[1]                 = s.ssrBlur;
    out.fade[2]                 = available && s.ssrOnly ? 1.0f : 0.0f;
}

void DeferredRenderer::FillScreenReflectionBlur(float* out) const {
    out[0] = gReflectionSettings.Active().ssrBlurMax;
    out[1] = mSsrTraceLevels > 0 ? static_cast<float>(mSsrTraceLevels - 1) : 0.0f;
    out[2] = static_cast<float>(std::max(mSsrTraceStep, 1u));
    out[3] = SsrTraceOf(gScene3D.GetFrameSerial()) ? 1.0f : 0.0f;
}

void DeferredRenderer::BindReflectionSources(bool bind, bool screen, bool blur) {
    static_assert(rhi::kSsrSourceSlot == rhi::kEnvCubeSlot + 1 && rhi::kSsrTraceSlot == rhi::kSsrSourceSlot + 1 && rhi::kSsrTraceInfoSlot == rhi::kSsrTraceSlot + 1 && rhi::kEnvFarCubeSlot == rhi::kSsrTraceInfoSlot + 1);
    constexpr uint32 kSources             = 5;
    const bool cube                       = bind && gEnvProbe.IsReadable();
    const bool farCube                    = cube && gEnvProbe.IsFarReadable();
    const bool copy                       = cube && screen && mSsrSource.IsValid();
    const bool trace                      = copy && blur && mSsrTrace.IsValid();
    const rhi::Texture textures[kSources] = {cube ? gEnvProbe.GetCube() : rhi::Texture {}, copy ? mSsrSource : rhi::Texture {}, trace ? mSsrTrace : rhi::Texture {}, trace ? mSsrTraceInfo : rhi::Texture {}, farCube ? gEnvProbe.GetFarCube() : rhi::Texture {}};
    mDevice->SetTextures(rhi::kEnvCubeSlot, kSources, textures);
    if (cube) {
        const rhi::Sampler sampler            = gEnvProbe.GetSampler();
        const rhi::Sampler samplers[kSources] = {sampler, sampler, sampler, sampler, sampler};
        mDevice->SetSamplers(rhi::kEnvCubeSlot, kSources, samplers);
    }
}

void DeferredRenderer::ReleaseScreenReflectionTrace() {
    if (mDevice && mSsrTraceTarget.IsValid()) {
        mDevice->DestroyRenderTarget(mSsrTraceTarget);
    }
    if (mDevice) {
        for (rhi::Texture* texture : {&mSsrTrace, &mSsrTraceInfo}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
        }
    }
    mSsrTraceTarget = {};
    mSsrTrace       = {};
    mSsrTraceInfo   = {};
    mSsrTraceLevels = 0;
    mSsrTraceStep   = 0;
    mSsrTraceWidth  = 0;
    mSsrTraceHeight = 0;
    mSsrTraceFrame  = 0;
}

void DeferredRenderer::ReleaseScreenReflections() {
    ReleaseScreenReflectionTrace();
    if (mDevice && mSsrTarget.IsValid()) {
        mDevice->DestroyRenderTarget(mSsrTarget);
    }
    if (mDevice && mSsrSource.IsValid()) {
        mDevice->DestroyTexture(mSsrSource);
    }
    mSsrTarget     = {};
    mSsrSource     = {};
    mSsrLevels     = 0;
    mSsrFrame      = 0;
    mWaterUploaded = false;
}

bool DeferredRenderer::PrepareScreenReflections() {
    if (!mSsrPipeline.IsValid() || !gReflectionSettings.SsrActive() || !ReflectionsActive() || mWidth == 0 || mHeight == 0) {
        ReleaseScreenReflections();
        return false;
    }
    if (mSsrFailed) {
        return false;
    }
    if (!mSsrTarget.IsValid()) {
        uint32 levels = 1;
        while (levels < kSsrMipLevels && (std::max(mWidth, mHeight) >> levels) > 0) {
            ++levels;
        }
        rhi::TextureDesc desc;
        desc.mWidth     = mWidth;
        desc.mHeight    = mHeight;
        desc.mFormat    = rhi::Format::RGBA16F;
        desc.mFlags     = rhi::kTextureSampled | rhi::kTextureRenderTarget | rhi::kTextureGenerateMips;
        desc.mMipLevels = levels;
        mSsrSource      = mDevice->CreateTexture(desc);
        if (mSsrSource.IsValid()) {
            rhi::RenderTargetDesc target;
            target.mColor[0] = mSsrSource;
            mSsrTarget       = mDevice->CreateRenderTarget(target);
        }
        if (!mSsrTarget.IsValid()) {
            DebugLog("Reflections: screen-space reflection source %ux%u was not created, ssr is off", mWidth, mHeight);
            ReleaseScreenReflections();
            mSsrFailed = true;
            return false;
        }
        mSsrLevels = levels;
    }
    // Копия станет целью: вода G-прохода могла оставить её привязанной
    const rhi::Texture none;
    mDevice->SetTextures(rhi::kSsrSourceSlot, 1, &none);
    return true;
}

bool DeferredRenderer::DrawScreenReflectionSource() {
    const uint64 start = platform::PerfCounter();
    const bool drawn   = UploadReflectConstants();
    if (drawn) {
        const rhi::Texture textures[kReflectTextures] = {mLight, rhi::Texture {}, rhi::Texture {}, mDepth};
        DrawFullscreen(mSsrPipeline, textures, kReflectTextures);
    }
    rhi::gFrameCounters.mEnv.mReflectTicks += platform::PerfCounter() - start;
    return drawn;
}

bool DeferredRenderer::PrepareScreenReflectionTrace() {
    const ReflectionSettings& s = gReflectionSettings;
    const bool rough            = s.WetActive() || (gReflectionUserSettings.paint && s.ssrPaint && s.paintRoughness >= kSsrBlurRoughness);
    if (!rough) {
        ReleaseScreenReflectionTrace();
        return false;
    }
    if (!mSsrTracePipeline.IsValid() || mSsrTraceFailed || !SsrCopyOf(gScene3D.GetFrameSerial())) {
        return false;
    }
    const uint32 step = s.Active().ssrHalfRes ? kSsrHalfStep : 1;
    if (mSsrTraceTarget.IsValid() && mSsrTraceStep != step) {
        ReleaseScreenReflectionTrace();
    }
    if (!mSsrTraceTarget.IsValid()) {
        const uint32 width  = (mWidth + step - 1) / step;
        const uint32 height = (mHeight + step - 1) / step;
        uint32 levels       = 1;
        while (levels < kSsrMipLevels && (std::max(width, height) >> levels) > 0) {
            ++levels;
        }
        rhi::TextureDesc desc;
        desc.mWidth     = width;
        desc.mHeight    = height;
        desc.mFormat    = rhi::Format::RGBA16F;
        desc.mFlags     = rhi::kTextureSampled | rhi::kTextureRenderTarget | rhi::kTextureGenerateMips;
        desc.mMipLevels = levels;
        mSsrTrace       = mDevice->CreateTexture(desc);
        // Признак и путь луча в долях дальности - 8 бит хватает
        desc.mFormat  = rhi::Format::RGBA8;
        mSsrTraceInfo = mDevice->CreateTexture(desc);
        if (mSsrTrace.IsValid() && mSsrTraceInfo.IsValid()) {
            rhi::RenderTargetDesc target;
            target.mColor[0] = mSsrTrace;
            target.mColor[1] = mSsrTraceInfo;
            mSsrTraceTarget  = mDevice->CreateRenderTarget(target);
        }
        if (!mSsrTraceTarget.IsValid()) {
            DebugLog("Reflections: screen-space reflection trace %ux%u was not created, rough reflections are not blurred", width, height);
            ReleaseScreenReflectionTrace();
            mSsrTraceFailed = true;
            return false;
        }
        mSsrTraceLevels = levels;
        mSsrTraceStep   = step;
        mSsrTraceWidth  = width;
        mSsrTraceHeight = height;
    }
    // Цели станут целью прохода: просмотр G-буфера прошлого кадра мог оставить их привязанными
    const rhi::Texture none[2];
    mDevice->SetTextures(rhi::kSsrTraceSlot, 2, none);
    return true;
}

bool DeferredRenderer::DrawScreenReflectionTrace() {
    const uint64 start = platform::PerfCounter();
    rhi::Viewport viewport;
    viewport.mWidth  = static_cast<float>(mSsrTraceWidth);
    viewport.mHeight = static_cast<float>(mSsrTraceHeight);
    mDevice->SetViewport(viewport);
    const bool drawn = UploadReflectConstants();
    if (drawn) {
        BindReflectionSources(true, true, false);
        const rhi::Texture textures[kReflectTextures] = {mAlbedo, mNormal, rhi::Texture {}, mDepth};
        DrawFullscreen(mSsrTracePipeline, textures, kReflectTextures);
        BindReflectionSources(false, false, false);
    }
    rhi::gFrameCounters.mEnv.mReflectTicks += platform::PerfCounter() - start;
    return drawn;
}

void DeferredRenderer::FinishScreenReflectionTrace() {
    const uint64 start = platform::PerfCounter();
    mDevice->GenerateMips(mSsrTrace);
    mDevice->GenerateMips(mSsrTraceInfo);
    mSsrTraceFrame = gScene3D.GetFrameSerial();
    ++rhi::gFrameCounters.mEnv.mSsrTraces;
    rhi::gFrameCounters.mEnv.mReflectTicks += platform::PerfCounter() - start;
}

void DeferredRenderer::FinishScreenReflectionSource() {
    const uint64 start = platform::PerfCounter();
    mDevice->GenerateMips(mSsrSource);
    const RenderMatrix& v  = gScene3D.GetViewBase().mView;
    const float rows[3][4] = {{v._11, v._21, v._31, v._41}, {v._12, v._22, v._32, v._42}, {v._13, v._23, v._33, v._43}};
    mSsrView               = {};
    memcpy(mSsrView.worldToView, rows, sizeof(rows));
    memcpy(mSsrView.projection, mProjectionParams, sizeof(mSsrView.projection));
    memcpy(mSsrView.viewport, mViewportParams, sizeof(mSsrView.viewport));
    mSsrView.target[0] = static_cast<float>(mWidth);
    mSsrView.target[1] = static_cast<float>(mHeight);
    mSsrView.target[2] = static_cast<float>(mSsrLevels - 1);
    mSsrFrame          = gScene3D.GetFrameSerial();
    // Отложенное прозрачное берёт копию этого кадра
    mWaterUploaded = false;
    ++rhi::gFrameCounters.mEnv.mSsrCopies;
    rhi::gFrameCounters.mEnv.mReflectTicks += platform::PerfCounter() - start;
}

bool DeferredRenderer::UploadReflectConstants() {
    rhi::DeferredReflectConstants* const c = static_cast<rhi::DeferredReflectConstants*>(mDevice->MapBuffer(mReflectConstants, 0, sizeof(rhi::DeferredReflectConstants), rhi::MapMode::Discard));
    if (!c) {
        return false;
    }
    memset(c, 0, sizeof(*c));
    memcpy(c->projection, mProjectionParams, sizeof(c->projection));
    c->depthParams[0] = mDepthParams[0];
    c->depthParams[1] = mDepthParams[1];
    memcpy(c->viewport, mViewportParams, sizeof(c->viewport));
    c->targetSize[0] = static_cast<float>(mWidth);
    c->targetSize[1] = static_cast<float>(mHeight);
    memcpy(c->viewToWorld, mViewToWorld, sizeof(c->viewToWorld));
    const EnvProbeCapture& capture = gEnvProbe.GetCapture();
    SetVector(c->probe, capture.mPosition);
    c->probe[3] = static_cast<float>(gEnvProbe.GetMaxMip());
    SetVector(c->boxMin, capture.mBoxMin);
    SetVector(c->boxMax, capture.mBoxMax);
    c->boxMin[3] = static_cast<float>(capture.mProxy);
    c->boxMax[3] = capture.mRadius;
    SetFarProbe(c->farProbe);
    SetReflectionParams(c->paint, c->wet, c->puddle, c->stretch);
    FillScreenReflection(c->ssr, SsrCopyOf(gScene3D.GetFrameSerial()));
    FillScreenReflectionBlur(c->ssrBlur);
    mDevice->UnmapBuffer(mReflectConstants);
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mReflectConstants, 0, 0);
    return true;
}

void DeferredRenderer::DrawReflections() {
    if (!ReflectionsActive()) {
        return;
    }
    const uint64 start = platform::PerfCounter();
    if (UploadReflectConstants()) {
        const uint32 serial = gScene3D.GetFrameSerial();
        BindReflectionSources(true, SsrCopyOf(serial), SsrTraceOf(serial));
        mDevice->SetConstantBuffer(rhi::kStagePixel, rhi::kEnvReflectLightSlot, gEnvProbe.GetReflectLights(), 0, 0);
        const rhi::Texture textures[kReflectTextures] = {mAlbedo, mNormal, mFog, mDepth};
        DrawFullscreen(mReflectPipeline, textures, kReflectTextures);
        BindReflectionSources(false, false, false);
        ++rhi::gFrameCounters.mEnv.mPasses;
    }
    rhi::gFrameCounters.mEnv.mReflectTicks += platform::PerfCounter() - start;
}

void DeferredRenderer::BeginWaterReflections() {
    mWaterUploaded   = false;
    mPuddlesUploaded = false;
}

void DeferredRenderer::BindWaterReflections() {
    if (!mWaterConstants.IsValid()) {
        return;
    }
    const ReflectionSettings& s = gReflectionSettings;
    const bool late             = gScene3D.GetDeferredPhase() == scene3d::DeferredPhase::Late;
    const bool cube             = gEnvProbe.IsReadable();
    // G-проход берёт копию только прошлого кадра: копия многокадровой давности (были
    // кадры без deferred) уже чужая
    const uint32 serial = gScene3D.GetFrameSerial();
    const bool screen   = cube && s.Active().ssrWater && s.SsrActive() && SsrCopyOf(late ? serial : serial - 1);
    if (!mWaterUploaded || mWaterUploadedLate != late || mWaterUploadedCube != cube) {
        rhi::SceneWaterConstants* const c = static_cast<rhi::SceneWaterConstants*>(mDevice->MapBuffer(mWaterConstants, 0, sizeof(rhi::SceneWaterConstants), rhi::MapMode::Discard));
        if (!c) {
            return;
        }
        const EnvProbeCapture& capture = gEnvProbe.GetCapture();
        *c                             = {};
        SetVector(c->probe, capture.mPosition);
        c->probe[3] = cube ? static_cast<float>(gEnvProbe.GetMaxMip()) : kWaterNoCube;
        SetVector(c->boxMin, capture.mBoxMin);
        SetVector(c->boxMax, capture.mBoxMax);
        c->boxMin[3] = static_cast<float>(capture.mProxy);
        c->boxMax[3] = capture.mRadius;
        SetFarProbe(c->farProbe);
        c->params[0] = s.waterBump;
        c->params[1] = s.waterFresnel;
        c->params[2] = s.waterF0;
        c->params[3] = s.waterPower;
        c->debug[0]  = s.waterOnly ? 1.0f : 0.0f;
        FillScreenReflection(c->ssr, screen);
        if (cube) {
            c->lights = gEnvProbe.GetReflectLightData();
        }
        mDevice->UnmapBuffer(mWaterConstants);
        mWaterUploaded     = true;
        mWaterUploadedLate = late;
        mWaterUploadedCube = cube;
    }
    mDevice->SetConstantBuffer(rhi::kStagePixel, rhi::kSceneWaterSlot, mWaterConstants, 0, 0);
    BindReflectionSources(true, screen, false);
    ++rhi::gFrameCounters.mEnv.mWaterDraws;
    rhi::gFrameCounters.mEnv.mSsrWaterDraws += screen ? 1 : 0;
}

void DeferredRenderer::BindPuddles() {
    if (!mPuddleConstants.IsValid()) {
        return;
    }
    if (!mPuddlesUploaded) {
        rhi::ScenePuddleConstants* const c = static_cast<rhi::ScenePuddleConstants*>(mDevice->MapBuffer(mPuddleConstants, 0, sizeof(rhi::ScenePuddleConstants), rhi::MapMode::Discard));
        if (!c) {
            return;
        }
        const ReflectionSettings& s = gReflectionSettings;
        const float coverage        = s.puddleAmount * gPuddles.GetWetness();
        *c                          = {};
        c->shape[0]                 = 1.0f / s.puddleScale;
        c->shape[1]                 = coverage > 0.0f ? kPuddleNoiseMean + (0.5f - coverage) * kPuddleNoiseSpread : kPuddleNone;
        c->shape[2]                 = 1.0f / kPuddleEdge;
        c->shape[3]                 = 1.0f - s.puddleDarken;
        c->ripple[0]                = s.puddleRipple * kRippleSlope * gPuddles.GetRain();
        c->ripple[1]                = 1.0f / kRippleCell;
        c->ripple[2]                = kRippleRate;
        mDevice->UnmapBuffer(mPuddleConstants);
        mPuddlesUploaded = true;
    }
    mDevice->SetConstantBuffer(rhi::kStagePixel, rhi::kScenePuddleSlot, mPuddleConstants, 0, 0);
    ++rhi::gFrameCounters.mEnv.mPuddleDraws;
}

void DeferredRenderer::UnbindWaterReflections() {
    if (mDevice) {
        BindReflectionSources(false, false, false);
    }
}

void DeferredRenderer::BindLateShadows(bool bind) {
    static_assert(rhi::kShadowCascadeSlot == rhi::kShadowAtlasSlot + 1);
    const rhi::Texture maps[2]     = {bind ? gShadowMaps.GetSampledAtlas() : rhi::Texture {}, bind ? gShadowMaps.GetSampledCascades() : rhi::Texture {}};
    const rhi::Sampler samplers[2] = {gShadowMaps.GetCompareSampler(), gShadowMaps.GetCompareSampler()};
    mDevice->SetTextures(rhi::kShadowAtlasSlot, 2, maps);
    if (bind) {
        mDevice->SetSamplers(rhi::kShadowAtlasSlot, 2, samplers);
        mDevice->SetConstantBuffer(rhi::kStagePixel, rhi::kShadowConstantSlot, gShadowMaps.GetConstants(), 0, 0);
    }
}

void DeferredRenderer::DrawResolve() {
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mConstants, 0, 0);
    DrawFullscreen(mResolvePipeline, &mLight, 1);
}

GBufferViewLayout DeferredRenderer::LayoutDebugView(uint32 mask) {
    GBufferViewLayout layout;
    for (uint32 i = 0; i < rhi::kGBufferViewCount; ++i) {
        if ((mask >> i) & 1u) {
            layout.mViews[layout.mCount++] = static_cast<rhi::GBufferView>(i);
        }
    }
    if (layout.mCount == 0) {
        return layout;
    }
    // При равной стороне - больше столбцов: кадр шире, чем выше
    uint32 rows = 1;
    for (uint32 columns = layout.mCount; columns >= 1; --columns) {
        const uint32 needRows = (layout.mCount + columns - 1) / columns;
        const float tile      = 1.0f / static_cast<float>(std::max(columns, needRows));
        if (tile > layout.mTile) {
            layout.mTile    = tile;
            layout.mColumns = columns;
            rows            = needRows;
        }
    }
    layout.mX = (1.0f - layout.mTile * static_cast<float>(layout.mColumns)) * 0.5f;
    layout.mY = (1.0f - layout.mTile * static_cast<float>(rows)) * 0.5f;
    return layout;
}

bool DeferredRenderer::DrawDebugView(const GBufferViewLayout& layout) {
    if (!mDevice || !mDebugPipeline.IsValid() || !mDebugConstants.IsValid() || !mGBufferTarget.IsValid() || layout.mCount == 0) {
        return false;
    }
    rhi::DeferredDebugConstants* const c = static_cast<rhi::DeferredDebugConstants*>(mDevice->MapBuffer(mDebugConstants, 0, sizeof(rhi::DeferredDebugConstants), rhi::MapMode::Discard));
    if (!c) {
        return false;
    }
    memset(c, 0, sizeof(*c));
    c->grid[0]     = layout.mX;
    c->grid[1]     = layout.mY;
    c->grid[2]     = layout.mTile;
    c->grid[3]     = gDeferredExposure;
    c->gridSize[0] = static_cast<int32>(layout.mColumns);
    c->gridSize[1] = static_cast<int32>(layout.mCount);
    c->depth[0]    = mDepthParams[0];
    c->depth[1]    = mDepthParams[1];
    // Глубина 1 - дальняя плоскость
    const float farDepth = 1.0f - mDepthParams[0];
    c->depth[2]          = fabsf(farDepth) > 0.000001f ? std::max(mDepthParams[1] / farDepth, 0.000001f) : 1.0f;
    memcpy(c->viewport, mViewportParams, sizeof(c->viewport));
    c->clusters[0] = mClusterParams[0];
    c->clusters[1] = mClusterParams[1];
    c->clusters[2] = static_cast<float>(mWidth);
    c->clusters[3] = static_cast<float>(mHeight);
    for (uint32 i = 0; i < layout.mCount; ++i) {
        c->tiles[i][0] = static_cast<int32>(layout.mViews[i]);
    }
    gShadowMaps.FillDebug(*c);
    memcpy(c->projection, mProjectionParams, sizeof(c->projection));
    memcpy(c->viewToWorld, mViewToWorld, sizeof(c->viewToWorld));
    const bool env    = gEnvProbe.IsReadable();
    const float level = static_cast<float>(gEnvProbe.GetMaxMip());
    c->envParams[0]   = env ? 1.0f : 0.0f;
    c->envParams[1]   = std::clamp(gEnvDebugMip, 0.0f, level);
    c->envParams[2]   = level;
    c->envParams[3]   = env && gEnvProbe.IsFarReadable() ? 1.0f : 0.0f;
    SetReflectionParams(c->paint, c->wet, c->puddle, c->stretch);
    const uint32 serial = gScene3D.GetFrameSerial();
    const bool screen   = SsrCopyOf(serial);
    FillScreenReflection(c->ssr, screen);
    FillScreenReflectionBlur(c->ssrBlur);
    mDevice->UnmapBuffer(mDebugConstants);
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mDebugConstants, 0, 0);
    // Атлас теней - слот 6, каскады - 7
    const rhi::Texture textures[] = {mAlbedo, mNormal, mFog, mDepth, mLight, mClusters.GetHeaders(), gShadowMaps.GetSampledAtlas(), gShadowMaps.GetSampledCascades()};
    BindReflectionSources(true, screen, SsrTraceOf(serial));
    DrawFullscreen(mDebugPipeline, textures, static_cast<uint32>(std::size(textures)));
    BindReflectionSources(false, false, false);
    return true;
}
