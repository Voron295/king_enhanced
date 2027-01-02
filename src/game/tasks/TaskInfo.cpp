#include "game/tasks/TaskInfo.h"

#include "core/GameApp.h"
#include "core/StringHelpers.h"
#include "game/ai/Player.h"
#include "game/ai/Present.h"
#include "game/core/TheGame.h"
#include "game/economy/Merchandise.h"
#include "game/economy/OrderInfo.h"
#include "game/economy/Parking.h"       // gParkingInfo
#include "game/economy/Service.h"       // GetVehicleSystemsState
#include "game/economy/TownInfo.h"
#include "game/economy/VehicleOrders.h" // VehCoeff
#include "game/tasks/TaskMess.h"
#include "graphics/GfxSurface.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/menu/MenuGameStart.h"     // gRightSideBarOffsetX/Y
#include "ui/menu/ingame/InGameMenu.h" // gSideBarOffsetX/Y
#include "ui/menu/ingame/MenuInGameMy.h"

#include <cstdio>

TaskInfo* gTaskInfo   = nullptr;         // 0x6F3454
PresentId gHudPresent = gPresents.end(); // 0x6F2F28

TaskInfo::TaskInfo()
    : Task("Info", TaskPhase::kLate) {
    mPanelEvent = kPanelNone;
    mPanelParam = -1;
}

TaskInfo::~TaskInfo() {
    if (gTaskInfo == this) {
        gTaskInfo = nullptr;
    }
}

namespace {

// Усечение в int64, берётся младший dword.
int32 Ftol(double v) {
    return static_cast<int32>(static_cast<int64>(v));
}

// Мигание раз в секунду: нечётная секунда игрового времени.
int32 IsOddSecond() {
    return Ftol(gTheGame->mTimePassed) % 2 != 0;
}

// Состояние 19 систем техники игрока; буфер заводится с mId = 0, mCoeff = 1.0.
void ReadPlayerSystems(VehCoeff* systems) {
    for (int32 i = 0; i < 19; ++i) {
        systems[i].mCoeff = 1.0;
        systems[i].mId    = 0;
    }
    GetVehicleSystemsState(GetCurrentPlayerId(), systems);
}

void ShowPanelHint(int32 localeId) {
    if (gTaskMess != nullptr && gTaskMess->GetState() == TaskMess::kMessNone) {
        gTaskMess->ShowMessage(TaskMess::kMessHint, BindKeyHints(GetLocaleString(localeId)).c_str());
    }
}

// Хвост карточки заказа - пять строк под заголовком, общий у заказа города и
// у презента; отличаются только форматы денег и срока.
void DrawOrderTail(GfxSurface* surface, int32 x, int32 y, const OrderInfo& order, const MerchandiseProperties& props, const char* moneyFormat, const char* timeFormat) {
    char text[128];

    sprintf(text, moneyFormat, Ftol(order.mMoney));
    DrawMenuText(surface, x, y + 0x37, gMatrix1Font, text, 5, 0);

    const int32 time = Ftol(order.mDeliveryTime);
    sprintf(text, timeFormat, time / 60, time % 60);
    DrawMenuText(surface, x, y + 0x4B, gMatrix1Font, text, 5, 0);

    FormatDataText(text, GetLocaleString(kStrWeightTons), order.mWeight * 0.001);
    DrawMenuText(surface, x, y + 0x5F, gMatrix1Font, text, 5, 0);

    FormatDataText(text, GetLocaleString(kStrVolumeM3), order.mVolume);
    DrawMenuText(surface, x, y + 0x73, gMatrix1Font, text, 5, 0);

    sprintf(text, "%d%%", Ftol((1.0 - props.mDurability) * 100.0));
    DrawMenuText(surface, x, y + 0x87, gMatrix1Font, text, 5, 0);
}

} // namespace

// Панель живёт тик, пока событие не придёт снова. Подсказку показывает только панель,
// которую видно: её рисует HUD над самой игрой
void TaskInfo::OnLate() {
    mShownEvent = mPanelEvent;
    mShownParam = mPanelParam;
    mPanelEvent = kPanelNone;
    if (gGameApp.mInputScreen != gTheGame) {
        return;
    }
    if (mShownEvent == kPanelVehicleSale && mShownParam >= 0) {
        ShowPanelHint(kStrBuyHint);
    } else if (mShownEvent == kPanelHireDriver && gParkingInfo.mOwner != gPlayersPool.end()) {
        ShowPanelHint(kStrHireHint);
    }
}

