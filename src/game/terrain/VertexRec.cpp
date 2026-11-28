#include "game/terrain/VertexRec.h"

#include "game/terrain/TerrainRoam.h"
#include "game/terrain/TerrainRoamNode.h"

#include <math.h>

// 0x60F060
VertexRec::VertexRec(uint32 buildTime, TerrainRoamNode* node, const VertexData* interpVD, const VertexData* builtVD, uint32 lodLevel, TerrainRoam* mesh) {
    mNext            = this;
    mPrev            = this;
    mTarget          = *builtVD;
    mSource          = *interpVD;
    mMesh            = mesh;
    mStartTime       = buildTime;
    mNode            = node;
    node->mVertexRec = this;
    if (lodLevel < 9) {
        mDurationMs = 5;
        return;
    }
    mDurationMs = (lodLevel < 11) ? 100 : 250;
    // Перезапись UV цели значениями built-вершины узла, которым mTarget уже равен
    VertexData tmp = mesh->CopyNodeVertexData(node->mIndexPtr);
    mTarget.mU1x   = tmp.mU1x;
    mTarget.mU1y   = tmp.mU1y;
    mTarget.mU2x   = tmp.mU2x;
    mTarget.mU2y   = tmp.mU2y;
}

// 0x60F140. Кольцо развязывает вызывающий
VertexRec::~VertexRec() {
    mNode->mVertexRec = nullptr;
}

// 0x61C2E0 - кадр геоморфа: позиция и нормаль интерполируются, нормаль
// перенормализуется, оба UV-набора берутся из цели b. x-компоненты считаются в
// double, у y/z дельта и произведение на t - во float
static VertexData VertexData_Lerp(const VertexData* a, const VertexData* b, float t) {
    VertexData out;
    // Порядок суммы под sqrt: z, y, x
    const float dny = b->mNormal.y - a->mNormal.y;
    const float dnz = b->mNormal.z - a->mNormal.z;
    const float pny = dny * t;
    const float pnz = dnz * t;
    const double nx = ((double)b->mNormal.x - a->mNormal.x) * t + a->mNormal.x;
    const double ny = (double)pny + a->mNormal.y;
    const double nz = (double)pnz + a->mNormal.z;
    const float len = (float)sqrt(nz * nz + ny * ny + nx * nx);
    const float onz = (float)(nz / len);
    const float ony = (float)(ny / len);
    const float onx = (float)(nx / len);
    // Позиция - та же разница точности x и y/z
    const float dpy = b->mPos.y - a->mPos.y;
    const float dpz = b->mPos.z - a->mPos.z;
    const float ppy = dpy * t;
    const float ppz = dpz * t;
    const float px  = (float)(((double)b->mPos.x - a->mPos.x) * t + a->mPos.x);
    const float py  = (float)((double)ppy + a->mPos.y);
    const float pz  = (float)((double)ppz + a->mPos.z);
    out.mPos.x      = px;
    out.mPos.y      = py;
    out.mPos.z      = pz;
    out.mNormal.x   = onx;
    out.mNormal.y   = ony;
    out.mNormal.z   = onz;
    out.mU1x        = b->mU1x;
    out.mU1y        = b->mU1y;
    out.mU2x        = b->mU2x;
    out.mU2y        = b->mU2y;
    return out;
}

// 0x60F150 - записать лерп source -> target в vertex-массив меша; 1 - время
// вышло, записана финальная target. mStartTime знаковый, now и duration беззнаковые
int VertexRec::UpdateGeomorph(uint32 now) {
    const double elapsed  = (double)now - (double)(int32)mStartTime;
    const double duration = (double)mDurationMs;
    if (elapsed <= duration) {
        const uint16 idx             = *mNode->mIndexPtr;
        VertexData tmp               = VertexData_Lerp(&mSource, &mTarget, (float)(elapsed / duration));
        mMesh->mVertexDataArray[idx] = tmp;
        return 0;
    }
    mMesh->mVertexDataArray[*mNode->mIndexPtr] = mTarget;
    return 1;
}

// 0x60F210
void VertexRec::SetTargetUV0(float u, float v) {
    mTarget.mU1x = u;
    mTarget.mU1y = v;
}
void VertexRec::SetTargetUV1(float u, float v) {
    mTarget.mU2x = u;
    mTarget.mU2y = v;
}
