#include "RoadDebugOverlay.h"

#include "game/blocks/BlockBase.h"
#include "game/core/TheGame.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/Room.h"
#include "graphics/GfxSurface.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Vector3.h"
#include "math/dVector3.h"
#include "ui/Font.h"

#include <cstdio>
#include <cstring>

// Отладочные величины оверлея; пишет их только статическая инициализация (нули).
static double gRoadDebugValueA  = 0.0;                // 0x6962F0
static double gRoadDebugValueB  = 0.0;                // 0x6962F8
static double gRoadDebugBars[4] = {};                 // 0x696300 - [4]
static double gRoadDebugStat0   = 0.0;                // 0x696320
static double gRoadDebugStat1   = 0.0;                // 0x696328
static int32 gRoadDebugCounter  = 0;                  // 0x696330
static Vector3 gRoadDebugTarget = {0.0f, 0.0f, 0.0f}; // 0x696334

// Лента вдоль дороги: центральная линия и до двух пар боковых линий, каждая точка соединяется
// с предыдущей.
class RoadDebugRibbon {
public:
    // Биты sides
    enum : int32 {
        kSidePlus  = 0x1, // смещение по +cross(dir, gWorldUp)
        kSideMinus = 0x2, // смещение по -cross(dir, gWorldUp)
    };

    // 0x4D32C0
    void AddPoint(Vector3 pos, Vector3 dir, double innerOffset, double outerOffset, int32 sides);

    void Restart() { mRestart = 1; }
    void SetRenderer(Renderer* renderer) { mRenderer = renderer; }

private:
    int32 mRestart {1};         // 0x00 - следующая точка начинает ленту заново
    int32 mSides {};            // 0x04 - стороны предыдущей точки
    Vector3 mPrevPos {};        // 0x08
    Vector3 mPrevPlusInner {};  // 0x14
    Vector3 mPrevPlusOuter {};  // 0x20
    Vector3 mPrevMinusInner {}; // 0x2C
    Vector3 mPrevMinusOuter {}; // 0x38
    Renderer* mRenderer {};     // 0x44
};

static RoadDebugRibbon gRoadDebugRibbon; // 0x696298

void RoadDebugRibbon::AddPoint(Vector3 pos, Vector3 dir, double innerOffset, double outerOffset, int32 sides) {
    const Vector3 side = dir.Cross(gWorldUp).Normalized();

    Vector3 plusInner;
    Vector3 plusOuter;
    Vector3 minusInner;
    Vector3 minusOuter;
    if (sides & kSidePlus) {
        plusInner = pos + (dVector3(side) * innerOffset).ToVector3();
        plusOuter = pos + (dVector3(side) * outerOffset).ToVector3();
    }
    if (sides & kSideMinus) {
        minusInner = pos - (dVector3(side) * innerOffset).ToVector3();
        minusOuter = pos - (dVector3(side) * outerOffset).ToVector3();
    }

    if (mRestart) {
        mRestart = 0;
    } else {
        mRenderer->DrawLine3D(mPrevPos, pos, 5);
        if ((sides & kSidePlus) && (mSides & 1)) {
            mRenderer->DrawLine3D(mPrevPlusInner, mPrevPlusInner + (plusInner - mPrevPlusInner), 6);
            mRenderer->DrawLine3D(mPrevPlusOuter, mPrevPlusOuter + (plusOuter - mPrevPlusOuter), 7);
        }
        if ((sides & kSideMinus) && (mSides & 2)) {
            mRenderer->DrawLine3D(mPrevMinusInner, mPrevMinusInner + (minusInner - mPrevMinusInner), 6);
            mRenderer->DrawLine3D(mPrevMinusOuter, mPrevMinusOuter + (minusOuter - mPrevMinusOuter), 7);
        }
    }

    mSides   = sides;
    mPrevPos = pos;
    if (sides & kSidePlus) {
        mPrevPlusInner = plusInner;
        mPrevPlusOuter = plusOuter;
    }
    if (sides & kSideMinus) {
        mPrevMinusInner = minusInner;
        mPrevMinusOuter = minusOuter;
    }
}

// Направления проезда дороги для ленты
enum : int32 {
    kRibbonOneWayBackward = 1,
    kRibbonOneWayForward  = 2,
    kRibbonTwoWay         = 3,
};

