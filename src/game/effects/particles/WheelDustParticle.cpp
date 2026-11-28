#include "game/effects/particles/WheelDustParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/DustSettings.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/TaskDustColor.h"
#include "game/effects/particles/NodePool.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <new>

NodePool* gWheelDustPool = nullptr; // 0x6F6ABC
int32 gDustParticleCount = 0;       // 0x6F6A8C

namespace {

// Литерал 3.1415926f на ULP ниже float(pi)
const float kDustSpinPi = 3.1415926f;

// Ровно 0.05f / 32767.0f, посчитанное во float
const float kDustGrowScale = 1.5259255e-06f;

// 0x4BB170 - гейт погоды: продолжаем при облачности <= 0.7 (сравнение с double)
// и дожде <= 0.001; NaN тоже продолжает. Облачность берётся у gTaskWeather
int32 IsDustWeatherOk() {
    // NaN проходит дальше
    if (gTaskWeather->GetCloudiness(0.0) > 0.7) {
        return 0;
    }
    if (gTaskWeather->mRainIntensity > 0.001f) {
        return 0;
    }
    return 1;
}

} // namespace

// 0x59D720 - frameDuration = lifetime / frameCount (беззнаковый) в float; боковая ось -
// cross(vel, up). Длина сравнивается с 0.01 неокруглённой, а делится округлённой до float;
// вырожденная ветка ловит и NaN
WheelDustParticle::WheelDustParticle(TheGame* game, const Vector3* pos, const Vector3* vel, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, int32 colorVariant, float lifetime)
    : ScaledParticle(game, pos,
          /*widthStart  */ sizeStart + sizeStart,
          /*widthEnd    */ sizeEnd + sizeEnd,
          /*heightStart */ sizeStart,
          /*heightEnd   */ sizeEnd,
          frames,
          frameCount,
          /*frameDuration*/
          static_cast<float>(static_cast<double>(lifetime) / static_cast<uint32>(frameCount)),
          lifetime,
          /*unused*/ 100) {
    mFlags |= 1; // кадр анимации клампится, а не берётся по модулю

    mVelocity = *vel;

    mOffsetVec = mVelocity.Cross(gWorldUp);

    // Длина сравнивается неокруглённой, а делится - округлённой
    const double lengthExact = mOffsetVec.Length();
    const float length       = static_cast<float>(lengthExact);
    if (!(lengthExact >= 0.01)) {
        mOffsetVec = gWorldRight; // вырожденный вектор (и NaN)
    } else {
        mOffsetVec /= length;
    }
    mOffsetVec *= gDustSettings.swirlRadius;

    const float r1  = static_cast<float>(static_cast<double>(VisualRand()) * kKingRandScale);
    const double r2 = static_cast<double>(VisualRand()) * kKingRandScale;
    mSpin           = static_cast<float>((r2 - r1) * kDustSpinPi);

    mGrow = static_cast<float>(static_cast<double>(VisualRand()) * kDustGrowScale);

    mBasePos = *pos;

    ++gDustParticleCount;

    // У варианта > 2 слот остаётся нулевым; эмиттер шлёт 0
    if (colorVariant == 0) {
        mColorSlot = kDustColorSlot0;
    } else if (colorVariant == 1) {
        mColorSlot = kDustColorSlot1;
    } else if (colorVariant == 2) {
        mColorSlot = kDustColorSlot2;
    }
}

// 0x5A2CE0
WheelDustParticle::~WheelDustParticle() {
    --gDustParticleCount;
}

