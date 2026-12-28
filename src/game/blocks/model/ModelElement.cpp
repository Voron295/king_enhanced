#include "game/blocks/model/ModelElement.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/ModelInstanceState.h"
#include "game/blocks/model/StaticMeshBuilder.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>

// 0x5F14F0; для файлового типа 35 диспетчер после ctor ставит mRenderFlag = 1
ModelElement::ModelElement(const char* name, int16 renderFlag)
    : BlockBase(name, BlockType::ModelElement) {
    mVertices   = nullptr;
    mFacesCount = 0;
    mFaces      = nullptr;
    mRenderFlag = renderFlag;
    mMaterialId = 0;
}

// 0x5F14D0. mVertices не освобождается - им владеет родительский меш-контейнер
ModelElement::~ModelElement() {
    delete[] mFaces;
}

// 0x5F0890
// Формат: bounding-сфера, [для типа 35: режим (1 -> 2 в HW) + id материала],
// число граней; далее либо запекание плоского индексного списка (режим 3 при
// наличии D3D-девайса: на треугольник 32 байта = 20 отбрасываемых + 3 int32
// индекса), либо массив Face.
// data1 = вершины родителя, data2 = нормали родителя
int ModelElement::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    if (mRenderFlag) {
        int16 flag  = (int16)ReadIntFromFile(f);
        mRenderFlag = flag;
        if (flag == kElementLit && !(gRenderStateFlags & kRenderIntensity)) {
            mRenderFlag = kElementBaked;
        }
        mMaterialId = ReadIntFromFile(f);
    }

    const int32 count = ReadIntFromFile(f);
    if (count < 0) {
        DebugLog("ModelElement %s: negative face count %d", mName ? mName : "", count);
        return 0;
    }
    mFacesCount = count;
    mVertices   = (MeshVertex*)data1;

    if (mRenderFlag == kElementIndexed) {
        // Индексы запекаются сразу в кэш примитива, Face не создаются
        mFaces                  = nullptr;
        const uint32 indexCount = 3u * static_cast<uint32>(count);
        mPrimData.mIndices      = new uint16[indexCount];

        bool fits = true;
        uint8 rec[32];
        for (uint32 i = 0; i < indexCount; i += 3) {
            fread(rec, 1, 0x14, f); // 20 байт данных - отбрасываются
            fread(rec, 1, 0x0C, f); // 3 x int32 индекса
            for (uint32 k = 0; k < 3; ++k) {
                uint32 index;
                memcpy(&index, rec + 4 * k, sizeof(index));
                fits                      = fits && index <= 0xFFFF;
                mPrimData.mIndices[i + k] = static_cast<uint16>(index);
            }
        }
        // Индексы меша 16-битные: элемент с вершинами дальше 65535-й не рисуется
        if (!fits) {
            DebugLog("ModelElement %s: vertex index above 65535, element dropped", mName ? mName : "");
            delete[] mPrimData.mIndices;
            mPrimData.mIndices = nullptr;
            return 1;
        }
        mPrimData.mVertsCount = indexCount;
        return 1;
    }

    mFaces = new Face[count];

    for (int32 i = 0; i < count; ++i) {
        if (!mFaces[i].ReadFromFile(f, mVertices, (Vector3*)data2)) {
            return 0;
        }
    }
    return 1;
}

static void CountDraws(ModelStats& stats, uint32 path, uint32 count, int32 chainFlags, bool faded, bool cullCcw) {
    rhi::MeshDrawCounters& draws = stats.mDraws;
    draws.mDraws[path] += count;
    draws.mAnimated += (chainFlags & (MATERIAL_MOVE | MATERIAL_HAS_ROTATION | MATERIAL_ENV)) ? count : 0;
    draws.mFaded += faded ? count : 0;
    draws.mBump += (chainFlags & MATERIAL_HAS_BUMP) ? count : 0;
    draws.mCullCcw += cullCcw ? count : 0;
}

