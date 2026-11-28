#include "game/blocks/model/MeshPrimitiveData.h"

#include "game/blocks/model/MeshDataInternal.h"
#include "graphics/Material.h"

// 0x5E5C70
void MeshPrimitiveData::BuildStridedData(Material* materials, int32 materialId) {
    // Число texcoord-наборов по цепочке материала (mInternalId)
    int32 texSets = 0;
    for (Material* mat = &materials[materialId]; mat;
         mat           = &materials[mat->mInternalId]) {
        if (!(mat->mFlags & MATERIAL_HAS_TEXTURE)) {
            break;
        }
        if (mat->mInternalTexCoordsId + 1 > texSets) {
            texSets = mat->mInternalTexCoordsId + 1;
        }
        if (mat->mInternalId < 0) {
            break;
        }
    }

    mFormat = 0;
    if (mProcessedA || mProcessedB) {
        StridedVertexData* sd = new StridedVertexData {};
        mStrideData           = sd;
        // По умолчанию diffuse и specular читают белый поток
        sd->mSpecular.mData = (void*)gWhiteStream;
        sd->mDiffuse.mData  = sd->mSpecular.mData;

        if (mProcessedA) {
            uint8* base       = (uint8*)mProcessedA;
            sd->mPosition     = {base, 32};
            sd->mNormal       = {base + 12, 32};
            sd->mTexCoords[0] = {base + 24, 32};
            mFormat |= VERTEX_XYZ | VERTEX_NORMAL;
        } else {
            uint8* base       = (uint8*)mProcessedB;
            sd->mPosition     = {base, 32};
            sd->mDiffuse      = {base + 16, 32};
            sd->mTexCoords[0] = {base + 24, 32};
            mFormat |= VERTEX_XYZ | VERTEX_DIFFUSE;
        }
        // Доп. texcoord-потоки из mUVSets (шаг 8*mUVSetCount)
        for (int32 k = 0; k < mUVSetCount && k + 1 < kMaxTexCoordSets; ++k) {
            sd->mTexCoords[k + 1].mData   = (uint8*)mUVSets + 8 * k;
            sd->mTexCoords[k + 1].mStride = 8 * mUVSetCount;
        }
    }
    // Число texcoord-наборов -> старший байт mFormat (D3DFVF_TEX<n>)
    if (texSets >= 1 && texSets <= 8) {
        mFormat |= (texSets << 8);
    }
}

uint32 MeshPrimitiveData::ReleaseRenderCopies() {
    uint32 bytes = 0;
    if (mProcessedA || mProcessedB) {
        bytes += 32u * mVertsCount;
    }
    if (mUVSets) {
        bytes += 8u * mUVSetCount * mVertsCount;
    }
    if (mAnimSourceUVs) {
        bytes += 8u * (mUVSetCount + 1) * mVertsCount;
    }
    if (mIndices) {
        bytes += 2u * mVertsCount;
    }
    if (mStrideData) {
        bytes += sizeof(StridedVertexData);
    }
    delete[] (char*)mProcessedA;
    delete[] (char*)mProcessedB;
    delete[] mIndices;
    delete mStrideData;
    delete[] (char*)mUVSets;
    delete[] (char*)mAnimSourceUVs;
    mProcessedA    = nullptr;
    mProcessedB    = nullptr;
    mIndices       = nullptr;
    mStrideData    = nullptr;
    mUVSets        = nullptr;
    mAnimSourceUVs = nullptr;
    return bytes;
}

// 0x5E57E0 - освобождает все буферы
MeshPrimitiveData::~MeshPrimitiveData() {
    delete[] (char*)mProcessedA;
    delete[] (char*)mProcessedB;
    delete[] mIndices;
    delete mStrideData;
    delete[] (char*)mUVSets;
    delete[] (char*)mAnimSourceUVs;
}
