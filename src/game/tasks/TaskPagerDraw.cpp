// TaskPager::Draw - 2D-отрисовка HUD заезда: приборная строка и всплывающая панель пейджера.
#include "game/tasks/TaskPager.h"

#include "audio/Sound.h"
#include "core/GameApp.h" // gGameApp
#include "core/StringHelpers.h"
#include "core/TruckConfig.h"
#include "game/achievements/Achievements.h"
#include "game/ai/Player.h"           // GetPlayerData / GetPlayerFlags / gPlayersPool
#include "game/core/ScreenElement.h"  // ScreenElement::pGraphicsData
#include "game/core/TheGame.h"        // gTheGame, mTimePassed, mTaskManager
#include "game/tasks/viewer/Viewer.h" // gViewerInstance->mAttachedVehicle
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"          // CarVBase::mTechId
#include "game/vehicle/tech/TechDataLoader.h" // gTechClassFirst
#include "graphics/GfxSurface.h"              // DrawTexture2 / DrawMask2
#include "math/EngineAxes.h"                  // gZeroVector
#include "math/Matrix.h"
#include "ui/Font.h"                          // DrawMenuText / DrawMenuTextClipped
#include "ui/Locale.h"                        // GetLocaleString
#include "ui/hud/HudLayout.h"
#include "ui/menu/MenuControls.h"             // gMenuControls
#include "ui/menu/MenuHost.h"                 // gMenuHost
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameService.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// Ширины полосы, с которых действуют её раскладки: сложенная 1024 - до
// kBarLayout1024MaxWidth, шире - полная
static const int32 kBarLayout800Width     = 800;
static const int32 kBarLayout1024Width    = 1024;
static const int32 kBarLayout1024MaxWidth = 0x4B4;

// Кэш значений приборной строки: снимается раз в fps кадров, рисуется каждый кадр.

// 0x67B72C - позиция игрока в гонке (+1); -1 = гонки нет
static int32 gHudRacePosition = -1;
// 0x6F3348 - состояние ручника (копия Vehicle::mIsParkingBrakeOn)
static int32 gHudHandBrake = 0;
// 0x6F345C - "пищать": в хвосте по нему дёргается mEmptyTankSound
static int32 gHudAlarmBeep = 0;
// 0x6F3460 - фаза мигания, переключается раз в fps кадров. Мигает НЕ только
// ручник: по ней гейтятся ещё полуприцеп, топливо и износ
static int32 gHudBlinkPhase = 0;
// 0x6F3464 - число участников гонки (+1)
static int32 gHudRaceVehCount = 0;
// 0x6F3468 - скорость в отображаемых единицах
static int32 gHudSpeed = 0;
// 0x6F346C - передача (копия Vehicle::mDashGear)
static int32 gHudGear = 0;
// Значение gHudGear первой передачи вперёд: 0 - задняя, 1 - нейтраль
static constexpr int32 kHudGearFirst = 2;
// 0x6F3470 - режим КПП (копия Vehicle::mIsAutoGearbox)
static int32 gHudGearMode = 0;
// 0x6F3474 - обороты двигателя (Vehicle::mDashRpm * 0.6f)
static int32 gHudEngineRpm = 0;
// 0x6F3478 - размер AI_Player::mLicenceExpiries (счётчик дедлайнов)
static int32 gHudDeadlineCount = 0;
// 0x6F347C - индекс дорожного знака 1..4 (AI_Player::mNavSign)
static int32 gHudRoadSign = 0;
// 0x6F3480 - PlayerData::mTimeLeft
static double gHudTimeLeft = 0.0;
// 0x6F3488 - PlayerData::mTimeToLastDeadline, тоже пара dword'ов
static double gHudTimeToLastDeadline = 0.0;

// Остальное, что показывают приборы, в виде, снятом последним пересчётом
struct HudInstrumentsView {
    // Машина была привязана: без неё рисуется только фон
    bool mVisible;
    // Строка гонки и времени заказа - у машины с игроком
    bool mHasPlayer;
    bool mUseMiles;
    bool mHandBrakeIcon;
    const char* mSemitrailerIcon;
    bool mFuelIconVisible;
    char mFuelIcon[4];
    bool mWearIconVisible;
    char mWearIcon[4];
    // Дорожный знак гонки или стрелка на путевую точку; nullptr - нет
    const char* mNavGlyph;
};
static HudInstrumentsView gHudView {};

