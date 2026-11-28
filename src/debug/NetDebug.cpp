#include "debug/DebugTools.h"
#include "game/ai/AiMult.h"
#include "game/ai/AiWorldStart.h"
#include "net/MpPlayersData.h"
#include "net/NetSession.h"
#include "net/NetTransport.h"
#include "third_party/imgui/imgui.h"

void DrawNetDebug() {
    ImGui::SetNextWindowPos(ImVec2(20.0f, 140.0f), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Network session", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::End();
        return;
    }
    if (!gNetSession.mIsOn) {
        ImGui::TextUnformatted("session is off");
        ImGui::End();
        return;
    }
    static const char* const kRoles[] = {"connecting", "client", "host"};
    ImGui::Text("role: %s", kRoles[gNetSession.mRole >= NetSession::kRoleNone && gNetSession.mRole <= NetSession::kRoleHost ? gNetSession.mRole : NetSession::kRoleNone]);
    ImGui::Text("station id: %u   player index: %d   lobby slot: %d", gNetTransport.GetLocalPlayerId(), gNetSession.mLocalPlayerIndex, gNetSession.mLobbySlot);
    ImGui::Text("players count: %u   world running: %d   server: %d", gNetSession.mPlayersCount, gIsMultiplayerRunning, gMpRestoreFromSave);

    ImGui::SeparatorText("stations");
    for (const uint32 id : gNetTransport.GetRemotePlayers()) {
        ImGui::Text("remote %u", id);
    }
    if (gIsMultiplayerRunning) {
        for (const MpParticipant& station : gMpParticipants) {
            ImGui::Text("id %u  bots %d%s%s", station.mNetId, station.mOwnedPlayers, station.mIsLocal ? "  local" : "", station.mIsServer ? "  server" : "");
        }
    }

    ImGui::SeparatorText("lobby");
    for (int32 i = 0; i < gPlayersMpData.mCount && i < 8; ++i) {
        ImGui::Text("%d  %s  loaded %d", i, gPlayersMpData.mNicknames[i], gPlayersMpData.mLoadedFlags[i]);
    }
    ImGui::End();
}
