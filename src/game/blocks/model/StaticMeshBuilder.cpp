#include "game/blocks/model/StaticMeshBuilder.h"

#include "core/Log.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/blocks/model/BlockModel7.h"
#include "game/blocks/model/ModelElement.h"
#include "game/world/GameModule.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/scene3d/SceneResources.h"

#include <algorithm>
#include <cstring>

namespace {

// Вершины прогона граней адресуются uint16 от начала прогона
constexpr uint32 kMaxRunVertices = 0xFFFF;

const uint8* StreamAt(const VertexStream& stream, uint32 index) {
    return static_cast<const uint8*>(stream.mData) + static_cast<size_t>(index) * stream.mStride;
}

// Треугольники грани списком: веер (0, i, i + 1), полоса с чередованием обхода
void AppendFaceTriangles(const Face& face, uint32 base, std::vector<uint16>& out) {
    const uint32 count = static_cast<uint32>(face.mVertsCount);
    if (count < 3) {
        return;
    }
    if (face.mFormat & Face::kStrip) {
        for (uint32 k = 0; k + 2 < count; ++k) {
            if (k & 1) {
                out.push_back(static_cast<uint16>(base + k + 1));
                out.push_back(static_cast<uint16>(base + k));
            } else {
                out.push_back(static_cast<uint16>(base + k));
                out.push_back(static_cast<uint16>(base + k + 1));
            }
            out.push_back(static_cast<uint16>(base + k + 2));
        }
        return;
    }
    for (uint32 i = 1; i + 1 < count; ++i) {
        out.push_back(static_cast<uint16>(base));
        out.push_back(static_cast<uint16>(base + i));
        out.push_back(static_cast<uint16>(base + i + 1));
    }
}

// Наборы UV, которые видит отрисовка: наборы цепочки материала, у которых есть поток
uint32 FaceVisibleUvs(const MeshPrimitiveData& prim) {
    return std::min<uint32>((static_cast<uint32>(prim.mFormat) >> 8) & 0xF, StaticUvStreams(prim));
}

// При showfacemode полосы детального пути красятся отдельно от вееров
bool SameRun(const Face& a, const Face& b) {
    const int16 split = gShowFaceMode ? (Face::kCullCCW | Face::kStrip) : Face::kCullCCW;
    return a.mMaterialId == b.mMaterialId && ((a.mFormat ^ b.mFormat) & split) == 0 && a.mDetailThreshold == b.mDetailThreshold &&
           (a.mPrimData.mProcessedA != nullptr) == (b.mPrimData.mProcessedA != nullptr) && FaceVisibleUvs(a.mPrimData) == FaceVisibleUvs(b.mPrimData);
}

} // namespace

uint32 StaticUvStreams(const MeshPrimitiveData& prim) {
    uint32 count = 0;
    while (prim.mStrideData && count < 4 && prim.mStrideData->mTexCoords[count].mData) {
        ++count;
    }
    return count;
}

scene3d::MeshLayout StaticMeshLayout(bool lit, uint32 uvStreams) {
    if (lit) {
        return uvStreams > 2 ? scene3d::MeshLayout::Lit4 : scene3d::MeshLayout::Lit2;
    }
    return uvStreams > 2 ? scene3d::MeshLayout::Color4 : scene3d::MeshLayout::Color2;
}

StaticMeshBuilder::StaticMeshBuilder(StaticMeshArena* arena, Material* materials)
    : mArena(arena), mMaterials(materials) {
}

int StaticMeshBuilder::Visit(BlockBase* block, void* context) {
    StaticMeshBuilder* const builder = static_cast<StaticMeshBuilder*>(context);
    switch (block->mType) {
        case BlockType::Model6: {
            BlockModel6* const mesh = static_cast<BlockModel6*>(block);
            builder->AddMesh(mesh->mVertices, &mesh->mPrimData);
            break;
        }
        case BlockType::Model7: {
            BlockModel7* const mesh = static_cast<BlockModel7*>(block);
            builder->AddMesh(mesh->mVertices, &mesh->mPrimData);
            break;
        }
        case BlockType::ModelElement:
            builder->AddElement(static_cast<ModelElement*>(block));
            break;
        default:
            break;
    }
    return -1;
}