// Цифры '0'..'9' - в глифы 0x40..0x49 иконочного шрифта icon.fon.
static void ShiftDigitsToIconGlyphs(char* text) {
    for (char* p = text; *p != '\0'; ++p) {
        *p = static_cast<char>(*p + 0x10);
    }
}

// Глиф указателя направления: знак разметки в гонке либо стрелка на путевую точку сетевого
// заезда. nullptr - на этом месте ничего.
static const char* PickNavGlyph(Vehicle* veh) {
    if (veh->mPlayerId != gPlayersPool.end() && (GetPlayerFlags(veh->mPlayerId) & AI_Player::kFlagInService) != 0) {
        // --- гонка: дорожный знак + контроль полосы ---

        // В сетевом "tball" знак не показывается
        if (gMenuHost->GetRaceType() == MenuHost::kRaceTBall && gMenuControls->GetMultiplayerMode() != 0) {
            return nullptr;
        }

        // Блок работает при строго больше 80; NaN сюда не входит
        if (gPlayerLaneExcess > 80.0) {
            // Меньше 100 или NaN -> тревога
            if (!(gPlayerLaneExcess >= 100.0)) {
                gHudAlarmBeep = 1;
            }
        }
        // Строго больше 100 уходит в хвост; NaN остаётся здесь
        if (gPlayerLaneExcess > 100.0) {
            return nullptr;
        }
        // Выше 60 знак начинает мигать
        if (gPlayerLaneExcess > 60.0) {
            const int32 blinkPhase =
                static_cast<int32>(((gPlayerLaneExcess - 60.0) * 0.05 + 0.5) * gTheGame->mTimePassed) % 2;
            if (blinkPhase == 0) {
                return nullptr;
            }
        }

        // Неизвестный знак - в хвост
        switch (gHudRoadSign) {
            case AI_Player::kNavSignStraight:
                return "<";
            case AI_Player::kNavSignUTurn:
                return "]";
            case AI_Player::kNavSignTurnNeg:
                return ";";
            case AI_Player::kNavSignTurnPos:
                return "=";
            default:
                return nullptr;
        }
    }

    // --- вне гонки: стрелка на путевую точку сетевого заезда ---

    if (gMenuControls->GetMultiplayerMode() == 0) {
        return nullptr;
    }
    if (gMenuHost->GetRaceType() != MenuHost::kRaceTrial) {
        return nullptr;
    }

    // Поза берётся у машины камеры, а не у аргумента.
    Matrix pose = gViewerInstance->mAttachedVehicle->GetPosMatrix();

    // Координаты цели зависят от опции заезда
    Vector3 target;
    if (gRaceOpt3 == 0) {
        target.x = 4531.0f - pose.pos.x;
        target.y = -5628.0f - pose.pos.y;
        // Вычитается pos.z из самого себя: вектор до цели всегда плоский по Z
        target.z = pose.pos.z - pose.pos.z;
    } else if (gRaceOpt3 == 1) {
        target.x = 2196.0f - pose.pos.x;
        target.y = -3759.0f - pose.pos.y;
        target.z = pose.pos.z - pose.pos.z;
    } else {
        target = gZeroVector;
    }

    // Рисуем только при строго больше 10; равенство и NaN уходят в хвост
    if (!(target.Length() > 10.0f)) {
        return nullptr;
    }
    target.Normalize();

    const Matrix inverse = pose.GetInverse();

    // Порядок столбцов up -> front -> right, суммирование (A + B) + C; до float округляется только dotX.
    const float dotX  = static_cast<float>(static_cast<double>(target.z) * inverse.up.x + static_cast<double>(target.y) * inverse.front.x + static_cast<double>(target.x) * inverse.right.x);
    const double dotY = static_cast<double>(target.z) * inverse.up.y + static_cast<double>(target.y) * inverse.front.y + static_cast<double>(target.x) * inverse.right.y;

    const bool upperHemisphere = (dotY > 0.0);
    const bool dotXAbove085    = (dotX > 0.85);

    if (upperHemisphere) {
        if (dotXAbove085) {
            return "de";
        }
        if (dotX > 0.35) {
            return "bc";
        }
        if (dotX > -0.35) {
            return "`a";
        }
        if (dotX > -0.85) {
            return "no";
        }
        return "lm";
    }
    if (dotXAbove085) {
        return "de";
    }
    if (dotX > 0.35) {
        return "fg";
    }
    if (dotX > -0.35) {
        return "hi";
    }
    if (dotX > -0.85) {
        return "jk";
    }
    return "lm";
}

