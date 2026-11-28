// enet подключает winsock2.h, ему положено идти раньше windows.h
// clang-format off
#include <enet/enet.h>
// clang-format on

#include "net/NetTransport.h"

#include "core/Version.h"
#include "net/DpMessage.h"
#include "net/NetLog.h"
#include "platform/Platform.h"

#include <cstdlib>
#include <cstring>

NetTransport gNetTransport;

namespace {

// "KNG" и версия протокола: игра другой версии не подключится и не найдёт хоста в сети
constexpr uint32 kProtocolTag   = 0x00474E4Bu;
constexpr uint32 kProtocolMagic = kProtocolTag | (kNetProtocolVersion << 24);
// Причина отказа в подключении (данные разрыва ENet)
constexpr uint32 kRejectWrongVersion = 1;
constexpr uint32 kHostPlayerId       = 1;

enum PacketKind : uint8 {
    kPacketData,    // [from][to][данные игры]
    kPacketWelcome, // [номер новичка][номера уже вошедших...]
    kPacketJoined,  // [номер]
    kPacketLeft,    // [номер]
};

constexpr size_t kDataHeaderSize = 1 + 2 * sizeof(uint32);

enum DiscoveryKind : uint16 {
    kDiscoveryQuery = 1,
    kDiscoveryReply = 2,
};

struct DiscoveryPacket {
    uint32 mMagic;
    uint16 mKind;
    uint16 mPort;
};

uint32 ReadUint32(const uint8* data) {
    uint32 value;
    std::memcpy(&value, data, sizeof(value));
    return value;
}

uint32 PeerPlayer(const ENetPeer* peer) {
    return static_cast<uint32>(reinterpret_cast<uintptr_t>(peer->data));
}

bool IsJoinedPeer(const ENetPeer* peer) {
    return peer->state == ENET_PEER_STATE_CONNECTED && peer->data;
}

} // namespace

NetTransport::~NetTransport() {
    Close();
}

void NetTransport::Configure(uint16 port, const char* address) {
    std::lock_guard<std::mutex> lock(mMutex);
    mPort = port;
    // Ведущие пробелы поля ввода адресом не считаются
    while (address && *address == ' ') {
        ++address;
    }
    std::strncpy(mAddress, address ? address : "", sizeof(mAddress) - 1);
    mAddress[sizeof(mAddress) - 1] = 0;
}

bool NetTransport::Start(bool host, int32 maxPlayers) {
    Close();
    static const bool initialized = enet_initialize() == 0;
    if (!initialized) {
        return false;
    }

    mIsHost     = host;
    mMaxPlayers = maxPlayers;
    if (host) {
        ENetAddress address;
        address.host = ENET_HOST_ANY;
        address.port = mPort;
        mHost        = enet_host_create(&address, 32, 1, 0, 0);
        mLocalId     = kHostPlayerId;
        mNextId      = kHostPlayerId + 1;
    } else {
        mHost = enet_host_create(nullptr, 1, 1, 0, 0);
    }
    if (!mHost) {
        mIsHost  = false;
        mLocalId = 0;
        return false;
    }

    // Поиск в локальной сети: хост слушает соседний порт и отвечает на запросы
    mDiscovery = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
    if (mDiscovery != ENET_SOCKET_NULL) {
        enet_socket_set_option(mDiscovery, ENET_SOCKOPT_NONBLOCK, 1);
        enet_socket_set_option(mDiscovery, ENET_SOCKOPT_BROADCAST, 1);
        if (host) {
            enet_socket_set_option(mDiscovery, ENET_SOCKOPT_REUSEADDR, 1);
            ENetAddress address;
            address.host = ENET_HOST_ANY;
            address.port = static_cast<uint16>(mPort + 1);
            if (enet_socket_bind(mDiscovery, &address) != 0) {
                enet_socket_destroy(mDiscovery);
                mDiscovery = ENET_SOCKET_NULL;
            }
        }
    }

    mStop   = false;
    mThread = std::thread(&NetTransport::ThreadMain, this);
    return true;
}

NetTransport::JoinResult NetTransport::Host(int32 maxPlayers) {
    return Start(true, maxPlayers) ? JoinResult::Ready : JoinResult::Failed;
}

NetTransport::JoinResult NetTransport::Join() {
    {
        std::lock_guard<std::mutex> lock(mMutex);
        if (mHost && !mIsHost) {
            return mJoined ? JoinResult::Ready : JoinResult::NotFound;
        }
    }
    return Start(false, 0) ? JoinResult::NotFound : JoinResult::Failed;
}

