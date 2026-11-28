#include "VehicleStatusHud.h"

#include "game/ai/Player.h"
#include "game/economy/Service.h"
#include "game/economy/VehicleOrders.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "graphics/GfxSurface.h"
#include "ui/menu/ingame/MenuInGameMy.h"

namespace {

// Число ламп-"систем"
const int kLampCount = 19;
// Счётчик цикла идёт до 20, а таблица покрывает только 0..18: двадцатая итерация ничего не делает.
const int kLoopCount = 20;

// Подложка-схема кладётся в один и тот же угол в обеих раскладках.
const int kBackdropDx = 0x11;
const int kBackdropDy = 0x2D2;

// Индексы масок износа (хвост после цикла). Индекс в таблице масок = 2 * i + j, где i - позиция
// в таблице имён (vehParamsNames / upgradeNamesB), j - вариант изображения; у всего хвоста
// j = 0 ("...сломано"), у ламп цикла j = 1.
const int kMaskEngineWorn = 12; // engine_0   (имя 6)
const int kMaskBrakeWorn  = 2;  // vbrake_0   (имя 1)
const int kMaskTireWorn   = 18; // tire_0     (имя 9)
const int kMaskTransWorn  = 38; // transmiss_0(имя 19)
const int kMaskSteerWorn  = 40; // wheel_0    (имя 20)
const int kMaskBodyWorn   = 6;  // shassis_0  (имя 3)
const int kMaskFrontWorn  = 10; // hlights_0  (имя 5)

// Условие блита лампы цикла.
enum LampGate {
    LampInstalled,    // mId != 0
    LampBrakeCurve,   // mBrakeDamageCurve  >= 0.5 && mId != 0
    LampRotCurve,     // mRotMomentumCurve >= 0.5 && mId != 0
    LampTireVariant1, // mMaterialCurve    >= 0.5 && mId == 1, блит на всех колёсах
    LampTireVariant2  // то же при mId == 2
};

// Одна лампа цикла. mMask всюду равен 2 * <номер случая> + 1, то есть случай i - i-е имя
// таблицы масок с суффиксом "_1".
struct StatusLamp {
    int mSystem; // индекс системы в снимке из 19 коэффициентов
    int mMask;   // индекс маски в mUpgradeMaskA / mUpgradeMaskB
    int mDx;     // смещение по X от аргумента x (у колёсных ламп не используется)
    int mDy;     // смещение по Y от аргумента y
    int mGate;
};

// Колонка mSystem - та же последовательность, что и kUpgradeSystem в MenuInGameService.cpp.

// Легковая раскладка: маски mUpgradeMaskB (имена с суффиксом "c").
const StatusLamp kCarLamps[kLampCount] = {
    {3, 1, 0x75, 0x329, LampInstalled},   // susp_1
    {4, 3, 0x28, 0x314, LampBrakeCurve},  // vbrakec_1
    {5, 5, 0x2B, 0x316, LampInstalled},   // ebrakec_1
    {6, 7, 0x17, 0x2F3, LampInstalled},   // shassisc_1
    {7, 9, 0x3C, 0x2F5, LampInstalled},   // glassc_1
    {17, 11, 0x19, 0x308, LampInstalled}, // hlightsc_1
    {0, 13, 0x21, 0x329, LampRotCurve},   // engine_1
    {1, 15, 0x3D, 0x329, LampInstalled},  // oil_1
    {18, 17, 0x32, 0x2F4, LampInstalled}, // snorkelc_1
    {9, 19, 0, 0x30F, LampTireVariant1},  // tirec_1
    {9, 21, 0, 0x30F, LampTireVariant2},  // tirec_1 (тот же файл, вариант 2)
    {13, 23, 0x7B, 0x302, LampInstalled}, // ftankc_1
    {2, 25, 0x75, 0x2D6, LampInstalled},  // abs_1
    {15, 27, 0x3F, 0x2F2, LampInstalled}, // radar_1
    {16, 29, 0x3D, 0x2D6, LampInstalled}, // stealthc_1
    {10, 31, 0x21, 0x2D6, LampInstalled}, // scan_1
    {12, 33, 0x59, 0x329, LampInstalled}, // fire_1
    {8, 35, 0x59, 0x2D6, LampInstalled},  // navig_1
    {11, 37, 0x21, 0x2FE, LampInstalled}  // signal_1
};

// Грузовая раскладка: маски mUpgradeMaskA.
const StatusLamp kTruckLamps[kLampCount] = {
    {3, 1, 0x75, 0x329, LampInstalled},   // susp_1
    {4, 3, 0x2C, 0x317, LampBrakeCurve},  // vbrake_1
    {5, 5, 0x2F, 0x318, LampInstalled},   // ebrake_1
    {6, 7, 0x1B, 0x2E6, LampInstalled},   // shassis_1
    {7, 9, 0x1C, 0x2F3, LampInstalled},   // glass_1
    {17, 11, 0x18, 0x312, LampInstalled}, // hlights_1
    {0, 13, 0x21, 0x329, LampRotCurve},   // engine_1
    {1, 15, 0x3D, 0x329, LampInstalled},  // oil_1
    {18, 17, 0x3D, 0x2DE, LampInstalled}, // snorkel_1
    {9, 19, 0, 0x312, LampTireVariant1},  // tire_1
    {9, 21, 0, 0x312, LampTireVariant2},  // tire_1 (тот же файл, вариант 2)
    {13, 23, 0x47, 0x311, LampInstalled}, // ftank_1
    {2, 25, 0x75, 0x2D6, LampInstalled},  // abs_1
    {15, 27, 0x15, 0x2EB, LampInstalled}, // radar_1
    {16, 29, 0x75, 0x2F2, LampInstalled}, // stealth_1
    {10, 31, 0x59, 0x2F2, LampInstalled}, // scan_1
    {12, 33, 0x59, 0x329, LampInstalled}, // fire_1
    {8, 35, 0x59, 0x2D6, LampInstalled},  // navig_1
    {11, 37, 0x26, 0x2E1, LampInstalled}  // signal_1
};

// Позиции колёсных ламп по X. Одни и те же и для ламп цикла (варианты 1/2), и
// для хвостовой лампы износа: у легкового ДВЕ, у грузового ТРИ.
const int kCarWheelDx[2]   = {0x24, 0x72};
const int kTruckWheelDx[3] = {0x29, 0x67, 0x7E};

// Всё, чем две ветки различаются.
struct StatusLayout {
    int mMaskTable; // 0 - грузовые маски (mUpgradeMaskA), 1 - легковые (mUpgradeMaskB)
    const StatusLamp* mLamps;
    const int* mWheelDx;
    int mWheelCount;
    int mWheelDy;
    int mBrakeDx, mBrakeDy; // хвост: тормоза
    int mTransDx, mTransDy; //        КПП
    int mSteerDx, mSteerDy; //        руль
    int mBodyDx, mBodyDy;   //        шасси
    int mFrontDx, mFrontDy; //        перёд
};

// Лампа износа двигателя стоит в одной точке в обеих раскладках.
const int kEngineWornDx = 0x21;
const int kEngineWornDy = 0x329;

const StatusLayout kCarLayout = {
    1, kCarLamps, kCarWheelDx, 2, 0x30F, 0x28, 0x314, 0x44, 0x308, 0x33, 0x2FF, 0x17, 0x2F3, 0x19, 0x308};

const StatusLayout kTruckLayout = {
    0, kTruckLamps, kTruckWheelDx, 3, 0x312, 0x2C, 0x317, 0x22, 0x305, 0x22, 0x2FB, 0x1B, 0x2E6, 0x18, 0x312};

// Снимок систем: mId = 0, mCoeff = 1.0
void ResetVehCoeffs(VehCoeff* coeffs) {
    for (int i = 0; i < kLampCount; ++i) {
        coeffs[i].mId    = 0;
        coeffs[i].mCoeff = 1.0;
    }
}

} // namespace

