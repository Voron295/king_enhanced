#include "game/effects/drops/DropEmitterSnow.h"

#include "game/core/TheGame.h"
#include "game/weather/BlockParticleBatch.h"
#include "game/weather/WeatherGlobals.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

// Тюнинг переворачивает жизненный цикл частицы: фаза убывает от 1.0
DropEmitterSnow::DropEmitterSnow(TheGame* game)
    : DropEmitter(game) {
    mColor         = 0xFFFFFFFF;
    mPhaseRate     = -1.0f;
    mSizeBase      = 0.19f;
    mPhaseLimit    = 0.0f;
    mSpawnInterval = 0.01f;
    AllocPool();
}

// 0x4C3490 - одна проверка: жива при строго больше, NaN уходит в смерть
int DropEmitterSnow::Advance(DropParticle* p, float dt) {
    p->mPhase = dt * mPhaseRate + p->mPhase;
    return p->mPhase > mPhaseLimit;
}

// 0x4C34C0
int DropEmitterSnow::Spawn(DropParticle* p) {
    Vector3 pos {};
    Vector3 normal {};

    if (!mZone.PickRandom(&pos, &normal)) {
        return 0;
    }

    p->mSize = mSizeBase;
    // Фаза стартует с единицы и убывает (mPhaseRate = -1)
    p->mPhase = 1.0f;
    // Точка приподнимается над поверхностью на 0.25
    p->mPos.x = pos.x;
    p->mPos.y = pos.y;
    p->mPos.z = pos.z + 0.25f;
    return 1;
}

// 0x4C3570
void DropEmitterSnow::PrepareFrame() {
    mZone.Refill(mGame);
}

// 0x4C3DC0
void DropEmitterSnow::SetEnabled(int on) {
    if (!on) {
        mZone.Clear();
    }
    mEnabled = on;
    if (!on) {
        mSpawnAccum = 0.0f;
    }
}

// 0x4C3580
int DropEmitterSnow::Publish(BlockParticleBatch* batch) {
    const Matrix m     = Matrix::RotationZ(static_cast<float>(mGame->mYawCurrent));
    const Vector3 wind = m.TransformPoint(gWorldFront);

    const Vector3 side = gWorldUp.Cross(wind) * 0.5f;

    // Глобальный тинт от погоды с двусторонним клампом
    float tint = gWeatherTask->mDayBrightness * 1.25f;
    if (tint > 0.76f) {
        tint = 0.76f;
    } else if (tint < 0.25f) {
        tint = 0.25f;
    }

    // Серый: один канал трижды; упаковка без маскирования каналов
    const int32 level = static_cast<int32>(tint * 255.0f);
    uint32 argb       = static_cast<uint32>(level);
    argb |= 0xFFFFFF00u;
    argb <<= 8;
    argb |= static_cast<uint32>(level);
    argb <<= 8;
    argb |= static_cast<uint32>(level);
    mColor = argb;

    for (DropParticle* p = mActiveHead; p; p = p->mNext) {
        // Альфа частицы = фаза * 191.25; тинт даёт RGB, альфа тинта затирается
        const int32 alpha = static_cast<int32>(p->mPhase * 191.25f);
        const uint32 vertexColor =
            (mColor & 0x00FFFFFFu) | (static_cast<uint32>(alpha) << 24);

        // Верхушка строго по мировому Z
        Vector3 v0 {p->mPos.x, p->mPos.y, p->mSize + p->mPos.z};
        batch->PushVertex(&v0, &vertexColor, 0.0f, 0.0f);

        // V1 / V2 - разлёт по боковой оси
        const Vector3 off = side * p->mSize;
        Vector3 v1        = p->mPos + off;
        batch->PushVertex(&v1, &vertexColor, 0.5f, 1.0f);

        Vector3 v2 = p->mPos - off;
        batch->PushVertex(&v2, &vertexColor, 1.0f, 0.0f);
    }

    return 0;
}
