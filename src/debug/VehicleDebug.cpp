#include "game/vehicle/Vehicle.h"

#include "debug/DebugTools.h"
#include "debug/DebugUi.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/vehicle/VehicleGlobals.h"
#include "net/NetSession.h"
#include "net/NetTransport.h"

#include <algorithm>
#include <cstdio>

namespace {

constexpr uint32 kColorLocal   = 0xFF40FF40; // физика машины, которую считает эта станция
constexpr uint32 kColorRemote  = 0xFF4040FF; // физика машины, которую ведёт другая станция
constexpr uint32 kColorVisual  = 0xFFFFFFFF; // куда поставлена модель
constexpr uint32 kColorNetwork = 0xFF00FFFF; // последняя поза, пришедшая по сети

// Габарит бокса в позе pose
void DrawBox(const MovingBox* box, const Matrix& pose, uint32 color) {
    Vector3 corners[8];
    for (int32 i = 0; i < 8; ++i) {
        Vector3 local;
        local.x    = (i & 1) ? box->mBoxMaxX : box->mBoxMinX;
        local.y    = (i & 2) ? box->mBoxMaxY : box->mBoxMinY;
        local.z    = (i & 4) ? box->mBoxMaxZ : box->mBoxMinZ;
        corners[i] = pose.TransformPoint(local);
    }
    for (int32 i = 0; i < 8; ++i) {
        for (int32 bit = 1; bit < 8; bit <<= 1) {
            if (!(i & bit)) {
                DebugDrawLine(corners[i], corners[i | bit], color);
            }
        }
    }
}

} // namespace

void DrawVehicleDebug() {
    if (!gTheGame) {
        return;
    }
    const uint32 localStation = gNetSession.mIsOn ? gNetTransport.GetLocalPlayerId() : 0;

    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh   = VehicleFromLink(link);
        MovingBox* const box = veh->GetTask();
        const bool slave     = box->mIsGuest != 0;

        Matrix space;
        static_cast<BlockAnmObj*>(box->mAttachBlock)->mSpace->CopyMatrix(&space);
        const Matrix visual = box->mBodyMatrix * space;

        DrawBox(box, box->mPosMatrixA, slave ? kColorRemote : kColorLocal);
        const float modelOffset = static_cast<float>((visual.pos - box->mPosMatrixA.pos).Length());
        if (modelOffset > 0.02f) {
            DrawBox(box, visual, kColorVisual);
        }
        float netOffset = 0.0f;
        if (slave) {
            const Matrix target = box->mBodyMatrix * box->mNetTargetPose;
            netOffset           = static_cast<float>((target.pos - box->mPosMatrixA.pos).Length());
            DrawBox(box, target, kColorNetwork);
        }

        char text[400];
        int32 length = std::snprintf(text, sizeof(text), "%s\n%s  speed %.1f  detail %d  vehin %d", static_cast<BlockAnmObj*>(veh)->mModel->mName, gTheGame->mReplayPlaying ? "REPLAY" : slave ? "REMOTE physics"
                                                                                                                                                                                               : "LOCAL physics",
            static_cast<double>(box->mVelocity.Length()),
            box->mBoxCollisionDetail,
            veh->mVehinMode);
        if (slave) {
            length += std::snprintf(text + length, sizeof(text) - length, "\nnet offset %.2f  age %.2f s  model offset %.2f%s", netOffset, (std::max)(0.0, gTheGame->mTimePassed - box->mNetTargetTime), modelOffset, box->mNetCatchUp ? "  CATCH-UP" : "");
        }
        if (veh->mPlayerId != gPlayersPool.end()) {
            const AI_Player& ai = *veh->mPlayerId;
            const char* owner   = "";
            if (localStation) {
                owner = static_cast<uint32>(ai.mOwnerStationId) == localStation ? " (this station)" : " (other station)";
            }
            std::snprintf(text + length, sizeof(text) - length, "\nai %s  owner %d%s  flags %08X%s", ai.mName.data(), ai.mOwnerStationId, owner, ai.mFlags, ai.mRole == kRoleHuman ? "  HUMAN" : "");
        }

        Vector3 top;
        top.x = (box->mBoxMinX + box->mBoxMaxX) * 0.5f;
        top.y = (box->mBoxMinY + box->mBoxMaxY) * 0.5f;
        top.z = box->mBoxMaxZ + 0.5f;
        DebugDrawText(box->mPosMatrixA.TransformPoint(top), slave ? kColorRemote : kColorLocal, text);
    }
}