// Пересчёт приборной строки; рисует её DrawInstruments каждый кадр. Тревога gHudAlarmBeep
// взводится здесь же.
void TaskPager::UpdateInstruments(Vehicle* veh, int32 fps) {
    // gUseKmph == 0 -> отображать мили
    const int32 useMiles = (gUseKmph == 0) ? 1 : 0;

    // Значения пересъёмываются раз в fps кадров; первые 10 кадров - каждый кадр
    if (mDrawCounter % fps == 0 || mDrawCounter < 10) {
        // У машины без игрока весь блок гонки и времени пропускается
        if (veh->mPlayerId != gPlayersPool.end()) {
            PlayerData pd;
            GetPlayerData(veh->mPlayerId, &pd);

            if (pd.mBusy != 0) {
                gHudRacePosition = veh->mPlayerId->mCompetitionPlace + 1;
                gHudRaceVehCount = veh->mPlayerId->mCompetitionSize + 1;
            } else {
                gHudRacePosition = -1;
            }

            gHudTimeLeft      = pd.mTimeLeft;
            gHudDeadlineCount = static_cast<int32>(veh->mPlayerId->mLicenceExpiries.size());
            // При пустом списке дедлайнов gHudTimeToLastDeadline не обновляется и держит прошлую выборку
            if (gHudDeadlineCount > 0) {
                gHudTimeToLastDeadline = pd.mTimeToLastDeadline;
            }
        }

        // Делитель скорости - 1.6 для миль, 1.0 для км/ч
        const double speedDivisor = (useMiles != 0) ? 1.6 : 1.0;
        Vector3 velocity          = veh->mVelocity;
        const double speed        = velocity.Length();
        gHudSpeed                 = static_cast<int32>(speed * 3.6 / speedDivisor);
        achievements::OnSpeedometer(veh, speed);

        gHudHandBrake = veh->mIsParkingBrakeOn;
        gHudGear      = veh->mDashGear;
        gHudGearMode  = veh->mIsAutoGearbox;
        gHudEngineRpm = static_cast<int32>(static_cast<double>(veh->mDashRpm) * static_cast<double>(0.6f));

        // Читается и у машины без игрока: тогда это поле sentinel-головы списка игроков, значение мусорное
        gHudRoadSign = veh->mPlayerId->mNavSign;
    }

    gHudView.mVisible   = true;
    gHudView.mHasPlayer = veh->mPlayerId != gPlayersPool.end();
    gHudView.mUseMiles  = useMiles != 0;

    // Значок ручника - только у машины с физикой и только в активной фазе мигания
    gHudView.mHandBrakeIcon = veh->mCarData != nullptr && gHudHandBrake != 0 && gHudBlinkPhase != 0;

    // Иконка полуприцепа; состояние 2 ("только что отцеплен") ещё и взводит тревогу и мигает
    if (mSemitrailerState == 0) {
        gHudView.mSemitrailerIcon = "KL";
    } else if (mSemitrailerState == 1) {
        gHudView.mSemitrailerIcon = "MN";
    } else {
        gHudAlarmBeep             = 1;
        gHudView.mSemitrailerIcon = (gHudBlinkPhase != 0) ? "KL" : "MN";
    }

    const double fuel = veh->mDashFuel;
    int32 fuelIcon;
    // Ноль и NaN уходят в ветку "пусто"
    if (fuel > 0.0) {
        fuelIcon = 2 - static_cast<int32>(fuel * -8.0);
        if (fuelIcon > 9) {
            fuelIcon = 9;
        }
    } else {
        fuelIcon = 0;
    }
    sprintf(gHudView.mFuelIcon, "?%c", fuelIcon + 0x50);
    // На последних делениях иконка мигает
    gHudView.mFuelIconVisible = fuelIcon > 3 || gHudBlinkPhase != 0;
    // Ниже 0.02 (и при NaN) - тревога
    if (!(fuel >= 0.02)) {
        gHudAlarmBeep = 1;
    }

    // Износ: 1.0 - wear
    int32 wearIcon = static_cast<int32>((1.0 - static_cast<double>(veh->mDashTotalWear)) * 9.1);
    if (wearIcon < 0) {
        wearIcon = 0;
    } else if (wearIcon > 9) {
        wearIcon = 9;
    }
    // У легковушек (techId в диапазоне класса CARS) шкала рисуется двумя глифами, у остальных -
    // одним с префиксом "O" (буква).
    if (veh->mCarData != nullptr && veh->mCarData->mTechId >= gTechClassFirst[0] && veh->mCarData->mTechId < gTechClassFirst[1]) {
        sprintf(gHudView.mWearIcon, "%c%c", 0x5F, wearIcon + 0x50);
    } else {
        sprintf(gHudView.mWearIcon, "O%c", wearIcon + 0x50);
    }
    gHudView.mWearIconVisible = wearIcon > 3 || gHudBlinkPhase != 0;

    gHudView.mNavGlyph = PickNavGlyph(veh);
}