// Точка ленты: координаты и касательная позиции, полуширина полосы и внешний
// край со сдвигом по кривизне. Для kRibbonOneWayBackward касательная разворачивается.
static void AddRibbonPoint(const PositionId& pos, const LocalRoadParameters& rp, int32 mode, int32 sides) {
    const Vector3 coords = GetCoordinatesByPosId(pos);
    Vector3 dir          = GetRoadTangent(pos).Normalized();
    if (mode == kRibbonOneWayBackward) {
        dir = -dir;
    }
    const double half = rp.mRoadWidth * 0.5;
    gRoadDebugRibbon.AddPoint(coords, dir, half, rp.mSideMargin * 10.0 + half, sides);
}

void DrawRoadDebugOverlay(GfxSurface* surface) {
    if (!gRoadViewEnabled) {
        return;
    }

    const double delta  = gRoadDebugValueA - gRoadDebugValueB;
    const int32 centerX = surface->mWidth >> 1;
    char text[80];
    sprintf(text, "%d  %d  %d", static_cast<int32>(gRoadDebugStat0), static_cast<int32>(gRoadDebugStat1), gRoadDebugCounter);
    DrawMenuText(surface, centerX, 90, gMatrix1Font, text, 5, 0);

    // NaN и ноль дают цвет 7
    const double centerXd = centerX;
    DrawLine(surface, centerX, 100, static_cast<int32>(delta * 100.0 + centerXd), 100, SurfaceColor::Index(static_cast<uint8>(delta > 0.0 ? 5 : 7)));
    static const int32 kBarY[4] = {120, 130, 140, 150};
    for (int32 i = 0; i < 4; ++i) {
        const double bar = gRoadDebugBars[i];
        DrawLine(surface, centerX, kBarY[i], static_cast<int32>(centerXd - bar * 100.0), kBarY[i], SurfaceColor::Index(static_cast<uint8>(bar > 0.0 ? 5 : 7)));
    }

    Renderer* const renderer = &gRenderer;
    GfxSurface* const screen = gTheGame->pGraphicsData;
    renderer->SetView(gTheGame->mView);
    renderer->SetOverlaySurface(screen);
    gTheGame->mCurrentRoom->SetupCamera(renderer);
    const Vector3 target = renderer->GetFullMatrix().TransformPoint(gRoadDebugTarget);
    const int32 halfH    = screen->mHeight >> 1;
    if (target.y > 1.0f) {
        const int32 halfW = screen->mWidth >> 1;
        const int32 x     = static_cast<int32>(((double)target.x / target.y + 1.0) * halfW);
        const int32 y     = static_cast<int32>(halfH - (double)target.z / target.y * halfH);
        DrawLine(screen, x - 5, y, x + 5, y, SurfaceColor::Index(6));
        DrawLine(screen, x, y - 5, x, y + 5, SurfaceColor::Index(6));
    }

    gRoadDebugRibbon.SetRenderer(renderer);
    gTheGame->mCurrentRoom->SetupCamera(renderer);

    // Индексы дорог 0..size-1
    for (int32 roadId = 0; roadId < static_cast<int32>(gRoads.size()); ++roadId) {
        for (int32 segIdx = 0; segIdx < gRoads[roadId]->SegmentCount(); ++segIdx) {
            PositionId pos;
            LocalRoadParameters rp;
            pos.mRoadId    = roadId;
            pos.mSegmentId = segIdx;
            GetRoadParameters(pos, &rp);
            if (strcmp(rp.mRoomName, gViewerInstance->mAttachedVehicle->GetTaskBlock()->mName) != 0) {
                continue;
            }

            gRoadDebugRibbon.Restart();
            int32 mode = kRibbonOneWayBackward;
            if ((rp.mFlags & dRoadSegmentBase::kFlagOneWayBackward) == 0) {
                mode = (rp.mFlags & dRoadSegmentBase::kFlagOneWayForward) ? kRibbonOneWayForward : kRibbonTwoWay;
            }
            const int32 sides = mode != kRibbonTwoWay ? RoadDebugRibbon::kSidePlus : RoadDebugRibbon::kSidePlus | RoadDebugRibbon::kSideMinus;
            do {
                AddRibbonPoint(pos, rp, mode, sides);
            } while (!gRoads[roadId]->mSegments[segIdx]->StepVector(&pos.mT, 0.05001, &pos.mVectorId));
            AddRibbonPoint(pos, rp, mode, sides);
        }
    }
}
