#include "WeldingSparkles.h"

#include "core/KingRand.h"
#include "game/blocks/BlockGenerator.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/TaskParticles.h"
#include "graphics/Renderer.h"
#include "math/Vector3.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

#include <vector>

namespace {

struct WeldingPost {
    Vector3 mPos;
    Vector3 mDir;
};

// Посты, нарисованные главным видом с прошлого шага сцены
std::vector<WeldingPost> gVisiblePosts;

// Своего типа у записи в файле нет, поэтому единственный признак дескриптора - длина:
// 6 float, [0..2] позиция поста, [3..5] единичное направление разлёта
const int32 kWeldingValueCount = 6;

// kSparkSpeedRand задан точными битами: литерал 0.8f / 32767.0f даёт на один ULP меньше
const float kSparkChance    = 0.6f;           // 0x3F19999A
const float kSparkSpread    = 16.0f;          // 0x41800000
const float kSparkSpeedRand = 2.4414809e-05f; // 0x37CCCE67
const float kSparkSpeedBase = 0.2f;           // 0x3E4CCCCD

// Байты mPad не инициализируются: в сеть уходит мусор стека
struct SparksPacket {
    uint8 mKind;
    uint8 mPad[3];
    Vector3 mPos;
    Vector3 mVelocity;
};

void EmitSparksOfKind(float enabled, uint8 kind, Vector3* pos, Vector3* velocity, int32 broadcastToMp) {
    // NaN гасит искры
    if (!(enabled > 0.5f)) {
        return;
    }
    if (broadcastToMp && (gMenuControls->GetRecordPlayState() == kRecordOn || gMenuControls->GetMultiplayerMode())) {
        SparksPacket packet;
        packet.mKind     = kind;
        packet.mPos      = *pos;
        packet.mVelocity = *velocity;
        gTheGamePtr->mFramePacket.AddDataBlock(kNetMsgEffectAtPos, &packet, static_cast<int32>(sizeof(packet)));
    }
    double count = velocity->Length() * 6.0f;
    // NaN проходит без клампа
    if (count > 100.0f) {
        count = 100.0f;
    }
    gTaskParticles->Emit(pos, velocity, static_cast<uint32>(static_cast<int32>(count)));
}

} // namespace

void EmitSparks(Vector3* pos, Vector3* velocity, int32 broadcastToMp) {
    EmitSparksOfKind(gSparksEnabled, kNetEffectSparks, pos, velocity, broadcastToMp);
}

void EmitSparksType2(Vector3* pos, Vector3* velocity, int32 broadcastToMp) {
    EmitSparksOfKind(gSparks2Enabled, kNetEffectSparks2, pos, velocity, broadcastToMp);
}

// 0x4CC020
int WeldingSparklesResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block) {
    (void)renderFlags;
    if (!renderer->GetView().Has(kViewPrimary)) {
        return 0;
    }
    // Перерисовка идёт без шага сцены и отметила бы пост повторно
    if (gMenuControls->GetTheGame()->IsRedrawFrame()) {
        return 1;
    }

    ShapeParams* params = &block->mParams;
    if (!params || params->mValueCount != kWeldingValueCount) {
        return 0;
    }

    const float* values = reinterpret_cast<const float*>(params->mValues);
    gVisiblePosts.push_back({{values[0], values[1], values[2]}, {values[3], values[4], values[5]}});
    return 1;
}

void StepWeldingSparkles() {
    if (!gTaskParticles) {
        gVisiblePosts.clear();
        return;
    }
    for (WeldingPost& post : gVisiblePosts) {
        // Одна искра за шаг и только в ~40% шагов
        if (static_cast<double>(VisualRand()) * kKingRandScale > kSparkChance) {
            const double speed = static_cast<double>(VisualRand()) * kSparkSpeedRand + kSparkSpeedBase;
            Vector3 velocity   = post.mDir * static_cast<float>(kSparkSpread * speed);
            // Посты рисует у себя каждая станция и воспроизведение: в сеть и в запись искры не идут
            EmitSparks(&post.mPos, &velocity, 0);
        }
    }
    gVisiblePosts.clear();
}
