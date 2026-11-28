#include "ui/menu/ingame/MenuInGameService.h"

#include "audio/Sound.h"
#include "core/StringHelpers.h"
#include "game/achievements/Achievements.h"
#include "game/ai/Player.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/economy/Service.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/VehicleStatusHud.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/sprite/SpriteContainer.h"

#include <cstdio>
#include <cstring>
#include <new>

// id чекбоксов: группа A - 217..255 (шаг 2), группа B - 257..271 (шаг 2).
// Чекбокс сообщает свой id при включении и id+1 при выключении (SpriteCheckbox),
// поэтому обработчик ловит и чётные значения.
static const int kUpgradeFirstId = 217;
static const int kUpgradeAllId   = 255; // 20-й чекбокс "выбрать всё"
static const int kSupplyFirstId  = 257;
static const int kSupplyAllId    = 271; // 8-й чекбокс "полное ТО"
static const int kCancelId       = 2;   // servcanc
static const int kPayId          = 279; // servpay
// Строки группы A с двумя взаимоисключающими вариантами шин
static const int kRowTiresHighway = 9;
static const int kRowTiresOffRoad = 10;

// Чекбокс i группы A -> индекс системы в таблицах ServiceInfo/VehicleOrders.
// Порядок строк в интерфейсе с порядком систем не совпадает; индексы 9 и 10 -
// два варианта одной системы 9, поэтому оба ссылаются на неё.
static const int kUpgradeSystem[MenuInGameService::kUpgradeCount] = {
    3, 4, 5, 6, 7, 17, 0, 1, 18, 9, 9, 13, 2, 15, 16, 10, 12, 8, 11};

// Строка j группы B -> категория износа Vehicle (Vehicle::GetWearAmount).
static const int kSupplyWear[MenuInGameService::kSupplyCount] = {
    Vehicle::kWearEngine, Vehicle::kWearSteering, Vehicle::kWearDriveMode, Vehicle::kWearDrivetrain, Vehicle::kWearBody, Vehicle::kWearAllZones, Vehicle::kWearWheels};

// 19-слотовая таблица коэффициентов: mId = 0, mCoeff = 1.0.
static void ResetVehCoeffs(VehCoeff* coeffs) {
    for (int i = 0; i < MenuInGameService::kUpgradeCount; ++i) {
        coeffs[i].mId    = 0;
        coeffs[i].mCoeff = 1.0;
    }
}

// Right/bottom считаются от старых left/top, затем left/top перезаписываются
// (иначе bottom берёт уже затёртый top).
static void PlaceSprite(Sprite* s, int32 left, int32 top) {
    s->mRect.right += left - s->mRect.left;
    s->mRect.bottom = top - s->mRect.top + s->mRect.bottom;
    s->mRect.left   = left;
    s->mRect.top    = top;
}

// Подложка: правый край пространства боковых панелей минус 640 по X, сайдбар по Y
static void PlaceBackdrop(Sprite* backdrop) {
    PlaceSprite(backdrop, GetSideHudSpace().mWidth - 640, gSideBarOffsetY);
}