// Вершины из потоков примитива: нормаль - при формате с нормалями, цвет - при
// формате с цветом (иначе белый), наборы UV без потока нулевые
bool StaticMeshBuilder::PackPrimitive(const MeshPrimitiveData& prim, scene3d::MeshLayout layout, std::vector<uint8>& out) const {
    const StridedVertexData* const data = prim.mStrideData;
    const uint32 count                  = prim.mVertsCount;
    if (!data || !data->mPosition.mData || count == 0) {
        return false;
    }
    const uint32 format   = static_cast<uint32>(prim.mFormat);
    const bool lit        = scene3d::MeshLayoutLit(layout);
    const uint32 stride   = scene3d::MeshLayoutStride(layout);
    const uint32 uvSets   = (layout == scene3d::MeshLayout::Lit4 || layout == scene3d::MeshLayout::Color4) ? 4 : 2;
    const uint32 uvOffset = lit ? 24 : 16;
    out.assign(static_cast<size_t>(count) * stride, 0);
    for (uint32 i = 0; i < count; ++i) {
        uint8* const vertex = out.data() + static_cast<size_t>(i) * stride;
        memcpy(vertex, StreamAt(data->mPosition, i), 12);
        if (lit) {
            if ((format & VERTEX_NORMAL) && data->mNormal.mData) {
                memcpy(vertex + 12, StreamAt(data->mNormal, i), 12);
            }
        } else {
            uint32 color = 0xFFFFFFFFu;
            if ((format & VERTEX_DIFFUSE) && data->mDiffuse.mData) {
                memcpy(&color, StreamAt(data->mDiffuse, i), 4);
            }
            memcpy(vertex + 12, &color, 4);
        }
        for (uint32 set = 0; set < uvSets; ++set) {
            if (data->mTexCoords[set].mData) {
                memcpy(vertex + uvOffset + 8 * set, StreamAt(data->mTexCoords[set], i), 8);
            }
        }
    }
    return true;
}

void StaticMeshBuilder::AddMesh(MeshVertex* vertices, MeshPrimitiveData* prim) {
    if (!prim->mStrideData) {
        return;
    }
    const scene3d::MeshLayout layout = StaticMeshLayout((prim->mFormat & VERTEX_NORMAL) != 0, StaticUvStreams(*prim));
    if (!PackPrimitive(*prim, layout, mVertices)) {
        return;
    }
    mArena->BeginMesh(static_cast<uint32>(mVertices.size()));
    prim->mStatic     = mArena->AddVertices(layout, mVertices.data(), prim->mVertsCount);
    mMeshes[vertices] = prim;
}

void StaticMeshBuilder::RankMaterial(int32 materialId) {
    mMaterials[materialId].mDrawRank = ++mRank;
}

void StaticMeshBuilder::AddElement(ModelElement* element) {
    if (element->mRenderFlag != ModelElement::kElementFaces) {
        RankMaterial(element->mMaterialId);
    }
    switch (element->mRenderFlag) {
        case ModelElement::kElementIndexed:
            AddIndexedElement(element);
            break;
        case ModelElement::kElementLit:
        case ModelElement::kElementBaked: {
            MeshPrimitiveData& prim = element->mPrimData;
            if (!prim.mStrideData) {
                break;
            }
            const scene3d::MeshLayout layout = StaticMeshLayout(prim.mProcessedA != nullptr, StaticUvStreams(prim));
            if (!PackPrimitive(prim, layout, mVertices)) {
                break;
            }
            mArena->BeginMesh(static_cast<uint32>(mVertices.size()));
            prim.mStatic          = mArena->AddVertices(layout, mVertices.data(), prim.mVertsCount);
            prim.mStatic.mUvCount = static_cast<uint8>(FaceVisibleUvs(prim));
            break;
        }
        case ModelElement::kElementFaces:
            AddFaceRuns(element);
            break;
        default:
            break;
    }
}

void StaticMeshBuilder::AddIndexedElement(ModelElement* element) {
    MeshPrimitiveData& prim = element->mPrimData;
    const auto found        = mMeshes.find(element->mVertices);
    if (found == mMeshes.end() || !prim.mIndices || prim.mVertsCount == 0) {
        return;
    }
    const StaticMeshRange& mesh = found->second->mStatic;
    prim.mStatic                = mesh;
    prim.mStatic.mUvCount       = static_cast<uint8>(std::min<uint32>((static_cast<uint32>(prim.mFormat) >> 8) & 0xF, StaticUvStreams(*found->second)));
    prim.mStatic.mFirstIndex    = mArena->AddIndices(mesh.mChunk, prim.mIndices, prim.mVertsCount);
    prim.mStatic.mIndexCount    = prim.mVertsCount;
}

