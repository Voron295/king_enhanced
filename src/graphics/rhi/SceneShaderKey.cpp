#include "graphics/rhi/SceneShaderKey.h"

#include <cstdio>

namespace rhi {

namespace {

enum StageField : uint32 {
    kFieldColorOp,
    kFieldColorArg1,
    kFieldColorArg2,
    kFieldAlphaOp,
    kFieldAlphaArg1,
    kFieldAlphaArg2,
    kFieldUv,
    kFieldTex,
    kFieldCount,
};

struct FieldInfo {
    const char* mName;
    uint32 mShift;
    uint32 mMask;
};

const FieldInfo kFields[kFieldCount] = {
    {"COLOR_OP", 0, 0x1F},
    {"COLOR_ARG1", 5, 0x3},
    {"COLOR_ARG2", 7, 0x3},
    {"ALPHA_OP", 9, 0x1F},
    {"ALPHA_ARG1", 14, 0x3},
    {"ALPHA_ARG2", 16, 0x3},
    {"UV", 18, 0x3},
    {"TEX", 20, 0x3},
};

// Коды старого API, которые различает программа; прочие оставляют результат прошлой стадии
constexpr int32 kOpSelectArg1   = 2;
constexpr int32 kOpSelectArg2   = 3;
constexpr int32 kOpModulate     = 4;
constexpr int32 kOpModulate2x   = 5;
constexpr int32 kOpAdd          = 7;
constexpr int32 kOpBlendTexture = 13;
constexpr int32 kOpBlendFactor  = 14;
constexpr int32 kOpBlendCurrent = 16;
constexpr int32 kOpBumpEnvMap   = 22;

constexpr uint32 kArgDiffuse = 0;
constexpr uint32 kArgCurrent = 1;
constexpr uint32 kArgTexture = 2;
constexpr uint32 kArgFactor  = 3;

// Поле TEX: текстура с цветовым ключом
constexpr uint32 kTexKeyed = 2;

uint32 NormalizeOp(int32 op, bool color) {
    switch (op) {
        case kOpSelectArg1:
        case kOpSelectArg2:
        case kOpModulate:
        case kOpModulate2x:
        case kOpAdd:
        case kOpBlendTexture:
        case kOpBlendFactor:
        case kOpBlendCurrent:
            return static_cast<uint32>(op);
        case kOpBumpEnvMap:
            return color ? static_cast<uint32>(op) : 0;
        default:
            return 0;
    }
}

bool UsesArg1(uint32 op) {
    return op != 0 && op != kOpSelectArg2 && op != kOpBumpEnvMap;
}

bool UsesArg2(uint32 op) {
    return op != 0 && op != kOpSelectArg1 && op != kOpBumpEnvMap;
}

// Модификаторы аргумента в старших битах программа не читает
uint32 NormalizeArg(int32 arg) {
    const uint32 source = static_cast<uint32>(arg) & 15;
    if (source == kArgDiffuse || source == kArgTexture || source == kArgFactor) {
        return source;
    }
    return kArgCurrent;
}

uint32 Field(uint32 stage, StageField field) {
    return (stage >> kFields[field].mShift) & kFields[field].mMask;
}

uint32 PackStage(const uint32* values) {
    uint32 stage = 0;
    for (uint32 i = 0; i < kFieldCount; ++i) {
        stage |= (values[i] & kFields[i].mMask) << kFields[i].mShift;
    }
    return stage;
}

template <typename Visit>
void ForEachDefine(const SceneShaderKey& key, Visit visit) {
    visit("STAGES", key.StageCount());
    visit("ALPHA_TEST", (key.mFlags & kSceneAlphaTest) ? 1u : 0u);
    visit("FOG", (key.mFlags & kSceneFog) ? 1u : 0u);
    visit("SPECULAR", (key.mFlags & kSceneSpecular) ? 1u : 0u);
    for (uint32 stage = 0; stage < kSceneStages; ++stage) {
        for (uint32 field = 0; field < kFieldCount; ++field) {
            char name[32];
            snprintf(name, sizeof(name), "S%u_%s", stage, kFields[field].mName);
            visit(name, Field(key.mStages[stage], static_cast<StageField>(field)));
        }
    }
    visit("BACKDROP", (key.mFlags & kSceneBackdrop) ? 1u : 0u);
}

} // namespace

size_t SceneShaderKeyHash::operator()(const SceneShaderKey& key) const {
    uint64 hash = 0xCBF29CE484222325ull;
    for (uint32 stage : key.mStages) {
        hash = (hash ^ stage) * 0x100000001B3ull;
    }
    hash = (hash ^ key.mFlags) * 0x100000001B3ull;
    return static_cast<size_t>(hash ^ (hash >> 32));
}

ProgramId SceneProgramId(const SceneShaderKey& key) {
    const bool animated = (key.mFlags & kSceneUvAnimated) != 0;
    if (key.mFlags & kSceneForwardHdr) {
        switch (key.mFlags & kSceneVertexMask) {
            case kSceneVertexMesh:
                return animated ? ProgramId::Scene3DHMeshAnimated : ProgramId::Scene3DHMesh;
            case kSceneVertexMeshColor:
                return animated ? ProgramId::Scene3DHMeshColorAnimated : ProgramId::Scene3DHMeshColor;
            default:
                return ProgramId::Scene3DHColor;
        }
    }
    if (key.mFlags & kSceneGBuffer) {
        switch (key.mFlags & kSceneVertexMask) {
            case kSceneVertexMesh:
                return animated ? ProgramId::Scene3DGMeshAnimated : ProgramId::Scene3DGMesh;
            case kSceneVertexMeshColor:
                return animated ? ProgramId::Scene3DGMeshColorAnimated : ProgramId::Scene3DGMeshColor;
            default:
                return ProgramId::Scene3DGColor;
        }
    }
    switch (key.mFlags & kSceneVertexMask) {
        case kSceneVertexMesh:
            return animated ? ProgramId::Scene3DMeshAnimated : ProgramId::Scene3DMesh;
        case kSceneVertexMeshColor:
            return animated ? ProgramId::Scene3DMeshColorAnimated : ProgramId::Scene3DMeshColor;
        default:
            return ProgramId::Scene3DColor;
    }
}

SceneSurface SceneSurfaceOf(const SceneShaderKey& key) {
    if (key.mFlags & kSceneWater) {
        return (key.mFlags & (kSceneGBuffer | kSceneForwardHdr)) != 0 ? SceneSurface::Water : SceneSurface::Plain;
    }
    if (key.mFlags & kScenePuddles) {
        return (key.mFlags & kSceneGBuffer) != 0 ? SceneSurface::Puddles : SceneSurface::Plain;
    }
    return SceneSurface::Plain;
}

SceneShaderKey MakeSceneShaderKey(const SceneMaterialConstants& material, bool vertexSpecular) {
    SceneShaderKey key;
    uint32 count = 0;
    for (uint32 stage = 0; stage < kSceneStages && material.stageOp[stage][0] > 1; ++stage, ++count) {
        const int32* const op  = material.stageOp[stage];
        const int32* const arg = material.stageArg[stage];
        uint32 values[kFieldCount] {};
        values[kFieldColorOp]   = NormalizeOp(op[0], true);
        values[kFieldColorArg1] = UsesArg1(values[kFieldColorOp]) ? NormalizeArg(op[1]) : 0;
        values[kFieldColorArg2] = UsesArg2(values[kFieldColorOp]) ? NormalizeArg(op[2]) : 0;
        values[kFieldAlphaOp]   = NormalizeOp(op[3], false);
        values[kFieldAlphaArg1] = UsesArg1(values[kFieldAlphaOp]) ? NormalizeArg(arg[0]) : 0;
        values[kFieldAlphaArg2] = UsesArg2(values[kFieldAlphaOp]) ? NormalizeArg(arg[1]) : 0;
        const uint32 texture    = (arg[3] == 1 || arg[3] == 2) ? static_cast<uint32>(arg[3]) : 0;
        // Без текстуры стадия читает белый цвет, координаты ей не нужны
        const bool texelRead = values[kFieldColorArg1] == kArgTexture || values[kFieldColorArg2] == kArgTexture || values[kFieldAlphaArg1] == kArgTexture ||
                               values[kFieldAlphaArg2] == kArgTexture || values[kFieldColorOp] == kOpBlendTexture || values[kFieldAlphaOp] == kOpBlendTexture ||
                               values[kFieldColorOp] == kOpBumpEnvMap || texture == 2;
        if (texture != 0 && texelRead) {
            values[kFieldTex] = texture;
            values[kFieldUv]  = (arg[2] >= 1 && arg[2] <= 3) ? static_cast<uint32>(arg[2]) : 0;
        }
        key.mStages[stage] = PackStage(values);
    }
    key.mFlags = count;
    if (material.flags[2] != 0) {
        key.mFlags |= kSceneAlphaTest;
    }
    if (material.params[1] != 0.0f) {
        key.mFlags |= kSceneFog;
    }
    // С освещением без блика вершинная стадия даёт нулевой блик
    const bool specular = material.flags[0] != 0 ? material.flags[1] != 0 : vertexSpecular;
    if (specular) {
        key.mFlags |= kSceneSpecular;
    }
    if ((material.flags[3] & kSceneBackdropStage) != 0 && count > 1) {
        key.mFlags |= kSceneBackdrop;
    }
    return key;
}

std::string SceneShaderDefines(const SceneShaderKey& key) {
    std::string out;
    uint32 id = 0;
    ForEachDefine(key, [&](const char*, uint32 value) {
        char line[64];
        snprintf(line, sizeof(line), "#define SPIRV_CROSS_CONSTANT_ID_%u %u\n", id++, value);
        out += line;
    });
    return out;
}

bool SceneUsesDiscard(const SceneShaderKey& key) {
    if (key.mFlags & kSceneAlphaTest) {
        return true;
    }
    for (uint32 stage = 0; stage < key.StageCount() && stage < kSceneStages; ++stage) {
        if (Field(key.mStages[stage], kFieldTex) == kTexKeyed) {
            return true;
        }
    }
    return false;
}

std::string SceneShaderKeyText(const SceneShaderKey& key) {
    std::string out;
    ForEachDefine(key, [&](const char* name, uint32 value) {
        if (value == 0 && out.size() != 0) {
            return;
        }
        char item[64];
        snprintf(item, sizeof(item), "%s%s=%u", out.empty() ? "" : " ", name, value);
        out += item;
    });
    return out;
}

} // namespace rhi