void NetTransport::Close() {
    if (mThread.joinable()) {
        {
            std::lock_guard<std::mutex> lock(mMutex);
            mStop = true;
        }
        mThread.join();
    }

    if (mHost) {
        // Отправленное перед закрытием должно дойти: разрыв после опустошения очереди
        bool waiting = false;
        for (size_t i = 0; i < mHost->peerCount; ++i) {
            if (mHost->peers[i].state == ENET_PEER_STATE_CONNECTED) {
                enet_peer_disconnect_later(&mHost->peers[i], 0);
                waiting = true;
            }
        }
        for (int32 attempt = 0; waiting && attempt < 50; ++attempt) {
            ENetEvent event;
            if (enet_host_service(mHost, &event, 10) > 0 && event.type == ENET_EVENT_TYPE_RECEIVE) {
                enet_packet_destroy(event.packet);
            }
            waiting = false;
            for (size_t i = 0; i < mHost->peerCount; ++i) {
                waiting = waiting || mHost->peers[i].state != ENET_PEER_STATE_DISCONNECTED;
            }
        }
        enet_host_destroy(mHost);
        mHost = nullptr;
    }
    if (mDiscovery != ENET_SOCKET_NULL) {
        enet_socket_destroy(mDiscovery);
        mDiscovery = ENET_SOCKET_NULL;
    }

    mServer    = nullptr;
    mIsHost    = false;
    mJoined    = false;
    mLocalId   = 0;
    mNextId    = 0;
    mLastQuery = 0;
    mPlayers.clear();
    mEvents.clear();
}

uint32 NetTransport::GetLocalPlayerId() {
    std::lock_guard<std::mutex> lock(mMutex);
    return mLocalId;
}

std::vector<uint32> NetTransport::GetRemotePlayers() {
    std::lock_guard<std::mutex> lock(mMutex);
    return mPlayers;
}

void NetTransport::Send(uint32 player, const void* data, int32 size) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (!mHost || mLocalId == 0 || !data || size <= 0 || player == mLocalId) {
        return;
    }
    ENetPacket* const packet = enet_packet_create(nullptr, kDataHeaderSize + size, ENET_PACKET_FLAG_RELIABLE);
    packet->data[0]          = kPacketData;
    std::memcpy(packet->data + 1, &mLocalId, sizeof(uint32));
    std::memcpy(packet->data + 1 + sizeof(uint32), &player, sizeof(uint32));
    std::memcpy(packet->data + kDataHeaderSize, data, size);
    SendPacket(player, nullptr, packet);
    enet_host_flush(mHost);
}

bool NetTransport::Receive(DpMessage& message) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (mEvents.empty()) {
        return false;
    }
    const Event& event = mEvents.front();
    message.Assign(event.mType, static_cast<int32>(event.mPlayer), event.mData.data(), static_cast<int32>(event.mData.size()));
    mEvents.pop_front();
    return true;
}

// Сеть обслуживается своим потоком: на время загрузки мира игра кадры не
// крутит, а соединение без обслуживания рвётся по таймауту
void NetTransport::ThreadMain() {
    for (;;) {
        {
            std::lock_guard<std::mutex> lock(mMutex);
            if (mStop) {
                return;
            }
            Service();
        }
        platform::SleepMs(1);
    }
}

void NetTransport::Service() {
    ENetEvent event;
    while (enet_host_service(mHost, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT:
                OnConnect(event.peer, event.data);
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
                if (!mIsHost && event.peer == mServer && event.data == kRejectWrongVersion) {
                    NetLog("Net: host runs another game version (protocol %u expected)", kNetProtocolVersion);
                }
                OnDisconnect(event.peer);
                break;
            case ENET_EVENT_TYPE_RECEIVE:
                OnPacket(event.peer, event.packet->data, event.packet->dataLength);
                enet_packet_destroy(event.packet);
                break;
            default:
                break;
        }
    }
    if (!mIsHost && !mServer && !mJoined) {
        BeginConnect();
    }
    ServiceDiscovery();
}