// 0x520DC0. Подложка BackService + группа A (20 чекбоксов апгрейдов, 3 столбца) +
// группа B (8 расходников, 2 столбца) + кнопки отмена/оплата. Позиция корня -
// правый край экрана минус 640 по X, левый сайдбар по Y.
MenuInGameService::MenuInGameService(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // Внешний контейнер-подложка "MENU"(4) с текстурой BackService (не сохраняется)
    SpriteContainer* backdrop      = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp4.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackService.txr" : "m_16\\BackService.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    // группа A: 20 чекбоксов апгрейдов (id 217..255), 3 столбца (left 362/181/0)
    mUpgradeContainer = new SpriteContainer("MENU", 0);
    int idA           = kUpgradeAllId;
    for (int r = 0; r < 7; ++r, idA -= 2) {
        Sprite* cb = CreateSpriteCheckbox("check", idA, false);
        mUpgradeContainer->AddChild(cb);
        PlaceSprite(cb, 362, 95 - 19 * r);
    }
    for (int r = 0; r < 7; ++r, idA -= 2) {
        Sprite* cb = CreateSpriteCheckbox("check", idA, false);
        mUpgradeContainer->AddChild(cb);
        PlaceSprite(cb, 181, 95 - 19 * r);
    }
    for (int r = 0; r < 6; ++r, idA -= 2) {
        Sprite* cb = CreateSpriteCheckbox("check", idA, false);
        mUpgradeContainer->AddChild(cb);
        PlaceSprite(cb, 0, 95 - 19 * r);
    }
    PlaceSprite(mUpgradeContainer, 231, 613);
    backdrop->AddChild(mUpgradeContainer);

    // группа B: 8 расходников (id 257..271), 2 столбца (left 181/0), фабрика "_ok"
    mSupplyContainer = new SpriteContainer("MENU", 0);
    int idB          = kSupplyAllId;
    for (int r = 0; r < 4; ++r, idB -= 2) {
        Sprite* cb = CreateSpriteCheckbox_("check", idB, false);
        mSupplyContainer->AddChild(cb);
        PlaceSprite(cb, 181, 57 - 19 * r);
    }
    for (int r = 0; r < 4; ++r, idB -= 2) {
        Sprite* cb = CreateSpriteCheckbox_("check", idB, false);
        mSupplyContainer->AddChild(cb);
        PlaceSprite(cb, 0, 57 - 19 * r);
    }
    PlaceSprite(mSupplyContainer, 412, 481);
    backdrop->AddChild(mSupplyContainer);

    // кнопки отмена / оплата (контейнер не сохраняется)
    SpriteContainer* buttons = new SpriteContainer("MENU", 0);
    Sprite* cancelBtn        = CreateInGameMenuBtn("servcanc", kCancelId);
    buttons->AddChild(cancelBtn);
    PlaceSprite(cancelBtn, 349, 800);
    Sprite* payBtn = CreateInGameMenuBtn("servpay", kPayId);
    buttons->AddChild(payBtn);
    PlaceSprite(payBtn, 209, 800);
    backdrop->AddChild(buttons);

    backdrop->RecalcBoundsFromContent();

    PlaceBackdrop(backdrop);

    mParent->AddChild(backdrop);
}

