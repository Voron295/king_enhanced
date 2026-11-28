#include "game/blocks/model/Face.h"

#include "core/Log.h"
#include "graphics/DisplayState.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "io/GameFile.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <cstring>

// Запечённое направление света для baked-интенсивностей и однократный guard инициализации
static Vector3 gBakedLightDir     = {0.0f, 0.0f, 0.0f};
static uint8 gBakedLightDirInited = 0;

// Однократная инициализация направления запеченного света (повернутый на
// 45 град. вокруг X и 30 град. вокруг Z единичный вектор)
static void InitBakedLightDir() {
    if (gBakedLightDirInited & 1) {
        return;
    }
    gBakedLightDirInited |= 1;

    Matrix rotX = Matrix::RotationX(0.78539813f);
    Vector3 v {rotX.pos.x + rotX.front.x, rotX.pos.y + rotX.front.y, rotX.pos.z + rotX.front.z};

    Matrix rotZ;
    rotZ           = Matrix::RotationZ(0.52359879f);
    gBakedLightDir = rotZ.TransformPoint(v);
}

// 0x5E5850
// Формат грани: mFormat ^ kLit, float mFaceIntensity, mDetailThreshold, id материала, число вершин;
// далее на вершину: индекс, [UV по слоям при kHasUV], [нормаль/интенсивность
// при kVertexShading]. В HW-режиме нормали сразу запекаются в интенсивности
// скалярным произведением с gBakedLightDir
int Face::ReadFromFile(FILE* f, MeshVertex* vertices, Vector3* normals) {
    InitBakedLightDir();

    mFormat          = (int16)(ReadIntFromFile(f) ^ kLit);
    mTexLayers       = (int16)((mFormat >> kTexLayersShift) & kTexLayersMask);
    mFaceIntensity   = ReadFloatFromFile(f);
    mDetailThreshold = (int16)ReadIntFromFile(f);
    mMaterialId      = ReadIntFromFile(f);
    mVertsCount      = ReadIntFromFile(f);
    mGlobalId        = (int16)gFacesCount++;
    if (mVertsCount < 0) {
        DebugLog("Face: negative vertex count %d", mVertsCount);
        return 0;
    }

    mIndices = new uint32[mVertsCount];

    if (mFormat & kHasUV) {
        ++mTexLayers;
        mTexU = new float[mVertsCount * mTexLayers];
        mTexV = new float[mVertsCount * mTexLayers];
    }
    if (mFormat & kVertexShading) {
        if (!(mFormat & kLit) || !(gRenderStateFlags & kRenderIntensity)) {
            mIntensities = new float[mVertsCount];
        } else {
            mNormals = new Vector3[mVertsCount];
        }
    }

    for (int32 i = 0; i < mVertsCount; ++i) {
        mIndices[i] = static_cast<uint32>(ReadIntFromFile(f));

        if (mFormat & kHasUV) {
            for (int32 j = 0; j < mTexLayers; ++j) {
                mTexU[i * mTexLayers + j] = ReadFloatFromFile(f);
                mTexV[i * mTexLayers + j] = ReadFloatFromFile(f);
            }
        }

        if (mFormat & kVertexShading) {
            if (mFormat & kLit) {
                // Нормаль: из файла (kShadingInFile) или из массива родителя
                Vector3 n;
                if (mFormat & kShadingInFile) {
                    ReadVectorFromFile(n, f);
                } else {
                    n = normals[mIndices[i]];
                }

                if (gRenderStateFlags & kRenderIntensity) {
                    // SW: хранить сырую нормаль
                    mNormals[i] = n;
                } else {
                    // HW: запечь интенсивность
                    mIntensities[i] = (n.x * gBakedLightDir.x + n.y * gBakedLightDir.y + n.z * gBakedLightDir.z + 1.0f) * 0.5f;
                }
            } else if (mFormat & kShadingInFile) {
                // Готовая интенсивность из файла
                mIntensities[i] = ReadFloatFromFile(f);
            }
        }
    }

    // Нормаль грани - плоскость по первым трем вершинам
    mNormal.SetFromPoints(vertices[mIndices[0]].mPos, vertices[mIndices[1]].mPos, vertices[mIndices[2]].mPos);
    return 1;
}

// 0x5E5740
Face::~Face() {
    delete[] mIndices;
    delete[] mTexU;
    delete[] mTexV;
    delete[] mIntensities;
    delete[] mNormals;
}