// ---------------------------------------------------------------------------
//  Приборная строка по значениям последнего пересчёта
// ---------------------------------------------------------------------------
void TaskPager::DrawInstruments(ScreenElement* screen, int32 hudX) {
    char buf[20];

    // Строка гонки и времени - только у машины с игроком
    if (gHudView.mHasPlayer) {
        // -1 означает "гонки нет"
        if (gHudRacePosition >= 0) {
            DrawMenuText(screen->pGraphicsData, hudX + 0x1A, 0x17, mMatrixFont, GetLocaleString(kStrPosition), 0, 0);

            sprintf(buf, "%d", gHudRacePosition);
            ShiftDigitsToIconGlyphs(buf);
            DrawMenuText(screen->pGraphicsData, hudX + 0x1A, 0x2B, mIconFont, buf, 0, 0);

            const char* const ofText = GetLocaleString(kStrOf);
            const int32 ofLen        = mMatrixFont->GetProportionalTextLen(GetLocaleString(kStrOf));
            DrawMenuText(screen->pGraphicsData, hudX + 0x32 - ofLen / 2, 0x26, mMatrixFont, ofText, 0, 0);

            sprintf(buf, "%d", gHudRaceVehCount);
            ShiftDigitsToIconGlyphs(buf);
            DrawMenuText(screen->pGraphicsData, hudX + 0x3F, 0x2B, mIconFont, buf, 0, 0);
        }

        // Оставшееся время заказа
        DrawMenuText(screen->pGraphicsData, hudX + 0x55, 0x17, mMatrixFont, GetLocaleString(kStrTimeLeft), 0, 0);
        const int32 timeLeft = static_cast<int32>(gHudTimeLeft);
        sprintf(buf, "%02d:%02d", timeLeft / 60, timeLeft % 60);
        ShiftDigitsToIconGlyphs(buf);
        DrawMenuText(screen->pGraphicsData, hudX + 0x55, 0x2B, mIconFont, buf, 0, 0);

        // Блок дедлайнов
        if (gHudDeadlineCount > 0) {
            DrawMenuText(screen->pGraphicsData, hudX + 0x9A, 0x17, mMatrixFont, GetLocaleString(kStrLicenses), 0, 0);

            // Единственное число без ремапа цифр: рисуется шрифтом подписей
            sprintf(buf, "%d", gHudDeadlineCount);
            DrawMenuText(screen->pGraphicsData, hudX + 0xD2, 0x17, mMatrixFont, buf, 0, 0);

            const int32 toDeadline = static_cast<int32>(gHudTimeToLastDeadline);
            sprintf(buf, "%02d:%02d", toDeadline / 60, toDeadline % 60);
            ShiftDigitsToIconGlyphs(buf);
            DrawMenuText(screen->pGraphicsData, hudX + 0x9E, 0x2B, mIconFont, buf, 0, 0);
        }
    }

    // Скорость: цифры уходят в icon.fon без ремапа
    sprintf(buf, "%d", gHudSpeed);
    const int32 speedWidth = mIconFont->GetProportionalTextLen(buf);
    DrawMenuText(screen->pGraphicsData, hudX + 0x11F - speedWidth, 0x26, mIconFont, buf, 0, 0);

    // Подпись единиц
    DrawMenuText(screen->pGraphicsData, hudX + 0x123, 0x28, mMatrixFont, gHudView.mUseMiles ? "MpH" : GetLocaleString(kStrKmh), 0, 0);

    if (gHudView.mHandBrakeIcon) {
        DrawMenuText(screen->pGraphicsData, hudX + 0x13B, 0x28, mIconFont, "[\\", 0, 0);
    }

    // Передача: ниже первой передачи - буква 'N' или 'R', дальше номер (gHudGear 2 - первая).
    // Формат из локали печатает передачу одним символом "%c"; двузначный номер
    // вписывается на место "%c" строкой
    const int32 gearNumber        = gHudGear - (kHudGearFirst - 1);
    const char* const gearFormat  = GetLocaleString((gHudGearMode != 0) ? kStrAutoGearbox : kStrManualGearbox);
    const char* const gearCharPos = strstr(gearFormat, "%c");
    if (gHudGear >= kHudGearFirst && gearNumber >= 10 && gearCharPos) {
        snprintf(buf, sizeof(buf), "%.*s%d%s", static_cast<int>(gearCharPos - gearFormat), gearFormat, gearNumber, gearCharPos + 2);
    } else {
        int32 gearChar;
        if (gHudGear >= kHudGearFirst) {
            gearChar = '0' + gearNumber;
        } else {
            gearChar = (gHudGear != 0) ? 'N' : 'R';
        }
        FormatDataText(buf, gearFormat, gearChar);
    }
    // Сдвиг на 15 при автомате
    DrawMenuText(screen->pGraphicsData, hudX + 0x169 + ((gHudGearMode != 0) ? 15 : 0), 0x17, mMatrixFont, buf, 0, 0);

    // Обороты (число выравнивается по правому краю)
    sprintf(buf, "%d", gHudEngineRpm);
    ShiftDigitsToIconGlyphs(buf);
    const int32 rpmWidth = mIconFont->GetProportionalTextLen(buf);
    DrawMenuText(screen->pGraphicsData, hudX + 0x182 - rpmWidth, 0x2B, mIconFont, buf, 0, 0);
    DrawMenuText(screen->pGraphicsData, hudX + 0x182, 0x28, mMatrixFont, GetLocaleString(kStrRpm100), 0, 0);

    DrawMenuText(screen->pGraphicsData, hudX + 0x1CA, 0x28, mIconFont, gHudView.mSemitrailerIcon, 0, 0);
    if (gHudView.mFuelIconVisible) {
        DrawMenuText(screen->pGraphicsData, hudX + 0x200, 0x28, mIconFont, gHudView.mFuelIcon, 0, 0);
    }
    if (gHudView.mWearIconVisible) {
        DrawMenuText(screen->pGraphicsData, hudX + 0x229, 0x28, mIconFont, gHudView.mWearIcon, 0, 0);
    }

    // Указатель направления правее приборов
    if (gHudView.mNavGlyph) {
        DrawMenuText(screen->pGraphicsData, hudX + 0x260, 0x28, mIconFont, gHudView.mNavGlyph, 0, 0);
    }
}

