#include "graphics/rhi/gl/ShadersGL.h"

#include "core/EmbeddedFile.h"

#include <cstddef>
#include <cstdio>

// Исходники генерирует tools/shaders/build_shaders.py из shaders/*.slang
extern const EmbeddedFile kGlShaderFiles[];
extern const uint32 kGlShaderFilesCount;

namespace {

// Раскладка блоков std140 совпадает со структурами C++: все поля - vec4/ivec4,
// массивы и структуры из них, без добавочного выравнивания
static_assert(sizeof(rhi::SceneViewConstants) == 128);
static_assert(offsetof(rhi::SceneEnvironmentConstants, lights) == 64);
static_assert(sizeof(rhi::LightConstants) == 112);
static_assert(sizeof(rhi::SceneEnvironmentConstants) == 960);
static_assert(offsetof(rhi::SceneMaterialConstants, stageOp) == 32);
static_assert(offsetof(rhi::SceneMaterialConstants, diffuse) == 224);
static_assert(sizeof(rhi::SceneMaterialConstants) == 480);
static_assert(offsetof(rhi::SceneObjectConstants, flags) == 64);
static_assert(sizeof(rhi::SceneObjectConstants) == 160);
static_assert(sizeof(rhi::SceneFrameConstants) == 48);
static_assert(sizeof(rhi::DeferredLightConstants) == 128);
static_assert(sizeof(rhi::DeferredConstants) == 160);
static_assert(sizeof(rhi::SsrConstants) == 128);
static_assert(sizeof(rhi::DeferredReflectConstants) == 400);
static_assert(sizeof(rhi::EnvFilterConstants) == 64);
static_assert(sizeof(rhi::EnvReflectLightConstants) == 1040);
static_assert(sizeof(rhi::SceneWaterConstants) == 1264);
static_assert(sizeof(rhi::ScenePuddleConstants) == 32);
static_assert(offsetof(rhi::SceneLightsConstants, lights) == 32);
static_assert(sizeof(rhi::SceneLightsConstants) == 1344);
static_assert(sizeof(rhi::InteriorShadowConstants) == 48);
static_assert(sizeof(rhi::ShadowConstants) == 1696);
static_assert(offsetof(rhi::ShadowConstants, cascadeMatrix) == 1296);
static_assert(offsetof(rhi::ShadowConstants, rect) == 1024);
static_assert(sizeof(rhi::DeferredDebugConstants) == 1264);

// "quad2d_vs" -> текст quad2d_vs.es300.glsl или quad2d_vs.gl330.glsl
const char* File(const char* name, bool es) {
    char path[64];
    snprintf(path, sizeof(path), "%s.%s.glsl", name, es ? "es300" : "gl330");
    const EmbeddedFile* const file = FindEmbeddedFile(kGlShaderFiles, kGlShaderFilesCount, path);
    return file ? reinterpret_cast<const char*>(file->mData) : nullptr;
}

// Пиксельная стадия варианта поверхности (без discard: вариант с ним тот же
// текст); nullptr - у программы такого варианта нет
const char* SurfacePixelFile(rhi::ProgramId id, rhi::SceneSurface surface) {
    const bool gbuffer = id >= rhi::ProgramId::Scene3DGColor && id <= rhi::ProgramId::Scene3DGMeshColorAnimated;
    const bool hdr     = id >= rhi::ProgramId::Scene3DHColor && id <= rhi::ProgramId::Scene3DHMeshColorAnimated;
    if (surface == rhi::SceneSurface::Water && (gbuffer || hdr)) {
        return hdr ? "hdr_water_variant_ps" : "gbuf_water_variant_ps";
    }
    if (surface == rhi::SceneSurface::Puddles && gbuffer) {
        return "gbuf_puddles_variant_ps";
    }
    return nullptr;
}

} // namespace

ShaderSourceGL GetSceneShaderSourceGL(rhi::ProgramId id, rhi::SceneSurface surface, bool es) {
    ShaderSourceGL source = GetShaderSourceGL(id, es);
    if (const char* const pixel = SurfacePixelFile(id, surface)) {
        source.mFragment        = File(pixel, es);
        source.mFragmentDiscard = source.mFragment;
    }
    return source;
}

