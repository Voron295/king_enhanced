#include "game/blocks/model/MeshData.h"

#include "game/blocks/model/MeshDataInternal.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cstring>

// Предвычисленное направление света для запекания меша и guard инициализации
static Vector3 gMeshLightDir  = {0.0f, 0.0f, 0.0f};
static uint8 gMeshLightInited = 0;

// 0x5F2A00 - запекатель меша Model6/Model7
void BuildMeshRenderData(MeshPrimitiveData* prim, int32* pMode, RenderBuildContext* ctx, int32 vertCount, MeshVertex* verts, Vector3* vertexNormals) {
    // Разовая инициализация направления света: поворот вокруг X на 45 град., затем front+pos через поворот
    // вокруг Z на 30 град.
    if (!(gMeshLightInited & 1)) {
        gMeshLightInited |= 1;
        Matrix rotX = Matrix::RotationX(0.78539813f);
        Vector3 v {rotX.pos.x + rotX.front.x, rotX.pos.y + rotX.front.y, rotX.pos.z + rotX.front.z};
        Matrix rotZ;
        rotZ          = Matrix::RotationZ(0.52359879f);
        gMeshLightDir = rotZ.TransformPoint(v);
    }

    ctx->mMode         = *pMode;
    ctx->mVertexCount  = vertCount;
    ctx->mVertexColors = vertexNormals;

    if (!*pMode || !vertexNormals) {
        return;
    }

    prim->mVertsCount = static_cast<uint32>(vertCount);
    uint8 uvSets      = (uint8)(verts->mExtraUVCount + 1);
    prim->mUVSetCount = uvSets;

    MeshUV* uvBuf = nullptr;
    if (uvSets != 0) {
        uvBuf         = (MeshUV*)new char[8 * static_cast<size_t>(vertCount) * uvSets];
        prim->mUVSets = uvBuf;
    }

    StridedVertexData* sd = new StridedVertexData {};
    prim->mStrideData     = sd;
    sd->mSpecular.mData   = (void*)gWhiteStream;
    sd->mDiffuse.mData    = sd->mSpecular.mData;

    for (int32 i = 0; i < vertCount; ++i) {
        Vector3& nc = vertexNormals[i];
        if (*pMode == kMeshVertexColors) {
            // kMeshVertexColors: упаковать цвет-вершину в .x (alpha=1.0 -> A=0xFF)
            const uint32 packed = PackD3DColor(1.0f, nc.x, nc.y, nc.z);
            memcpy(&nc.x, &packed, sizeof(packed));
        } else if (*pMode == kMeshNormals && (gRenderStateFlags & kRenderIntensity) == 0) {
            // kMeshNormals при HW-освещении: запечь интенсивность dot(normal, light),
            // повысить режим до kMeshIntensity
            float I = (nc.x * gMeshLightDir.x + nc.y * gMeshLightDir.y + nc.z * gMeshLightDir.z + 1.0f) * 0.5f;
            nc.x = nc.y = nc.z = I;
            *pMode             = kMeshIntensity;
            ctx->mMode         = kMeshIntensity;
        }
        // Interleaved UV: слот 0 - основной UV вершины, далее доп. наборы
        MeshUV* dst = uvBuf + i * uvSets;
        dst[0].u    = verts[i].mU;
        dst[0].v    = verts[i].mV;
        for (int32 j = 1; j < uvSets; ++j) {
            dst[j].u = verts[i].mExtraUVs[j - 1].u;
            dst[j].v = verts[i].mExtraUVs[j - 1].v;
        }
    }

    sd->mPosition.mData   = &verts->mPos;
    sd->mPosition.mStride = sizeof(MeshVertex);
    prim->mFormat         = VERTEX_XYZ;
    for (int32 k = 0; k < uvSets && k < kMaxTexCoordSets; ++k) {
        sd->mTexCoords[k].mData   = (uint8*)uvBuf + 8 * k;
        sd->mTexCoords[k].mStride = 8u * uvSets;
    }

    if (*pMode == kMeshNormals) {
        prim->mFormat |= VERTEX_NORMAL;
        sd->mNormal.mData   = vertexNormals;
        sd->mNormal.mStride = 0x0C;
    } else {
        prim->mFormat |= VERTEX_DIFFUSE;
        sd->mDiffuse.mData   = vertexNormals;
        sd->mDiffuse.mStride = 0x0C;
    }
}

void ReadMeshVertices(FILE* f, int32 formatFlag, int32& outCount, MeshVertex*& outVertices, Vector3*& outNormals) {
    int32 uvCount    = formatFlag >> kMeshUVCountShift;
    int32 normalMode = formatFlag & kMeshNormalModeMask;
    // Наборы сверх потоков текстурных координат читаются и отбрасываются
    const int32 keptUVs = std::min(uvCount, kMaxTexCoordSets - 1);

    outCount = ReadIntFromFile(f);

    outVertices = new MeshVertex[outCount];

    if (normalMode > 0 && outCount > 0) {
        // count + 1 векторов, занулённых
        outNormals = new Vector3[outCount + 1];
    }

    for (int32 i = 0; i < outCount; ++i) {
        MeshVertex& v = outVertices[i];

        ReadVectorFromFile(v.mPos, f);
        v.mU = ReadFloatFromFile(f);
        v.mV = ReadFloatFromFile(f);

        if (uvCount > 0) {
            v.mExtraUVCount = keptUVs;
            v.mExtraUVs     = new MeshUV[keptUVs];
            for (int32 j = 0; j < uvCount; ++j) {
                MeshUV uv;
                uv.u = ReadFloatFromFile(f);
                uv.v = ReadFloatFromFile(f);
                if (j < keptUVs) {
                    v.mExtraUVs[j] = uv;
                }
            }
        }

        if (normalMode == kMeshVertexColors || normalMode == kMeshNormals) {
            ReadVectorFromFile(outNormals[i], f);
        } else if (normalMode == kMeshIntensity) {
            outNormals[i].x = ReadFloatFromFile(f);
        }
    }
}
