#pragma once
#include "core/common.h"

#include <vector>

struct AI_Player;

// Станция сетевой сессии
struct MpParticipant {
    uint8 mIsServer     = 0; // +0x00
    uint8 mIsLocal      = 0; // +0x01
    int32 mOwnedPlayers = 0; // +0x04 - записей AI, закреплённых за станцией
    uint32 mNetId       = 0; // +0x08
};

// 0x68D328 - станции сессии по возрастанию mNetId; порядок общий для всех машин
inline std::vector<MpParticipant> gMpParticipants;
// 0x68D334 / 0x68D338 - записи сервера и своей станции внутри gMpParticipants
inline MpParticipant* gMpServer = nullptr;
inline MpParticipant* gMpLocal  = nullptr;
// 0x68D340 - индекс своей станции, он же место на стартовой решётке
inline int32 gMpMyOrderParam = 0;
// 0x66F62B - рассылка состояния записей разрешена; снята на время наполнения мира
inline uint8 gMpSyncEnabled = 1;

// 0x46E2F0
int32 MpGetMyOrder();
// 0x46E310
int32 MpGetParticipantCount();
// 0x46D740
void InitMpParticipants();
// 0x46DE20
void SendSomePosDataToMp(AI_Player* player);
// 0x46E0B0
void SyncMultiplayerData();
// 0x46D9C0. Возврат 0 - сообщение не из диапазона 991..999
int32 ProcessMpPlayerMessage(int32 msgId, char* data, int32 size);
