#pragma once
#include "core/common.h"

#include <deque>
#include <mutex>
#include <thread>
#include <vector>

typedef struct _ENetHost ENetHost;
typedef struct _ENetPeer ENetPeer;
typedef struct _ENetPacket ENetPacket;

class DpMessage;

// Транспорт сетевой игры: сессия-звезда, хост пересылает пакеты между
// клиентами. Доставка надёжная и упорядоченная. Игроки различаются
// ненулевыми номерами, общими для всех участников; 0 - "всем"
class NetTransport {
public:
    enum class JoinResult {
        Ready    = 0,
        NotFound = 1, // хост ещё не найден или не ответил
        Failed   = 3,
    };

    static constexpr uint32 kAllPlayers = 0;

    ~NetTransport();

    // port - порт игры; address - хост для клиента, "имя[:порт]", пустая
    // строка - поиск в локальной сети
    void Configure(uint16 port, const char* address);

    JoinResult Host(int32 maxPlayers);
    // Опрашивается до Ready: подключение идёт в фоне
    JoinResult Join();
    void Close();

    uint32 GetLocalPlayerId();
    // Номера остальных игроков сессии
    std::vector<uint32> GetRemotePlayers();

    void Send(uint32 player, const void* data, int32 size);
    // false - очередь пуста
    bool Receive(DpMessage& message);

private:
    struct Event {
        int32 mType;
        uint32 mPlayer;
        std::vector<char> mData;
    };

    bool Start(bool host, int32 maxPlayers);
    void ThreadMain();
    void Service();
    void ServiceDiscovery();
    void BeginConnect();
    void OnConnect(ENetPeer* peer, uint32 data);
    void OnDisconnect(ENetPeer* peer);
    void OnPacket(ENetPeer* peer, const uint8* data, size_t size);
    void Deliver(uint32 from, const uint8* payload, size_t size);
    void RemovePlayer(uint32 player);
    ENetPeer* FindPeer(uint32 player);
    void SendControl(ENetPeer* peer, uint8 kind, const uint32* values, size_t count);
    void SendPacket(uint32 to, ENetPeer* except, ENetPacket* packet);

    std::mutex mMutex;
    std::thread mThread;
    bool mStop = false;

    ENetHost* mHost   = nullptr;
    ENetPeer* mServer = nullptr; // клиент: соединение с хостом
    bool mIsHost      = false;
    bool mJoined      = false;   // клиент: хост выдал номер
    uint32 mLocalId   = 0;
    uint32 mNextId    = 0;
    int32 mMaxPlayers = 0;
    std::vector<uint32> mPlayers;
    std::deque<Event> mEvents;

    char mAddress[64] {};
    uint16 mPort         = 0;
    uintptr_t mDiscovery = ~uintptr_t(0);
    uint32 mLastQuery    = 0;
};

extern NetTransport gNetTransport;
