#include "game/ai/PlayerSwap.h"

#include "game/ai/AiSchemeLoad.h" // FindAiMessage
#include "game/ai/DsstData.h"
#include "game/ai/Player.h"
#include "game/ai/PlayerGuilt.h"
#include "game/core/TheGame.h" // ApplyOrderCargoToVehicle
#include "game/economy/AiCompany.h"
#include "game/economy/DeliveryOrder.h"
#include "ui/menu/ingame/InGameMenu.h" // ShowSomeMessageToPlayer

#include <utility>
#include <vector>

// 0x472400
void SyncOrderWaypoints(PlayerId p) {
    DeliveryOrder* const order = GetAiPlayerVehData(&*p);
    if (order) {
        order->SyncCompetitors(p);
    }
}

// 0x472430
void SnapshotOrderCompetitors(PlayerId p) {
    DeliveryOrder* const order = GetAiPlayerVehData(&*p);
    if (order) {
        order->SnapshotCompetitors();
    }
}

namespace {

// 0x4739E0
void SwapDests(std::vector<DsstData>& a, std::vector<DsstData>& b) {
    std::vector<DsstData> tmp;
    tmp = a;
    a   = b;
    b   = tmp;
}

PlayerGuilt& Guilt(AI_Player& ai) {
    return ai.mGuilt;
}

} // namespace

// 0x473BC0
int32 SwapPlayerVehicles(PlayerId a, PlayerId b, int32 flags) {
    AI_Player& aiA = *a;
    AI_Player& aiB = *b;

    if ((flags & 1) == 0) {
        const double valueA = GetPlayerNetTractorValue(a);
        const double diff   = valueA - GetPlayerNetTractorValue(b);
        // NaN - во вторую ветку
        if (diff > 0.0) {
            if (aiB.mRole == kRoleHuman && diff > aiB.mMoney) {
                ShowSomeMessageToPlayer(FindAiMessage("NOT_ENOUGH_MONEY"));
                return -2;
            }
        } else if (aiA.mRole == kRoleHuman && -diff > aiA.mMoney) {
            ShowSomeMessageToPlayer(FindAiMessage("NOT_ENOUGH_MONEY"));
            return -1;
        }
        aiB.mMoney = aiB.mMoney - diff;
        aiA.mMoney = diff + aiA.mMoney;
    }
    if ((flags & 1) == 0) {
        DropOrders(a);
        DropOrders(b);
    }
    if (aiA.mRole == kRoleHuman) {
        SnapshotOrderCompetitors(a);
    }
    if (aiB.mRole == kRoleHuman) {
        SnapshotOrderCompetitors(b);
    }

    // Временный маршрут живёт до конца функции - буфер отдаётся пулу после праймера
    const std::vector<Hop> hopsA(aiA.mHops);
    aiA.mHops = aiB.mHops;
    aiB.mHops = hopsA;

    SwapDests(aiA.mDests, aiB.mDests);

    PositionId posA = aiA.mPosition;
    PositionId posB = aiB.mPosition;
    aiA.UpdatePosition(&posB);
    aiB.UpdatePosition(&posA);

    std::swap(aiA.mVrRight, aiB.mVrRight);
    std::swap(aiA.mVrTop, aiB.mVrTop);
    std::swap(aiA.mVrAt, aiB.mVrAt);
    std::swap(aiA.mCabPos, aiB.mCabPos);
    std::swap(aiA.mVrId, aiB.mVrId);
    std::swap(aiA.mTractorOrders, aiB.mTractorOrders);
    std::swap(aiA.mTrailerOrders, aiB.mTrailerOrders);
    std::swap(aiA.mPrevPosX, aiB.mPrevPosX);
    std::swap(aiA.mPrevPosY, aiB.mPrevPosY);
    std::swap(aiA.mPrevPosZ, aiB.mPrevPosZ);
    std::swap(aiA.mSmoothedSpeed, aiB.mSmoothedSpeed);
    std::swap(aiA.mSpeed, aiB.mSpeed);
    std::swap(aiA.mSmoothedSpeedFilter, aiB.mSmoothedSpeedFilter);
    std::swap(aiA.mSpeedFilter, aiB.mSpeedFilter);
    std::swap(Guilt(aiA), Guilt(aiB));

    if (aiA.mRole != kRoleDealer) {
        ReleaseRaceRecordByNode(a);
        aiA.mActivity = AI_Player::kActivityIdle;
    }
    if (aiB.mRole != kRoleDealer) {
        ReleaseRaceRecordByNode(b);
        aiB.mActivity = AI_Player::kActivityIdle;
    }
    ResetPlayerCurrentTask(a);
    ResetPlayerCurrentTask(b);
    CancelSellingOrHiring(a);
    CancelSellingOrHiring(b);

    // Бит 0 флагов (позиция от кабины) меняется местами, главному игроку - всегда 1
    const uint32 flagsA = aiA.mFlags;
    const uint32 flagsB = aiB.mFlags;
    aiA.mFlags          = (flagsA & ~AI_Player::kFlagVrDriven) | (flagsB & AI_Player::kFlagVrDriven);
    aiB.mFlags          = (flagsB & ~AI_Player::kFlagVrDriven) | (flagsA & AI_Player::kFlagVrDriven);
    if (aiA.mRole == kRoleHuman) {
        aiA.mFlags |= AI_Player::kFlagVrDriven;
    }
    if (aiB.mRole == kRoleHuman) {
        aiB.mFlags |= AI_Player::kFlagVrDriven;
    }
    if (aiA.mRole == kRoleHuman) {
        SyncOrderWaypoints(a);
    }
    if (aiB.mRole == kRoleHuman) {
        SyncOrderWaypoints(b);
    }

    if (IsLocalHuman(a) || IsLocalHuman(b)) {
        ApplyOrderCargoToVehicle();
    }
    AccountForChangeInLoadState(a);
    AccountForChangeInLoadState(b);
    RefreshPlayerFlags(a);
    RefreshPlayerFlags(b);
    PrimeLoadEntities();
    return 0;
}