// 0x5F15E0
template <class Visit>
void ModelElement::VisitPieces(int renderFlags, Material* materials, int32 paint, int32 detailPercent, uint8 fadeAlpha, ModelStats& stats, const ModelFaceRun* forcedRun, Visit visit) const {
    const bool faded = fadeAlpha != 0xFF;
    ModelPiece piece;
    piece.mBounds = &mPos;
    if (mRenderFlag != kElementFaces) {
        const StaticMeshRange& range = mPrimData.mStatic;
        if (!range.IsValid()) {
            return;
        }
        const bool indexed = mRenderFlag == kElementIndexed;
        piece.mRange       = &range;
        piece.mMaterial    = &materials[mMaterialId];
        piece.mFirstIndex  = indexed ? range.mFirstIndex : 0;
        piece.mIndexCount  = indexed ? range.mIndexCount : 0;
        piece.mUvCount     = range.mUvCount;
        piece.mPainted     = GetPaintedMaterial(materials, piece.mMaterial, paint);
        piece.mAnimated    = true;
        if (gShowFaceMode) {
            piece.mShowFace = indexed ? Renderer::kShowFaceBlue : Renderer::kShowFaceGreen;
        }
        const uint32 kind = (indexed ? 4u : 0u) + (scene3d::MeshLayoutLit(range.mLayout) ? 2u : 0u) + (piece.mMaterial->mFlags & MATERIAL_HAS_TEXTURE);
        stats.mElementFaces[kind] += mFacesCount;
        ++stats.mElements;
        CountDraws(stats, indexed ? rhi::kMeshPathIndexed : rhi::kMeshPathElement, 1, GetMaterialChainFlags(materials, piece.mMaterial), faded, false);
        visit(piece);
        return;
    }

    // Прогоны граней: настройка материала и упрощённый путь - как у одной грани прогона
    stats.mRunFaces += mFacesCount;
    const bool reverse   = (renderFlags & kDrawReverse) != 0;
    piece.mFaceAnimation = true;
    for (size_t i = 0; i < mFaceRuns.size(); ++i) {
        const ModelFaceRun& run = forcedRun ? *forcedRun : mFaceRuns[reverse ? mFaceRuns.size() - 1 - i : i];
        Material* const mat     = &materials[run.mMaterialId];
        const bool lit          = (run.mFormat & Face::kLit) && (gRenderStateFlags & kRenderIntensity);
        const bool detailed     = (mat->mFlags & MATERIAL_HAS_TEXTURE) && (run.mDetailThreshold < 0 || detailPercent < run.mDetailThreshold);
        const bool cullCcw      = (run.mFormat & Face::kCullCCW) != 0;
        CountDraws(stats, detailed ? rhi::kMeshPathFace : rhi::kMeshPathFaceFlat, run.mFaceCount, GetMaterialChainFlags(materials, mat), faded, cullCcw);
        stats.mStripTriangles[detailed ? 1 : 0] += run.mStripTriangles;
        stats.mStrips += run.mStripFaces;
        // Вершин для другого вида освещения у прогона нет
        if (run.mRange.mIndexCount == 0 || scene3d::MeshLayoutLit(run.mRange.mLayout) != lit) {
            continue;
        }
        piece.mRange          = &run.mRange;
        piece.mMaterial       = mat;
        piece.mPainted        = GetPaintedMaterial(materials, mat, paint);
        piece.mFirstIndex     = reverse ? run.mReverseFirstIndex : run.mRange.mFirstIndex;
        piece.mIndexCount     = run.mRange.mIndexCount;
        piece.mUvCount        = detailed ? run.mRange.mUvCount : 1;
        piece.mVertexSpecular = !detailed && !lit;
        piece.mAnimated       = detailed;
        piece.mReverseCull    = cullCcw;
        // Полосы отдельно от вееров: showfacemode не смешивает их в прогоне
        piece.mShowFace = (detailed && (run.mFormat & Face::kStrip) && gShowFaceMode) ? Renderer::kShowFaceRed : Renderer::kShowFaceOff;
        visit(piece);
    }
}

// 0x5F16E0
int ModelElement::Render(int renderFlags, Renderer* renderer) {
    if (!gModelRenderEnabled) {
        return 0;
    }
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    if (!renderer->IsPointVisible(&mPos)) {
        return 0;
    }
    ModelStats stats;
    VisitPieces(renderFlags, renderer->mMaterials, renderer->GetPaint(), renderer->GetView().mDetailPercent, renderer->GetFadeAlpha(), stats, nullptr, [renderer](const ModelPiece& piece) { renderer->DrawPiece(piece); });
    renderer->CountModels(stats);
    return 1;
}

