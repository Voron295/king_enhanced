#include "game/vehicle/copter/CopterWay.h"

#include "core/Log.h"
#include "game/ai/AiNameIndex.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "math/Vector3.h"

// 0x560EB0
int32 CopterWay::Init(int16 startId, int16 endId) {
    mNodes[0]  = startId;
    mNodes[1]  = endId;
    mIsEdge[0] = 1;
    mIsEdge[1] = 0;
    mCount     = 1;
    return 1;
}

// 0x560EE0
int16 CopterWay::GetNodeId(int32 depth) {
    if (depth > mCount) {
        return 0;
    }
    return mNodes[mCount - depth];
}

// 0x560F00
int16 CopterWay::PeekNextNodeId() {
    if (mCount <= 1) {
        return -1;
    }
    return mNodes[mCount - 1];
}

// 0x560F20
int16 CopterWay::PopNode() {
    int32 c = mCount;
    // Уход мимо тела: пустой стек ЛИБО "вершина - вторая половина ребра, а под
    // ней уже основание" (mCount == 2). Тогда вершина просто перечитывается.
    if (c > 1 && !(mIsEdge[c - 1] != 0 && c == 2)) {
        --c;
        mCount = c;
        // Снятый слот сам оказался первой половиной ребра - снять и её.
        if (mIsEdge[c] != 0) {
            --c;
            mCount = c;
        }
        c = mCount;
    }
    return mNodes[c];
}

// 0x560F60
int16 CopterWay::PullNode(int32 depth) {
    if (mCount > depth) {
        mCount -= depth;
    }
    if (mIsEdge[mCount] != 0) {
        WriteLogError("_Way::PullNode");
        ++mCount;
        return mNodes[mCount];
    }
    return mNodes[mCount];
}

// 0x560FC0
int32 CopterWay::PushNode(int16 id) {
    if (mCount >= 1000) {
        return 0;
    }
    ++mCount;
    mNodes[mCount]  = id;
    mIsEdge[mCount] = 0;
    return mCount;
}

// 0x561000
int32 CopterWay::PushEdge(int16 a, int16 b) {
    if (mCount >= 999) {
        return 0;
    }
    ++mCount;
    mNodes[mCount]  = a;
    mIsEdge[mCount] = 1;
    PushNode(b);
    return mCount;
}

// 0x561050
int32 CopterWay::SwapTop() {
    const int16 next   = mNodes[mCount - 1];
    const int16 top    = mNodes[mCount];
    mNodes[mCount]     = next;
    mNodes[mCount - 1] = top;
    return mCount;
}

// 0x561080. id сравниваются как 16-битные
int32 CopterWay::PushPos(const char* roomName, const Vector3* pos) {
    const RoomId roomId = GetRoomIdByName(roomName);
    if (roomId == RoomId()) {
        return -1;
    }

    PositionId probe = GetPositionIdInRoomF(roomId, *pos);
    if (probe.mRoadId == -1) {
        return -2;
    }

    const dRoad* const road = gRoads[probe.mRoadId];
    const int16 startId     = static_cast<int16>(road->mStartNode->mId);
    const int16 endId       = static_cast<int16>(road->mEndNode->mId);

    // Поиск пары (startId, endId) среди соседних слотов стека, в любом порядке.
    int32 i = 0;
    for (;;) {
        const int16 a = GetNodeId(i);
        const int16 b = GetNodeId(i + 1);
        if ((startId == a && endId == b) || (startId == b && endId == a)) {
            // Нашли: снять пометку ребра с этого слота и подрезать стек до него.
            const int32 slot = mCount - i;
            if (mIsEdge[slot] != 0) {
                mIsEdge[slot] = 0;
            }
            PullNode(i);
            return i != 0;
        }
        ++i;
        if (b == 0) {
            break;
        }
        if (i >= mCount) {
            break;
        }
    }

    // Не нашли - дописываем. n0 - вершина, n1 - следующий за ней узел.
    int16 n0 = GetNodeId(0);
    int16 n1 = GetNodeId(1);
    if (mIsEdge[mCount - 1] != 0) {
        // Вершина - вторая половина ребра: если наша дорога цепляется за n1,
        // а не за n0, развернуть ребро.
        if (startId != n0 && endId != n0) {
            if (startId == n1 || endId == n1) {
                SwapTop();
                n0 = GetNodeId(0);
                n1 = GetNodeId(1);
            }
        }
    }
    if (startId == n1 || endId == n1) {
        PullNode(1);
        n0 = GetNodeId(0);
        n1 = GetNodeId(1);
    }

    if (startId != n0) {
        if (endId == n0) {
            if (PushNode(startId) != 0) {
                return 3;
            }
        } else {
            return PushEdge(startId, endId) != 0 ? 2 : -3;
        }
    }
    if (endId != n0) {
        if (PushNode(endId) != 0) {
            return 4;
        }
    }
    WriteLogError("_Way::PushPos");
    return -4;
}
