#include "game/effects/drops/DropEmitter.h"

#include "game/core/TheGame.h"
#include "game/effects/EffectColor.h"
#include "game/weather/BlockParticleBatch.h"
#include "graphics/GfxSurface.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

// 0x4C2B70
DropEmitter::DropEmitter(TheGame* game)
    : mGame(game) {}

DropEmitter::~DropEmitter() {
    delete[] mParticles;
}

void DropEmitter::AllocPool() {
    mParticles = new DropParticle[mCapacity];

    for (int32 i = 0; i < mCapacity - 1; ++i) {
        mParticles[i].mNext = &mParticles[i + 1];
    }
    mParticles[mCapacity - 1].mNext = nullptr;

    mFreeHead   = mParticles;
    mActiveHead = nullptr;
}

// 0x4C2C60
void DropEmitter::Update(float dt) {
    mLiveCount = 0;

    DropParticle* prev = nullptr;
    DropParticle* cur  = mActiveHead;

    // PrepareFrame зовётся до обхода и даже когда активных частиц нет
    PrepareFrame();

    while (cur) {
        if (Advance(cur, dt)) {
            ++mLiveCount;
            prev = cur;
            cur  = cur->mNext;
        } else {
            DropParticle* const next = cur->mNext;
            cur->mNext               = mFreeHead;
            mFreeHead                = cur;
            if (prev) {
                prev->mNext = next;
            }
            if (cur == mActiveHead) {
                mActiveHead = next;
            }
            cur = next;
        }
    }

    if (!mEnabled) {
        return;
    }

    // NaN уходит в возврат
    if (!(dt > 0.0f)) {
        return;
    }

    float remaining = dt;
    for (;;) {
        if (!(remaining > mSpawnAccum)) {
            // Остаток времени списывается с аккумулятора в этом порядке
            mSpawnAccum = mSpawnAccum - remaining;
            return;
        }

        DropParticle* const p = mFreeHead;
        // Вычитание идёт по старому значению аккумулятора, запись нового - после
        remaining   = remaining - mSpawnAccum;
        mSpawnAccum = mSpawnInterval;

        // Пустой free-список не прерывает цикл: остаток времени прокручивается вхолостую
        if (p) {
            if (!Spawn(p)) {
                mSpawnAccum = 0.0f;
                return;
            }
            mFreeHead   = mFreeHead->mNext;
            p->mNext    = mActiveHead;
            mActiveHead = p;
            ++mLiveCount;
        }

        // Выход без хвостовой коррекции аккумулятора
        if (!(remaining > 0.0f)) {
            return;
        }
    }

    // При mSpawnInterval == 0 остаток не убывает и цикл становится бесконечным;
    // все значения в данных ненулевые
}

// Цвет из записи 8 палитры кадра через HSL: насыщенность вдвое ниже, яркость
// поднята на величину узла с двусторонним клампом; упаковка в ARGB
void DropEmitter::UpdateColorFromPalette(float lightnessBias) {
    const RGB& src = mGame->pGraphicsData->GetPalette()->mColors[8];
    float r        = src.r * (1.0f / 255.0f);
    float g        = src.g * (1.0f / 255.0f);
    float b        = src.b * (1.0f / 255.0f);

    float hue, lightness, saturation;
    RgbToHsl(r, g, b, &hue, &lightness, &saturation);

    saturation *= 0.5f;
    lightness += lightnessBias;
    // Сперва верхний кламп, потом нижний; NaN уходит в нижнюю проверку
    if (lightness > 1.0f) {
        lightness = 1.0f;
    } else if (!(lightness >= 0.0f)) {
        lightness = 0.0f;
    }
    HslToRgb(hue, lightness, saturation, &r, &g, &b);

    // Каналы упаковываются без маскирования: при выходе HslToRgb за [0,1]
    // биты лезут в соседний канал
    uint32 argb = static_cast<uint32>(static_cast<int32>(r * 255.0f));
    argb |= 0xFFFFFF00u;
    argb <<= 8;
    argb |= static_cast<uint32>(static_cast<int32>(g * 255.0f));
    argb <<= 8;
    argb |= static_cast<uint32>(static_cast<int32>(b * 255.0f));
    mColor = argb;
}

int DropEmitter::Advance(DropParticle* p, float dt) {
    (void)p;
    (void)dt;
    return 0;
}

int DropEmitter::Spawn(DropParticle* p) {
    (void)p;
    return 0;
}

void DropEmitter::PrepareFrame() {}

// Вызывателя нет
void DropEmitter::Unused4() {}

// 0x4C2D60 - три вершины на частицу; боковая ось - cross(up, dir) без нормализации
int DropEmitter::Render(BlockParticleBatch* batch) {
    const Matrix m    = Matrix::RotationZ(static_cast<float>(mGame->mYawCurrent));
    const Vector3 dir = m.TransformPoint(gWorldFront);

    const Vector3 side = gWorldUp.Cross(dir);

    // Вертикаль кадра - константа, не gWorldUp
    const Vector3 upAxis {0.0f, 0.0f, 1.0f};

    for (DropParticle* p = mActiveHead; p; p = p->mNext) {
        // Широкая UV при ">=", NaN уходит в узкую
        const bool wide = (mPhaseLimit * 0.5f >= p->mPhase);
        const float h   = p->mSize * 0.5f;

        // Верхушка строго по мировому Z, длина = полный размер
        Vector3 v0 = p->mPos + upAxis * p->mSize;
        // Ветки различаются только UV нулевой вершины: (0,0) против (1,1)
        batch->PushVertex(&v0, &mColor, wide ? 1.0f : 0.0f, wide ? 1.0f : 0.0f);

        Vector3 v1 = p->mPos + side * h;
        batch->PushVertex(&v1, &mColor, 1.0f, 0.0f);

        Vector3 v2 = p->mPos - side * h;
        batch->PushVertex(&v2, &mColor, 0.0f, 1.0f);
    }

    return 0;
}

// 0x4C31D0
void DropEmitter::SetEnabled(int on) {
    mEnabled = on;
    if (!on) {
        mSpawnAccum = 0.0f;
    }
}