// Подряд идущие грани с одним материалом, отсечением, порогом детализации,
// раскладкой и числом видимых наборов UV - один прогон: вершины граней подряд,
// треугольники в порядке граней и в обратном порядке граней (kDrawReverse)
void StaticMeshBuilder::AddFaceRuns(ModelElement* element) {
    const uint32 faceCount = static_cast<uint32>(element->mFacesCount);
    if (!element->mFaces || faceCount == 0) {
        return;
    }
    for (uint32 i = 0; i < faceCount; ++i) {
        const MeshPrimitiveData& prim = element->mFaces[i].mPrimData;
        if (!prim.mStrideData || (!prim.mProcessedA && !prim.mProcessedB)) {
            return;
        }
    }
    std::vector<ModelFaceRun> runs;
    std::vector<uint8> faceVertices;
    for (uint32 first = 0; first < faceCount;) {
        const Face& head = element->mFaces[first];
        uint32 end       = first;
        uint32 vertices  = 0;
        uint32 uvStreams = 0;
        while (end < faceCount && SameRun(head, element->mFaces[end]) && vertices + static_cast<uint32>(element->mFaces[end].mVertsCount) <= kMaxRunVertices) {
            vertices += static_cast<uint32>(element->mFaces[end].mVertsCount);
            uvStreams = std::max(uvStreams, StaticUvStreams(element->mFaces[end].mPrimData));
            ++end;
        }
        if (end == first) {
            // Вершины прогона адресуются 16-битными индексами: грань больше прогона не рисуется
            DebugLog("Static meshes: face with %d vertices skipped", head.mVertsCount);
            ++first;
            continue;
        }
        const scene3d::MeshLayout layout = StaticMeshLayout(head.mPrimData.mProcessedA != nullptr, uvStreams);
        const uint32 stride              = scene3d::MeshLayoutStride(layout);
        ModelFaceRun run;
        run.mFaceCount       = end - first;
        run.mFormat          = head.mFormat;
        run.mMaterialId      = head.mMaterialId;
        run.mDetailThreshold = head.mDetailThreshold;
        mVertices.clear();
        mIndices.clear();
        std::vector<uint32> faceBase;
        for (uint32 f = first; f < end; ++f) {
            const Face& face = element->mFaces[f];
            faceBase.push_back(static_cast<uint32>(mVertices.size() / stride));
            if (!PackPrimitive(face.mPrimData, layout, faceVertices)) {
                return;
            }
            mVertices.insert(mVertices.end(), faceVertices.begin(), faceVertices.end());
            if (face.mFormat & Face::kStrip) {
                ++run.mStripFaces;
                run.mStripTriangles += static_cast<uint32>(face.mVertsCount) - 2;
            }
        }
        for (uint32 f = first; f < end; ++f) {
            AppendFaceTriangles(element->mFaces[f], faceBase[f - first], mIndices);
        }
        const uint32 forwardCount = static_cast<uint32>(mIndices.size());
        for (uint32 f = end; f-- > first;) {
            AppendFaceTriangles(element->mFaces[f], faceBase[f - first], mIndices);
        }
        mArena->BeginMesh(static_cast<uint32>(mVertices.size()));
        run.mRange             = mArena->AddVertices(layout, mVertices.data(), vertices);
        run.mRange.mIndexCount = forwardCount;
        run.mRange.mUvCount    = static_cast<uint8>(FaceVisibleUvs(head.mPrimData));
        if (forwardCount != 0) {
            run.mRange.mFirstIndex = mArena->AddIndices(run.mRange.mChunk, mIndices.data(), static_cast<uint32>(mIndices.size()));
            run.mReverseFirstIndex = run.mRange.mFirstIndex + forwardCount;
        }
        runs.push_back(run);
        RankMaterial(run.mMaterialId);
        first = end;
    }
    element->mFaceRuns = std::move(runs);
}