// Поля по бокам от полосы приборов до краёв кадра: повтор крайних кусков фона.
// Рисуется в пространстве полосы; tabloRight - правый край фона в нём
void TaskPager::DrawBarSideFill(GfxSurface* surface, const HudSpace& space, int32 tabloRight) {
    // Декоративные блоки фона слева и справа от окна приборов
    static const int32 kTileWidth = 480;
    const int32 texWidth          = mTabloTexture->mWidth;
    // Отрицательные координаты рисование отсекает: левое поле - в своём пространстве,
    // начало которого левее кадра на целое число кусков, последний кусок кончается у полосы
    const float tileFrame  = static_cast<float>(kTileWidth) * space.mScale;
    const int32 leftTiles  = static_cast<int32>(std::ceil(static_cast<float>(space.mOriginX) / tileFrame));
    const int32 leftOrigin = space.mOriginX - static_cast<int32>(std::lround(static_cast<float>(leftTiles) * tileFrame));
    Rect leftTile          = {0, 0, kTileWidth - 1, mTabloTexture->mHeight - 1};
    if (leftTiles > 0) {
        const DrawTransformScope left(space.mScale, leftOrigin, space.mOriginY);
        for (int32 i = 0; i < leftTiles; ++i) {
            DrawTextureRect(surface, mTabloTexture, &leftTile, i * kTileWidth, 0);
        }
    }
    // Правее фона - и у полосы по центру, и у сложенной полосы, и дробный остаток ширины кадра
    const float frameRight = static_cast<float>(surface->mWidth - space.mOriginX) / space.mScale;
    Rect rightTile         = {texWidth - kTileWidth, 0, texWidth - 1, mTabloTexture->mHeight - 1};
    for (int32 x = tabloRight; static_cast<float>(x) < frameRight; x += kTileWidth) {
        DrawTextureRect(surface, mTabloTexture, &rightTile, x, 0);
    }
}

