#include "graphics/rhi/d3d11/ShadersD3D11.h"

#include "core/EmbeddedFile.h"

// Байткод компилирует fxc в tools/shaders/build_shaders.py из shaders/*.slang
extern const EmbeddedFile kDxbcShaderFiles[];
extern const uint32 kDxbcShaderFilesCount;

namespace {

ShaderStageD3D11 Stage(const char* name) {
    const EmbeddedFile* const file = FindEmbeddedFile(kDxbcShaderFiles, kDxbcShaderFilesCount, name);
    if (!file) {
        return {};
    }
    return {file->mData, file->mSize};
}

// Пиксельная стадия варианта поверхности; nullptr - у программы такого варианта нет
const char* SurfacePixelFile(rhi::ProgramId id, rhi::SceneSurface surface) {
    const bool gbuffer = id >= rhi::ProgramId::Scene3DGColor && id <= rhi::ProgramId::Scene3DGMeshColorAnimated;
    const bool hdr     = id >= rhi::ProgramId::Scene3DHColor && id <= rhi::ProgramId::Scene3DHMeshColorAnimated;
    if (surface == rhi::SceneSurface::Water && (gbuffer || hdr)) {
        return hdr ? "hdr_water_ps.dxbc" : "gbuf_water_ps.dxbc";
    }
    if (surface == rhi::SceneSurface::Puddles && gbuffer) {
        return "gbuf_puddles_ps.dxbc";
    }
    return nullptr;
}

} // namespace

ShaderSourceD3D11 GetSceneShaderSourceD3D11(rhi::ProgramId id, rhi::SceneSurface surface) {
    ShaderSourceD3D11 source = GetShaderSourceD3D11(id);
    if (const char* const pixel = SurfacePixelFile(id, surface)) {
        source.mPixel = Stage(pixel);
    }
    return source;
}