static uint32 ReleaseFaces(ModelElement* element) {
    uint32 bytes           = 0;
    const uint32 faceCount = static_cast<uint32>(element->mFacesCount);
    for (uint32 i = 0; i < faceCount; ++i) {
        Face& face          = element->mFaces[i];
        const uint32 verts  = static_cast<uint32>(face.mVertsCount);
        const uint32 layers = (uint16)face.mTexLayers;
        bytes += face.mPrimData.ReleaseRenderCopies() + static_cast<uint32>(sizeof(uint32)) * verts;
        if (face.mTexU) {
            bytes += 2u * 4u * verts * layers;
        }
        if (face.mIntensities) {
            bytes += 4u * verts;
        }
        if (face.mNormals) {
            bytes += static_cast<uint32>(sizeof(Vector3)) * verts;
        }
    }
    bytes += static_cast<uint32>(sizeof(Face)) * faceCount;
    delete[] element->mFaces;
    element->mFaces = nullptr;
    return bytes;
}

// Нормали и доп. наборы UV вершин меша нужны только сборке; позиции вершин
// остаются: по ним кабина считает свой радиус
static uint32 ReleaseMeshSource(MeshVertex* vertices, int32 count, Vector3*& normals) {
    uint32 bytes = 0;
    if (normals) {
        bytes += static_cast<uint32>(sizeof(Vector3)) * static_cast<uint32>(count + 1);
        delete[] normals;
        normals = nullptr;
    }
    for (int32 i = 0; vertices && i < count; ++i) {
        MeshVertex& vertex = vertices[i];
        if (vertex.mExtraUVs) {
            bytes += 8u * static_cast<uint32>(vertex.mExtraUVCount);
            delete[] vertex.mExtraUVs;
            vertex.mExtraUVs     = nullptr;
            vertex.mExtraUVCount = 0;
        }
    }
    return bytes;
}

// Всё, что попало в арену, рисуется из неё: копии данных отрисовки и исходные
// данные граней после заливки никто не читает
static int ReleaseRenderCopies(BlockBase* block, void* context) {
    uint32& bytes = *static_cast<uint32*>(context);
    switch (block->mType) {
        case BlockType::Model6: {
            BlockModel6* const mesh = static_cast<BlockModel6*>(block);
            if (mesh->mPrimData.mStatic.IsValid()) {
                bytes += mesh->mPrimData.ReleaseRenderCopies();
                bytes += ReleaseMeshSource(mesh->mVertices, mesh->mVerticesCount, mesh->mVertexNormals);
            }
            break;
        }
        case BlockType::Model7: {
            BlockModel7* const mesh = static_cast<BlockModel7*>(block);
            if (mesh->mPrimData.mStatic.IsValid()) {
                bytes += mesh->mPrimData.ReleaseRenderCopies();
                bytes += ReleaseMeshSource(mesh->mVertices, mesh->mVerticesCount, mesh->mVertexNormals);
            }
            break;
        }
        case BlockType::ModelElement: {
            ModelElement* const element = static_cast<ModelElement*>(block);
            if (element->mPrimData.mStatic.IsValid()) {
                bytes += element->mPrimData.ReleaseRenderCopies();
            }
            if (!element->mFaceRuns.empty() && element->mFaces) {
                bytes += ReleaseFaces(element);
            }
            break;
        }
        default:
            break;
    }
    return -1;
}

void BuildModuleStaticMeshes(GameModule* module) {
    StaticMeshArena* const arena = new StaticMeshArena;
    StaticMeshBuilder builder(arena, module->mMaterials);
    module->TraverseTree(StaticMeshBuilder::Visit, &builder);
    arena->MarkBuilt();
    arena->SetCopiesRelease([module] {
        uint32 released = 0;
        module->TraverseTree(ReleaseRenderCopies, &released);
        DebugLog("Static meshes %s: uploaded on draw, released %u KB", module->mModuleName, released / 1024);
    });
    module->mStaticMeshes = arena;
    UploadModuleStaticMeshes(module);
}

void UploadModuleStaticMeshes(GameModule* module) {
    if (!module || !module->mStaticMeshes || !gSceneResources.IsDeviceThread() || module->mStaticMeshes->IsUploaded()) {
        return;
    }
    StaticMeshArena* const arena = module->mStaticMeshes;
    arena->Upload();
    uint32 released = 0;
    if (arena->TakeCopiesPending()) {
        module->TraverseTree(ReleaseRenderCopies, &released);
    }
    DebugLog("Static meshes %s: %u chunks, vertices %u KB, indices %u KB, released %u KB", module->mModuleName, arena->GetChunkCount(), arena->GetVertexBytes() / 1024, arena->GetIndexBytes() / 1024, released / 1024);
}

void ReleaseDrawUploadedCopies() {
    gSceneResources.VisitArenasWithPendingCopies([](StaticMeshArena& arena) { arena.ReleaseCopies(); });
}