// 0x5748E0
void DrawVehicleStatusHud(GfxSurface* surface, int x, int y, int serviceMode) {
    VehCoeff state[kLampCount];
    ResetVehCoeffs(state);

    PlayerId player = GetCurrentPlayerId();
    GetVehicleSystemsState(player, state); // возврат не используется

    CarVBase* const car = gViewerInstance->mAttachedVehicle->mCarData;

    // Техкласс [gTechClassFirst[0], gTechClassFirst[1]) = CARS -> легковая
    // раскладка; всё остальное (в т.ч. techId < CARS) - грузовая.
    const int techId           = car->mTechId;
    const bool isCar           = techId >= gTechClassFirst[0] && techId < gTechClassFirst[1];
    const StatusLayout& layout = isCar ? kCarLayout : kTruckLayout;

    MenuInGameMy* const my = gMenuInGameMy;

    Texture* backdrop;
    if (serviceMode != 0) {
        backdrop = isCar ? my->GetServiceBackCar() : my->GetServiceBackTruck();
    } else {
        backdrop = isCar ? my->GetUpgradeBackCar() : my->GetUpgradeBackTruck();
    }
    DrawTexture2(surface, x + kBackdropDx, y + kBackdropDy, backdrop);

    for (int i = 0; i < kLoopCount; ++i) {
        if (i >= kLampCount) {
            continue; // двадцатая итерация
        }
        const StatusLamp& lamp = layout.mLamps[i];
        // Чтение mId и кривой в любом порядке: побочных эффектов у чтения кривой нет.
        const int32 id   = state[lamp.mSystem].mId;
        Mask* const mask = my->GetUpgradeMask(layout.mMaskTable, lamp.mMask);

        switch (lamp.mGate) {
            case LampInstalled:
                if (id == 0) {
                    continue;
                }
                break;

            case LampBrakeCurve:
                // Рисуем при frac >= 0.5, NaN гасит лампу.
                if (!(car->mBrakeDamageCurve.GetFraction() >= 0.5)) {
                    continue;
                }
                if (id == 0) {
                    continue;
                }
                break;

            case LampRotCurve:
                if (!(car->mRotMomentumCurve.GetFraction() >= 0.5)) {
                    continue;
                }
                if (id == 0) {
                    continue;
                }
                break;

            case LampTireVariant1:
            case LampTireVariant2:
                if (!(car->mMaterialCurve.GetFraction() >= 0.5)) {
                    continue;
                }
                if (id != (lamp.mGate == LampTireVariant1 ? 1 : 2)) {
                    continue;
                }
                // Обе колёсные лампы (три у грузового) - БЕЗ проверки бита колеса.
                for (int w = 0; w < layout.mWheelCount; ++w) {
                    DrawMask2(surface, x + layout.mWheelDx[w], y + lamp.mDy, mask, 0);
                }
                continue;
        }

        DrawMask2(surface, x + lamp.mDx, y + lamp.mDy, mask, 0);
    }

    // --- хвост: лампы износа (гейты инвертированы относительно ламп цикла) ---

    // Рисуем при frac < 0.99, NaN зажигает лампу.
    if (!(car->mRotMomentumCurve.GetFraction() >= 0.99)) {
        DrawMask2(surface, x + kEngineWornDx, y + kEngineWornDy, my->GetUpgradeMask(layout.mMaskTable, kMaskEngineWorn), 0);
    }
    if (!(car->mBrakeDamageCurve.GetFraction() >= 0.5)) {
        DrawMask2(surface, x + layout.mBrakeDx, y + layout.mBrakeDy, my->GetUpgradeMask(layout.mMaskTable, kMaskBrakeWorn), 0);
    }

    // Колёса: по два бита на позицию (3 / 0xC / 0x30); смотрится только младший байт маски.
    for (int w = 0; w < layout.mWheelCount; ++w) {
        if ((car->mActiveWheelsMask & (3 << (2 * w))) != 0) {
            DrawMask2(surface, x + layout.mWheelDx[w], y + layout.mWheelDy, my->GetUpgradeMask(layout.mMaskTable, kMaskTireWorn), 0);
        }
    }

    if (car->mCurrentGearboxDamageLevel > 0) {
        DrawMask2(surface, x + layout.mTransDx, y + layout.mTransDy, my->GetUpgradeMask(layout.mMaskTable, kMaskTransWorn), 0);
    }
    if (car->mCurrentSteerIndex > 0) {
        DrawMask2(surface, x + layout.mSteerDx, y + layout.mSteerDy, my->GetUpgradeMask(layout.mMaskTable, kMaskSteerWorn), 0);
    }

    // Слоты 16/17 - через vtable машины (у тягача на них другие тела), машина перечитывается из
    // Viewer на каждый вызов.
    if (gViewerInstance->mAttachedVehicle->GetTotalDamageLevel() > 3) {
        DrawMask2(surface, x + layout.mBodyDx, y + layout.mBodyDy, my->GetUpgradeMask(layout.mMaskTable, kMaskBodyWorn), 0);
    }
    if (gViewerInstance->mAttachedVehicle->IsFrontDamaged() > 0) {
        DrawMask2(surface, x + layout.mFrontDx, y + layout.mFrontDy, my->GetUpgradeMask(layout.mMaskTable, kMaskFrontWorn), 0);
    }
}