// 0x5213C0. Найти ближайший (< 30 ед.) узел сервиса, посчитать цену каждого
// предлагаемого им апгрейда и каждого расходника, расставить чекбоксы (отмечен =
// уже стоит, серый = станция не предлагает), подготовить cab-состояние
// (нейтральная посадка).
void MenuInGameService::Preload() {
    PlaceBackdrop(mParent->GetChildren());
    SaveMousePosForPause();
    ResetInGameKeyStates();
    joySendFFBCommand(4);
    ScreenElement::Preload();

    // Что предлагает ближайшая станция. Если её рядом нет - таблица остаётся
    // нулевой, и весь список окажется недоступным.
    VehCoeff nodeUpgrades[kUpgradeCount];
    ResetVehCoeffs(nodeUpgrades);

    ServiceId serviceId = GetFirstServiceId();
    if (serviceId != -1) {
        for (;;) {
            // Снимок узла строится заново на каждой итерации.
            ServiceInfo si;
            si.mId   = -1;
            si.mPosX = 0.0f;
            si.mPosY = 0.0f;
            si.mPosZ = 0.0f;
            ResetVehCoeffs(si.mCoeffs);
            GetServiceInfo(serviceId, &si);

            const Matrix pose     = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
            const Vector3& vehPos = pose.pos;
            Vector3 delta;
            delta.x = si.mPosX - vehPos.x;
            delta.y = si.mPosY - vehPos.y;
            delta.z = si.mPosZ - vehPos.z;
            // NaN уходит в ветку "нашли"
            if (!(delta.Length() >= 30.0)) {
                std::memcpy(nodeUpgrades, si.mCoeffs, sizeof(nodeUpgrades));
                break;
            }
            serviceId = GetNextServiceId(serviceId);
            if (serviceId == -1) {
                break;
            }
        }
    }

    // Что уже стоит у игрока.
    VehCoeff vehState[kUpgradeCount];
    ResetVehCoeffs(vehState);
    PlayerId player = GetCurrentPlayerId();
    GetVehicleSystemsState(player, vehState);

    mSelectedCost               = 0;
    mUpgradeCost[kUpgradeCount] = 0;
    mSupplyCost[kSupplyCount]   = 0;

    for (int i = 0; i < kUpgradeCount + 1; ++i) {
        Sprite* cb    = mUpgradeContainer->GetChildById(2 * i + kUpgradeFirstId);
        int installed = 0; // уже стоит на машине -> чекбокс отмечен
        int available = 0; // станция это предлагает -> чекбокс активен

        if (i == kUpgradeCount) {
            // 20-й чекбокс "выбрать всё": всегда активен, никогда не отмечен
            available = 1;
        } else if (i == kRowTiresHighway || i == kRowTiresOffRoad) {
            // два взаимоисключающих варианта системы 9; доступность - биты 1/2
            const int variant = (i == kRowTiresHighway) ? 1 : 2;
            installed         = (vehState[9].mId == variant);
            if (nodeUpgrades[9].mId & variant) {
                available       = 1;
                mUpgradeCost[i] = (long)GetRepairPrice(9, variant);
            } else {
                available       = 0;
                mUpgradeCost[i] = (long)-1.0;
            }
        } else {
            const int sys   = kUpgradeSystem[i];
            available       = nodeUpgrades[sys].mId;
            installed       = vehState[sys].mId;
            mUpgradeCost[i] = available ? (long)GetRepairPrice(sys, 1) : (long)-1.0;
        }

        if (installed) {
            cb->mStateFlags |= Sprite::kStateActive;
        } else {
            cb->mStateFlags &= ~Sprite::kStateActive;
        }
        if (available) {
            cb->mIsDisabled = 0;
            if (!installed && i != kUpgradeCount) {
                mUpgradeCost[kUpgradeCount] += mUpgradeCost[i];
            }
        } else {
            cb->mIsDisabled = 1;
        }
    }

    Vehicle* veh              = gViewerInstance->mAttachedVehicle;
    mSupplyCost[kSupplyCount] = 0;
    for (int j = 0; j < kSupplyCount + 1; ++j) {
        Sprite* cb = mSupplyContainer->GetChildById(2 * j + kSupplyFirstId);

        double wear = 0.5; // 8-я строка ("полное ТО") - фиксировано, цены нет
        if (j != kSupplyCount) {
            wear = veh->GetWearAmount(kSupplyWear[j]);
            // NaN тоже уводит строку в "нечего чинить"
            if (!(wear >= 0.01)) {
                cb->mIsDisabled = 1;
                mSupplyCost[j]  = -1;
                continue;
            }
        }
        // Бит kStateActive снимается только у доступной строки
        cb->mStateFlags &= ~Sprite::kStateActive;
        cb->mIsDisabled = 0;
        if (j != kSupplyCount) {
            const int cost = (long)(wear * 5000.0);
            mSupplyCost[j] = cost;
            mSupplyCost[kSupplyCount] += cost;
        }
    }

    CarVBase* car                 = gViewerInstance->mAttachedVehicle->mCarData;
    car->mCabState.mSeatMode      = 0;
    car->mCabState.mBrakeInput    = 0.5f;
    car->mCabState.mThrottleInput = 0.0f;
    car->mCabState.mThrottleKey   = 0;
    car->mCabState.mBrakeKey      = 1;
    car->mCabState.mShiftCommand  = CarVCabState::kShiftNeutral;
}