ShaderSourceGL GetShaderSourceGL(rhi::ProgramId id, bool es) {
    switch (id) {
        case rhi::ProgramId::Scene3DColor:
            return {File("scene_color_vs", es), File("scene_variant_ps", es), File("scene_variant_discard_ps", es)};
        case rhi::ProgramId::Scene3DMesh:
            return {File("scene_mesh_vs", es), File("scene_variant_ps", es), File("scene_variant_discard_ps", es)};
        case rhi::ProgramId::Scene3DMeshColor:
            return {File("scene_mesh_color_vs", es), File("scene_variant_ps", es), File("scene_variant_discard_ps", es)};
        case rhi::ProgramId::Scene3DMeshAnimated:
            return {File("scene_mesh_anim_vs", es), File("scene_variant_ps", es), File("scene_variant_discard_ps", es)};
        case rhi::ProgramId::Scene3DMeshColorAnimated:
            return {File("scene_mesh_color_anim_vs", es), File("scene_variant_ps", es), File("scene_variant_discard_ps", es)};
        case rhi::ProgramId::Scene3DGColor:
            return {File("gbuf_color_vs", es), File("gbuf_variant_ps", es), File("gbuf_variant_ps", es)};
        case rhi::ProgramId::Scene3DGMesh:
            return {File("gbuf_mesh_vs", es), File("gbuf_variant_ps", es), File("gbuf_variant_ps", es)};
        case rhi::ProgramId::Scene3DGMeshColor:
            return {File("gbuf_mesh_color_vs", es), File("gbuf_variant_ps", es), File("gbuf_variant_ps", es)};
        case rhi::ProgramId::Scene3DGMeshAnimated:
            return {File("gbuf_mesh_anim_vs", es), File("gbuf_variant_ps", es), File("gbuf_variant_ps", es)};
        case rhi::ProgramId::Scene3DGMeshColorAnimated:
            return {File("gbuf_mesh_color_anim_vs", es), File("gbuf_variant_ps", es), File("gbuf_variant_ps", es)};
        case rhi::ProgramId::Scene3DHColor:
            return {File("gbuf_color_vs", es), File("hdr_variant_ps", es), File("hdr_variant_ps", es)};
        case rhi::ProgramId::Scene3DHMesh:
            return {File("gbuf_mesh_vs", es), File("hdr_variant_ps", es), File("hdr_variant_ps", es)};
        case rhi::ProgramId::Scene3DHMeshColor:
            return {File("gbuf_mesh_color_vs", es), File("hdr_variant_ps", es), File("hdr_variant_ps", es)};
        case rhi::ProgramId::Scene3DHMeshAnimated:
            return {File("gbuf_mesh_anim_vs", es), File("hdr_variant_ps", es), File("hdr_variant_ps", es)};
        case rhi::ProgramId::Scene3DHMeshColorAnimated:
            return {File("gbuf_mesh_color_anim_vs", es), File("hdr_variant_ps", es), File("hdr_variant_ps", es)};
        case rhi::ProgramId::Scene3DDepth:
            return {File("scene_depth_vs", es), File("scene_depth_ps", es)};
        case rhi::ProgramId::Frame:
            return {File("frame_vs", es), File("frame_ps", es)};
        case rhi::ProgramId::FrameSharp:
            return {File("frame_vs", es), File("frame_sharp_ps", es)};
        case rhi::ProgramId::Sprite2D:
            return {File("quad2d_vs", es), File("sprite2d_ps", es)};
        case rhi::ProgramId::Color2D:
            return {File("quad2d_vs", es), File("color2d_ps", es)};
        case rhi::ProgramId::Line2D:
            return {File("quad2d_vs", es), File("line2d_ps", es)};
        case rhi::ProgramId::Sprite2DLinear:
            return {File("quad2d_vs", es), File("sprite2d_linear_ps", es)};
        case rhi::ProgramId::Sprite2DPremultipliedLinear:
            return {File("quad2d_vs", es), File("sprite2d_premul_linear_ps", es)};
        case rhi::ProgramId::Color2DLinear:
            return {File("quad2d_vs", es), File("color2d_linear_ps", es)};
        case rhi::ProgramId::Line2DLinear:
            return {File("quad2d_vs", es), File("line2d_linear_ps", es)};
        case rhi::ProgramId::RhiTestWrite:
            return {File("rhitest_vs", es), File("rhitest_write_ps", es)};
        case rhi::ProgramId::RhiTestFar:
            return {File("rhitest_far_vs", es), File("rhitest_write_ps", es)};
        case rhi::ProgramId::RhiTestRead:
            return {File("rhitest_vs", es), File("rhitest_read_ps", es)};
        case rhi::ProgramId::RhiTestFetch:
            return {File("rhitest_vs", es), File("rhitest_fetch_ps", es)};
        case rhi::ProgramId::DeferredImport:
            return {File("deferred_vs", es), File("deferred_import_ps", es)};
        case rhi::ProgramId::DeferredLight:
            return {File("deferred_vs", es), File("deferred_light_ps", es)};
        case rhi::ProgramId::DeferredResolve:
            return {File("deferred_vs", es), File("deferred_resolve_ps", es)};
        case rhi::ProgramId::DeferredDebug:
            return {File("deferred_vs", es), File("deferred_debug_ps", es)};
        case rhi::ProgramId::EnvProbeTransfer:
            return {File("deferred_vs", es), File("env_transfer_ps", es)};
        case rhi::ProgramId::DeferredReflect:
            return {File("deferred_vs", es), File("deferred_reflect_ps", es)};
        case rhi::ProgramId::EnvProbeFilter:
            return {File("deferred_vs", es), File("env_filter_ps", es)};
        case rhi::ProgramId::DeferredSsrSource:
            return {File("deferred_vs", es), File("deferred_ssr_source_ps", es)};
        case rhi::ProgramId::DeferredSsrTrace:
            return {File("deferred_vs", es), File("deferred_ssr_trace_ps", es)};
        case rhi::ProgramId::EnvProbeFarSplit:
            return {File("deferred_vs", es), File("env_far_split_ps", es)};
        case rhi::ProgramId::EnvProbeFarFill:
            return {File("deferred_vs", es), File("env_far_fill_ps", es)};
        case rhi::ProgramId::DeferredInteriorShadow:
            return {File("deferred_vs", es), File("deferred_interior_shadow_ps", es)};
    }
    return {};
}