// Клиент без соединения: раз в секунду новая попытка по адресу либо запрос в
// локальную сеть
void NetTransport::BeginConnect() {
    const uint32 now = enet_time_get();
    if (mLastQuery != 0 && now - mLastQuery < 1000) {
        return;
    }
    mLastQuery = now ? now : 1;

    if (mAddress[0]) {
        char name[sizeof(mAddress)];
        std::strcpy(name, mAddress);
        ENetAddress address;
        address.port      = mPort;
        char* const colon = std::strrchr(name, ':');
        if (colon) {
            *colon = 0;
            if (std::atoi(colon + 1) != 0) {
                address.port = static_cast<uint16>(std::atoi(colon + 1));
            }
        }
        if (enet_address_set_host(&address, name) == 0) {
            mServer = enet_host_connect(mHost, &address, 1, kProtocolMagic);
        }
        return;
    }

    if (mDiscovery == ENET_SOCKET_NULL) {
        return;
    }
    DiscoveryPacket query = {kProtocolMagic, kDiscoveryQuery, 0};
    ENetBuffer buffer;
    buffer.data       = &query;
    buffer.dataLength = sizeof(query);
    ENetAddress address;
    address.port = static_cast<uint16>(mPort + 1);
    address.host = ENET_HOST_BROADCAST;
    enet_socket_send(mDiscovery, &address, &buffer, 1);
    // Хост на этом же компьютере широковещательный запрос может не получить
    enet_address_set_host_ip(&address, "127.0.0.1");
    enet_socket_send(mDiscovery, &address, &buffer, 1);
}

void NetTransport::ServiceDiscovery() {
    if (mDiscovery == ENET_SOCKET_NULL) {
        return;
    }
    for (;;) {
        DiscoveryPacket packet;
        ENetBuffer buffer;
        buffer.data       = &packet;
        buffer.dataLength = sizeof(packet);
        ENetAddress from;
        const int received = enet_socket_receive(mDiscovery, &from, &buffer, 1);
        if (received <= 0) {
            return;
        }
        if (received != sizeof(packet) || packet.mMagic != kProtocolMagic) {
            continue;
        }
        if (mIsHost && packet.mKind == kDiscoveryQuery) {
            DiscoveryPacket reply = {kProtocolMagic, kDiscoveryReply, mPort};
            buffer.data           = &reply;
            buffer.dataLength     = sizeof(reply);
            enet_socket_send(mDiscovery, &from, &buffer, 1);
        } else if (!mIsHost && packet.mKind == kDiscoveryReply && !mServer && !mJoined && !mAddress[0]) {
            ENetAddress address;
            address.host = from.host;
            address.port = packet.mPort;
            mServer      = enet_host_connect(mHost, &address, 1, kProtocolMagic);
        }
    }
}

void NetTransport::OnConnect(ENetPeer* peer, uint32 data) {
    if (!mIsHost) {
        return;
    }
    peer->data = nullptr;
    if (data != kProtocolMagic) {
        if ((data & 0x00FFFFFFu) == kProtocolTag) {
            NetLog("Net: player rejected, protocol version %u, ours %u", data >> 24, kNetProtocolVersion);
        }
        enet_peer_disconnect(peer, kRejectWrongVersion);
        return;
    }
    if (static_cast<int32>(mPlayers.size()) + 1 >= mMaxPlayers) {
        enet_peer_disconnect(peer, 0);
        return;
    }

    const uint32 player = mNextId++;
    std::vector<uint32> welcome;
    welcome.push_back(player);
    welcome.push_back(mLocalId);
    welcome.insert(welcome.end(), mPlayers.begin(), mPlayers.end());
    SendControl(peer, kPacketWelcome, welcome.data(), welcome.size());
    for (size_t i = 0; i < mHost->peerCount; ++i) {
        if (IsJoinedPeer(&mHost->peers[i])) {
            SendControl(&mHost->peers[i], kPacketJoined, &player, 1);
        }
    }
    peer->data = reinterpret_cast<void*>(static_cast<uintptr_t>(player));
    mPlayers.push_back(player);
    mEvents.push_back({DpMessage::kMsgPlayerJoined, player, {}});
}

void NetTransport::OnDisconnect(ENetPeer* peer) {
    if (mIsHost) {
        const uint32 player = PeerPlayer(peer);
        peer->data          = nullptr;
        if (!player) {
            return;
        }
        RemovePlayer(player);
        for (size_t i = 0; i < mHost->peerCount; ++i) {
            if (IsJoinedPeer(&mHost->peers[i])) {
                SendControl(&mHost->peers[i], kPacketLeft, &player, 1);
            }
        }
        return;
    }

    if (peer != mServer) {
        return;
    }
    mServer = nullptr;
    // Хост потерян: сессии больше нет, для игры ушли все
    while (mJoined && !mPlayers.empty()) {
        RemovePlayer(mPlayers.front());
    }
}

