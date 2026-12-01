#include "game/ai/Present.h"

#include "core/GameHeap.h"       // gPoolFreeListsText
#include "core/Log.h"
#include "game/ai/EVehicle.h"    // gEVehicles
#include "game/ai/Player.h"      // PrintAimsLog, gAimsPresentIdScratch, StateDumpMark
#include "game/ai/PresentLife.h" // RemovePresent
#include "game/ai/TrashBoxRecord.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "game/economy/AiTown.h"
#include "game/economy/DeliveryOrder.h"
#include "game/economy/Merchandise.h"
#include "game/economy/PeriodicJob.h" // GetAiGameTime
#include "game/economy/VehicleOrders.h"
#include "game/items/TBCluster.h"
#include "game/items/TrashFactory.h" // TrashVrRecord, GetAONumberFromTech
#include "game/ovl/OvlBase.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h" // gNodes
#include "game/road/WayRegistry.h" // dRoom, WayModule
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h" // gTechDataAdd
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "math/EngineAxes.h" // gZeroVector
#include "ui/menu/MenuControls.h"

#include <cstdio>
#include <cstring>

int32 PresentIdGetFlags(PresentId id) {
    if (IsPresentIdInvalid(id)) {
        std::sprintf(gAimsPresentIdScratch, "()");
        PrintAimsLog(33, 100, kAiMainFile, kAiMainId, 0x40D2, "Invalid id", "PresentId", gAimsPresentIdScratch);
    }
    return (*id)->mFlags;
}

// У хендла "презента нет" (end()) записи нет: голова списка не инициализирована
int IsPresentIdInvalid(PresentId id) {
    if (id == gPresents.end()) {
        return 1;
    }
    const Present* p = *id;
    if (!p || p->mMagic != Present::kMagicAlive) {
        return 1;
    }
    return 0;
}

void AimsPresentAssert(int32 line) {
    std::strcpy(gAimsPresentIdScratch, "()");
    PrintAimsLog(33, 100, kAiMainFile, kAiMainId, line, "Invalid id", "PresentId", gAimsPresentIdScratch);
}

static char* StringOrNull(std::vector<char>& s) {
    return s.empty() ? nullptr : s.data();
}

static const EVehicle* EVehicleOrNull(int32 index) {
    return static_cast<uint32>(index) < gEVehicles.size() ? gEVehicles[static_cast<size_t>(index)] : nullptr;
}

static bool IsSemitrailerLookValid(int32 techIndex, int32 colorId) {
    return static_cast<uint32>(techIndex) < ARRAY_SIZE(gVehicleNodes) && static_cast<uint32>(colorId) < ARRAY_SIZE(gVehicleNodes[0].mCarClassRes);
}

static bool IsTrashTechValid(int32 techIndex) {
    return static_cast<uint32>(techIndex) < ARRAY_SIZE(gTBClusterRows);
}