// 0x521FF0. ESC -> выход из меню в игру; всегда возврат базового.
int MenuInGameService::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);
    if (data->id == platform::kEvKeyDown && data->keyPressed == platform::kKeyEscape) {
        SetActive();
        gTheGame->Preload();
        joySendFFBCommand(8);
        gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
    }
    return ScreenSprite::ProcessEvents(data);
}

// 0x521D90. Контейнер + HUD состояния машины + наличные игрока, итог отмеченного,
// имя тягача и два столбца цен (20 строк апгрейдов в трёх колонках, 8 строк
// расходников в двух).
int MenuInGameService::RenderMenu(GfxSurface* data) {
    DrawContainer(data);
    DrawVehicleStatusHud(data, gSideBarOffsetX - 362, gSideBarOffsetY - 233, 1);

    char text[32];
    PlayerId player = GetCurrentPlayerId();

    std::sprintf(text, "$%d", static_cast<int32>(GetPlayerMoney(player)));
    DrawMenuText(pGraphicsData, gSideBarOffsetX - 140, gSideBarOffsetY + 764, gMatrix1Font, text, 5, 0);

    std::sprintf(text, "$%d", mSelectedCost);
    DrawMenuText(pGraphicsData, gSideBarOffsetX + 40, gSideBarOffsetY + 764, gMatrix1Font, text, 5, 0);

    // Имя тягача из снимка игрока. Без PVEH поле = 0, и в DrawText уходит nullptr.
    PlayerData pd;
    player = GetCurrentPlayerId();
    GetPlayerData(player, &pd);
    DrawMenuText(pGraphicsData, gSideBarOffsetX - 300, gSideBarOffsetY + 478, gMatrix1Font, pd.mTractorName, 5, 0);

    // Группа A: счётчик строки идёт по Y от -114 с шагом 19 и сам разбивает
    // список на три колонки (0 / 181 / 362).
    int rowY = -114;
    for (int i = 0; i < kUpgradeCount + 1; ++i, rowY += 19) {
        int col;
        int y;
        if (rowY >= 133) {
            col = 362;
            y   = rowY - 133;
        } else if (rowY >= 0) {
            col = 181;
            y   = rowY;
        } else {
            col = 0;
            y   = rowY + 133;
        }
        // Последняя строка (итог "остальное") печатается даже нулевой.
        if (mUpgradeCost[i] > 0 || rowY == 247) {
            std::sprintf(text, "%4d", mUpgradeCost[i]);
            DrawMenuText(pGraphicsData, gSideBarOffsetX + col - 221, gSideBarOffsetY + y + 612, gMatrix1Font, text, 5, 0);
        }
    }

    // Группа B: 2 колонки по 4 строки.
    for (int j = 0; j < kSupplyCount + 1; ++j) {
        if (mSupplyCost[j] > 0) {
            std::sprintf(text, "%4d", mSupplyCost[j]);
            DrawMenuText(pGraphicsData, gSideBarOffsetX + 181 * (j / 4) - 40, gSideBarOffsetY + 19 * (j % 4) + 499, gMatrix1Font, text, 5, 0);
        }
    }
    return 0;
}

