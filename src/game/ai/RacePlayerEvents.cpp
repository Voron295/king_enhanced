#include "game/ai/RacePlayerEvents.h"

#include "audio/Sound.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "game/achievements/Achievements.h"
#include "game/ai/AiWorldStart.h" // SearchForNodeId
#include "game/ai/CareerSettings.h"
#include "game/ai/Player.h"
#include "game/core/TheGame.h"
#include "game/ovl/OvlBase.h"
#include "game/road/Road.h"
#include "game/tasks/TaskMess.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h" // gPlayerRunGate
#include "game/vehicle/VehicleGuilt.h"   // RetracePlayerToNode
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/Room.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuDriver.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/movie/ScreenElementMovie.h" // PlayMovie

#include <cstring>

// 0x696350 / 0x69634C - режимы кольца чекпоинтов (три / два узла). Писателей
// нет, всегда 0, поэтому коды 9/10 отдают -1.
static int32 gCheckPointRing3 = 0;
static int32 gCheckPointRing2 = 0;

// Кольцо узлов чекпоинтов: текущий, предыдущий, следующий.
static int32 sCheckPointCur  = -1;
static int32 sCheckPointPrev = -1;
static int32 sCheckPointNext = -1;

namespace {

// 0x568E60 - сдвигать id до свободного слота реестра gTheGame; номер
// объекта внутри класса идёт по кругу 0..499.
void FindFreeModuleId(int32* id) {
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

// Поза на дороге в позиции pos со сдвигом на полосу lane: (lane + 0.5) * 3.5
// вдоль gWorldRight, каждая компонента округляется до float.
Matrix LanePose(const PositionId& pos, int32 lane) {
    const double offset = (static_cast<double>(lane) + 0.5) * 3.5;
    const float x       = static_cast<float>(gWorldRight.x * offset);
    const float y       = static_cast<float>(gWorldRight.y * offset);
    const float z       = static_cast<float>(gWorldRight.z * offset);
    const Matrix road   = GetOrientationMatrixAtPos(pos);
    return Matrix::Translation(x, y, z) * road;
}

// 0x4D4460 - поза игрока на его дороге, полоса - по положению
// вдоль дороги; rp заполняется параметрами дороги.
Matrix RoadLanePose(PlayerId player, LocalRoadParameters* rp) {
    const PositionId pos = GetPlayerPositionId(player);
    GetRoadParameters(pos, rp);
    int32 lane;
    if ((GetPlayerFlags(player) & AI_Player::kFlagRacing) != 0 || gMenuControls->GetMultiplayerMode()) {
        lane = ShadowIndexFromParity(player->mGridIndex);
    } else {
        lane = (int32)(int64)((rp->mRoadWidth * 0.5 + 1.75) * (2.0 / 7.0));
        if (lane) {
            --lane;
        }
    }
    return LanePose(pos, lane);
}

// 0x4D45A0 - поза игрока на дороге в нулевой полосе (при флаге
// игрока 0x4000 и в мультиплеере - полоса по чётности).
Matrix DefaultLanePose(PlayerId player) {
    const PositionId pos = GetPlayerPositionId(player);
    int32 lane           = 0;
    if ((GetPlayerFlags(player) & AI_Player::kFlagRacing) != 0 || gMenuControls->GetMultiplayerMode()) {
        lane = ShadowIndexFromParity(player->mGridIndex);
    }
    return LanePose(pos, lane);
}

// 0x4D76B0 - переписать в дескрипторе записи комнату (если задана) и позу.
void SetRecordPlacement(VrStateObj* rec, const char* roomName, const Matrix* pose) {
    VehicleStateRecord* const data = static_cast<VehicleStateRecord*>(rec->mPayload);
    if (roomName) {
        strncpy(data->mRoomName, roomName, sizeof(data->mRoomName));
    }
    data->mPose = *pose;
}

// 0x487630 - поставить игрока на узел nodeId и перетрассировать
// маршрут до retraceNode.
void PutPlayerOnNode(PlayerId player, int32 nodeId, int32 retraceNode) {
    PositionId pos(nodeId);
    player->UpdatePosition(&pos);
    RetracePlayerToNode(player, retraceNode);
}

void RotateCheckPoints3() {
    const int32 prev = sCheckPointPrev;
    sCheckPointPrev  = sCheckPointCur;
    sCheckPointCur   = sCheckPointNext;
    sCheckPointNext  = prev;
}

void SwapCheckPoints2() {
    const int32 cur = sCheckPointCur;
    sCheckPointCur  = sCheckPointPrev;
    sCheckPointPrev = cur;
}

Car_V* SpawnedCarData(VrStateObj* rec) {
    return static_cast<Car_V*>(static_cast<Vehicle*>(rec->mSpawned)->mCarData);
}

} // namespace

// 0x4D7730
int RacePlayerEventHandler(PlayerIdNode* node, int32 code, void* arg) {
    const PlayerId player(node);

    if (gCheckPointRing3 && sCheckPointCur == -1) {
        sCheckPointCur  = SearchForNodeId("check_point1");
        sCheckPointPrev = SearchForNodeId("check_point3");
        sCheckPointNext = SearchForNodeId("check_point2");
    }
    if (gCheckPointRing2 && sCheckPointCur == -1) {
        sCheckPointCur  = SearchForNodeId("$$$_anode_117");
        sCheckPointPrev = SearchForNodeId("$$$_anode_101");
    }

    TheGame* const game = gMenuControls->GetTheGame();
    ModuleRegistry& reg = game->mModuleRegistry;
    PlayerData pd;
    GetPlayerData(player, &pd);

    switch (code) {
        case kVrMsgSpawn: {
            if (GetPlayerFlags(player) & AI_Player::kFlagRemoteOwned) {
                SetPlayerVrId(player, -1);
                return 0;
            }
            const int32 vrId = player->mVrId;
            LocalRoadParameters rp;
            Matrix pose;
            const int32 techIndex = pd.mTractorTechIndex;
            const int32 colorId   = pd.mTractorColorId;
            int32 id;
            VrStateObj* rec;
            bool ownTruck = false;
            if (vrId >= 0) {
                id  = vrId;
                rec = reg.GetById(vrId);
                if (!rec) {
                    LogError("can not find saved params for player", nullptr);
                }
                // Запись не найдена - после лога она всё равно разыменовывается
                VehicleStateRecord* const data = static_cast<VehicleStateRecord*>(rec->mPayload);
                pose                           = data->mPose;
                data->mPlayerId                = player;
                if (pd.mRole == kRoleHuman) {
                    game->mCurrentRoom->SetRoomName(data->mRoomName);
                    game->mCurrentRoom->SetName(rec->mModule->mName);
                    ownTruck = true;
                }
            } else {
                id                = gVrModuleSlotBase + VrStateObj::kClassVehicle * VrStateObj::kIdClassStride;
                gVrModuleSlotBase = (gVrModuleSlotBase + 1) % 500;
                FindFreeModuleId(&id);
                pose = RoadLanePose(player, &rp);
                reg.CreateById(id, const_cast<char*>(rp.mModuleName));
                rec               = reg.GetById(id);
                const int32 vrNew = id;
                if (pd.mRole == kRoleHuman) {
                    player->mSlotIndex = gMenuDriver->GetLogoId();
                    SetPlayerImage(player, gMenuDriver->GetPhotoId() + 1);
                } else if (gPlayerRunGate && pd.mRole == kRoleTrucker) {
                    gLocalPlayerId           = node;
                    game->mCurrentRoomMatrix = pose;
                    game->mCurrentRoom->SetRoomName(rp.mRoomName);
                    game->mCurrentRoom->SetName(rp.mModuleName);
                }
                VehicleStateRecord data(techIndex + 1000 * colorId, id % VrStateObj::kIdClassStride, rp.mRoomName, &pose, player, nullptr, 0.0f, 0, 0);
                reg.SetObjData(id, const_cast<char*>(rp.mModuleName), sizeof(VehicleStateRecord), &data);
                SetPlayerVrId(player, vrNew);
                if (pd.mRole == kRoleHuman) {
                    game->mCurrentRoom->SetRoomName(rp.mRoomName);
                    game->mCurrentRoom->SetName(rp.mModuleName);
                    ownTruck = true;
                }
            }

            if (ownTruck) {
                game->mCurrentRoomMatrix = pose;
                gVrModuleIdToLoad        = id;
                Texture* const photo     = gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(player));
                gSurfaces.CopySurface16(gMenuInGameMy->GetF3Background()->mDDSurface, photo->mDDSurface, COPY_STEP2 | COPY_MIRROR);
            } else {
                rec->mFlags |= VrStateObj::kFlagPinned;
            }

            OvlBase* const carClassRes = gVehicleNodes[techIndex].mCarClassRes[colorId];
            if (!carClassRes) {
                LogError("Not found claster for truck", nullptr);
                return 0;
            }
            rec->mMemSize = carClassRes->GetCpuSize();
            return 0;
        }

        case kVrMsgRelocate: {
            VrStateObj* const rec = reg.GetById(pd.mVrId);
            if (!rec || pd.mRole == kRoleHuman) {
                return 0;
            }
            LocalRoadParameters rp;
            const Matrix pose = RoadLanePose(player, &rp);
            SetRecordPlacement(rec, rp.mRoomName, &pose);
            if (reg.BindAndSyncObj(const_cast<char*>(rp.mModuleName), rec, 1) == -1) {
                LogError("can't attach to module ", rp.mModuleName);
            }
            if (gPlayerRunGate && node == gLocalPlayerId) {
                game->mCurrentRoomMatrix = GetOrientationMatrixAtPos(GetPlayerPositionId(player));
                game->mCurrentRoom->SetRoomName(rp.mRoomName);
                game->mCurrentRoom->SetName(rp.mModuleName);
            }
            return 0;
        }

        case kVrMsgResetPose: {
            VrStateObj* const rec = reg.GetById(pd.mVrId);
            if (!rec || rec->mSpawned) {
                return 0;
            }
            const Matrix pose = DefaultLanePose(player);
            SetRecordPlacement(rec, nullptr, &pose);
            return 0;
        }

        case kVrMsgJumpToCheckpoint:
            if (gCheckPointRing3) {
                PutPlayerOnNode(player, sCheckPointCur, sCheckPointNext);
                RotateCheckPoints3();
                return 0;
            }
            if (gCheckPointRing2 && pd.mRole != kRoleHuman) {
                PutPlayerOnNode(player, sCheckPointCur, sCheckPointPrev);
                SwapCheckPoints2();
                return 0;
            }
            return -1;

        case kVrMsgRetraceToCheckpoint:
            if (gCheckPointRing3) {
                RetracePlayerToNode(player, sCheckPointCur);
                RotateCheckPoints3();
                return 0;
            }
            if (gCheckPointRing2 && pd.mRole != kRoleHuman) {
                RetracePlayerToNode(player, sCheckPointCur);
                SwapCheckPoints2();
                return 0;
            }
            return -1;

        case kVrMsgRaceFinish: {
            const RaceFinishReport* const report = static_cast<const RaceFinishReport*>(arg);
            if (!report) {
                return -1;
            }
            if (player != GetCurrentPlayerId()) {
                return -1;
            }
            if (report->mFlags & RaceFinishReport::kFlagWin) {
                if (!gMenuControls->GetMultiplayerMode()) {
                    // Ролик гасит внутриигровые экраны и после конца перезагружает сцену
                    AI_Player& me = *player;
                    if (!gCareerSettings.licenceMovieOnce || !me.mLicenceMovieShown) {
                        if (PlayMovie("\\trw.bne", MoviePlayer::kModeInGameClip) != 0) {
                            me.mLicenceMovieShown = true;
                        }
                    }
                    ShowTaskMessage(TaskMess::kMessRaceResult, nullptr, report->mWinCount, report->mStars + 100 * (int32)(int64)report->mLicenceDuration);
                    return 0;
                }
            } else if (!gMenuControls->GetMultiplayerMode()) {
                if ((GetPlayerFlags(GetCurrentPlayerId()) & AI_Player::kFlagRacing) == 0) {
                    gResultScreenValueA = (int32)(int64)report->mResultIncome;
                    gResultScreenValueB = (int32)(int64)report->mResultExpenses;
                    ShowTaskMessage(TaskMess::kMessRaceResult, nullptr, 0, (int32)(int64)(100.0 - report->mResultFraction * 100.0));
                }
            }
            return 0;
        }

        case kVrMsgGameOver:
            if (player == GetCurrentPlayerId() && (GetPlayerFlags(player) & AI_Player::kFlagBankrupt) != 0) {
                PlayMovie("\\trbn.bne", MoviePlayer::kModeBankrupt);
                return -1;
            }
            if (player == GetCurrentPlayerId()) {
                achievements::OnCareerWon();
                PlayMovie("\\trw1.bne", MoviePlayer::kModeCareerWon);
            } else {
                gMenuEndGame->Open(MenuEndGame::kResultLostOnTime);
            }
            return -1;

        case kVrMsgTimeout:
            NamedResourceStorage::GetByName<Sound>("timeoutSound")->Play(1.0f, 1.0f);
            return -1;

        case kVrMsgRemove: {
            const int32 id        = pd.mVrId;
            VrStateObj* const rec = reg.GetById(id);
            if (!rec) {
                return -1;
            }
            if (rec->mSpawned) {
                rec->Unload(&reg);
            }
            reg.BindAndSyncObj(nullptr, rec, 0);
            reg.RemoveById(id);
            return -1;
        }

        case kVrMsgLaneLeft: {
            VrStateObj* const rec = reg.GetById(pd.mVrId);
            if (rec && rec->mSpawned) {
                Car_V* const cv     = SpawnedCarData(rec);
                cv->mShadowSegIndex = 0;
                cv->mAiLaneSlot     = 0;
                cv->mAiLaneFlags |= Car_V::kAiLaneLocked;
            }
            return 0;
        }

        case kVrMsgLaneRight: {
            VrStateObj* const rec = reg.GetById(pd.mVrId);
            if (rec && rec->mSpawned) {
                Car_V* const cv = SpawnedCarData(rec);
                LocalRoadParameters rp;
                GetRoadParameters(GetPlayerPositionId(player), &rp);
                const int32 seg     = (int32)(int64)(rp.mRoadWidth * 0.5 / cv->mShadowStep - 1.0);
                cv->mShadowSegIndex = seg;
                cv->mAiLaneSlot     = seg + seg;
                cv->mAiLaneFlags |= Car_V::kAiLaneLocked;
            }
            return 0;
        }

        case kVrMsgLaneFree: {
            VrStateObj* const rec = reg.GetById(pd.mVrId);
            if (rec && rec->mSpawned) {
                Car_V* const cv     = SpawnedCarData(rec);
                const int32 seg     = KingRand() % 4;
                cv->mShadowSegIndex = seg;
                cv->mAiLaneSlot     = seg + seg;
                cv->mAiLaneFlags &= ~Car_V::kAiLaneLocked;
            }
            return 0;
        }

        default:
            return -1;
    }
}
