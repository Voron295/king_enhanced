#pragma once
#include "core/common.h"
#include "game/road/NodeId.h"
#include "game/road/RoomId.h"

// Позиция на дорожной сети - сквозной тип для Player, vehicle, economy, net и
// tasks; Road.h включает этот файл.

// Биты PositionId::mDirFlags.
enum PositionDirFlag : int32 {
    kPositionReversed = 1, // движение против направления дороги
};

// Позиция на дорожной сети. В дорожные функции передаётся по значению.
// mVectorId - индекс точки в полилинии сегмента, mSegmentId - индекс сегмента в дороге.
struct PositionId {
    int mRoadId;    // id дороги (-1 = нет)
    NodeId mNodeId; // id узла (-1 = нет)
    double mT;      // параметр вдоль ребра полилинии [0..1]
    int mVectorId;  // индекс точки (ребра) в полилинии сегмента
    int mSegmentId; // индекс сегмента в дороге
    int mDirFlags;  // PositionDirFlag (kPositionReversed: GetRoadTangentD негирует вектор)
    int mHopIndex;  // индекс hop'а маршрута, на котором лежит позиция (-1 = не найден)

    // 0x40A650 - полная валидация: (mRoadId в границах gRoads или mNodeId в
    // границах gNodes) и mT в [-2e-4, 1.0002] (NaN ловится нижней границей)
    // и оба индекса неотрицательны.
    int IsValid();
    // 0x423C80 - только mRoadId в границах gRoads.
    int IsRoadIdValid();

    // 0x45EDB0 - равенство позиций. NaN в mT считается равенством; mHopIndex не
    // сравнивается.
    bool Equals(const PositionId& other) const {
        return mRoadId == other.mRoadId && mNodeId == other.mNodeId && !(mT < other.mT || mT > other.mT) && mVectorId == other.mVectorId && mSegmentId == other.mSegmentId && mDirFlags == other.mDirFlags;
    }

    // 0x413550 - пустая позиция {-1, -1, 0.0, 0, 0, 0, -1}.
    PositionId() {
        mRoadId     = -1;
        mNodeId.mId = -1;
        mT          = 0.0;
        mVectorId   = 0;
        mSegmentId  = 0;
        mDirFlags   = 0;
        mHopIndex   = -1;
    }

    // 0x40A620 - позиция на узле: тот же пустой паттерн, но mNodeId = nodeId.
    explicit PositionId(int nodeId) {
        mNodeId.mId = nodeId;
        mT          = 0.0;
        mRoadId     = -1;
        mVectorId   = 0;
        mSegmentId  = 0;
        mDirFlags   = 0;
        mHopIndex   = -1;
    }
};