// 0x522050. Учёт отметок в бегущем итоге + оплата (servpay): запись апгрейдов
// игроку, восстановление расходников, списание денег.
void MenuInGameService::SpriteClicked(int spriteId) {
    // --- чекбокс апгрейда: нечётный id = включили, чётный (id + 1) = выключили
    if (spriteId >= kUpgradeFirstId && spriteId < kUpgradeAllId) {
        const int idx = (spriteId - kUpgradeFirstId) / 2;
        if (spriteId % 2 != 0) {
            // Варианты 1 и 2 системы 9 взаимоисключающие: включение одного
            // гасит другой и возвращает его цену в остаток.
            if (idx == kRowTiresHighway) {
                Sprite* other = mUpgradeContainer->GetChildById(2 * kRowTiresOffRoad + kUpgradeFirstId);
                if (other->mStateFlags & Sprite::kStateActive) {
                    other->mStateFlags &= ~Sprite::kStateActive;
                    mSelectedCost -= mUpgradeCost[kRowTiresOffRoad];
                    mUpgradeCost[kUpgradeCount] += mUpgradeCost[kRowTiresOffRoad];
                }
            } else if (idx == kRowTiresOffRoad) {
                Sprite* other = mUpgradeContainer->GetChildById(2 * kRowTiresHighway + kUpgradeFirstId);
                if (other->mStateFlags & Sprite::kStateActive) {
                    other->mStateFlags &= ~Sprite::kStateActive;
                    mSelectedCost -= mUpgradeCost[kRowTiresHighway];
                    mUpgradeCost[kUpgradeCount] += mUpgradeCost[kRowTiresHighway];
                }
            }
            mSelectedCost += mUpgradeCost[idx];
            mUpgradeCost[kUpgradeCount] -= mUpgradeCost[idx];
        } else {
            mSelectedCost -= mUpgradeCost[idx];
            mUpgradeCost[kUpgradeCount] += mUpgradeCost[idx];
            mUpgradeContainer->GetChildById(kUpgradeAllId)->mStateFlags &= ~Sprite::kStateActive;
        }
        return;
    }

    // --- чекбокс расходника
    if (spriteId >= kSupplyFirstId && spriteId < kSupplyAllId) {
        const int idx = (spriteId - kSupplyFirstId) / 2;
        if (spriteId % 2 != 0) {
            mSelectedCost += mSupplyCost[idx];
            mSupplyCost[kSupplyCount] -= mSupplyCost[idx];
        } else {
            mSelectedCost -= mSupplyCost[idx];
            mSupplyCost[kSupplyCount] += mSupplyCost[idx];
            mSupplyContainer->GetChildById(kSupplyAllId)->mStateFlags &= ~Sprite::kStateActive;
        }
        return;
    }

    switch (spriteId) {
        case kUpgradeAllId: // отметить все доступные апгрейды
            for (int i = 0; i < kUpgradeCount; ++i) {
                Sprite* cb = mUpgradeContainer->GetChildById(2 * i + kUpgradeFirstId);
                if (!(cb->mStateFlags & Sprite::kStateActive) && !cb->mIsDisabled) {
                    if (i == kRowTiresOffRoad) {
                        // второй вариант системы 9 массовой отметке не поддаётся
                        cb->mStateFlags &= ~Sprite::kStateActive;
                    } else {
                        cb->mStateFlags |= Sprite::kStateActive;
                        mSelectedCost += mUpgradeCost[i];
                    }
                }
            }
            // Остаток обнуляется безусловно, хотя пропущенный вариант 10 отмечен
            // не был - его цена из табло пропадает.
            mUpgradeCost[kUpgradeCount] = 0;
            break;

        case kSupplyAllId: // отметить все доступные расходники ("полное ТО")
            for (int j = 0; j < kSupplyCount; ++j) {
                Sprite* cb = mSupplyContainer->GetChildById(2 * j + kSupplyFirstId);
                if (!(cb->mStateFlags & Sprite::kStateActive) && !cb->mIsDisabled) {
                    cb->mStateFlags |= Sprite::kStateActive;
                    mSelectedCost += mSupplyCost[j];
                }
            }
            mSupplyCost[kSupplyCount] = 0;
            break;

        case kCancelId: // вернуться в игру
            SetActive();
            gTheGame->Preload();
            joySendFFBCommand(8);
            gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
            break;

        case kPayId: { // оплатить и применить
            Sprite* fullService = mSupplyContainer->GetChildById(kSupplyAllId);
            const int selected  = mSelectedCost;

            // К счёту "полного ТО" добирается невыкупленная скидка на тягач.
            int discountFee = 0;
            if (fullService->mStateFlags & Sprite::kStateActive) {
                PlayerId p = GetCurrentPlayerId();
                if (GetPlayerFlags(p) & AI_Player::kFlagDiscountedTractor) {
                    p           = GetCurrentPlayerId();
                    discountFee = (long)GetUnpaidDiscountFee(p);
                }
            }
            const int total = selected + discountFee;

            PlayerId player = GetCurrentPlayerId();
            // Unordered проходит в ветку "хватает"
            if ((double)total > GetPlayerMoney(player)) {
                ShowSomeMessageToPlayer(GetLocaleString(kStrNotEnoughMoney));
                break;
            }

            // Новое состояние систем = отметки чекбоксов поверх текущего состояния.
            VehCoeff state[kUpgradeCount];
            ResetVehCoeffs(state);
            player = GetCurrentPlayerId();
            GetVehicleSystemsState(player, state);
            state[kSystemTires].mId = kTiresRegular;
            for (int i = 0; i < kUpgradeCount; ++i) {
                const int checked =
                    (mUpgradeContainer->GetChildById(2 * i + kUpgradeFirstId)->mStateFlags >> 1) & 1;
                if (i == kRowTiresHighway || i == kRowTiresOffRoad) {
                    if (checked) {
                        state[kSystemTires].mId = (i == kRowTiresHighway) ? kTiresHighway : kTiresOffRoad;
                    }
                } else {
                    VehCoeff& system = state[kUpgradeSystem[i]];
                    // Купленный огнетушитель - с полным запасом зарядов
                    if (kUpgradeSystem[i] == kSystemFireProtection && checked && !system.mId) {
                        system.mCoeff = 1.0;
                    }
                    system.mId = checked;
                }
            }
            player = GetCurrentPlayerId();
            SetVehicleSystemsState(player, state);

            Vehicle* veh = gViewerInstance->mAttachedVehicle;
            ApplyPlayerUpgradesToVehicle(veh);

            // Один бюджет ремонта на весь цикл оплаты: слоты 2..8 читают и пишут по
            // этому указателю, вычитая израсходованное; 1.0f выставляется до цикла.
            float restored = 1.0f;
            for (int j = 0; j < kSupplyCount + 1; ++j) {
                if (mSupplyContainer->GetChildById(2 * j + kSupplyFirstId)->mStateFlags & Sprite::kStateActive) {
                    if (j != kSupplyCount) {
                        veh->RestoreWear(kSupplyWear[j], restored);
                    }
                }
            }

            player             = GetCurrentPlayerId();
            const double money = GetPlayerMoney(player);
            veh->ResetMaterialCurve();
            veh->ResetBrakeDamageCurve();

            player = GetCurrentPlayerId();
            if (GetPlayerFlags(player) & AI_Player::kFlagDiscountedTractor) {
                ShowSomeMessageToPlayer(GetLocaleString(kStrSoldUsedCar));
                achievements::OnUsedCarServiced();
                if (discountFee > 1) {
                    player = GetCurrentPlayerId();
                    ClearVehicleDiscountFlag(player);
                }
            }

            if (fullService->mStateFlags & Sprite::kStateActive) {
                gViewerInstance->RepairAttachedVehicle((float)(veh->GetTotalWear() + 0.1));
            }

            // В мультиплеере обслуживание бесплатное: деньги списываются только в
            // одиночной игре.
            if (!gMenuControls->GetMultiplayerMode()) {
                player = GetCurrentPlayerId();
                SetPlayerMoney(player, money - (double)total);

                char msg[80];
                FormatDataText(msg, GetLocaleString(kStrRepairFee), total);
                ShowSomeMessageToPlayer(msg);
            }

            Sound* snd = NamedResourceStorage::GetByName<Sound>("repairSound");
            snd->Play(0.5f, 0.5f);

            gTheGame->Preload();
            gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
            joySendFFBCommand(8);
            SetActive();
            break;
        }

        default:
            break;
    }
}
