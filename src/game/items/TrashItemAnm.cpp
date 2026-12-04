#include "game/items/TrashItemAnm.h"

#include "audio/Sound.h"
#include "core/Log.h" // WriteLogError
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/world/NamedResourceStorage.h"
#include "math/EngineAxes.h"
#include "net/InetMessage.h"

#include <cstring>

namespace {

// 0x5E4870 - пустой обработчик на случай, когда фабрика прислала nullptr
void TrashSpawnNull(Vehicle*, double) {}

} // namespace

// 0x52E1C0 / 0x52E360 / 0x52E2A0 / 0x52E410: forward всех аргументов, кроме
// последнего, в парный ctor TrashItem, затем InitSpawn(последний аргумент).

// 0x52E1C0 - хозяин, поза матрицей
TrashItemAnm::TrashItemAnm(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 mode, TrashSpawnCallback callback)
    : TrashItem(game, poseRoot, carNode, pose, techId, subNum, mode) {
    InitSpawn(callback);
}

// 0x52E360 - хозяин, поза у узла
TrashItemAnm::TrashItemAnm(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 mode, TrashSpawnCallback callback)
    : TrashItem(game, carNode, techId, subNum, mode) {
    InitSpawn(callback);
}

// 0x52E2A0 - гость, поза матрицей
TrashItemAnm::TrashItemAnm(TheGame* game, BlockBase* poseRoot, BlockContainer* carNode, const Matrix* pose, int32 techId, int32 subNum, int32 netId, int32 mode, TrashSpawnCallback callback)
    : TrashItem(game, poseRoot, carNode, pose, techId, subNum, netId, mode) {
    InitSpawn(callback);
}

// 0x52E410 - гость, поза у узла
TrashItemAnm::TrashItemAnm(TheGame* game, BlockContainer* carNode, int32 techId, int32 subNum, int32 netId, int32 mode, TrashSpawnCallback callback)
    : TrashItem(game, carNode, techId, subNum, netId, mode) {
    InitSpawn(callback);
}

// 0x52E4F0
void TrashItemAnm::InitSpawn(TrashSpawnCallback callback) {
    mSpawnRoom = mBlockA;

    const Matrix lift = Matrix::Translation(gWorldUp.x * 10.0f,
        gWorldUp.y * 10.0f,
        gWorldUp.z * 10.0f);
    mSpawnPose        = mPosMatrixA * lift;

    if (callback != nullptr) {
        mSpawnCallback = callback;
    } else {
        mSpawnCallback = &TrashSpawnNull;
    }

    mSound = NamedResourceStorage::GetByName<Sound>("ovation1Sound");
}

void TrashItemAnm::OnPhysics() {
    if (mSpawnState == kSpawnReturnPending) {
        mSpawnState = kSpawnReturned;
        SetPoseSafe(mSpawnRoom, &mSpawnPose);
        SetV(&gZeroVector, nullptr);
        SetIW(&gZeroVector, nullptr);
    }
    // NaN эффект не гасит.
    if (mEffect && gViewProvider->mTimePassed - mEffectTime > 2.0) {
        BlockRef::SetActiveList(mEffect, 0);
        mEffect = nullptr;
    }
    TrashItem::OnPhysics();
    if (mHadContact != 0 && mSpawnState == kSpawnReturned) {
        mSpawnState = kSpawnNone;
    }
}

// Блочный слот 12, 0x52E6B0
int TrashItemAnm::Render(int renderFlags, Renderer* renderer) {
    return TrashItem::Render(renderFlags, renderer);
}

void TrashItemAnm::OnContact(ColPoint* contact) {
    if (mIsGuest != 0) {
        return;
    }
    const ShapeParams* const params = contact->mHitShapeParams;
    if (contact->mHitOwner == nullptr && params && params->mFlags == 2 && params->mParam == 2 && params->mValueCount != 0 && params->mValues) {
        float value;
        std::memcpy(&value, &params->mValues[0], sizeof(value));
        if (mEffect) {
            BlockRef::SetActiveList(mEffect, 0);
        }
        if (mKnocker) {
            // Имя эффекта лежит строкой сразу за значением, не длиннее 100 символов.
            const char* const src = reinterpret_cast<const char*>(&params->mValues[1]);
            char effectName[101];
            int32 len = 0;
            while (len < 100 && src[len] != 0) {
                effectName[len] = src[len];
                ++len;
            }
            effectName[len] = 0;
            BroadcastKnockdown(mKnocker, value, effectName);
            ShowKnockdown(mKnocker, value, effectName);
            mSpawnState = kSpawnReturnPending;
        }
        mKnocker = nullptr;
    }
    if (contact->mHitOwner) {
        MovingItem* const item = ValidateRegistryPtr(static_cast<MovingItem*>(contact->mHitOwner));
        if (item) {
            mKnocker = VehicleFromContactItem(item);
        }
    }
}

// Слот 44, 0x52E690. Пока идёт возврат на место спавна, сетевой удар игнорируется.
void TrashItemAnm::OnNetHit(void* msg) {
    if (mSpawnState == kSpawnNone) {
        MovingItem::OnNetHit(msg);
    }
}

// Слот 49, 0x52E8C0 - базовый приёмник; если он сообщение не съел - сверить netId
// (расхождение только пишется в лог) и обработать свой тип 10.
int TrashItemAnm::ReceiveNetMessage(void* msg) {
    if (!MovingItem::ReceiveNetMessage(msg)) {
        int32* const block = static_cast<int32*>(msg);
        if (block[0] != mNetMessageId) {
            WriteLogError("_MovingItem::receiveNetMessage():receivednetid!=netID");
        }
        if (block[1] != 10) {
            return 0;
        }
        ApplyNetHitBlock(block + 2);
    }
    return 1;
}

void TrashItemAnm::ApplyNetHitBlock(void* data) {
    const int32* const block = static_cast<const int32*>(data);
    const int32 ownerId      = block[0];
    float value;
    std::memcpy(&value, &block[1], sizeof(value));
    const char* const effectName = reinterpret_cast<const char*>(&block[3]);
    Vehicle* knocker             = nullptr;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh->mVrSlot == ownerId) {
            knocker = veh;
            break;
        }
    }
    ShowKnockdown(knocker, value, effectName);
}

void TrashItemAnm::BroadcastKnockdown(Vehicle* knocker, float value, const char* effectName) {
    struct KnockdownBlock {
        int32 netId;
        int32 kind;
        int32 ownerId;
        float value;
        int32 nameSize;
        char name[380];
    } block;
    const int32 nameSize = static_cast<int32>(std::strlen(effectName)) + 1;
    block.netId          = mNetMessageId;
    block.kind           = 10;
    block.ownerId        = knocker->mVrSlot;
    block.value          = value;
    block.nameSize       = nameSize;
    std::memcpy(block.name, effectName, nameSize);
    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, &block, nameSize + 0x14);
    gViewProvider->SendMsgToAllPlayers(&msg);
}

void TrashItemAnm::ShowKnockdown(Vehicle* knocker, float value, const char* effectName) {
    if (knocker && knocker->GetTask()->mIsGuest == 0) {
        mSpawnCallback(knocker, value);
    }
    PlaySoundEffectAt(mSound, 1.0f, 1.0f, &gWorldFront);
    mEffect = static_cast<BlockContainer*>(BlockContainer::FindBlockByName(nullptr, effectName));
    BlockRef::SetActiveList(mEffect, 1);
    mEffectTime = static_cast<float>(gViewProvider->mTimePassed);
}
