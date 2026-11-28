#include "game/vehicle/Pursuit.h"

#include "audio/Sound.h"
#include "core/GameHeap.h"
#include "core/KingRand.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/TaskEffectAnim.h"
#include "game/effects/WeldingSparkles.h"
#include "game/items/MovingBox.h"
#include "game/tasks/Task.h"
#include "game/tasks/TaskMess.h"
#include "game/tasks/TaskPager.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/copter/CopterSpawn.h"
#include "game/world/CollisionQuery.h"
#include "game/world/NamedResourceStorage.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "math/Vector3.h"
#include "ui/Locale.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/movie/ScreenElementMovie.h"

#include <cmath>

namespace {

// Продольная сила пули и размах случайного подброса.
const float kBulletPush   = 1500.0f;
const float kBulletLift   = 1500.0f;
const double kLiftRandDiv = 3.125e-05; // 1/32000
// 1/6100 - масса, к которой нормирован толчок.
const float kMassNorm      = 0.00016393443f;
const float kTorqueScale   = 2.0f;
const float kSparkImpulse  = 40.0f;
const char* const kNoSound = gPoolFreeListsText;

void PlayVoice(const char* name) {
    Sound* const voice = NamedResourceStorage::GetByName<Sound>(name);
    if (voice) {
        voice->Play(1.0f, 1.0f);
    }
}

Task* CreateBulletDust(BlockBase* room, const Vector3& pos) {
    return new TaskEffectAnim(gViewProvider, room, pos, 0.5, "bulletDust", kNoSound, 3, 0.1);
}

void HitVehicle(Vehicle* veh, const Vector3* from, const Vector3* to, Vector3 hit, float power) {
    MovingBox* const task = veh->GetTask();

    const Vector3 dir    = (*to - *from).Normalized();
    const double lift    = static_cast<double>(16000 - KingRand()) * kBulletLift * kLiftRandDiv;
    const double scale   = std::sqrt(static_cast<double>(task->mBoxMass) * kMassNorm) * power;
    auto kick            = [&](float up, float along) { return static_cast<float>((up * lift + along * kBulletPush) * scale); };
    Vector3 impulse      = {kick(gWorldUp.x, dir.x), kick(gWorldUp.y, dir.y), kick(gWorldUp.z, dir.z)};
    const Vector3 newVel = task->mVelocity + impulse / task->mBoxMass;

    const Vector3 arm         = hit - task->GetPosMatrix().pos;
    const Vector3 hitMomentum = arm.Cross(impulse) * kTorqueScale;
    task->SetV(&newVel, nullptr);
    const Vector3 newL = hitMomentum + task->mAngularMomentum;
    task->SetWMP(&newL, nullptr);

    const Vector3 local   = task->GetPoseInverse().TransformPoint(hit);
    const Vector3 spin    = task->mAngularVelocity.Cross(local);
    Vector3 pointVelocity = task->mVelocity + task->GetPosMatrix().TransformDir(spin);
    EmitSparksType2(&hit, &pointVelocity, 1);

    ResponseCurve& curve = veh->mResponseCurves[Vehicle::kCurveBulletproofGlass];
    impulse *= static_cast<float>(curve.Interp() * kSparkImpulse);
    task->ApplyImpulse(&hit, &impulse);

    const float roll = KingRand() * kKingRandScale;
    // local.y > |local.y| не выполняется никогда: ветка с шансом 0.2 мертва, и
    // поджог решает только шанс 0.03. NaN в шансах поджигает.
    const bool hotHit = veh->Vehicle::GetTotalWear() > 0.05 && local.y > std::fabs(local.y) &&
                        !(1.0 - curve.Interp() * power * 0.2 / (power + 0.3) >= roll);
    if (hotHit || !(1.0 - curve.Interp() * power * 0.03 / (power + 0.3) >= roll)) {
        veh->mFire.IgniteWithFlame();
    }

    veh->mImpactEventActive[Vehicle::kImpactBullet]    = 1;
    veh->mImpactEventPoints[Vehicle::kImpactBullet]    = hit;
    veh->mImpactEventStrengths[Vehicle::kImpactBullet] = 1.0f;
}

} // namespace