// 0x569A40
void TaskPager::Draw() {
    ScreenElement* const screen = gGameApp.mRootScreen;

    // Результат первого GetWidth не используется.
    mTheGame->GetWidth();
    const HudSpace space    = GetTopHudSpace();
    const int32 screenWidth = space.mWidth;
    const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY);

    // Раскладка HUD по ширине полосы в пикселях её графики: на узком кадре полоса складывается -
    // фон сдвигается влево, окно приборов встаёт к левому краю, пейджер - правее него или под
    // полосой. Раскладка выбирается самая широкая из тех, что входят в кадр: каждая свёрстана
    // под свою ширину. pagerX/pagerY читаются только в хвосте.
    int32 pagerX = 0xAA;
    int32 pagerY = 0x32;
    int32 hudX   = -10;  // x-база приборной строки
    int32 tabloX = -479; // x фона "tablo.txr"
    if (screenWidth > kBarLayout1024MaxWidth) {
        // Кадр уже полосы: она прижата к правому краю, чтобы пейджер был виден целиком
        const int32 shift = screenWidth < mTabloTexture->mWidth ? screenWidth - mTabloTexture->mWidth : 0;
        pagerX            = 0x489 + shift;
        pagerY            = 0x0B;
        tabloX            = shift;
        hudX              = 0x1D5 + shift;
    } else if (screenWidth >= kBarLayout1024Width) {
        pagerX = 0x2AA;
        pagerY = 0x0B;
        tabloX = -479;
    } else if (screenWidth >= kBarLayout800Width) {
        pagerX = 0xFA;
        pagerY = 0x32;
        tabloX = -399;
        hudX   = 0x46;
    }

    // Перерисовка без шага мира рисует последний пересчёт: без счётчика, мигания и звука
    const bool redraw       = gTheGame->mRedrawOnly;
    const int32 drawCounter = redraw ? mDrawCounter : ++mDrawCounter;

    // Средняя длительность кадра и производный "fps"
    // С фиксированным шагом тики идут проходами расчёта, а не кадрами: длину кадра считает игра (не больше секунды: fps - делитель)
    TheGame* const game   = gTheGame;
    const int32 tickPlus1 = game->mTaskManager.mTickCount + 1;
    double avgFrame       = game->IsFixedStepActive() ? std::min(game->GetAverageFrameLength(), 1.0) : game->mTimePassed / static_cast<double>(tickPlus1);
    // NaN уходит в кламп
    if (!(avgFrame >= 0.001)) {
        avgFrame = 0.001;
    }
    int32 fps = static_cast<int32>(1.0 / avgFrame);
    // Мигание (топливо и износ на исходе, тревога) - раз в секунду и поверх меню
    const int32 blinkPeriod = fps;

    // Пока открыто меню заправки, СТО или подключения - пересчитывать значения каждый кадр
    if (gGameApp.mInputScreen == gMenuInGameService || gGameApp.mInputScreen == gMenuInGameGas || gGameApp.mInputScreen == gMenuInGameConnect) {
        fps = 1;
    }

    // Гейт частоты пересчёта: значения приборов, мигание и тревога обновляются при остатке 0 и 1
    // и в первые 10 кадров; приборная строка рисуется каждый кадр по последнему пересчёту
    const int32 remainder = drawCounter % fps;
    const bool refresh    = !redraw && (remainder == 0 || remainder == 1 || drawCounter < 10);
    if (refresh) {
        if (drawCounter % blinkPeriod == 0) {
            gHudBlinkPhase ^= 1;
        }
        gHudAlarmBeep = 0;
    }

    // Фон приборной строки
    DrawTexture2(screen->pGraphicsData, tabloX, 0, mTabloTexture);
    DrawBarSideFill(screen->pGraphicsData, space, tabloX + mTabloTexture->mWidth);

    if (refresh) {
        // Без привязанной машины выход мимо хвоста: панель пейджера тоже не рисуется
        Vehicle* const veh = gViewerInstance->mAttachedVehicle;
        if (veh == nullptr) {
            gHudView.mVisible = false;
            return;
        }
        UpdateInstruments(veh, fps);
    }
    if (gHudView.mVisible) {
        DrawInstruments(screen, hudX);
    }

    // --- общий хвост ---

    // Звук пустого бака
    if (gHudAlarmBeep != 0 && !redraw) {
        mEmptyTankSound->UpdateSoundVoice(0.6f, 0.6f, 0);
    }

    // Строка-заглушка из одного пробела в (20, 20), рисуется безусловно
    DrawMenuText(screen->pGraphicsData, 0x14, 0x14, mMatrixFont, " ", 0, 0);

    // Панель пейджера; mShowingCounter == 1 - пейджер закрыт
    if (mShowingCounter == 1) {
        // режим "перечитать": панель показывается целиком, без анимации печати
        if (mRecallShown == 0) {
            return;
        }
        DrawMask2(screen->pGraphicsData, pagerX, pagerY, mPagerPanelMask, -1);
        DrawMenuTextClipped(screen->pGraphicsData, pagerX + 0x22, pagerY + 0x17, 0xF7, mMatrixFont, mCurrentMessage, 0, 0);
        return;
    }

    // Идёт печать строки
    DrawMask2(screen->pGraphicsData, pagerX, pagerY, mPagerPanelMask, -1);

    // Первые 20 шагов поверх панели мигает накладка pager_a.msk
    if (mShowingCounter > 1 && mShowingCounter < 0x14 && ((mShowingCounter / 2) & 1) != 0) {
        DrawMask2(screen->pGraphicsData, pagerX + 5, pagerY + 6, mPagerBlinkMask, -1);
    }

    if (mShowingCounter == 1) {
        return;
    }

    // В буфер переносится столько символов строки, сколько "напечатано" (mShowingCounter - 1),
    // но не дальше терминатора. Границы приёмника нет: держится на NUL-терминации
    // mCurrentMessage внутри её 0x80 байт.
    char textBuf[0xC0];
    const int32 limit = mShowingCounter - 1;
    int32 copied      = 0;
    if (limit > 0) {
        for (;;) {
            const char c    = mCurrentMessage[copied];
            textBuf[copied] = c;
            if (c == '\0') {
                // Строка кончилась раньше счётчика - доматываем счётчик до конечного значения
                if (mShowingCounter < 0x3E8) {
                    mShowingCounter = 0x3E8;
                }
                break;
            }
            ++copied;
            if (copied >= limit) {
                break;
            }
        }
    }
    textBuf[copied] = '\0';

    // 0x56A91C: если напечатанное не влезает в 0xF7 пикселей, начало строки
    // отматывается на целое число символов средней ширины
    int32 skip            = 0;
    const int32 textWidth = mMatrixFont->GetProportionalTextLen(textBuf);
    if (textWidth > 0xF7) {
        skip = (textWidth - 0xF7) / mMatrixFont->mDefaultCharWidth + 1;
    }
    DrawMenuText(screen->pGraphicsData, pagerX + 0x22, pagerY + 0x17, mMatrixFont, &textBuf[skip], 0, 0);
}
