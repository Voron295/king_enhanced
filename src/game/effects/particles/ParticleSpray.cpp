#include "game/effects/particles/ParticleSpray.h"

#include "core/KingRand.h"
#include "game/effects/particles/FlyingParticleCloud.h"
#include "math/EngineAxes.h"

#include <cmath>

namespace {

const int32 kCloudPoints = 10;
const double kPi         = 3.1415926;
const float kMinLift     = 0.1f;
const float kSwayGain    = 1.2f;

} // namespace

ParticleSpray::ParticleSpray(int32 count, Vector3 pos, Vector3 dir, double speed, const uint32* palette, int32 paletteCount, int32 wide)
    : ParticleSystemElement(1.0) {
    mChildren = nullptr;
    FlyingParticleCloud::InitShapeTables();

    const Vector3 side = gWorldUp.Cross(dir).Normalized();
    for (int32 i = 0; i < count; ++i) {
        const double power = std::sqrt(((VisualRand() % 10) * 0.02 + 1.0) * speed * 0.2);
        const int32 sector = wide ? 2 : 4;
        const float yaw    = (float)((VisualRand() % 100 - 50) * kPi / (sector * 100));
        const Vector3 v    = Matrix::RotationZ(yaw).TransformPoint(dir);

        // Подъём меньше 0.1 (и NaN) поднимается до 0.1
        float lift = v.z;
        if (!(lift >= 0.1)) {
            lift = kMinLift;
        }
        const float k          = (float)(power * 10.0 / lift);
        const Vector3 velocity = {v.x * k, v.y * k, lift * k};

        Vector3 origin = pos;
        if (wide) {
            const Vector3 sway = side * (float)speed * kSwayGain;
            const float t      = (float)((VisualRand() % 10 - 5) * 0.1);
            origin += sway * t;
        }

        ParticleCloud* const cloud = new FlyingParticleCloud(kCloudPoints, origin, velocity, power + power);
        if (palette && paletteCount) {
            cloud->ApplyPalette(paletteCount, palette, gParticleBrightness);
        }
        if (mChildren) {
            cloud->InsertAfter(mChildren);
        } else {
            mChildren = cloud;
        }
    }
}

ParticleSpray::~ParticleSpray() {
    ParticleSystemElement* node = mChildren;
    while (node) {
        ParticleSystemElement* const next = static_cast<ParticleSystemElement*>(node->mNext);
        delete node;
        node = next;
    }
}

void ParticleSpray::Update(double dt) {
    ParticleSystemElement* node = mChildren;
    while (node) {
        ParticleSystemElement* const next = static_cast<ParticleSystemElement*>(node->mNext);
        node->Update(dt);
        // Элемент жив только при mLife > 0, NaN снимается
        if (!(node->GetLife() > 0.0)) {
            if (mChildren == node) {
                mChildren = next;
            }
            node->Remove();
            delete node;
        }
        node = next;
    }
    if (!mChildren) {
        mLife = -1.0;
    }
}

void ParticleSpray::Render(ParticleRenderContext* ctx) {
    for (ParticleSystemElement* node = mChildren; node; node = static_cast<ParticleSystemElement*>(node->mNext)) {
        node->Render(ctx);
    }
}