// 0x59DB50 - dt округляется до float один раз.
// Снос: pos += (wind * 0.2 * gWorldFront + vel) * dt, без ветра pos += vel * dt.
// Доля жизни кламп: t < 0 и NaN - 0, сверху только упорядоченное "больше".
// W округляется до float сразу, H - нет: кламп по z считается по неокруглённому H.
// Радиус mPos.radius здесь не трогается - его пересчитает Render
void WheelDustParticle::Update() {
    const float dt    = static_cast<float>(mGame->mGlobalRate);
    const float angle = dt * mSpin;

    // Клуб вращается вокруг оси, которую сносит скорость: в позицию идёт только приращение смещения
    const Vector3 prevOffset = mOffsetVec;
    Matrix rot               = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mVelocity, angle);
    rot.OffsetPoint(mOffsetVec);

    const float scale = static_cast<float>(static_cast<double>(dt) * mGrow + 1.0f);
    mOffsetVec *= scale;
    mPosition += mOffsetVec - prevOffset;

    if (gWeatherTask) {
        const float wind = gWeatherTask->mWindStrength;
        mPosition += (gWorldFront * (wind * 0.2f) + mVelocity) * dt;
    } else {
        mPosition += mVelocity * dt;
    }

    // Доля оставшейся жизни в [0, 1]
    double t = (static_cast<double>(mLifetime) - mAge) / mLifetime;
    if (!(t >= 0.0f)) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }

    const double u = 1.0f - t;
    // Ширина округляется до float сразу, высота - нет: кламп по z считается по неокруглённой высоте
    const float quadWidth   = static_cast<float>(u * mWidthEnd + t * mWidthStart);
    const double quadHeight = u * mHeightEnd + t * mHeightStart;

    // Пол H/3 + z0 (по неокруглённой высоте) и потолок 0.75H + z0 (округлён до float)
    const double zLow = quadHeight * (1.0f / 3.0f) + mBasePos.z;
    const float zHigh = static_cast<float>(quadHeight * 0.75f + mBasePos.z);

    double z = zLow;
    if (!(z > mPosition.z)) {
        z = mPosition.z;
    }
    mPosition.z = static_cast<float>(z);
    if (z > zHigh) {
        z = zHigh;
    }
    mPosition.z = static_cast<float>(z);

    // Умножение на +-0.5 точное, поэтому округление высоты до умножения ничего не меняет
    const float quadHeightF = static_cast<float>(quadHeight);

    mElements[0].mPointsX[0] = quadWidth * -0.5f;
    mElements[0].mPointsX[3] = quadWidth * -0.5f;
    mElements[0].mPointsX[1] = quadWidth * 0.5f;
    mElements[0].mPointsX[2] = quadWidth * 0.5f;

    mElements[0].mPointsY[0] = quadHeightF * -0.5f;
    mElements[0].mPointsY[1] = quadHeightF * -0.5f;
    mElements[0].mPointsY[2] = quadHeightF * 0.5f;
    mElements[0].mPointsY[3] = quadHeightF * 0.5f;

    mPos.center = mPosition;

    // ScaledParticle::Update пропускается
    AnimParticleNode::Update();
}

// 0x59DE50 - ScaledParticle::Render цветом слота пыли палитры (MATERIAL_USE_COL)
int WheelDustParticle::Render(int renderFlags, Renderer* renderer) {
    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_USE_COL;
    effect.mColorId  = mColorSlot;
    return RenderScaled(renderFlags, renderer, effect);
}

// 0x4BB1B0 - эмиттер. Пылит колесо, чья тряска на грунте amount (0.1..0.4) выше порога; частота и
// размер клубов растут с тряской. Частота задана в секунду и разыгрывается одной выборкой
// VisualRand за кадр, поэтому поток ровный при любом fps и не упирается в лимит живых пылинок.
// Порядок rand (VisualRand): гейт -> стартовый размер -> финальный размер -> коэффициент скорости
// (только при удачном PoolAlloc) -> три выборки в ctor
void EmitWheelDust(Vector3* pos, const Vector3* wheelVel, float amount, int32 unused) {
    (void)unused; // четвёртый аргумент не используется (оба сайта шлют 1)

    if (!IsDustWeatherOk()) {
        return;
    }
    if (!(gWheelDustEnabled >= 0.5f)) {
        return;
    }
    // NaN - без пыли
    float strength = amount / gDustSettings.fullShake;
    if (!(strength > 0.0f)) {
        return;
    }
    if (strength > 1.0f) {
        strength = 1.0f;
    }
    const double chance = static_cast<double>(gDustSettings.ratePerWheel) * strength * gTheGamePtr->mGlobalRate;
    if (!(static_cast<double>(VisualRand()) * kKingRandScale < chance)) {
        return;
    }

    double fps = 1.0f / gTheGamePtr->mGlobalRate;
    if (fps > 20.0f) {
        fps = 20.0f;
    }
    const int32 maxLive = static_cast<int32>(
        static_cast<double>(static_cast<uint32>(gGeometryKeyLimit)) * fps * 0.05f);
    if (static_cast<uint32>(gDustParticleCount) > static_cast<uint32>(maxLive)) {
        return;
    }

    const float sizeScale = gDustSettings.minSizeScale + (1.0f - gDustSettings.minSizeScale) * strength;
    const float sizeStart = (VisualRand() * kKingRandScale * gDustSettings.sizeSpread + 1.0f) * gDustSettings.startHeight * sizeScale;
    const float sizeEnd   = (VisualRand() * kKingRandScale * gDustSettings.sizeSpread + 1.0f) * gDustSettings.endHeight * sizeScale;

    PoolNode* const node = PoolAlloc(0xC8, gWheelDustPool);
    if (node) {
        const float drift      = VisualRand() * kKingRandScale * 0.1f + 0.8f;
        const Vector3 velocity = *wheelVel * (drift * gDustSettings.driftSpeed);
        new (node) WheelDustParticle(gTheGamePtr, pos, &velocity, sizeStart, sizeEnd, gDustMaterials, gDustMaterialsCount, 0, gDustSettings.lifetime);
    }
}
