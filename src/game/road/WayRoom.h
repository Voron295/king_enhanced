#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <cstdio>
#include <vector>

struct WaySegmentRecord;

// Промежуточный узел-анкер - источник dNode.
struct WayRoomNode {
    // Биты mFlags (FLAG)
    enum : int32 {
        kFlagIsolated   = 0x1, // -> dNode::kFlagIsolated
        kFlagRoamTarget = 0x2  // -> dNode::kFlagRoamTarget
    };

    std::vector<char> mName; // NNAM
    dVector3 mPos;           // POSN (ORTN тоже пишет = basis[3])
    dVector3 mBasis[4];      // ORTN: right/top/at/pos; дефолт identity
    int32 mFlags;            // FLAG (ctor = arg)
    uint8 mHasBasis;         // ORTN ставит 1

    // Имя + зануление позиции + identity-базис + mFlags=flags + mHasBasis=0.
    // Удаляется из ~WayRoom.
    WayRoomNode(const char* name, int32 flags);
};

// Комната-источник: элемент списка комнат Way.
struct WayRoom {
    std::vector<char> mName;                  // RNAM
    std::vector<WaySegmentRecord*> mSegments; // записи сегментов
    std::vector<WayRoomNode*> mNodes;         // узлы-анкеры

    // Обнулить 3 вектора + скопировать имя.
    WayRoom(const char* name);
    // Комната владеет записями и узлами: копия удалила бы их дважды.
    WayRoom(const WayRoom&)            = delete;
    WayRoom& operator=(const WayRoom&) = delete;
    // 0x4887E0 - delete записей/узлов.
    ~WayRoom();
    // 0x488E20 - прочитать один RSEG или RNOD-блок в эту
    // комнату (push в mSegments/mNodes).
    int ReadBlock(FILE* File);
};