void FireBullet(BlockBase* room, const Vector3* from, const Vector3* to, MovingBox* ignore, float power) {
    ColPoint col;
    const int32 hit = ProbeSweptSegment(room, ignore, 0.0f, from, to, &col);
    Vehicle* veh    = nullptr;
    if ((hit & kColHit) != 0 && col.mHitOwner) {
        veh = FindVehicleByTask(static_cast<MovingBox*>(col.mHitOwner));
        if (veh && FindVehicleInList(veh)) {
            HitVehicle(veh, from, to, col.mHitPoint, power);
        }
    }

    // Громкость эффектов из меню - то же, что PlaySoundEffectAt с громкостью 1.0.
    const Matrix view = gViewProvider->GetInversePoseMatrix();
    if ((hit & kColHit) != 0) {
        const Vector3 hitRel = view.TransformPoint(col.mHitPoint);
        PlaySoundEffectAt(static_cast<Sound*>(gHitGroundSound), 2.0f, 1.0f, &hitRel);
        if (!veh) {
            BlockBase* const dustRoom = (hit & kColHitRoom) != 0 ? static_cast<BlockBase*>(col.mRoomBlock) : room;
            CreateBulletDust(dustRoom, col.mHitPoint)->Activate(1);
        }
    }
    const Vector3 shotRel = view.TransformPoint(*from);
    PlaySoundEffectAt(static_cast<Sound*>(gShootSound), 3.0f, 1.0f, &shotRel);
}

void PursuitEvent(int32 kind) {
    const PlayerId player = GetCurrentPlayerId();
    switch (kind) {
        case kPursuitPoliceStop:
            gTaskPager->PushMessage(GetLocaleString(kStrStopVehicleNow));
            PlayVoice("police_01Sound");
            break;
        case kPursuitPoliceWarnShoot:
            gTaskPager->PushMessage(GetLocaleString(kStrStopOrWeShoot));
            PlayVoice("police_02Sound");
            break;
        case kPursuitArrest:
            cleanBeforeLaw(player);
            ResetInGameKeyStates();
            PlayMovie("\\trp.avi", MoviePlayer::kModeInGameClip);
            break;
        case kPursuitMafiaAttack: {
            mafiaAttack(player);
            const AI_Player& ai = *player;
            // NaN уходит на проверку байта
            if (ai.mGuilt.mMafiaDebt.mAmount > 0.0 || ai.mGuilt.mHasMafiaCargo != 0) {
                PlayMovie("\\trml.avi", MoviePlayer::kModeInGameClip);
            }
            ResetInGameKeyStates();
            PlayMovie("\\trmm.avi", MoviePlayer::kModeInGameClip);
            break;
        }
        case kPursuitMafiaTalk:
            gTaskPager->PushMessage(GetLocaleString(kStrStopNeedTalk));
            break;
        default:
            break;
    }
}

int32 FineForSpeeding(PlayerId player, double degree) {
    static const char* const kName = "fineForSpeeding(PlayerId player, double degree )";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (IsPlayerIdInvalid(player)) {
        AimsPlayerAssert(12836);
    }
    // NaN считается равным нулю
    if (degree < 0.0 || degree > 0.0) {
        AddEventBannerAmount(degree);
        EventBanner(TaskMess::kBannerRadarFine, nullptr);
        AI_Player& ai = *player;
        ai.mMoney     = ai.mMoney - degree;
    }
    ResetPlayerCurrentTask(player);
    RefreshTownAAOrderFlag(player);
    RefreshPlayerFlags(player);
    ScheduleBankruptcyCheck(player);
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
    return 0;
}
