#include "ui/hud/Map.h"

#include "game/ai/AiWorldStart.h" // GetNodeName
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/economy/AiTown.h"
#include "game/economy/Obstacle.h"
#include "game/economy/OrderInfo.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/WorldLoad.h"
#include "graphics/GfxSurface.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudMasks.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuGraphics.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/sprite/SpriteList.h"

#include <cmath>
#include <cstring>

Map gMap {}; // 0x6CE518

namespace {

// 0x528FD0 - точка вне рамки мини-карты
int32 IsOutsideMapFrame(GfxSurface* surface, int32 x, int32 y) {
    const int32 width  = surface->mWidth;
    const int32 height = surface->mHeight;
    const int32 left   = width / 20;
    if (x > width / 3 - left) {
        return 1;
    }
    if (x < left) {
        return 1;
    }
    if (y > height - height / 4) {
        return 1;
    }
    return y < height / 4;
}

void DrawLoadingBarTimes20() {
    for (int32 i = 20; i != 0; --i) {
        DrawLoadingBar();
    }
}

} // namespace

int32 gCheatSlMap = 0; // 0x6CEDB4

// 0x4774F0 - следующий наёмник фирмы boss; курсор AI_Player::mCrewCursor делит с MenuInGameMy
PlayerId NextCrewMember(PlayerId boss) {
    CompanyMember* const member = boss->mCrewCursor;
    if (member == boss->mCrew.data() + boss->mCrew.size()) {
        return gPlayersPool.end();
    }
    boss->mCrewCursor = member + 1;
    return member->mPlayer;
}

// 0x477530 - первый наёмник фирмы boss
PlayerId FirstCrewMember(PlayerId boss) {
    boss->mCrewCursor = boss->mCrew.data();
    return NextCrewMember(boss);
}

namespace {

// Номер слота текущего заказа с городом town, либо count
int32 FindOrderTown(const int32* orderTowns, int32 count, int32 town) {
    int32 slot = 0;
    while (slot < count && orderTowns[slot] != town) {
        ++slot;
    }
    return slot;
}

} // namespace

bool MapSegment::Project(GfxSurface* surface, double scaleX, double scaleY, double offsetX, double offsetY, int32 minimap, LineSegment& out) const {
    out.x1 = static_cast<int32>(scaleX * mX1 + offsetX);
    out.x2 = static_cast<int32>(scaleX * mX2 + offsetX);
    out.y1 = static_cast<int32>(scaleY * mY1 + offsetY);
    out.y2 = static_cast<int32>(scaleY * mY2 + offsetY);
    return !minimap || (!IsOutsideMapFrame(surface, out.x1, out.y1) && !IsOutsideMapFrame(surface, out.x2, out.y2));
}

void Map::Build() {
    if (mSegments) {
        delete[] mSegments;
        mSegments = nullptr;
    }
    mMinX = 100000.0;
    mMaxX = -100000.0;
    mMinY = 100000.0;
    mMaxY = -100000.0;

    // Габариты по точкам через 100 м; начало дороги в них не входит
    for (int32 road = 0; static_cast<uint32>(road) < gRoads.size(); ++road) {
        PositionId pos = GetRoadPosition(road);
        LocalRoadParameters params;
        GetRoadParameters(pos, &params);
        double offset;
        do {
            offset    = 100.0;
            pos       = AdvancePositionOnRoad(pos, &offset, 0);
            Vector3 p = GetCoordinatesByPosId(pos);
            p.y       = -p.y;
            if (!(p.x >= mMinX)) {
                mMinX = p.x;
            }
            if (p.x > mMaxX) {
                mMaxX = p.x;
            }
            if (!(p.y >= mMinY)) {
                mMinY = p.y;
            }
            if (p.y > mMaxY) {
                mMaxY = p.y;
            }
        } while (!(offset > 1.0));
    }
    DrawLoadingBarTimes20();

    const double step = std::fabs(mMaxY - mMinY) * 0.0025;
    mCount            = 0;
    for (int32 road = 0; static_cast<uint32>(road) < gRoads.size(); ++road) {
        PositionId pos = GetRoadPosition(road);
        LocalRoadParameters params;
        GetRoadParameters(pos, &params);
        double offset;
        do {
            offset = step;
            pos    = AdvancePositionOnRoad(pos, &offset, 0);
            ++mCount;
        } while (!(offset > 0.1));
    }

    mSegments     = new MapSegment[mCount];
    int32 segment = 0;
    DrawLoadingBarTimes20();

    for (int32 road = 0; static_cast<uint32>(road) < gRoads.size(); ++road) {
        PositionId pos = GetRoadPosition(road);
        LocalRoadParameters params;
        GetRoadParameters(pos, &params);
        double offset;
        // Первый отрезок дороги пишется без проверки segment < mCount
        do {
            offset            = step;
            Vector3 from      = GetCoordinatesByPosId(pos);
            from.y            = -from.y;
            MapSegment& entry = mSegments[segment];
            entry.mX1         = from.x;
            entry.mY1         = from.y;
            pos               = AdvancePositionOnRoad(pos, &offset, 0);
            Vector3 to        = GetCoordinatesByPosId(pos);
            to.y              = -to.y;
            entry.mX2         = to.x;
            entry.mY2         = to.y;
            entry.mRoadId     = road;
            entry.mDiscovered = (params.mFlags & dRoadSegmentBase::kFlagHidden) ? 0 : 1;
            ++segment;
        } while (segment < mCount && !(offset > 0.1));
    }
    DrawLoadingBarTimes20();
}