void NetTransport::OnPacket(ENetPeer* peer, const uint8* data, size_t size) {
    if (size < 1) {
        return;
    }

    if (data[0] == kPacketData) {
        if (size <= kDataHeaderSize) {
            return;
        }
        const uint32 to = ReadUint32(data + 1 + sizeof(uint32));
        if (!mIsHost) {
            Deliver(ReadUint32(data + 1), data + kDataHeaderSize, size - kDataHeaderSize);
            return;
        }
        // Отправителя хост берёт из соединения, а не из пакета
        const uint32 from = PeerPlayer(peer);
        if (!from) {
            return;
        }
        if (to != mLocalId) {
            ENetPacket* const packet = enet_packet_create(data, size, ENET_PACKET_FLAG_RELIABLE);
            std::memcpy(packet->data + 1, &from, sizeof(uint32));
            SendPacket(to, peer, packet);
        }
        if (to == kAllPlayers || to == mLocalId) {
            Deliver(from, data + kDataHeaderSize, size - kDataHeaderSize);
        }
        return;
    }

    const size_t valueCount = (size - 1) / sizeof(uint32);
    if (mIsHost || peer != mServer || valueCount < 1) {
        return;
    }
    const uint32 player = ReadUint32(data + 1);
    switch (data[0]) {
        case kPacketWelcome:
            mLocalId = player;
            mPlayers.clear();
            for (size_t i = 1; i < valueCount; ++i) {
                mPlayers.push_back(ReadUint32(data + 1 + i * sizeof(uint32)));
            }
            mJoined = true;
            break;
        case kPacketJoined:
            mPlayers.push_back(player);
            mEvents.push_back({DpMessage::kMsgPlayerJoined, player, {}});
            break;
        case kPacketLeft:
            RemovePlayer(player);
            break;
        default:
            break;
    }
}

void NetTransport::Deliver(uint32 from, const uint8* payload, size_t size) {
    Event event {DpMessage::kMsgGamePacket, from, {}};
    event.mData.assign(reinterpret_cast<const char*>(payload), reinterpret_cast<const char*>(payload) + size);
    mEvents.push_back(std::move(event));
}

void NetTransport::RemovePlayer(uint32 player) {
    for (size_t i = 0; i < mPlayers.size(); ++i) {
        if (mPlayers[i] == player) {
            mPlayers.erase(mPlayers.begin() + i);
            mEvents.push_back({DpMessage::kMsgPlayerLeft, player, {}});
            return;
        }
    }
}

ENetPeer* NetTransport::FindPeer(uint32 player) {
    for (size_t i = 0; i < mHost->peerCount; ++i) {
        ENetPeer* const peer = &mHost->peers[i];
        if (IsJoinedPeer(peer) && PeerPlayer(peer) == player) {
            return peer;
        }
    }
    return nullptr;
}

void NetTransport::SendControl(ENetPeer* peer, uint8 kind, const uint32* values, size_t count) {
    ENetPacket* const packet = enet_packet_create(nullptr, 1 + count * sizeof(uint32), ENET_PACKET_FLAG_RELIABLE);
    packet->data[0]          = kind;
    std::memcpy(packet->data + 1, values, count * sizeof(uint32));
    enet_peer_send(peer, 0, packet);
}

// Клиент шлёт всё хосту; хост - адресату либо всем вошедшим, кроме except
void NetTransport::SendPacket(uint32 to, ENetPeer* except, ENetPacket* packet) {
    if (!mIsHost) {
        if (mServer && mJoined) {
            enet_peer_send(mServer, 0, packet);
        }
    } else if (to != kAllPlayers) {
        ENetPeer* const peer = FindPeer(to);
        if (peer) {
            enet_peer_send(peer, 0, packet);
        }
    } else {
        for (size_t i = 0; i < mHost->peerCount; ++i) {
            ENetPeer* const peer = &mHost->peers[i];
            if (peer != except && IsJoinedPeer(peer)) {
                enet_peer_send(peer, 0, packet);
            }
        }
    }
    if (packet->referenceCount == 0) {
        enet_packet_destroy(packet);
    }
}
