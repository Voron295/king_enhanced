#include "game/effects/particles/FlyingParticleCloud.h"

#include "core/KingRand.h"
#include "math/dVector3.h"

namespace {

const int32 kShapePoints = 100;
const int32 kMaxPoints   = 100;
const double kShapeScale = 0.1;
const double kShiftStep  = 0.01;
const double kGravity    = 9.0;

// Таблицы формы облака
uint32 sShapeColors[kShapePoints];
float sShapeX[kShapePoints];
float sShapeY[kShapePoints];
float sShapeZ[kShapePoints];

Vector3 ShiftAlongVelocity(const Vector3& pos, const Vector3& velocity) {
    const double t = (VisualRand() % 10) * kShiftStep;
    return pos + velocity * (float)t;
}

} // namespace

FlyingParticleCloud::FlyingParticleCloud(int32 count, Vector3 pos, Vector3 velocity, double life)
    : ParticleCloud(life, ShiftAlongVelocity(pos, velocity), count > kMaxPoints ? kMaxPoints : count, sShapeColors, sShapeX, sShapeY, sShapeZ, kShapeScale) {
    mVelocity     = velocity;
    mPalette      = nullptr;
    mPaletteCount = 0;
}

FlyingParticleCloud::~FlyingParticleCloud() {
    delete[] mPalette;
}

void FlyingParticleCloud::Update(double dt) {
    const Vector3 move = (dVector3(mVelocity) * dt).ToVector3();
    for (int32 i = 0; i < mCount; ++i) {
        mPoints[i].pos += move;
    }
    mOrigin += move;
    mVelocity.z = (float)(mVelocity.z - dt * kGravity);

    // Перекраска базой без повторного запоминания палитры
    ParticleCloud::ApplyPalette(mPaletteCount, mPalette, gParticleBrightness);
    mLife -= dt;
}

void FlyingParticleCloud::ApplyPalette(int32 paletteCount, const uint32* palette, double brightness) {
    ParticleCloud::ApplyPalette(paletteCount, palette, brightness);
    mPaletteCount = paletteCount;
    mPalette      = new uint32[paletteCount];
    // Запоминаются уже умноженные на яркость цвета: в кадре яркость входит дважды
    for (int32 i = 0; i < paletteCount; ++i) {
        mPalette[i] = i < mCount ? mPoints[i].color : 0;
    }
}

void FlyingParticleCloud::InitShapeTables() {
    for (int32 i = 0; i < kShapePoints; ++i) {
        sShapeX[i]      = (float)((VisualRand() % 100) * 0.02 - 1.0);
        sShapeY[i]      = (float)((VisualRand() % 100) * 0.02 - 1.0);
        sShapeZ[i]      = (float)((VisualRand() % 100) * 0.02 - 1.0);
        sShapeColors[i] = (VisualRand() % 2 != 0) ? 0xFF80C0F0 : 0xFFC0C0E0;
        // Вызов сохраняет поток rand
        VisualRand();
    }
}