void Map::MarkRoadDiscovered(int32 roadId) {
    for (int32 i = 0; i < mCount; ++i) {
        if (mSegments[i].mRoadId == roadId) {
            mSegments[i].mDiscovered = 1;
        }
    }
}

void Map::Draw(GfxSurface* surface, int32 minimap) {
    if (mCount == 0) {
        return;
    }

    // Стрелка своей машины: 24 сектора по 15 градусов
    const Matrix pose = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const float ownX  = pose.pos.x;
    float ownY        = pose.pos.y;
    const Vector3 dir = pose.TransformDir(gWorldFront);
    double cosAngle   = (static_cast<double>(dir.x) * gWorldFront.x + static_cast<double>(dir.z) * gWorldFront.z) + static_cast<double>(dir.y) * gWorldFront.y;
    // NaN уходит в -1
    if (cosAngle > 1.0) {
        cosAngle = 1.0;
    } else if (!(cosAngle >= -1.0)) {
        cosAngle = -1.0;
    }
    int32 sector = static_cast<int32>(std::acos(cosAngle) * 3.8197186993628645);
    // NaN - в левую половину
    if (!(dir.x >= 0.0f)) {
        sector = 24 - sector;
    }
    const int32 heading = sector % 24;
    ownY                = -ownY;

    const int32 width  = surface->mWidth;
    const int32 height = surface->mHeight;
    double scaleX      = static_cast<double>(width - 80) / (mMaxX - mMinX);
    double scaleY      = static_cast<double>(height - 130) / (mMaxY - mMinY);
    if (minimap) {
        scaleX = scaleX + scaleX;
        scaleY = scaleY + scaleY;
    }
    // При NaN остаётся scaleX
    double scale = scaleX;
    if (scaleX > scaleY) {
        scale = scaleY;
    }
    double offsetX = 40.0 - scale * mMinX;
    double offsetY = 40.0 - scale * mMinY;

    if (minimap) {
        offsetX           = static_cast<double>(width / 6) - static_cast<double>(ownX) * scale;
        offsetY           = static_cast<double>(height / 2) - static_cast<double>(ownY) * scale;
        const int32 left  = width / 20;
        const int32 top   = height / 4;
        const int32 right = width / 3 - width / 20;
        const int32 bot   = height - height / 4;
        DrawLine(surface, left, top, right, top, SurfaceColor::Pixel(ConvertRGB(0, 120, 255)));
        DrawLine(surface, right, top, right, bot, SurfaceColor::Pixel(ConvertRGB(0, 120, 255)));
        DrawLine(surface, right, bot, left, bot, SurfaceColor::Pixel(ConvertRGB(0, 120, 255)));
        DrawLine(surface, left, bot, left, top, SurfaceColor::Pixel(ConvertRGB(0, 120, 255)));
    }
    mLines.clear();
    for (int32 i = 0; i < mCount; ++i) {
        LineSegment line;
        if ((mSegments[i].mDiscovered || gCheatSlMap) && mSegments[i].Project(surface, scale, scale, offsetX, offsetY, minimap, line)) {
            mLines.push_back(line);
        }
    }
    DrawLines(surface, mLines, SurfaceColor::Pixel(ConvertRGB(0, 0xFF, 0x78)));

    // Общая точка всех иконок: город без узла оставляет её от прошлой иконки
    Vector3 pos;

    // Презенты: сдвиг -5 до усечения, рамка проверяется по углу иконки
    for (PresentId it = gPresents.begin(); it != gPresents.end(); ++it) {
        PresentData present;
        GetPresentData(gPlayersPool.end(), it, &present);
        pos           = present.mMatrix.pos;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX - 5.0);
        const int32 y = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY - 5.0);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        Mask* icon;
        if ((PresentIdGetFlags(it) & 0x40) && (PresentIdGetFlags(it) & 0x20)) {
            icon = I_trailer_msk;
        } else if ((PresentIdGetFlags(it) & 0x40) && !(PresentIdGetFlags(it) & 0x20)) {
            if (!gCheatSlMap) {
                continue;
            }
            icon = I_box_msk;
        } else {
            if (!(PresentIdGetFlags(it) & 0x10) || !gCheatSlMap) {
                continue;
            }
            icon = I_tank_msk;
        }
        DrawMask2(surface, x, y, icon, 0);
    }

    // Города текущих заказов (до двух) мигают
    int32 orderTowns[4] = {-1, -1, -1, -1};
    OrderInfo order;
    int32 orderCount = 0;
    while (orderCount < 2) {
        if (GetOrderInfo(GetCurrentPlayerId(), orderCount, &order) != 0) {
            break;
        }
        orderTowns[orderCount] = order.mDestTownIndex;
        ++orderCount;
    }
    int32 period = static_cast<int32>(0.125 / gTheGame->mGlobalRate + 0.5);
    if (period < 1) {
        period = 1;
    }
    const int32 blink    = gTheGame->mTaskManager.mTickCount / period % 6;
    const int32 blinkTri = blink > 3 ? 6 - blink : blink;

    // Города без заказа; заправки только на мини-карте
    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        GetTownCoordinates(&pos, town);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (FindOrderTown(orderTowns, orderCount, town) < orderCount) {
            continue;
        }
        Mask* icon;
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            icon = I_gazhold_msk;
        } else if (gTowns[town]->mFlags & AI_Town::kFlagGasStation) {
            if (!minimap) {
                continue;
            }
            icon = I_fuel_msk[0];
        } else {
            icon = I_city_msk[0];
        }
        DrawMask2(surface, x - 5, y - 5, icon, 0);
    }

    for (int32 id = 0; static_cast<uint32>(id) < gObstacles.size(); ++id) {
        ObstacleInfo info;
        info.mPos        = {};
        info.mBlocksRoad = 0;
        GetObstacleInfo(id, &info);
        if (!info.mBlocksRoad) {
            continue;
        }
        pos           = info.mPos;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY);
        if (!minimap || !IsOutsideMapFrame(surface, x, y)) {
            DrawMask2(surface, x - 5, y - 5, I_debris_msk, 0);
        }
    }

    // Финиш заезда - точка мира (-3000, -2750)
    {
        const int32 x = static_cast<int32>(offsetX - scale * 3000.0);
        const int32 y = static_cast<int32>(scale * 2750.0 + offsetY);
        if (!minimap || !IsOutsideMapFrame(surface, x, y)) {
            DrawMask2(surface, x - 5, y - 5, I_race_msk, 0);
            DrawMenuText(surface, x - 20, y - 5, gMatrix1Font, GetLocaleString(kStrRing), 5, 0);
        }
    }

    // СТО (только мини-карта) и стоянки
    for (int32 id = 0; static_cast<uint32>(id) < gNodes.size(); ++id) {
        if (!(gNodes[id]->mFlags & dNode::kFlagIsolated)) {
            continue;
        }
        const dVector3& nodePos = gNodes[id]->mPos;
        pos                     = {static_cast<float>(nodePos.x), static_cast<float>(nodePos.y), static_cast<float>(nodePos.z)};
        pos.y                   = -pos.y;
        const int32 x           = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y           = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        // Пустое имя узла с флагом 8 уходит в strncmp(nullptr)
        if (std::strncmp(GetNodeName(id), "mapSto", 6) == 0) {
            if (minimap) {
                DrawMask2(surface, x - 5, y - 5, I_repair_msk, 0);
            }
        } else if (std::strncmp(GetNodeName(id), "mapPark", 7) == 0) {
            DrawMask2(surface, x - 5, y - 5, I_park_msk, 0);
        }
    }

    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        const uint32 resolution = 3 - (gMenuGraphics->GetHudMode() - 0x10) / 16;
        pos                     = GetTownNameCoordinates(town, minimap, resolution);
        const int32 x           = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y           = static_cast<int32>(-static_cast<double>(pos.y) * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            continue;
        }
        if ((gTowns[town]->mFlags & AI_Town::kFlagGasStation) && !minimap) {
            continue;
        }
        DrawMenuText(surface, x - 20, y - 5, gMatrix1Font, gTowns[town]->mDisplayName.data(), 5, 0);
    }

    // Игроки: в одиночной игре только отмеченные битом 0x80
    PlayerData playerData;
    for (PlayerId player = gPlayersPool.begin(); player != gPlayersPool.end(); ++player) {
        if (!gMenuControls->GetMultiplayerMode() && !(GetPlayerFlags(player) & AI_Player::kFlagCompetitor)) {
            continue;
        }
        GetPlayerData(player, &playerData);
        if (playerData.mRole == kRoleHuman && !(GetPlayerFlags(player) & AI_Player::kFlagRemoteOwned)) {
            continue;
        }
        pos = GetCoordinatesByPosId(GetPlayerPositionId(player));
        if (VrStateObj* const vr = gTheGame->mModuleRegistry.GetById(player->mVrId)) {
            if (vr->mSpawned) {
                pos = static_cast<Vehicle*>(vr->mSpawned)->GetTaskPosMatrix().pos;
            }
        }
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (playerData.mRole == kRoleHuman) {
            if (I_tr_myc_msk) {
                DrawMask2(surface, x - 5, y - 5, I_tr_myc_msk, 0);
            } else {
                DrawLine(surface, x, y, x + 3, y + 3, SurfaceColor::Index(4));
            }
            DrawMenuText(surface, x + 15, y, gMatrix1Font, playerData.mVrName, 5, 0);
        } else {
            if (I_tr_opp_msk) {
                DrawMask2(surface, x - 5, y - 5, I_tr_opp_msk, 0);
            } else {
                DrawLine(surface, x, y, x + 3, y + 3, SurfaceColor::Index(4));
            }
        }
    }

    // Наёмники своей фирмы; выбранный в списке меню мигает
    for (PlayerId member = FirstCrewMember(GetCurrentPlayerId()); member != gPlayersPool.end(); member = NextCrewMember(GetCurrentPlayerId())) {
        pos = GetCoordinatesByPosId(GetPlayerPositionId(member));
        GetPlayerData(member, &playerData);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if ((!minimap || !IsOutsideMapFrame(surface, x, y)) && I_tr_myc_msk) {
            const char* const selected = gMenuInGameMy->GetPlayerList()->GetActiveRowText();
            if (!selected || std::strcmp(selected, playerData.mVrName) != 0 || static_cast<int32>(gTheGame->mTimePassed + gTheGame->mTimePassed) % 2 != 0) {
                DrawMask2(surface, x - 5, y - 5, I_tr_myc_msk, 0);
            }
        }
    }

    for (int32 town = 0; static_cast<uint32>(town) < gTowns.size(); ++town) {
        GetTownCoordinates(&pos, town);
        pos.y         = -pos.y;
        const int32 x = static_cast<int32>(pos.x * scale + offsetX);
        const int32 y = static_cast<int32>(pos.y * scale + offsetY);
        if (minimap && IsOutsideMapFrame(surface, x, y)) {
            continue;
        }
        if (FindOrderTown(orderTowns, orderCount, town) >= orderCount) {
            continue;
        }
        Mask* icon;
        if (gTowns[town]->mFlags & AI_Town::kFlagSellsFuel) {
            icon = I_gazhold_msk;
        } else if (gTowns[town]->mFlags & AI_Town::kFlagGasStation) {
            icon = I_fuel_msk[blinkTri];
        } else {
            icon = I_city_msk[blinkTri];
        }
        DrawMask2(surface, x - 5, y - 5, icon, 0);
    }

    // Своя машина: сдвиг -5 и +15 до усечения
    offsetY = static_cast<double>(ownY) * scale + offsetY;
    offsetX = static_cast<double>(ownX) * scale + offsetX;
    DrawMask2(surface, static_cast<int32>(offsetX - 5.0), static_cast<int32>(offsetY - 5.0), gTruckIconMasks[heading * 6 + blink], 0);
    if (gMenuControls->GetMultiplayerMode()) {
        GetPlayerData(GetCurrentPlayerId(), &playerData);
        DrawMenuText(surface, static_cast<int32>(offsetX + 15.0), static_cast<int32>(offsetY), gMatrix1Font, playerData.mVrName, 5, 0);
    }
}