// 0x5E5E50 - запекание одной грани в 32-байтные HW-вершины и strided-data. verts - вершины родителя,
// materials - материалы модуля, basePalette - палитра базового модуля
void Face::BuildRenderData(MeshVertex* verts, Material* materials, const RGB* basePalette) {
    Material& mat  = materials[mMaterialId];
    const RGB& rgb = basePalette[mat.mColorId];
    float cr, cg, cb;
    if (mat.mFlags & MATERIAL_HAS_TEXTURE) {
        cr = cg = cb = 1.0f;
    } else {
        cr = rgb.r / 255.0f;
        cg = rgb.g / 255.0f;
        cb = rgb.b / 255.0f;
    }

    bool sw             = (mFormat & kLit) && (gRenderStateFlags & kRenderIntensity);
    const uint32 vcount = static_cast<uint32>(mVertsCount);
    uint8* buf;
    if (sw) {
        mPrimData.mProcessedA = new char[32 * static_cast<size_t>(vcount)];
        buf                   = (uint8*)mPrimData.mProcessedA;
    } else {
        mPrimData.mProcessedB = new char[32 * static_cast<size_t>(vcount)];
        buf                   = (uint8*)mPrimData.mProcessedB;
    }

    // Буфер доп. UV-наборов (mUVSets): по слоям грани или по доп. UV вершины. Слои сверх потоков
    // текстурных координат отбрасываются
    if (mTexLayers > 1) {
        mPrimData.mUVSetCount = (uint8)std::min<int32>(mTexLayers - 1, kMaxTexCoordSets - 1);
        mPrimData.mUVSets     = new char[8 * static_cast<size_t>(vcount) * mPrimData.mUVSetCount];
    } else if (verts[0].mExtraUVCount > 0) {
        mPrimData.mUVSetCount = (uint8)verts[0].mExtraUVCount;
        mPrimData.mUVSets     = new char[8 * static_cast<size_t>(vcount) * mPrimData.mUVSetCount];
    }

    float alpha = (mat.mFlags & MATERIAL_IS_TRANSPARENT) ? 1.0f - mat.mTransparency : 1.0f;
    uint8 fc    = mPrimData.mUVSetCount;

    for (uint32 i = 0; i < vcount; ++i) {
        uint32 vi      = mIndices[i];
        MeshVertex& sv = verts[vi];
        float* v       = (float*)(buf + i * 32);

        // Позиция (+0/+4/+8)
        v[0] = sv.mPos.x;
        v[1] = sv.mPos.y;
        v[2] = sv.mPos.z;
        // Основной UV (+24/+28): из грани (kHasUV) или из вершины родителя
        const uint32 uvBase = i * (uint16)mTexLayers;
        if (mFormat & kHasUV) {
            v[6] = mTexU[uvBase];
            v[7] = mTexV[uvBase];
        } else {
            v[6] = sv.mU;
            v[7] = sv.mV;
        }
        // Доп. UV-наборы -> mUVSets: слои грани после основного или доп. UV вершины
        if (fc) {
            MeshUV* dstBase = (MeshUV*)mPrimData.mUVSets;
            for (int32 j = 0; j < fc; ++j) {
                MeshUV& d = dstBase[j + i * fc];
                if ((mFormat & kHasUV) && j + 1 < (uint16)mTexLayers) {
                    d.u = mTexU[uvBase + j + 1];
                    d.v = mTexV[uvBase + j + 1];
                } else if (j < sv.mExtraUVCount) {
                    d.u = sv.mExtraUVs[j].u;
                    d.v = sv.mExtraUVs[j].v;
                } else {
                    d = {};
                }
            }
        }

        if (sw) {
            // Нормаль (+12/+16/+20): вершинная (kVertexShading) или грани
            if (mFormat & kVertexShading) {
                v[3] = mNormals[i].x;
                v[4] = mNormals[i].y;
                v[5] = mNormals[i].z;
            } else {
                v[3] = mNormal.normal.x;
                v[4] = mNormal.normal.y;
                v[5] = mNormal.normal.z;
            }
        } else {
            // Запечённый diffuse (+16) и specular = 0 (+20); +12 не пишется - FVF XYZ|DIFFUSE его не читает
            float I                       = ((mFormat & kVertexShading) && (mFormat & kShadingInFile)) ? mIntensities[i] : mFaceIntensity;
            *(uint32*)(buf + i * 32 + 16) = PackD3DColor(alpha, cr * I, cg * I, cb * I);
            *(uint32*)(buf + i * 32 + 20) = 0;
        }
    }

    mPrimData.mVertsCount = vcount;
    mPrimData.BuildStridedData(materials, mMaterialId);
}
