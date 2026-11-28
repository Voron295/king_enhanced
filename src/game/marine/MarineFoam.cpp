#include "game/marine/MarineFoam.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/marine/MarineGlobals.h"
#include "game/marine/MarineSurface.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/Vector3.h"
#include "ui/menu/MenuControls.h" // гейт реплея в CanSpawn

#include <cmath>
#include <cstdlib>
#include <cstring>

// rand пены - из потока VisualRand

// Матрицы WORLD point-sprite пены; RenderMatrix - row-major 16 float подряд (_11.._44)

// 0x60A8D0 - identity и трансляция в строке 3 (_41/_42/_43)
static void FoamMatrixTranslate(RenderMatrix& out, float x, float y, float z) {
    std::memset(&out, 0, sizeof(RenderMatrix));
    out._11 = out._22 = out._33 = out._44 = 1.0f;
    out._41                               = x;
    out._42                               = y;
    out._43                               = z;
}

// 0x60A870 - identity и поворот вокруг Z
static void FoamMatrixRotZ(RenderMatrix& out, float angle) {
    const float c = static_cast<float>(std::cos(angle));
    const float s = static_cast<float>(std::sin(angle));
    std::memset(&out, 0, sizeof(RenderMatrix));
    out._11 = c;
    out._12 = -s;
    out._21 = s;
    out._22 = c;
    out._33 = out._44 = 1.0f;
}

// 0x60A920 - out = b * a: R[i][j] = sum_k b[i][k] * a[k][j], второй операнд слева
static void FoamMatrixMul(RenderMatrix& out, const RenderMatrix& a, const RenderMatrix& b) {
    const float* A = reinterpret_cast<const float*>(&a);
    const float* B = reinterpret_cast<const float*>(&b);
    RenderMatrix r;
    float* R = reinterpret_cast<float*>(&r);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            double acc = 0.0;
            for (int k = 0; k < 4; ++k) {
                acc += static_cast<double>(B[4 * i + k]) * A[4 * k + j];
            }
            R[4 * i + j] = static_cast<float>(acc);
        }
    }
    out = r;
}