bool ModelElement::CanCollectModel(BlockContainer& model) {
    if (!model.mModule) {
        return false;
    }
    for (const BlockBase* child = model.GetSubBlockAt(0); child; child = static_cast<const BlockBase*>(child->mNext)) {
        if (child->mType != BlockType::ModelElement) {
            return false;
        }
    }
    return true;
}

void ModelElement::CollectModel(BlockContainer& model, int renderFlags, bool inside, RenderCollector& collector) {
    if (!gModelRenderEnabled) {
        return;
    }
    Material* const materials             = model.mModule->mMaterials;
    const ModelInstanceState* const state = collector.GetInstanceState();
    const int32 paint                     = state ? state->GetPaint() : 0;
    collector.BeginModel(&model, materials);
    model.VisitChildren(0, renderFlags, [&](BlockBase* child) {
        ModelElement* const element = static_cast<ModelElement*>(child);
        collector.CountBlockVisit();
        if (!element->IsRenderable() || (!inside && !collector.IsPointVisible(&element->mPos))) {
            return;
        }
        element->VisitPieces(renderFlags, materials, paint, collector.GetView().mDetailPercent, collector.GetFadeAlpha(), collector.EditModelStats(), collector.GetForcedRun(element), [&collector](const ModelPiece& piece) { collector.AddPiece(piece); });
    });
    collector.EndModel();
}

// 0x5E64C0 - сфера одной грани: центроид вершин грани и максимальный радиус. При нуле вершин деление 0/0
// даёт NaN (вызыватель проверяет mFacesCount)
static void FaceBoundingSphere(Face& face, BoundSphere& out, MeshVertex* verts) {
    Vector3 c {};
    for (int32 i = 0; i < face.mVertsCount; ++i) {
        const Vector3& p = verts[face.mIndices[i]].mPos;
        c.x += p.x;
        c.y += p.y;
        c.z += p.z;
    }
    c.x /= face.mVertsCount;
    c.y /= face.mVertsCount;
    c.z /= face.mVertsCount;

    float maxR = 0.0f;
    for (int32 i = 0; i < face.mVertsCount; ++i) {
        const Vector3& p = verts[face.mIndices[i]].mPos;
        Vector3 d {c.x - p.x, c.y - p.y, c.z - p.z};
        float r = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (r > maxR) {
            maxR = r;
        }
    }
    out.center = c;
    out.radius = maxR;
}

// 0x5F0A40 - сфера по грани 0, затем последовательное слияние со сферами
// остальных граней (порядок слияния влияет на результат - merge наивный)
void ModelElement::UpdateBoundingSphere() {
    // Грани освобождаются после сборки статических мешей
    if (!mFacesCount || !mFaces) {
        return;
    }

    FaceBoundingSphere(mFaces[0], mPos, mVertices);
    for (int32 i = 1; i < mFacesCount; ++i) {
        BoundSphere s {};
        FaceBoundingSphere(mFaces[i], s, mVertices);
        mPos.MergeBoundingSphere(s);
    }
}

// Собирает per-face буферы (3 вершины на грань) в единый буфер элемента:
// вершины -> elemVerts (стрид 32), доп. UV -> mPrimData.mUVSets (стрид 8,
// fc слоев/вершина), env/spec-поток -> mPrimData.mAnimSourceUVs (стрид 8, fc+1
// слотов/вершина: слот 0 - основной UV, далее слои). useA выбирает
// per-face буфер mProcessedA (flag 1) или mProcessedB (flag 2)
static void GatherFaces(ModelElement* self, uint8* elemVerts, bool useA, bool needEnv) {
    uint8 fc       = self->mPrimData.mUVSetCount;
    uint8* elemUV  = (uint8*)self->mPrimData.mUVSets;
    uint8* elemEnv = (uint8*)self->mPrimData.mAnimSourceUVs;

    for (int32 j = 0; j < self->mFacesCount; ++j) {
        MeshPrimitiveData& fp = self->mFaces[j].mPrimData;
        uint8* faceVerts      = (uint8*)(useA ? fp.mProcessedA : fp.mProcessedB);
        uint8* faceUV         = (uint8*)fp.mUVSets;

        for (int32 local = 0; local < 3; ++local) {
            int32 e = 3 * j + local;
            memcpy(elemVerts + e * 32, faceVerts + local * 32, 32);
            if (needEnv) {
                // Основной UV грани (+24/+28) -> слот 0 env-потока
                MeshUV* slot0 = (MeshUV*)(elemEnv + 8 * (e * (fc + 1)));
                slot0->u      = *(float*)(faceVerts + local * 32 + 24);
                slot0->v      = *(float*)(faceVerts + local * 32 + 28);
            }
        }

        for (int32 local = 0; local < 3; ++local) {
            int32 e = 3 * j + local;
            for (int32 m = 0; m < fc; ++m) {
                MeshUV* dst = (MeshUV*)(elemUV + 8 * (e * fc + m));
                *dst        = *(MeshUV*)(faceUV + 8 * (local * fc + m));
                if (needEnv) {
                    // Слои -> слоты 1..fc env-потока
                    *(MeshUV*)(elemEnv + 8 * (e * (fc + 1) + m + 1)) = *dst;
                }
            }
        }
    }
}

