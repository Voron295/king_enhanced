#include "WeldingSparkles.h"

#include "core/KingRand.h"
#include "game/blocks/BlockGenerator.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/TaskParticles.h"
#include "math/Vector3.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

namespace {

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
    if (renderer != gMenuControls->GetTheGame()->mRenderer) {
        return 0;
    }
    // Искра - новая частица мира, перерисовка его не двигает
    if (gMenuControls->GetTheGame()->mRedrawOnly) {
        return 1;
    }

    ShapeParams* params = &block->mParams;
    if (!params || params->mValueCount != kWeldingValueCount) {
        return 0;
    }

    const float* values = reinterpret_cast<const float*>(params->mValues);
    Vector3 pos {values[0], values[1], values[2]};

    const float dirX = values[3];
    const float dirY = values[4];
    const float dirZ = values[5];

    // Одна искра за тик мира и только в ~40% тиков; сравнение строгое. С фиксированным шагом отрисовка
    // идёт по кадру, поэтому попыток столько, сколько проходов в кадре
    for (int32 attempt = 0; attempt < gMenuControls->GetTheGame()->GetDrawSpawnCount(); ++attempt) {
        if (static_cast<double>(VisualRand()) * kKingRandScale <= kSparkChance) {
            continue;
        }
        // Разгон округляется до float до умножения на случайную долю
        const float spreadX = dirX * kSparkSpread;
        const float spreadY = dirY * kSparkSpread;
        const float spreadZ = dirZ * kSparkSpread;

        // Сама доля [0.2 .. 1.0] не округляется до float
        const double speed = static_cast<double>(VisualRand()) * kSparkSpeedRand + kSparkSpeedBase;

        Vector3 velocity {static_cast<float>(spreadX * speed),
            static_cast<float>(spreadY * speed),
            static_cast<float>(spreadZ * speed)};

        EmitSparks(&pos, &velocity, 1);
    }

    // Возвращает 1 независимо от того, вылетела искра или гейт её съел
    return 1;
}