// 0x56BC10. Панель выбирается кодом события mShownEvent (неизвестный код - ничего)
void TaskInfo::DrawRightSideHud() const {
    TheGame* const game   = gTheGame;
    GfxSurface* const scr = game->pGraphicsData;
    char text[128];

    switch (mShownEvent) {
        case kPanelTownOrder: {
            if (mShownParam % 100 == 0) {
                DrawTexture2(scr, gSideBarOffsetX, gSideBarOffsetY, gBackOrderTxr);
                const int32 x = gSideBarOffsetX + 0x78;
                const int32 y = gSideBarOffsetY + 0x22D;
                DrawMenuText(scr, x - 0x14, y + 0xAF, gMatrix1Font, GetLocaleString(kStrUnloading), 4, 0);
                break;
            }

            OrderInfo order;
            GetTownOrderInfo(GetCurrentPlayerId(), mShownParam / 100, mShownParam % 100, &order);
            const int32 merchId = order.mMerchId;
            if (merchId == -1) {
                break;
            }
            DrawTexture2(scr, gSideBarOffsetX, gSideBarOffsetY, gBackOrderTxr);
            const int32 left = gSideBarOffsetX + 0x78;
            const int32 y    = gSideBarOffsetY + 0x22D;
            const int32 x    = left + 5;
            snprintf(text, sizeof(text), "%s %d", GetLocaleString(kStrLoadingWarehouse), mShownParam % 100);
            DrawMenuText(scr, left - 0x14, y + 0xAF, gMatrix1Font, text, 4, 0);

            MerchandiseProperties props;
            props.mName = nullptr;
            GetMerchandiseProperties(merchId, &props);

            VehCoeff systems[19];
            ReadPlayerSystems(systems);
            // При сканере груза и втором грузе строка в нечётную секунду
            // показывает имя второго груза шрифтом matrix2
            if (systems[kSystemCargoScanner].mId != 0 && order.mMerchName2Text != nullptr && IsOddSecond()) {
                DrawMenuText(scr, x, y + 0xF, gMatrix2Font, order.mMerchName2Text, 5, 0);
            } else {
                DrawMenuText(scr, x, y + 0xF, gMatrix1Font, order.mMerchNameText, 5, 0);
            }
            DrawMenuText(scr, x, y + 0x23, gMatrix1Font, order.mDestTownText, 5, 0);
            DrawOrderTail(scr, x, y, order, props, "$%d", "%02d:%02d");
            break;
        }

        case kPanelVehicleSale: {
            if (mShownParam < 0) {
                break;
            }
            const int32 y = gSideBarOffsetY + 0x249;
            const int32 x = gSideBarOffsetX + 0x67;
            DrawTexture2(scr, gSideBarOffsetX, gSideBarOffsetY, gBackSaleTxr);

            VehCoeff systems[19];
            ReadPlayerSystems(systems);
            const uint8 flags = static_cast<uint8>(gParkingInfo.mFlags);
            if (systems[kSystemCargoScanner].mId != 0 && (flags & ParkingInfo::kFlagStolenTractor) != 0 && IsOddSecond()) {
                DrawMenuText(scr, x, y + 0xF, gMatrix2Font, GetLocaleString(kStrStolen), 5, 0);
            } else if (systems[kSystemCargoScanner].mId != 0 && (flags & ParkingInfo::kFlagDiscountedTractor) != 0 && IsOddSecond()) {
                DrawMenuText(scr, x, y + 0xF, gMatrix2Font, GetLocaleString(kStrUsed), 5, 0);
            } else {
                DrawMenuText(scr, x, y + 0xF, gMatrix1Font, gParkingInfo.mVehicleName, 5, 0);
            }

            sprintf(text, "%.2f", gParkingInfo.mPrice);
            DrawMenuText(scr, x, y + 0x23, gMatrix1Font, text, 5, 0);
            sprintf(text, "%d", Ftol(gParkingInfo.mEnginePower));
            DrawMenuText(scr, x + 0x2D, y + 0x37, gMatrix1Font, text, 5, 0);
            sprintf(text, "%d", Ftol(gParkingInfo.mLoad));
            DrawMenuText(scr, x + 0x2D, y + 0x4B, gMatrix1Font, text, 5, 0);
            break;
        }

        case kPanelTown: { // свои заказы и до четырёх встречных
            DrawTexture2(scr, gRightSideBarOffsetX + 2, gRightSideBarOffsetY, gBackInfoTxr);
            TownInfo town;
            GetTownInfo(GetCurrentPlayerId(), mShownParam, &town);
            const int32 x = gRightSideBarOffsetX + 0x31;
            if (town.mOrderCount > 0) {
                int32 y = gRightSideBarOffsetY + 0x227;
                for (int32 i = 0; i < town.mOrderCount; ++i) {
                    const OrderInfo& order = town.mOrderData[i];
                    DrawMenuText(scr, x, y, gMatrix1Font, order.mMerchNameText, 5, 0);
                    DrawMenuText(scr, x + 0x66, y, gMatrix1Font, order.mFromTownText, 5, 0);
                    DrawMenuText(scr, x + 0xC0, y, gMatrix1Font, order.mDestTownText, 5, 0);
                    const int32 time = Ftol(order.mTimeLeft);
                    sprintf(text, "%02d:%02d", time / 60, time % 60);
                    DrawMenuText(scr, x + 0x118, y, gMatrix1Font, text, 5, 0);
                    y += 0x14;
                }
            }
            break;
        }

        case kPanelPresentCargo:
        case kPanelSemitrailerPresent: { // презент рядом с машиной
            if (gHudPresent == gPresents.end()) {
                break;
            }
            PresentData pd;
            GetPresentData(GetCurrentPlayerId(), gHudPresent, &pd);
            const OrderInfo& order = pd.mOrder;
            const int32 merchId    = order.mMerchId;
            if (merchId == -1) {
                break;
            }
            DrawTexture2(scr, gSideBarOffsetX, gSideBarOffsetY, gBackOrderTxr);
            MerchandiseProperties props;
            props.mName   = nullptr;
            const int32 y = gSideBarOffsetY + 0x22D;
            const int32 x = gSideBarOffsetX + 0x7D;
            GetMerchandiseProperties(merchId, &props);
            DrawMenuText(scr, x, y + 0xF, gMatrix1Font, order.mMerchNameText, 5, 0);
            // Мигание вдвое чаще: полсекунды горит, полсекунды нет
            if (Ftol(gTheGame->mTimePassed + gTheGame->mTimePassed) % 2 != 0) {
                DrawMenuText(scr, x, y + 0x23, gMatrix1Font, order.mDestTownText, 5, 0);
            }
            DrawOrderTail(scr, x, y, order, props, "%d", "%d:%d");
            break;
        }

        case kPanelHireDriver: {
            const int32 left = gSideBarOffsetX + 0x62;
            const int32 y    = gSideBarOffsetY + 0x235;
            int32 x          = left + 5;
            DrawTexture2(scr, gSideBarOffsetX, gSideBarOffsetY, gBackJobTxr);
            if (gParkingInfo.mOwner == gPlayersPool.end()) {
                break;
            }
            PlayerData pd;
            GetPlayerData(gParkingInfo.mOwner, &pd);
            DrawMenuText(scr, x, y + 0xF, gMatrix1Font, pd.mVrName, 5, 0);
            sprintf(text, "%.2f", gParkingInfo.mPayRate);
            DrawMenuText(scr, x, y + 0x23, gMatrix1Font, text, 5, 0);
            DrawMenuText(scr, x, y + 0x37, gMatrix1Font, gParkingInfo.mVehicleName, 5, 0);
            sprintf(text, "%.2f", gParkingInfo.mPrice);
            DrawMenuText(scr, x, y + 0x4B, gMatrix1Font, text, 5, 0);
            x += 0x2C;
            sprintf(text, "%d", Ftol(gParkingInfo.mEnginePower));
            DrawMenuText(scr, x, y + 0x5F, gMatrix1Font, text, 5, 0);
            sprintf(text, "%d", Ftol(gParkingInfo.mLoad));
            DrawMenuText(scr, x, y + 0x73, gMatrix1Font, text, 5, 0);
            Texture* const photo = gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(gParkingInfo.mOwner));
            DrawTexture2(scr, left, gSideBarOffsetY + 0x1C6, photo);
            break;
        }

        default:
            break;
    }
}