// 0x41C0D0
void GetPresentData(PlayerId player, PresentId present, PresentData* out) {
    static const char* const kName = "getPresentData(PlayerId player, PresentId present, GetPresentData & pd )";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (player != gPlayersPool.end() && IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(6221);
    }
    if (IsPresentIdInvalid(present)) {
        AimsPresentAssert(6224);
    }

    const Present* p = *present;
    out->mFlags      = p->mFlags;
    out->mPos        = p->mPos.ToVector3();

    const int32 nodeIndex  = p->mNodeId;
    const dNode* basisNode = nullptr;
    if (nodeIndex == -1) {
        LocalRoadParameters rp;
        GetRoadParameters(p->mPosId, &rp);
        out->mRoomId     = rp.mRoomId;
        out->mModuleId   = rp.mModuleId;
        out->mModuleName = rp.mModuleName;
        out->mRoomName   = rp.mRoomName;
    } else {
        const dNode* node = gNodes[nodeIndex];
        out->mRoomId      = node->mRoom->mId;
        out->mModuleId    = node->mModule->mId;
        out->mModuleName  = StringOrNull(node->mModule->mName);
        out->mRoomName    = StringOrNull(node->mRoom->mName);
        if (node->mFlags & dNode::kFlagHasBasis) {
            basisNode = node;
        }
    }

    if (basisNode) {
        out->mMatrix = Matrix(basisNode->mBasisRight.ToVector3(), basisNode->mBasisTop.ToVector3(), basisNode->mBasisAt.ToVector3(), basisNode->mBasisPos.ToVector3());
    } else {
        const dVector3 target = GetCoordinatesByPosIdD(p->mPosId);
        const dVector3 dir    = target - p->mPos;
        const dOrientation o  = GetOrientationFromDir(&p->mPos, &dir);
        out->mMatrix          = Matrix(o.mRight.ToVector3(), o.mDir.ToVector3(), o.mUp.ToVector3(), o.mCenter.ToVector3());
    }

    OrderInfo& info                     = out->mOrder;
    const TownOrder* const cargo        = p->mOrders ? nullptr : p->mCargo;
    const AI_Town* const cargoTown      = cargo ? FindTownByIndex(cargo->mDestTownId) : nullptr;
    const Merchandise* const cargoMerch = cargo ? FindMerchandiseByIndex(cargo->mMerchId) : nullptr;
    if (cargoTown && cargoMerch) {
        const Merchandise& merch = *cargoMerch;
        info.mMerchId            = cargo->mMerchId;
        info.mDestTownName       = cargoTown->mDisplayName;
        info.mMerchName          = merch.mName;
        info.mDeliveryTime       = cargo->mBaseValue;
        if (player != gPlayersPool.end()) {
            double load;
            double volume;
            double count;
            CalcPlayerOrderCapacity(player, &load, &volume, &count, &merch, -1);
            info.mWeight = load;
            info.mVolume = volume;
            DeliveryOrder order;
            InitOrderFromCargo(&order, cargo, -1, p->mPosId, count);
            order.mStatus = DeliveryOrder::kStatusPresentCargo;
            CalcOrderReward(player, &order, 1, (*player).mTrailerOrders != nullptr);
            if ((*player).mTrailerOrders) {
                info.mDeliveryTime = 1.3 * info.mDeliveryTime;
            }
            const double reward = order.GetRewardWithBonus(0.0, 0);
            info.mMoney         = reward;
            info.mProgress      = reward;
        }
        info.PublishTexts();
    }

    out->mTechIndex       = -1;
    out->mColorId         = -1;
    VehicleOrders* orders = p->mOrders;
    if (orders) {
        const EVehicle* const veh = EVehicleOrNull(orders->mId.mId);
        if (veh) {
            out->mTechIndex = veh->mTechIndex;
            out->mColorId   = veh->mColorId;
        }
        DeliveryOrder* const order          = orders->mOrders.empty() ? nullptr : &orders->mOrders.front();
        const AI_Town* const orderTown      = order ? FindTownByIndex(order->mDestTownId) : nullptr;
        const Merchandise* const orderMerch = order ? FindMerchandiseByIndex(order->mMerchId) : nullptr;
        if (veh && orderTown && orderMerch) {
            if (player != gPlayersPool.end()) {
                RefreshOrderForPlayer(player, order, orders->mId.mId);
            }
            const Merchandise& merch = *orderMerch;
            info.mMerchId            = order->mMerchId;
            info.mDestTownName       = orderTown->mDisplayName;
            info.mMerchName          = merch.mName;
            if (p->mDroppedByPlayer) {
                info.mDeliveryTime = order->mDeadline - GetAiGameTime();
                info.mTimeLeft     = order->mDeadline - GetAiGameTime();
            } else {
                info.mDeliveryTime = order->mDeliveryTime;
                info.mTimeLeft     = order->mDeliveryTime;
            }
            info.mWeight    = merch.mUnitWeight * order->mQuantity;
            info.mVolume    = merch.mUnitVolume * order->mQuantity;
            info.mMoney     = order->GetRewardWithBonus(0.0, order->mStatus == DeliveryOrder::kStatusTownOrder);
            info.mProgress  = GetOrderProfit(order, 0.0, order->mStatus == DeliveryOrder::kStatusTownOrder, nullptr, nullptr);
            info.mPickupPos = order->mPickupPos;
            info.mCount     = order->mQuantity;
            info.mValid     = 1;
            info.PublishTexts();
        }
    } else if (static_cast<uint32>(p->mTrashBoxId) < gTrashBoxes.size()) {
        const TrashBoxRecord* box = gTrashBoxes[static_cast<size_t>(p->mTrashBoxId)];
        out->mTechIndex           = box->mTechIndex;
        out->mColorId             = box->mColorId;
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x41F330
void PickPresentNow(PlayerId player, PresentId present) {
    static const char* const kName = "_pickPresent(PlayerId player, PresentId present)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(6853);
    }
    if (IsPresentIdInvalid(present)) {
        AimsPresentAssert(6854);
    }
    // Подбор чего угодно, кроме цистерны, снимает главного игрока с гонки.
    if (((*present)->mFlags & Present::kKindMask) != Present::kFuel) {
        disqualifyPlayer();
    }

    Present* const p = *present;
    if (p->mFlags & Present::kParked) {
        AimsFatal(0, 1, kAiMainFile, kAiMainId, 6870, "pickPresent called for a parked car", gPoolFreeListsText, gPoolFreeListsText);
    }

    if ((p->mFlags & Present::kSemitrailer) && p->mOrders) {
        // Блок заказов полуприцепа переезжает игроку, прежний SVEH сносится.
        AI_Player& ai = *player;
        delete ai.mTrailerOrders;
        ai.mTrailerOrders        = p->mOrders;
        ai.mTrailerOrders->mVrId = p->mVrId;
        p->mOrders               = nullptr;
        // У мирового полуприцепа дедлайн первого заказа запускается в момент
        // подбора, у брошенного игроком он уже идёт.
        if (!p->mDroppedByPlayer) {
            std::vector<DeliveryOrder>& orders = ai.mTrailerOrders->mOrders;
            if (!orders.empty()) {
                DeliveryOrder& first = orders.front();
                first.mDeadline      = GetAiGameTime() + first.mDeliveryTime;
            }
        }
        if (IsLocalHuman(player)) {
            SyncOrderWaypoints(player);
        }
    }

    if (p->mTrashBoxId != -1) {
        --gTrashBoxes[p->mTrashBoxId]->mLiveCount;
    }
    RemovePresent(present);
    ResetPlayerCurrentTask(player);
    RefreshTownAAOrderFlag(player);
    ApplyOrderCargoToVehicle();

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x41FB30 - одноразовый job "PresentPick": первый запуск в ближайший тик
// планировщика.
class PresentPickJob : public PeriodicJob {
public:
    PresentPickJob(PlayerIdNode* player, PresentNode* present)
        : PeriodicJob(nullptr, 0.0, "PresentPick") {
        mFlags |= kFlagOneShot;
        mNextTime = GetAiGameTime();
        mPlayer   = player;
        mPresent  = present;
    }

    // Живость проверяется только у записи игрока.
    void Run() override {
        const PlayerId player(mPlayer);
        if (IsPlayerIdInvalid(player)) {
            return;
        }
        PickPresentNow(player, PresentId(mPresent));
    }

private:
    PlayerIdNode* mPlayer; // 0x30
    PresentNode* mPresent; // 0x34
};

// 0x41F840
void SchedulePickPresent(PlayerId player, PresentId present) {
    static const char* const kName = "pickPresent(PlayerId player, PresentId present)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);

    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(6935);
    }
    if (IsPresentIdInvalid(present)) {
        AimsPresentAssert(6936);
    }
    if (((*present)->mFlags & Present::kKindMask) != Present::kFuel) {
        disqualifyPlayer();
    }

    if ((*present)->mFlags & Present::kParked) {
        PrintAimsLog(0, 1, kAiMainFile, kAiMainId, 6952, "pickPresent called for a parked car", gPoolFreeListsText, gPoolFreeListsText);
    } else {
        gJobScheduler.mJobs.insert(gJobScheduler.mJobs.begin(), new PresentPickJob(player.node(), present.node()));
    }

    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}

// 0x568E60 - сдвигать id до свободного слота реестра gTheGame; номер
// объекта внутри класса идёт по кругу 0..499.
static void FindFreeModuleId(int32* id) {
    int32 tries = 0;
    while (gTheGame->mModuleRegistry.GetById(*id)) {
        ++*id;
        if (*id % VrStateObj::kIdClassStride >= 500) {
            *id = VrStateObj::kIdClassStride * (*id / VrStateObj::kIdClassStride);
        }
        if (++tries > 500) {
            LogError("Not found free anm index", nullptr);
        }
    }
}

// 0x43FE40 - VR-слот презента; тот же id получает его блок заказов.
static void PresentIdSetModuleId(PresentId id, int32 vrId) {
    if (IsPresentIdInvalid(id)) {
        AimsPresentAssert(16685);
    }
    (*id)->mVrId = vrId;
    if (VehicleOrders* orders = (*id)->mOrders) {
        orders->mVrId = vrId;
    }
}

// 0x571A10 - анимобъект класса 200 + номер техники
// с записью TrashVrRecord; сразу подгружается по бюджету.
static int32 SpawnPresentTrashModule(TheGame* game, char* moduleName, const char* roomName, Matrix pose, int32 techIndex) {
    const int32 aoNumber = GetAONumberFromTech(techIndex);
    int32 id             = VrStateObj::kIdClassStride * (aoNumber + VrStateObj::kClassTrashBase);
    FindFreeModuleId(&id);
    ModuleRegistry& reg = game->mModuleRegistry;
    reg.CreateById(id, moduleName);

    const char* nodeName = gTechDataAdd[techIndex].mNodeName;
    BlockBase* node      = BlockContainer::FindBlockByName(nullptr, nodeName);
    if (!node) {
        LogError(nodeName, " not found");
    }

    // Хвосты имён не инициализируются: имя от 31 символа остаётся без нуля.
    TrashVrRecord rec;
    rec.mAoNumberTech    = aoNumber;
    rec.mSubNum          = id % VrStateObj::kIdClassStride;
    rec.mVelocity        = gZeroVector;
    rec.mAngularVelocity = gZeroVector;
    rec.mPose            = pose;
    strncpy(rec.mRoomName, roomName, 0x1F);
    strncpy(rec.mNodeName, node->mName, 0x1F);
    rec.mGuest    = 0;
    rec.mActivate = 0;
    rec.mNetId    = 0;
    reg.SetObjData(id, moduleName, sizeof(rec), &rec);

    VrStateObj* obj = reg.GetById(id);
    if (OvlBase* res = gTBClusterRows[techIndex].mObj[0]) {
        obj->mMemSize = res->GetCpuSize();
    }
    obj->StreamByBudget(&reg);
    return id;
}

// 0x571BB0 - анимобъект полуприцепа (класс 101) с
// записью VehicleStateRecord; techAndClass = tech + 1000 * класс окраски.
static int32 SpawnPresentSemitrailerModule(TheGame* game, char* moduleName, const char* roomName, Matrix pose, int32 techAndClass) {
    int32 id = VrStateObj::kClassSemitrailer * VrStateObj::kIdClassStride;
    FindFreeModuleId(&id);
    ModuleRegistry& reg = game->mModuleRegistry;
    reg.CreateById(id, moduleName);
    VrStateObj* obj = reg.GetById(id);

    if (OvlBase* res = gVehicleNodes[techAndClass % 1000].mCarClassRes[techAndClass / 1000]) {
        obj->mMemSize = res->GetCpuSize();
    } else {
        LogError("Not found cluster for semitrailer", nullptr);
    }

    VehicleStateRecord record(techAndClass, id % VrStateObj::kIdClassStride, roomName, &pose, gPlayersPool.end(), nullptr, 0.0f, 0, 0);
    reg.SetObjData(id, moduleName, sizeof(record), &record);
    return id;
}

// 0x4D8BE0. kPresentEventSpawn - презент появился в радиусе: завести (или
// освежить) его анимобъект; kPresentEventRemove - презент снят: выгрузить и удалить
// запись (полуприцепы kClassSemitrailer остаются). Возврат 0 на kPresentEventSpawn, иначе -1.
int PresentModuleCallback(void* handle, int event) {
    TheGame* game = gMenuControls->GetTheGame();
    PresentId present(static_cast<PresentNode*>(handle));

    if (event == kPresentEventSpawn) {
        PresentData pd;
        GetPresentData(GetCurrentPlayerId(), present, &pd);
        int32 vrId = (*present)->mVrId;
        if (vrId < 0) {
            const Matrix pose = pd.mMatrix;
            const int32 flags = PresentIdGetFlags(present);
            char* moduleName  = const_cast<char*>(pd.mModuleName);
            // Презент без опознанного вида техники остаётся без анимобъекта.
            if (flags & Present::kFuel) {
                if (IsTrashTechValid(pd.mTechIndex)) {
                    vrId = SpawnPresentTrashModule(game, moduleName, pd.mRoomName, pose, pd.mTechIndex);
                }
            } else if (flags & Present::kSemitrailer) {
                if (IsSemitrailerLookValid(pd.mTechIndex, pd.mColorId)) {
                    vrId = SpawnPresentSemitrailerModule(game, moduleName, pd.mRoomName, pose, pd.mTechIndex + 1000 * pd.mColorId);
                }
            } else if ((flags & Present::kCargo) || (flags & Present::kParked)) {
                if (IsTrashTechValid(pd.mTechIndex)) {
                    vrId = SpawnPresentTrashModule(game, moduleName, pd.mRoomName, pose, pd.mTechIndex);
                }
            }
            if (vrId < 0) {
                DebugLogOnce("present: no object for tech %d color %d in %s (module %s) - unknown tech or kind %d", pd.mTechIndex, pd.mColorId, pd.mRoomName, pd.mModuleName, flags);
            }
            PresentIdSetModuleId(present, vrId);
        } else {
            const int32 flags = PresentIdGetFlags(present);
            VrStateObj* obj   = game->mModuleRegistry.GetById(vrId);
            if (flags & Present::kSemitrailer) {
                if (obj) {
                    static_cast<VehicleStateRecord*>(obj->mPayload)->mPlayerId = gPlayersPool.end();
                }
                if (!IsSemitrailerLookValid(pd.mTechIndex, 0)) {
                    return 0;
                }
                if (OvlBase* res = gVehicleNodes[pd.mTechIndex].mCarClassRes[0]) {
                    if (obj) {
                        obj->mMemSize = res->GetCpuSize();
                    }
                }
            } else if (!IsTrashTechValid(pd.mTechIndex)) {
                return 0;
            } else if (OvlBase* res = gTBClusterRows[pd.mTechIndex].mObj[0]) {
                if (obj) {
                    obj->mMemSize = res->GetCpuSize();
                }
            }
        }
        return 0;
    }

    if (event == kPresentEventRemove) {
        PresentData pd;
        GetPresentData(GetCurrentPlayerId(), present, &pd);
        ModuleRegistry& reg = game->mModuleRegistry;
        const int32 vrId    = (*present)->mVrId;
        VrStateObj* obj     = reg.GetById(vrId);
        if (obj && vrId / VrStateObj::kIdClassStride != VrStateObj::kClassSemitrailer) {
            if (obj->mSpawned) {
                obj->Unload(&reg);
            }
            reg.BindAndSyncObj(nullptr, obj, 0);
            reg.RemoveById(vrId);
        }
    }
    return -1;
}
