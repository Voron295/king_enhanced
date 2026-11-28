#pragma once
#include "core/common.h"
#include "game/road/dRoadSegmentBase.h" // kTrafficClassDefault

// Выходные параметры точки дороги, заполняет GetRoadParameters. mModuleName и
// mRoomName вызывающий заводит строками-плейсхолдерами, GetRoadParameters
// перезаписывает указателями на имена из контейнеров.
struct LocalRoadParameters {
    int mFlags;                               // dRoadSegmentBase::mFlags (у открытой игроком дороги kFlagHidden снят)
    double mRoadWidth;                        // ширина дороги в точке: линейно между
                                              // шириной начала и конца сегмента по длине дуги
    const char* mModuleName;                  // дефолт "UNDEFINED_MODULE"
    const char* mRoomName;                    // дефолт "UNDEFINED_ROOM"
    double mSideMargin;                       // seg.mSideMargin: запас сбоку сверх полуширины
                                              // дороги (RoadLateralOffset отдаёт mSideMargin * 10.0)
    int mTrafficClass = kTrafficClassDefault; // seg.mTrafficClass (RoadTrafficClass)
    // Пара id к паре имён выше: mRoomId <-> mRoomName, mModuleId <-> mModuleName.
    // Дефолт -1. mRoomId уходит в getPositionIdEx как индекс комнаты.
    int mRoomId;
    int mModuleId;

    LocalRoadParameters() {
        mRoomId     = -1;
        mModuleId   = -1;
        mFlags      = 0;
        mRoadWidth  = 0.0;
        mModuleName = "UNDEFINED_MODULE";
        mRoomName   = "UNDEFINED_ROOM";
        mSideMargin = 0.0;
    }
};
