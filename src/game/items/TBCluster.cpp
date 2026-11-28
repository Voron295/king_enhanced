#include "game/items/TBCluster.h"

#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "game/items/MovingItem.h"
#include "game/ovl/OvlBase.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"       // TechDataAdd::mNodeName
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataAdd / gTechDataAddCount
#include "game/world/NamedResourceStorage.h"
#include "net/InetMessage.h"

#include <cstdio>
#include <new>

// 0x52ADB0. Цикл поиска LOD читает строку без счётчика цикла: условие инвариантно,
// и mLod всегда остаётся 0, LOD 1..4 недостижимы.
TBCluster::TBCluster(int32 techId, int32 guest)
    : mTechId(techId), mGuest(guest) {
    const TBClusterSlotRow& row = gTBClusterRows[techId];
    for (int32 i = 0;;) {
        if (row.mObj[0] != nullptr && row.mRefs[0] != 0) {
            mLod = i;
            break;
        }
        if (++i >= 5) {
            break;
        }
    }

    // Первая ссылка на LOD - поднять ресурс.
    if (gTBClusterRows[techId].mRefs[mLod] == 0) {
        OvlBase* const res = gTBClusterRows[techId].mObj[mLod];
        if (res != nullptr) {
            res->Reinit();
        }
    }
    ++gTBClusterRows[mTechId].mRefs[mLod];
}

// 0x52AF20. Диагностика при отрицательном счётчике форматируется в локальный
// буфер и никуда не выводится.
TBCluster::~TBCluster() {
    --gTBClusterRows[mTechId].mRefs[mLod];

    if (gTBClusterRows[mTechId].mRefs[mLod] == 0) {
        OvlBase* const res = gTBClusterRows[mTechId].mObj[mLod];
        if (res != nullptr) {
            res->Deinit();
        }
    }

    const int32 refs = gTBClusterRows[mTechId].mRefs[mLod];
    if (refs < 0) {
        char buf[200];
        std::sprintf(buf, "~_TBCluster: numT=%d numOLV=%d", mTechId, refs);
    }
}

void TBCluster::SetLod(int32 lod) {
    if (lod == mLod || lod < 0 || lod >= 5) {
        return;
    }
    TBClusterSlotRow& row = gTBClusterRows[mTechId];
    if (row.mObj[lod] == nullptr) {
        return;
    }
    --row.mRefs[mLod];
    if (row.mRefs[mLod] == 0) {
        if (row.mObj[mLod] != nullptr) {
            row.mObj[mLod]->Deinit();
        }
    }
    mLod = lod;
    if (mGuest == 0) {
        SendLodState(1);
    }
    if (row.mRefs[mLod] == 0) {
        row.mObj[mLod]->Reinit();
    }
    ++row.mRefs[mLod];
}

void TBCluster::SendLodState(int32 mode) {
    int32 payload[4];
    payload[0] = mOwnerNetId;
    payload[1] = MovingItem::kItemMsgClusterLod;
    payload[2] = mode;
    int32 size = 0x0C;
    if (mode == 1) {
        payload[3] = mLod;
        size       = 0x10;
    }
    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, payload, size);
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x52ACB0. Если есть общий ресурс "<узел>_car_cl", он ложится в LOD 0, а LOD 1..4
// гасятся; иначе каждый LOD ищется по своему имени "<узел><k+1>_car_cl".
// Первый FindBlockByName с nullptr-контейнером ищет в реестре именованных ресурсов,
// там же лежат "hit_*"-деревья.
void ReloadTBClusterResources() {
    for (int32 i = 0; i < gTechDataAddCount; ++i) {
        TBClusterSlotRow& row  = gTBClusterRows[i];
        const char* const node = gTechDataAdd[i].mNodeName;
        char name[96];

        std::sprintf(name, "%s_car_cl", node);
        row.mObj[0]  = NamedResourceStorage::GetByName<OvlBase>(name);
        row.mRefs[0] = 0;
        if (row.mObj[0] != nullptr) {
            for (int32 lod = 1; lod < 5; ++lod) {
                row.mObj[lod]  = nullptr;
                row.mRefs[lod] = 0;
            }
        } else {
            for (int32 lod = 0; lod < 5; ++lod) {
                std::sprintf(name, "%s%d_car_cl", node, lod + 1);
                row.mObj[lod]  = NamedResourceStorage::GetByName<OvlBase>(name);
                row.mRefs[lod] = 0;
            }
        }

        std::sprintf(name, "hit_%s", node);
        BlockBase* const hitTree = BlockContainer::FindBlockByName(nullptr, name);
        row.mCaseNode            = nullptr;
        if (hitTree != nullptr) {
            row.mCaseNode = BlockContainer::FindBlockByName(
                static_cast<BlockContainer*>(hitTree), "CollisionKey");
        }
    }
}