// 0x612F20 - облако точек всплеска. 7 rand на точку в фиксированном порядке:
// позиция (5), z (1), яркость (1)
void MarineFoam::InitPointCloud(int numPoints, uint32 color) {
    mPoints.resize(static_cast<uint32>(numPoints));

    // Каждый канал входного ARGB модулируется яркостью и пакуется обратно на своё место
    const float chan3 = static_cast<float>((color >> 24) & 0xFF);
    const float chan2 = static_cast<float>((color >> 16) & 0xFF);
    const float chan1 = static_cast<float>((color >> 8) & 0xFF);
    const float chan0 = static_cast<float>(color & 0xFF);

    for (scene3d::ColorVertex& point : mPoints) {
        const float r1     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float r2     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float r3     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float r4     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float r5     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float px     = (r4 - r5) * 2.0f;
        const float py     = (r2 - r3) * 2.0f;
        const float r6     = static_cast<float>(VisualRand()) * 0.000030518509f;
        const float pz     = (r6 - r1) * 0.25f;
        point.pos          = Vector3 {px, py, pz};
        const float bright = static_cast<float>(VisualRand()) * 0.000015259255f + 0.5f;
        const uint32 c3    = static_cast<uint32>(static_cast<int32>(chan3 * bright));
        const uint32 c2    = static_cast<uint32>(static_cast<int32>(chan2 * bright));
        const uint32 c1    = static_cast<uint32>(static_cast<int32>(chan1 * bright));
        const uint32 c0    = static_cast<uint32>(static_cast<int32>(chan0 * bright));
        point.color        = (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
    }
}

// 0x612DF0. mMinSize = 0 и mLifetime = 6000 переопределяет Init (-0.5 и 8000)
MarineFoam::MarineFoam(int capacity, int drawCount, uint32 color, MarineSurface* parent) {
    mParent    = parent;
    mCapacity  = static_cast<uint32>(capacity);
    mParticles = static_cast<MarineFoamParticle*>(malloc(sizeof(MarineFoamParticle) * static_cast<uint32>(capacity)));
    std::memset(mParticles, 0, sizeof(MarineFoamParticle) * static_cast<uint32>(capacity)); // результат malloc не проверяется
    InitPointCloud(drawCount, color);
    mLifetime = 6000;
    mCount    = 0;
    mMinSize  = 0.0f;
    mEnabled  = 1;
}

MarineFoam::~MarineFoam() {
    if (mParticles) {
        free(mParticles);
        mParticles = nullptr;
    }
}

// 0x612CB0. 2 rand: угол и приращение
void MarineFoam::InitParticle(MarineFoamParticle* p, const Vector3* pos, const Vector3* dir) {
    const uint32 time = MmTimeGetTime();
    p->mX             = pos->x;
    p->mY             = pos->y;
    p->mZ             = pos->z;
    p->mOriginX       = pos->x;
    p->mOriginY       = pos->y;
    p->mOriginZ       = pos->z;
    p->mVelX          = dir->x;
    p->mVelY          = dir->y;
    p->mVelZ          = dir->z;
    p->mSpawnTime     = time;
    p->mAngle         = static_cast<float>(static_cast<double>(VisualRand()) * gMarineFoamTwoPi * 0.000030518509);
    const int rv      = VisualRand();
    p->mExpiryTime    = p->mLifespan + time; // mLifespan ещё прежний: SpawnParticle пишет его после
    p->mAngleVel      = static_cast<float>(gMarineFoamTwoPi * (static_cast<double>(rv) * 0.000030518509) * 0.1);
}

// 0x612E70
int MarineFoam::SpawnParticle(const Vector3* pos, const Vector3* dir) {
    if (!mEnabled) {
        return 0;
    }
    const uint32 count = mCount;
    if (count >= mCapacity || !gMarineFoamEnabled) {
        return 0;
    }
    MarineFoamParticle* p = &mParticles[count];
    InitParticle(p, pos, dir);
    p->mLifespan = mLifetime;
    mCount       = count + 1;
    return 1;
}

// 0x612EE0. Swap-remove
int MarineFoam::RemoveParticle(uint32 index) {
    const uint32 count = mCount;
    if (index >= count) {
        return 0;
    }
    const uint32 last = count - 1;
    mCount            = last;
    if (index != last) {
        std::memcpy(&mParticles[index], &mParticles[last], sizeof(MarineFoamParticle));
    }
    return 1;
}

// 0x612D70. pos = origin + vel * t (t в секундах), угол += приращение
void MarineFoamParticle::Advance(uint32 time) {
    const double t = static_cast<double>(time - mSpawnTime) * 0.001;
    mX             = static_cast<float>(t * mVelX + mOriginX);
    mY             = static_cast<float>(t * mVelY + mOriginY);
    mZ             = static_cast<float>(t * mVelZ + mOriginZ);
    mAngle += mAngleVel;
}

// 0x613240. Сравнение счётчика с ёмкостью беззнаковое
int MarineFoam::CanSpawn() {
    // При воспроизведении пена не спавнится, иначе запись разъехалась бы с проигрыванием
    if (gMenuControls->GetRecordPlayState() == kReplayPlayback) {
        return 0;
    }
    if (!mEnabled) {
        return 0;
    }
    if (!gMarineFoamEnabled) { // MarineConfig_Init ставит 1
        return 0;
    }
    if (mCount >= mCapacity) {
        return 0;
    }
    return 1;
}

// 0x6130E0 - брызги воды точками: на каждую частицу высота волны у родителя, WORLD
// translate(x, y, z) * rotZ(angle) и облако точек; в конце восстанавливается мир рендерера
void MarineFoam::Draw(Renderer* renderer, Material* material) {
    if (!gMarineFoamEnabled) {
        return;
    }
    scene3d::MaterialDesc desc;
    const uint32 count = mCount != 0 && material && renderer->DescribeMaterial(material, 0, &desc) ? mCount : 0;
    for (uint32 i = 0; i < count; ++i) {
        MarineFoamParticle* p = &mParticles[i];
        // Первые три поля частицы - её позиция, поэтому в SampleWaveHeight идёт сама частица
        float z = static_cast<float>(mParent->SampleWaveHeight(reinterpret_cast<const Vector3*>(p)));

        // WORLD = rotZ(angle) * translate(x, y, z)
        RenderMatrix translate, rot, world;
        FoamMatrixTranslate(translate, p->mX, p->mY, z);
        FoamMatrixRotZ(rot, p->mAngle);
        FoamMatrixMul(world, translate, rot);

        gScene3D.SetWorld(world);
        scene3d::DynamicDraw draw;
        draw.mTopology    = rhi::Topology::Points;
        draw.mVertices    = mPoints.data();
        draw.mVertexCount = static_cast<uint32>(mPoints.size());
        draw.mSource      = &mFrameVertices;
        rhi::CountEffectDraw(rhi::kEffectFoam, gScene3D.IsFrameCurrent(mFrameVertices) ? 0 : draw.mVertexCount);
        gScene3D.DrawDynamic(desc, draw);
    }
    gScene3D.SetWorld(renderer->mWorldMatrixStack[renderer->mWorldMatrixTop]);
}

// Хвост 0x6130E0: swap-remove истёкших и утонувших, затем advance. На место удалённой
// встаёт последняя частица - её индекс проверяется заново
void MarineFoam::StepParticles(uint32 time) {
    if (!gMarineFoamEnabled) {
        return;
    }
    uint32 i = 0;
    while (i < mCount) {
        MarineFoamParticle* const p = &mParticles[i];
        if (time > p->mExpiryTime || p->mZ < mMinSize) {
            RemoveParticle(i);
            continue;
        }
        p->Advance(time);
        ++i;
    }
}
