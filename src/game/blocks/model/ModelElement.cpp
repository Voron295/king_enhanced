#include "game/blocks/model/ModelElement.h"

#include "core/Log.h"
#include "game/blocks/model/StaticMeshBuilder.h"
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

// 0x5F15E0 - отрисовка элемента: материал и вершины из арены модуля. Индексный элемент рисует вершины
// меша-родителя (gPrimData, публикация BlockModel6/7) своими индексами, склеенный - свои вершины
static void DrawMeshPrimitive(Renderer* data, MeshPrimitiveData* prim, Material* mat, bool indexed) {
    if (indexed) {
        if (!gPrimData) {
            return;
        }
        data->CountMeshDraw(rhi::kMeshPathIndexed, mat, false);
        const int32 lit = (gPrimData->mFormat >> 4) & 1;
        // Индексы - в куске арены меша-родителя, относительно его начала
        const StaticMeshRange& mesh  = gPrimData->mStatic;
        const StaticMeshRange& range = prim->mStatic;
        if (!range.IsValid() || !mesh.IsValid() || range.mArena != mesh.mArena || range.mChunk != mesh.mChunk || range.mBaseVertex != mesh.mBaseVertex || !data->CanDrawStatic(mesh, lit != 0)) {
            return;
        }
        if (data->PrepareStaticMaterial(mat, lit, gShowFaceMode ? Renderer::kShowFaceBlue : 0, 0)) {
            data->DrawStatic(mesh, range.mFirstIndex, range.mIndexCount, range.mUvCount, false, mat, false);
        }
        return;
    }

    data->CountMeshDraw(rhi::kMeshPathElement, mat, false);
    const StaticMeshRange& range = prim->mStatic;
    const bool lit               = scene3d::MeshLayoutLit(range.mLayout);
    if (!range.IsValid() || !data->CanDrawStatic(range, lit)) {
        return;
    }
    if (data->PrepareStaticMaterial(mat, lit ? 1 : 0, gShowFaceMode ? Renderer::kShowFaceGreen : 0, 0)) {
        data->DrawStatic(range, 0, 0, range.mUvCount, false, mat, false);
    }
}

// Прогон граней одной отрисовкой из арены: те же настройка материала,
// отсечение и статистика, что у детального и упрощённого пути на каждой грани
// прогона. При showfacemode прогоны не смешивают полосы с веерами (полосы красные)
static void RenderFaceRun(Renderer* data, const ModelElement::FaceRun& run, bool reverse) {
    Material* mat       = &data->mMaterials[run.mMaterialId];
    const bool lit      = (run.mFormat & Face::kLit) && (gRenderStateFlags & kRenderIntensity);
    const bool detailed = (mat->mFlags & MATERIAL_HAS_TEXTURE) && (run.mDetailThreshold < 0 || data->mDetailPercent < run.mDetailThreshold);
    if (!data->mSurface->GetPalette() || !data->CanDrawStatic(run.mRange, scene3d::MeshLayoutLit(run.mRange.mLayout))) {
        return;
    }
    const bool cullCcw = (run.mFormat & Face::kCullCCW) != 0;
    for (uint32 i = 0; i < run.mFaceCount; ++i) {
        data->CountMeshDraw(detailed ? rhi::kMeshPathFace : rhi::kMeshPathFaceFlat, mat, cullCcw);
    }
    const int32 showFace = (detailed && (run.mFormat & Face::kStrip) && gShowFaceMode) ? Renderer::kShowFaceRed : Renderer::kShowFaceOff;
    const bool prepared  = data->PrepareStaticMaterial(mat, lit ? 1 : 0, showFace, 0);
    // Упрощённый путь рисует вершины грани своего вида освещения, у другого вида их нет
    const bool drawn = detailed || scene3d::MeshLayoutLit(run.mRange.mLayout) == lit;
    if (prepared && drawn && run.mRange.mIndexCount != 0) {
        const uint32 first = reverse ? run.mReverseFirstIndex : run.mRange.mFirstIndex;
        data->DrawStatic(run.mRange, first, run.mRange.mIndexCount, detailed ? run.mRange.mUvCount : 1, !detailed && !lit, detailed ? mat : nullptr, true, cullCcw);
    }
    data->mStatStripFaces[detailed ? 1 : 0] += run.mStripTriangles;
    data->mStatStripFaces[8] += run.mStripFaces;
}

// 0x5F16E0 - элемент или прогоны граней из арены модуля + статистика
// mStatHwFaces[по типу]/mStatHwMeshes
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
    if (!mPaintedLamps.empty()) {
        gPaintedLamps.NoteDrawn(*this, *renderer);
    }

    Material* mat = &renderer->mMaterials[mMaterialId];
    int statIdx   = mat->mFlags & MATERIAL_HAS_TEXTURE;
    int batch     = 1;
    switch (mRenderFlag) {
        case kElementLit:
            statIdx += 2;
            break;
        case kElementBaked:
            break;
        case kElementIndexed:
            if (gPrimNormalMode != kMeshVertexColors && gPrimNormalMode != kMeshIntensity && gPrimNormalMode != kMeshNormals) {
                LogError("object is not indexed");
            }
            if (!gPrimData) {
                LogError("__hvobj==NULL");
            }
            statIdx += gPrimData->mProcessedB ? 4 : 6;
            break;
        default:
            batch = 0;
            break;
    }
    renderer->SetDrawBounds(&mPos);
    if (batch) {
        renderer->mStatHwFaces[statIdx] += mFacesCount;
        ++renderer->mStatHwMeshes;
        DrawMeshPrimitive(renderer, &mPrimData, mat, mRenderFlag == kElementIndexed);
        renderer->SetDrawBounds(nullptr);
        return 1;
    }

    // Грани прогонами
    renderer->mStatSwFaces += mFacesCount;
    const bool reverse = (renderFlags & kDrawReverse) != 0;
    for (size_t i = 0; mVertices && renderer->mSurface && i < mFaceRuns.size(); ++i) {
        RenderFaceRun(renderer, mFaceRuns[reverse ? mFaceRuns.size() - 1 - i : i], reverse);
    }
    renderer->SetDrawBounds(nullptr);
    return 1;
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