ShaderSourceD3D11 GetShaderSourceD3D11(rhi::ProgramId id) {
    switch (id) {
        case rhi::ProgramId::Scene3DColor:
            return {Stage("scene_color_vs.dxbc"), Stage("scene_ps.dxbc")};
        case rhi::ProgramId::Scene3DMesh:
            return {Stage("scene_mesh_vs.dxbc"), Stage("scene_ps.dxbc")};
        case rhi::ProgramId::Scene3DMeshColor:
            return {Stage("scene_mesh_color_vs.dxbc"), Stage("scene_ps.dxbc")};
        case rhi::ProgramId::Scene3DMeshAnimated:
            return {Stage("scene_mesh_anim_vs.dxbc"), Stage("scene_ps.dxbc")};
        case rhi::ProgramId::Scene3DMeshColorAnimated:
            return {Stage("scene_mesh_color_anim_vs.dxbc"), Stage("scene_ps.dxbc")};
        case rhi::ProgramId::Scene3DGColor:
            return {Stage("gbuf_color_vs.dxbc"), Stage("gbuf_ps.dxbc")};
        case rhi::ProgramId::Scene3DGMesh:
            return {Stage("gbuf_mesh_vs.dxbc"), Stage("gbuf_ps.dxbc")};
        case rhi::ProgramId::Scene3DGMeshColor:
            return {Stage("gbuf_mesh_color_vs.dxbc"), Stage("gbuf_ps.dxbc")};
        case rhi::ProgramId::Scene3DGMeshAnimated:
            return {Stage("gbuf_mesh_anim_vs.dxbc"), Stage("gbuf_ps.dxbc")};
        case rhi::ProgramId::Scene3DGMeshColorAnimated:
            return {Stage("gbuf_mesh_color_anim_vs.dxbc"), Stage("gbuf_ps.dxbc")};
        case rhi::ProgramId::Scene3DHColor:
            return {Stage("gbuf_color_vs.dxbc"), Stage("hdr_ps.dxbc")};
        case rhi::ProgramId::Scene3DHMesh:
            return {Stage("gbuf_mesh_vs.dxbc"), Stage("hdr_ps.dxbc")};
        case rhi::ProgramId::Scene3DHMeshColor:
            return {Stage("gbuf_mesh_color_vs.dxbc"), Stage("hdr_ps.dxbc")};
        case rhi::ProgramId::Scene3DHMeshAnimated:
            return {Stage("gbuf_mesh_anim_vs.dxbc"), Stage("hdr_ps.dxbc")};
        case rhi::ProgramId::Scene3DHMeshColorAnimated:
            return {Stage("gbuf_mesh_color_anim_vs.dxbc"), Stage("hdr_ps.dxbc")};
        case rhi::ProgramId::Scene3DDepth:
            return {Stage("scene_depth_vs.dxbc"), Stage("scene_depth_ps.dxbc")};
        case rhi::ProgramId::Frame:
            return {Stage("frame_vs.dxbc"), Stage("frame_ps.dxbc")};
        case rhi::ProgramId::FrameSharp:
            return {Stage("frame_vs.dxbc"), Stage("frame_sharp_ps.dxbc")};
        case rhi::ProgramId::Sprite2D:
            return {Stage("quad2d_vs.dxbc"), Stage("sprite2d_ps.dxbc")};
        case rhi::ProgramId::Color2D:
            return {Stage("quad2d_vs.dxbc"), Stage("color2d_ps.dxbc")};
        case rhi::ProgramId::Line2D:
            return {Stage("quad2d_vs.dxbc"), Stage("line2d_ps.dxbc")};
        case rhi::ProgramId::Sprite2DLinear:
            return {Stage("quad2d_vs.dxbc"), Stage("sprite2d_linear_ps.dxbc")};
        case rhi::ProgramId::Sprite2DPremultipliedLinear:
            return {Stage("quad2d_vs.dxbc"), Stage("sprite2d_premul_linear_ps.dxbc")};
        case rhi::ProgramId::Color2DLinear:
            return {Stage("quad2d_vs.dxbc"), Stage("color2d_linear_ps.dxbc")};
        case rhi::ProgramId::Line2DLinear:
            return {Stage("quad2d_vs.dxbc"), Stage("line2d_linear_ps.dxbc")};
        case rhi::ProgramId::RhiTestWrite:
            return {Stage("rhitest_vs.dxbc"), Stage("rhitest_write_ps.dxbc")};
        case rhi::ProgramId::RhiTestFar:
            return {Stage("rhitest_far_vs.dxbc"), Stage("rhitest_write_ps.dxbc")};
        case rhi::ProgramId::RhiTestRead:
            return {Stage("rhitest_vs.dxbc"), Stage("rhitest_read_ps.dxbc")};
        case rhi::ProgramId::RhiTestFetch:
            return {Stage("rhitest_vs.dxbc"), Stage("rhitest_fetch_ps.dxbc")};
        case rhi::ProgramId::DeferredImport:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_import_ps.dxbc")};
        case rhi::ProgramId::DeferredLight:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_light_ps.dxbc")};
        case rhi::ProgramId::DeferredResolve:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_resolve_ps.dxbc")};
        case rhi::ProgramId::DeferredDebug:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_debug_ps.dxbc")};
        case rhi::ProgramId::EnvProbeTransfer:
            return {Stage("deferred_vs.dxbc"), Stage("env_transfer_ps.dxbc")};
        case rhi::ProgramId::DeferredReflect:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_reflect_ps.dxbc")};
        case rhi::ProgramId::EnvProbeFilter:
            return {Stage("deferred_vs.dxbc"), Stage("env_filter_ps.dxbc")};
        case rhi::ProgramId::DeferredSsrSource:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_ssr_source_ps.dxbc")};
        case rhi::ProgramId::DeferredSsrTrace:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_ssr_trace_ps.dxbc")};
        case rhi::ProgramId::EnvProbeFarSplit:
            return {Stage("deferred_vs.dxbc"), Stage("env_far_split_ps.dxbc")};
        case rhi::ProgramId::EnvProbeFarFill:
            return {Stage("deferred_vs.dxbc"), Stage("env_far_fill_ps.dxbc")};
        case rhi::ProgramId::DeferredInteriorShadow:
            return {Stage("deferred_vs.dxbc"), Stage("deferred_interior_shadow_ps.dxbc")};
    }
    return {};
}