// 0x5F0AD0
void ModelElement::BuildRenderData(RenderBuildContext* ctx) {
    Material* materials    = ctx->mMaterials;
    const RGB* basePalette = ctx->mBasePalette;
    if (mFacesCount == 0) {
        return;
    }
    // Грани освобождаются первой сборкой (Lit/Baked) или заливкой в арену:
    // повторно собирать не из чего
    if (!mFaces && mRenderFlag != kElementIndexed) {
        assert(!"ModelElement::BuildRenderData: faces already released");
        return;
    }

    if (mRenderFlag != kElementIndexed) {
        // Обычный меш: запечь каждую грань в собственный кэш
        for (int32 i = 0; i < mFacesCount; ++i) {
            mFaces[i].BuildRenderData(mVertices, materials, basePalette);
        }
    } else if (ctx->mMode == kMeshIntensity) {
        // Индексированный: перекрасить вершины родителя цветом материала *
        // запеченной интенсивностью вершины
        Material& mat  = materials[mMaterialId];
        float alpha    = (mat.mFlags & MATERIAL_IS_TRANSPARENT) ? 1.0f - mat.mTransparency : 1.0f;
        const RGB& rgb = basePalette[mat.mColorId];
        float cr, cg, cb;
        if (mat.mFlags & MATERIAL_HAS_TEXTURE) {
            cr = cg = cb = 1.0f;
        } else {
            cr = rgb.r / 255.0f;
            cg = rgb.g / 255.0f;
            cb = rgb.b / 255.0f;
        }
        for (int32 i = 0; i < ctx->mVertexCount; ++i) {
            float* rec    = &ctx->mVertexColors[i].x;
            float I       = *rec;
            *(uint32*)rec = PackD3DColor(alpha, cr * I, cg * I, cb * I);
        }
    }

    // Нужен ли env/spec-поток: цепочка материала содержит ENV|ROTATION|MOVE
    bool needEnv = false;
    for (Material* mat = &materials[mMaterialId];;) {
        if (mat->mFlags & (MATERIAL_ENV | MATERIAL_HAS_ROTATION | MATERIAL_MOVE)) {
            needEnv = true;
        }
        if (mat->mInternalId < 0) {
            break;
        }
        mat = &materials[mat->mInternalId];
    }

    if (mRenderFlag == kElementLit || mRenderFlag == kElementBaked) {
        const uint32 elemVertCount = 3u * static_cast<uint32>(mFacesCount);
        mPrimData.mVertsCount      = elemVertCount;
        void* buf                  = new char[32 * static_cast<size_t>(elemVertCount)];
        if (mRenderFlag == kElementLit) {
            mPrimData.mProcessedA = buf;
        } else {
            mPrimData.mProcessedB = buf;
        }
        uint8 extra           = mFaces[0].mPrimData.mUVSetCount;
        mPrimData.mUVSetCount = extra;
        if (extra) {
            mPrimData.mUVSets = new char[8 * static_cast<size_t>(elemVertCount) * extra];
        }
        if (needEnv) {
            mPrimData.mAnimSourceUVs = new char[8 * static_cast<size_t>(elemVertCount) * (extra + 1)];
        }
        GatherFaces(this, (uint8*)buf, mRenderFlag == kElementLit, needEnv);

        // CPU-данные граней больше не нужны
        delete[] mFaces;
        mFaces = nullptr;
    }

    if (mRenderFlag) {
        mPrimData.BuildStridedData(materials, mMaterialId);
    }
}
