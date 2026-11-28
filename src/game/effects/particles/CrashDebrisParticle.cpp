#include "game/effects/particles/CrashDebrisParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/NodePool.h"
#include "math/EngineAxes.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

#include <cmath>
#include <new>

NodePool* gCrashDebrisPool = nullptr; // 0x6F6AC0

CrashDebrisParticle::CrashDebrisParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount)
    : ScaledParticle(game, pos, size, size, size, size, frames, frameCount, 1000.0f, 3.0f, 100) {
    mFlags |= 1;
    mVelocity = *velocity;
    // Кадр атласа за жизнь не меняется (кадр 1000 с) - выбирается здесь
    int32 frameBias = static_cast<int32>(std::floor(static_cast<double>(VisualRand()) * frameCount * kKingRandScale));
    if (frameBias > frameCount - 1) {
        frameBias = frameCount - 1;
    }
    mFrameBias = frameBias;
    mSpin      = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) + 1.0f) * kParticleSpinPi);
}

void CrashDebrisParticle::Update() {
    const double dt     = mGame->mGlobalRate;
    const float step    = static_cast<float>(dt);
    const Vector3 accel = gWorldUp * mGravity;
    // Позиция по старой скорости и с a*dt^2 без половины
    mPosition = mPosition + mVelocity * step + accel * step * step;
    mVelocity += accel * step;
    mPos.center = mPosition;
    mSpinAngle  = static_cast<float>(mSpin * dt + mSpinAngle);
    RotateQuadUv(mSpinAngle, mUvRadiusU, mUvRadiusV);
    AnimParticleNode::Update();
}

int CrashDebrisParticle::Render(int renderFlags, Renderer* renderer) {
    return AnimParticleNode::Render(renderFlags, renderer);
}

void EmitCrashDebris(Vector3* pos, Vector3* normal, Vector3* velocity, float speed, int32 count, float size, int32 broadcast) {
    if (broadcast && (gMenuControls->GetRecordPlayState() == kRecordOn || gMenuControls->GetMultiplayerMode())) {
        // Байты mPad не инициализируются: в сеть уходит мусор стека
        struct CrashDebrisPacket {
            uint8 mKind;
            uint8 mPad[3];
            Vector3 mPos;
            Vector3 mNormal;
            Vector3 mVelocity;
            float mSpeed;
            int32 mCount;
            float mSize;
        } packet;
        packet.mKind     = kNetEffectCrashDebris;
        packet.mPos      = *pos;
        packet.mNormal   = *normal;
        packet.mVelocity = *velocity;
        packet.mSpeed    = speed;
        packet.mCount    = count;
        packet.mSize     = size;
        gTheGamePtr->mFramePacket.AddDataBlock(kNetMsgEffectAtPos, &packet, static_cast<int32>(sizeof(packet)));
    }
    // NaN-настройка осколков не даёт
    if (!(gCrashDebrisEnabled >= 0.5f)) {
        return;
    }

    // Базис плоскости поперёк нормали; NaN уходит к gWorldRight.
    // Нормаль вдоль -X даёт нулевой базис
    Vector3 tangent;
    if (normal->x > 0.01f || normal->y > 0.01f) {
        tangent = normal->Cross(gWorldUp);
    } else {
        tangent = normal->Cross(gWorldRight);
    }
    tangent                = tangent.Normalized();
    const Vector3 binormal = normal->Cross(tangent).Normalized();

    // Беззнаковый счётчик: отрицательный count крутит ~2^32 раз
    for (uint32 left = static_cast<uint32>(count); left != 0; --left) {
        const float r1        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float pieceSize = static_cast<float>(((VisualRand() * static_cast<double>(kKingRandScale) - r1) * 0.1f + 1.0f) * size);
        const float r3        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float r4        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        Vector3 dir           = binormal * r3 + tangent * r4;
        const float r5        = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        dir *= static_cast<float>(((VisualRand() * static_cast<double>(kKingRandScale) - r5) * 0.1f + 1.0f) * speed);
        const float r7      = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        const float inherit = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - r7) * 0.1f + 1.0f);
        dir += *velocity * inherit;
        if (PoolNode* const node = PoolAlloc(0xB4, gCrashDebrisPool)) {
            new (node) CrashDebrisParticle(gTheGamePtr, pos, &dir, pieceSize, gCrPartMaterials, gCrPartMaterialsCount);
        }
    }
}
