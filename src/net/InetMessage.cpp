#include "net/InetMessage.h"

#include "net/NetLog.h"
#include "net/NetTransport.h"

int SendMessageToAllPlayers(const void* data, int size) {
    NetLogPacket("send to", 0, static_cast<const char*>(data), size);
    gNetTransport.Send(NetTransport::kAllPlayers, data, size);
    return 0;
}

int SendMessageToPlayer(int32 player, const void* data, int size) {
    NetLogPacket("send to", player, static_cast<const char*>(data), size);
    gNetTransport.Send(static_cast<uint32>(player), data, size);
    return 0;
}

// 0x602C20. Пустой пакет: заголовок {totalSize = 8, blocksCount = 0}, currentOffset = 8
InetMessage::InetMessage() {
    ApplyDword(8);
    ApplyDword(0);
    currentOffset = 8;
}

// 0x602CD0
int InetMessage::GetBlocksCount() {
    return *((int32*)message.data() + 1);
}

// 0x602CC0
int InetMessage::GetSize() {
    return *(int32*)message.data();
}

// 0x602CE0 - сброс в пустой пакет
void InetMessage::Reset() {
    message.clear();
    blocksCount   = 0;
    currentOffset = 0;
    ApplyDword(8); // header[0] = totalSize
    ApplyDword(0); // header[1] = blocksCount
    currentOffset = 8;
}

// 0x602EC0. [byte 7][int type][byte subType][6 float]
int InetMessage::AddPoseBlock(int32 type, const float* pose, uint8 subType) {
    ApplyByte(kPoseBlock);
    ApplyDword(type);
    ApplyByte(subType);
    for (int i = 0; i < 6; ++i) {
        float f = pose[i];
        message.insert(message.end(), (const char*)&f, (const char*)&f + 4);
    }
    return FinishBlock();
}

// 0x602F40. [byte 0x2A][int type][float value]; value усекается до float
int InetMessage::AddIntFloatBlock(int32 type, double value) {
    ApplyByte(kIntFloatBlock);
    ApplyDword(type);
    float f = (float)value;
    message.insert(message.end(), (const char*)&f, (const char*)&f + 4);
    return FinishBlock();
}

// 0x602FA0. [byte 0x2D][int type][int value]
int InetMessage::AddIntPairBlock(int32 type, int32 value) {
    ApplyByte(kIntPairBlock);
    ApplyDword(type);
    ApplyDword(value);
    return FinishBlock();
}

// 0x603000. [byte 0x78][int type][int size][size байт data]
int InetMessage::AddDataBlock(int32 type, const void* data, int32 size) {
    ApplyByte(kDataBlock);
    ApplyDword(type);
    ApplyDword(size);
    message.insert(message.end(), (const char*)data, (const char*)data + size);
    return FinishBlock();
}

// 0x603060 - загрузить принятый сырой пакет [data, data + size); blocksCount
// берётся из заголовка, currentOffset = 8
char* InetMessage::Init(const char* data, int32 size) {
    message.clear();
    currentOffset = 0;
    message.insert(message.end(), data, data + size);
    if (!IsWellFormed()) {
        Reset();
        return message.data();
    }
    blocksCount   = GetBlocksCount();
    currentOffset = 8;
    blocksCount   = *((int32*)message.data() + 1);
    return message.data();
}

bool InetMessage::IsWellFormed() const {
    const size_t total = message.size();
    if (total < 8 || static_cast<size_t>(*(const uint32*)message.data()) != total) {
        return false;
    }
    size_t offset = 8;
    while (offset < total) {
        size_t length;
        switch (static_cast<uint8>(message[offset])) {
            case kPoseBlock:
                length = 0x1E;
                break;
            case kIntFloatBlock:
            case kIntPairBlock:
                length = 9;
                break;
            case kDataBlock:
                if (total - offset < 9) {
                    return false;
                }
                length = 9 + static_cast<size_t>(*(const uint32*)(message.data() + offset + 5));
                break;
            default:
                return false;
        }
        if (length > total - offset) {
            return false;
        }
        offset += length;
    }
    return true;
}

// 0x6030D0 - тип текущего блока в *out и код состояния
int InetMessage::GetBlockType(int* out) {
    int total = (int)message.size();
    if (total < GetSize()) {
        return 5; // недокачанный пакет
    }
    int co = currentOffset;
    if (co == total) {
        return 1; // конец
    }
    if (co >= total) {
        return 4; // курсор за концом
    }
    int t = (uint8)message.data()[co];
    *out  = t;
    switch (t) {
        case kPoseBlock:
        case kIntFloatBlock:
        case kIntPairBlock:
        case kDataBlock:
            return 0;
        default:
            return 3; // неизвестный тег
    }
}

// 0x6031F0 - сдвинуть курсор на следующий блок и вернуть GetBlockType
int InetMessage::SeekNext() {
    int co  = currentOffset;
    uint8 t = (uint8)message.data()[co];
    switch (t) {
        case kPoseBlock:
            currentOffset = co + 0x1E;
            break;
        case kIntFloatBlock:
        case kIntPairBlock:
            currentOffset = co + 9;
            break;
        case kDataBlock:
            currentOffset = *(int32*)(message.data() + co + 5) + co + 9;
            break;
        default:
            break;
    }
    int tmp;
    return GetBlockType(&tmp);
}

// 0x6032E0 - разбор блока позы: *type, знаковый *subType, 6 float в pose
int InetMessage::ReadPoseBlock(int* type, float* pose, int* subType) {
    const char* p = message.data() + currentOffset;
    char tag      = *p;
    *type         = *(int32*)(p + 1);
    if (tag != kPoseBlock) {
        return 3;
    }
    *subType = (int8)message.data()[currentOffset + 5];
    for (int i = 0; i < 6; ++i) {
        pose[i] = *(const float*)(message.data() + currentOffset + 6 + i * 4);
    }
    return 0;
}

// 0x603350 - разбор блока 0x2A
int InetMessage::ReadIntFloatBlock(int* type, float* value) {
    const char* p = message.data() + currentOffset;
    char tag      = *p;
    *type         = *(int32*)(p + 1);
    if (tag != kIntFloatBlock) {
        return 3;
    }
    *value = *(const float*)(message.data() + currentOffset + 5);
    return 0;
}

// 0x603390 - разбор блока 0x2D
int InetMessage::ReadIntPairBlock(int* type, int* value) {
    const char* p = message.data() + currentOffset;
    char tag      = *p;
    *type         = *(int32*)(p + 1);
    if (tag != kIntPairBlock) {
        return 3;
    }
    *value = *(const int32*)(message.data() + currentOffset + 5);
    return 0;
}

// 0x6033D0 - разбор блока 0x78: *type, *size и копия данных в data
int InetMessage::ReadDataBlock(int* type, char* data, int capacity, int* size) {
    const char* p = message.data() + currentOffset;
    char tag      = *p;
    *type         = *(int32*)(p + 1);
    if (tag != kDataBlock) {
        return 3;
    }
    uint32 sz = *(const uint32*)(message.data() + currentOffset + 5);
    if (sz > static_cast<uint32>(capacity)) {
        return 3;
    }
    *size = (int)sz;
    memcpy(data, message.data() + currentOffset + 9, sz);
    return 0;
}
