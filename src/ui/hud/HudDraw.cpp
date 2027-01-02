#include "HudDraw.h"

#include "audio/Sound.h"                // Sound::UpdateSoundVoice
#include "core/GameApp.h"               // gGameApp
#include "core/GameClock.h"
#include "game/ai/Player.h"             // GetCurrentPlayerId / GetPlayerData / PlayerData
#include "game/core/ScreenElement.h"    // ScreenElement::pGraphicsData
#include "game/core/TheGame.h"          // gTheGame, bFlags, mTaskManager, mSessionEndPending
#include "game/economy/AiCompany.h"     // GetPlayerTractorValue / GetPlayerNetTractorValue
#include "game/economy/Merchandise.h"   // MerchandiseProperties
#include "game/economy/OrderInfo.h"     // OrderInfo / GetOrderInfo
#include "game/economy/Service.h"       // GetVehicleSystemsState
#include "game/economy/VehicleOrders.h" // VehCoeff
#include "game/tasks/TaskInfo.h"        // gTaskInfo
#include "game/tasks/TaskMess.h"        // gTaskMess
#include "game/tasks/TaskPager.h"       // gTaskPager
#include "game/tasks/viewer/Viewer.h"   // gViewerInstance
#include "game/vehicle/Vehicle.h"       // Vehicle::mCarData
#include "game/vehicle/carv/Car_V.h"    // CarVBase - кривые отклика панели F3
#include "graphics/GfxSurface.h"        // DrawMask2 / DrawTexture2 / DrawFillRect
#include "graphics/Mask.h"              // Mask::mWidth / mHeight
#include "graphics/MirrorObj.h"         // gMirrorObj
#include "graphics/Screenshot.h"
#include "graphics/Texture.h"
#include "net/MpPlayersData.h" // gPlayersMpData - ники лобби
#include "ui/Font.h"           // Font, DrawMenuText, gMenublkFont
#include "ui/Locale.h"         // GetLocaleString
#include "ui/hud/HudDraw.h"
#include "ui/hud/HudLayout.h"
#include "ui/hud/HudMasks.h" // I_icon
#include "ui/hud/Map.h"
#include "ui/hud/RoadDebugOverlay.h"
#include "ui/hud/VehicleStatusHud.h"     // DrawVehicleStatusHud
#include "ui/menu/MainMenu.h"            // tip1_leftMsk / tip1_middMsk / tip1_rightMsk
#include "ui/menu/MenuControls.h"        // gMenuControls, gKeyNames
#include "ui/menu/MenuDriver.h"          // gMenuDriver
#include "ui/menu/MenuHost.h"            // gMenuHost->GetRaceType() - формат строки F2 MP
#include "ui/menu/MenuRecord.h"          // gMenuRecord
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameMy.h" // gMenuInGameMy
#include "ui/sprite/Sprite.h"            // Sprite::GetSpriteId
#include "ui/sprite/SpriteContainer.h"   // SpriteContainer::GetChildren

#include <cstdio>
#include <cstring>

Sprite* gTooltipSprite = nullptr; // 0x6F34B4
int32 gTooltipVisible  = 0;       // 0x6F34B0

// 0x67BA20 - заглушка тултипа, когда локализованной строки нет или она пустая: "Tool Tips "
// шесть раз подряд (с завершающим пробелом), 60 символов.
static const char* const kTooltipFallbackText = "Tool Tips Tool Tips Tool Tips Tool Tips Tool Tips Tool Tips "; // 0x67BA20

// --- таблица мест (панель F2 в одиночной игре) -------------------------------

// 0x574120 - строка таблицы: имя, доля рейтинга в процентах, экипаж, рейтинг и иконка игрока.
// Возврат - строка игрока-человека (mRole == 1).
static int32 DrawHudF2Row(GfxSurface* surface, int32 x, int32 y, PlayerId player) {
    const uint32 flags = GetPlayerFlags(player);
    PlayerData pd;
    GetPlayerData(player, &pd);

    char text[128];
    const int32 textY = y + 0x17;
    DrawMenuTextClipped(surface, x + 0x2D, textY, 0x46, gMatrix1Font, pd.mVrName, 6, 0);
    sprintf(text, "%d%c", static_cast<int32>(pd.mRatingShare * 100.0), '%');
    DrawMenuText(surface, x + 0x87, textY, gMatrix1Font, text, 6, 0);
    sprintf(text, "%d", pd.mCrewCount);
    DrawMenuText(surface, x + 0xDC, textY, gMatrix1Font, text, 6, 0);
    sprintf(text, "%4.1f", pd.mRating);
    DrawMenuText(surface, x + 0x10E, textY, gMatrix1Font, text, 6, 0);
    if (flags & AI_Player::kFlagHasCrew) {
        DrawMask2(surface, x, y, I_icon[pd.mSlotIndex], 0);
    }
    return pd.mRole == kRoleHuman;
}

// 0x5742A0. Список - не больше 60 игроков рода 1/2 без флага 0x800; пузырёк по
// убыванию mRatingShare, при равенстве вперёд выходит игрок-человек.
void DrawHudF2(GfxSurface* surface, int32 x, int32 y, int32 rows) {
    PlayerId players[60];
    double shares[60];
    for (PlayerId& p : players) {
        p = gPlayersPool.end();
    }

    PlayerData pd;
    int32 count = 0;
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if (count >= 60) {
            break;
        }
        GetPlayerData(p, &pd);
        if ((pd.mRole == kRoleHuman || pd.mRole == kRoleTrucker) && (GetPlayerFlags(p) & AI_Player::kFlagEmployed) == 0) {
            players[count] = p;
            shares[count]  = pd.mRatingShare;
            ++count;
        }
    }

    const int32 last = count - 1;
    for (;;) {
        int32 swapped = 0;
        if (last <= 0) {
            break;
        }
        for (int32 j = 1; j <= last; ++j) {
            GetPlayerData(players[j], &pd);
            const double a = shares[j - 1];
            const double b = shares[j];
            if (!(a >= b) || (!(a < b) && !(a > b) && pd.mRole == kRoleHuman)) {
                shares[j - 1]    = b;
                shares[j]        = a;
                const PlayerId t = players[j - 1];
                players[j - 1]   = players[j];
                players[j]       = t;
                swapped          = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }

    int32 hasPlayer = 0;
    int32 i         = 0;
    for (int32 rowY = y; i < count && i < rows; rowY += 33) {
        hasPlayer |= DrawHudF2Row(surface, x, rowY, players[i]);
        if (i == rows - 2 && hasPlayer == 0) {
            ++i;
            break;
        }
        ++i;
    }
    if (hasPlayer) {
        return;
    }
    DrawHudF2Row(surface, x, y + 33 * i, GetCurrentPlayerId());
}

// --- сетевая таблица результатов (панель F2 в мультиплеере) ------------------
static int32 gNetScoreboardCount          = 0;  // 0x6F34F8
static const char* gNetScoreboardNames[8] = {}; // 0x6F33A8
static double gNetScoreboardValues[8]     = {}; // 0x6F2E18
static const int32 kNetScoreboardMax      = 60;
double gNetRaceResults[8]                 = {}; // 0x6F3358

// 0x5744C0. Круг/трайл - время игроков рода 1/2, проехавших больше 10 с, по
// возрастанию; tball - деньги игроков лобби по убыванию (таблица заводится, только
// если хоть у кого-то результат больше 1). Победа - первая строка совпала с игроком.
void BuildNetRaceResults() {
    gNetScoreboardCount = 0;
    if (gMenuHost->GetRaceType() < MenuHost::kRaceTBall) {
        PlayerData pd;
        int32 count = 0;
        for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
            if (count >= kNetScoreboardMax) {
                break;
            }
            GetPlayerData(p, &pd);
            if ((pd.mRole == kRoleHuman || pd.mRole == kRoleTrucker) && pd.mStateTime > 10.0 && (GetPlayerFlags(p) & AI_Player::kFlagRacing) == 0) {
                gNetScoreboardNames[count]  = pd.mVrName;
                gNetScoreboardValues[count] = pd.mStateTime;
                ++count;
            }
        }
        gNetScoreboardCount = count;
    } else {
        const int32 lobbyCount = gPlayersMpData.mCount;
        int32 finished         = 0;
        int32 i                = 0;
        for (; i < lobbyCount; ++i) {
            gNetScoreboardNames[i]  = gPlayersMpData.mNicknames[i];
            gNetScoreboardValues[i] = gNetRaceResults[i];
            if (gNetRaceResults[i] > 1.0) {
                finished = 1;
            }
        }
        if (finished) {
            gNetScoreboardCount = i;
        }
    }

    const int32 last = gNetScoreboardCount - 1;
    int32 swapped;
    do {
        swapped = 0;
        if (last <= 0) {
            break;
        }
        for (int32 j = 1; j <= last; ++j) {
            const int32 raceType = gMenuHost->GetRaceType();
            const double a       = gNetScoreboardValues[j - 1];
            const double b       = gNetScoreboardValues[j];
            bool swap;
            if (raceType < MenuHost::kRaceTBall) {
                swap = a > b;
            } else {
                swap = raceType == MenuHost::kRaceTBall && !(a >= b);
            }
            if (swap) {
                gNetScoreboardValues[j - 1] = b;
                gNetScoreboardValues[j]     = a;
                const char* const t         = gNetScoreboardNames[j - 1];
                gNetScoreboardNames[j - 1]  = gNetScoreboardNames[j];
                gNetScoreboardNames[j]      = t;
                swapped                     = 1;
            }
        }
    } while (swapped);

    if (gNetScoreboardCount == 0) {
        gMeWonRaceMp = kNetRaceNoResult;
        return;
    }
    if (gMenuHost->GetRaceType() < MenuHost::kRaceTBall) {
        PlayerData pd;
        GetPlayerData(GetCurrentPlayerId(), &pd);
        if (gNetScoreboardNames[0] && strcmp(gNetScoreboardNames[0], pd.mVrName) == 0) {
            gMeWonRaceMp = kNetRaceWon;
            return;
        }
    } else if (gNetScoreboardNames[0] && strcmp(gNetScoreboardNames[0], gMenuDriver->GetLastDriverName()) == 0) {
        gMeWonRaceMp = kNetRaceWon;
        return;
    }
    gMeWonRaceMp = kNetRaceLost;
}

// 0x5747A0 - содержимое панели F2 в сетевой игре: до восьми строк "номер | имя | результат" в
// две колонки по четыре. При типе гонки >= 2 результат - деньги ("$%d"), иначе время
// "%d:%02d" (минуты, секунды); значение усекается к нулю.
void DrawHudF2Multiplayer(GfxSurface* surface, int32 x, int32 y) {
    if (gNetScoreboardCount <= 0) {
        return;
    }
    char text[0x40];
    int32 colX = x + 0x26;
    for (int32 i = 0; i < gNetScoreboardCount; ++i) {
        sprintf(text, "%d", i + 1);
        const int32 rowY = y + 20 * (i % 4) + 0xF;
        DrawMenuText(surface, colX - 0x21, rowY, gMatrix1Font, text, 6, 0);
        DrawMenuTextClipped(surface, colX, rowY, 0x46, gMatrix1Font, gNetScoreboardNames[i], 6, 0);

        if (gMenuHost->GetRaceType() < MenuHost::kRaceTBall) {
            const int32 t = static_cast<int32>(gNetScoreboardValues[i]);
            sprintf(text, "%d:%02d", t / 60, t % 60);
        } else {
            sprintf(text, "$%d", static_cast<int32>(gNetScoreboardValues[i]));
        }
        DrawMenuText(surface, colX + 0x4A, rowY, gMatrix1Font, text, 6, 0);

        if (i == 3) {
            colX += 0xB5; // вторая колонка
        }
    }
}

// --- хелперы DrawMapAndEtc ---

// 0x574090 - одна строка таблицы подсказок клавиш панели F1: подпись из локали и имя клавиши
// в колонке +0x6F. Сетка та же, что у списка привязок ниже: 18 строк по 20 пикселей в
// колонке, колонки через 170.
static void DrawControlsHelpRow(GfxSurface* surface, int32 x, int32 y, int32 localeId, const char* keyText, int32 index) {
    const int32 rowY = y + 20 * (index % 18) + 10;
    const int32 colX = x + 170 * (index / 18);
    DrawMenuText(surface, colX, rowY, gMatrix1Font, GetLocaleString(localeId), 6, 0);
    DrawMenuText(surface, colX + 0x6F, rowY, gMatrix1Font, keyText, 6, 0);
}

// 0x575680 - панели F1/F2/F3, карта, верхнее зеркало.
void DrawMapAndEtc() {
    GfxSurface* const surface = gTheGame->pGraphicsData;
    DrawRoadDebugOverlay(surface);

    // --- карта ---
    // Второе условие - именно тождество объекта игры: карта рисуется только
    // над тем TheGame, к которому привязан экран управления.
    const int32 mapState = gMenuControls->GetMapShowState();
    if (mapState != 0 && gMenuControls->GetTheGame() == gTheGame) {
        gMap.Draw(surface, mapState - 1);
    }

    const HudSpace space = GetSideHudSpaceForSurface(surface->GetWindowRect().top);
    const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);

    // --- правая инфопанель под открытой панелью F1-F3; без панелей её рисует DrawHudAfterInput ---
    // Под стоящим миром заявку на панель никто не обновляет
    if (gTaskInfo != nullptr && gMenuControls->IsAnyHudPanelOpen() && !gTheGame->IsWorldStopped()) {
        gTaskInfo->DrawRightSideHud();
    }

    // --- панель F1: таблица управления ---
    if (gMenuControls->IsHudControlsPanelOpen()) {
        DrawTexture2(surface, gBackF2PosX, gBackF2PosY, gBackF1Txr);

        const int32 helpX = gBackF2PosX + 0x19;
        const int32 helpY = gBackF2PosY + 0x1CE;

        // Строки списка привязок и таблица подсказок клавиш нумеруются одним
        // сквозным счётчиком: подсказки продолжают сетку сразу за привязками.
        int32 rowIndex = 0;
        for (Sprite* node = gMenuControls->GetControlsContainer()->GetChildren();
             node != nullptr;
             node = static_cast<Sprite*>(node->mNext)) {

            // SpriteId строки экрана привязок = 1000 + номер действия.
            const int32 slot = node->GetSpriteId() - 1000;
            const int32 rowX = helpX + 170 * (rowIndex / 18);
            const int32 rowY = helpY + 20 * (rowIndex % 18) + 10;

            DrawMenuText(surface, rowX, rowY, gMatrix1Font, node->GetText(), 6, 0);
            if (const char* const keyName = GetKeyName(gMenuControls->GetBinding(slot))) {
                DrawMenuText(surface, rowX + 0x6F, rowY, gMatrix1Font, keyName, 6, 0);
            }
            ++rowIndex;
        }

        // F7 в списке пропущена (F1..F6, затем сразу F8). "Ctrl \x80" - байт 0x80 (глиф стрелок
        // шрифта), а не буква.
        DrawControlsHelpRow(surface, helpX, helpY, kStrGearKeysHint, "0,1-9", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrReverseGear, "X", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrFullThrottle, "Ctrl \x80", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrHighLowBeam, "Ctrl L", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrHelp, "F1", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrRating, "F2", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrInfo, "F3", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrMyCompany, "F4", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrRadio, "F5", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrPhoto, "F6", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrQuickSave, "F8", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrQuickLoad, "F9", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrOnRoad, "Esc", rowIndex++);
        DrawControlsHelpRow(surface, helpX, helpY, kStrPause, "Pause", rowIndex);
    }

    // --- панель F2: рейтинг водителя или результаты сетевой игры ---
    if (gMenuControls->IsHudRatingPanelOpen()) {
        if (gMenuControls->GetMultiplayerMode() == 0) {
            DrawTexture2(surface, gBackF2PosX, gBackF2PosY, gBackF2Txr);
            DrawHudF2(surface, gBackF2PosX + 0x11, gBackF2PosY + 0x1D7, 10);
        } else {
            DrawTexture2(surface, gBackF2PosX, gBackF2PosY, gBackF2TballTxr);
            DrawHudF2Multiplayer(surface, gBackF2PosX + 0x11, gBackF2PosY + 0x221);
        }
    }

    // --- панель F3: состояние игрока и его машины ---
    if (gMenuControls->IsHudStatusPanelOpen()) {

        // Общий прямоугольник всех полос панели: между заливками переписываются лишь те кромки,
        // которые меняются.
        Rect bar        = {0, 0, 0, 0};
        int32 loadBar   = 0; // накопитель шкалы массы груза
        int32 volumeBar = 0; // накопитель шкалы объёма груза

        DrawTexture2(surface, gBackF2PosX, gBackF2PosY, gBackF3Txr);

        const int32 panelX = gBackF2PosX + 0x11;
        const int32 panelY = gBackF2PosY + 0x1EC;

        PlayerData playerData;
        PlayerId self = GetCurrentPlayerId();
        GetPlayerData(self, &playerData);

        DrawMenuTextClipped(surface, panelX + 2, panelY, 0x94, gMatrix1Font, gMenuDriver->GetLastDriverName(), 5, 0);
        DrawMenuTextClipped(surface, panelX + 0x1E, panelY + 0xE4, 0x91, gMatrix1Font, playerData.mTractorName, 5, 0);

        // --- шкала капитала ---
        self               = GetCurrentPlayerId();
        const double money = GetPlayerMoney(self);
        self               = GetCurrentPlayerId();
        double total       = GetPlayerTractorValue(self) + money;
        // Сброс срабатывает и на несравнимом значении
        if (!(total >= 1.0)) {
            total = 1.0;
        }

        self             = GetCurrentPlayerId();
        int32 moneyBar   = static_cast<int32>(GetPlayerMoney(self) * 158.0 / total);
        self             = GetCurrentPlayerId();
        int32 tractorBar = static_cast<int32>(GetPlayerNetTractorValue(self) * 158.0 / total);
        if (moneyBar < 0) {
            moneyBar = 0;
        }
        if (tractorBar < 0) {
            tractorBar = 0;
        }
        if (moneyBar > 158) {
            moneyBar = 158;
        }
        if (tractorBar > 158) {
            tractorBar = 158;
        }

        // Полоса наличных растёт слева направо от левой кромки панели. Правая и нижняя границы
        // включаются, поэтому у шкал на столбец и строку больше
        bar.left   = panelX;
        bar.top    = panelY + 0x5F;
        bar.right  = panelX + moneyBar + 1;
        bar.bottom = panelY + 0x5F + 0x14;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        // Полоса стоимости тягача - справа налево до столбца panelX + 158
        const int32 tractorLast = panelX + 158;
        bar.left                = tractorLast - tractorBar;
        bar.right               = tractorLast + 1;
        DrawFillRect(surface, bar, SurfaceColor::Index(6));

        char text[0xA0];

        self = GetCurrentPlayerId();
        sprintf(text, "$%d", static_cast<int32>(GetPlayerMoney(self)));
        DrawMenuText(surface, gBackF2PosX + 0x17, gBackF2PosY + 0x25D, gTaskPager->mMatrixFont, text, 5, 0);

        self = GetCurrentPlayerId();
        sprintf(text, "$%d", static_cast<int32>(GetPlayerTractorValue(self)));
        // Ширина меряется matrix1, а рисуется строка шрифтом пейджера; выравнивание по правой кромке
        // полосы тягача.
        const int32 valueWidth = gMatrix1Font->GetProportionalTextLen(text);
        DrawMenuText(surface, tractorLast - valueWidth - 5, gBackF2PosY + 0x25D, gTaskPager->mMatrixFont, text, 5, 0);

        // --- заказы ---
        OrderInfo order;

        // Заказ 0 читается дважды в один и тот же объект - здесь и на первой итерации цикла ниже;
        // безопасно, пока getOrderInfo переприсваивает строки, а не дописывает их.
        self = GetCurrentPlayerId();
        if (GetOrderInfo(self, 0, &order) == 0) {
            sprintf(text, "$%d", static_cast<int32>(order.mMoney));
            DrawMenuText(surface, panelX + 0x6E, panelY + 0x3C, gMatrix1Font, text, 4, 0);

            // Знаменатель на ноль не проверяется: пустой заказ даёт INF, усечение INF даёт 0x80000000, и
            // правая кромка уезжает в минус.
            bar.left   = gBackF2PosX + 0x11;
            bar.right  = static_cast<int32>(order.mProgress * 99.0 / order.mMoney + bar.left) + 1;
            bar.top    = gBackF2PosY + 0x22D;
            bar.bottom = bar.top + 9;
            DrawFillRect(surface, bar, SurfaceColor::Index(5));
        }

        // --- цикл по всем заказам; выход только по отказу getOrderInfo ---
        int32 firstDone = 0;
        // Обнуляется только первое поле снимка, остальные 0x24 байта не инициализированы до первого
        // getMerchandiseProperties.
        MerchandiseProperties merch;
        merch.mName = nullptr;

        for (int32 orderIndex = 0;; ++orderIndex) {
            self = GetCurrentPlayerId();
            if (GetOrderInfo(self, orderIndex, &order) != 0) {
                break;
            }
            GetMerchandiseProperties(order.mMerchId, &merch);

            // Обе шкалы: доля занятой массы/объёма тягача, 76 пикселей на
            // полную загрузку. Гейта нуля у делителей нет.
            loadBar = static_cast<int32>(
                merch.mUnitWeight * order.mCount * 76.0 / playerData.mLoad + loadBar);
            volumeBar = static_cast<int32>(
                merch.mUnitVolume * order.mCount * 76.0 / playerData.mVolume + volumeBar);

            // Блок ниже исполняется только на первой итерации
            if (firstDone == 0) {
                VehCoeff systems[19];
                for (int32 i = 0; i < 19; ++i) {
                    systems[i].mCoeff = 1.0;
                    systems[i].mId    = 0;
                }
                self = GetCurrentPlayerId();
                GetVehicleSystemsState(self, systems);

                if (systems[kSystemCargoScanner].mId != 0 && order.mMerchName2Text != nullptr) {
                    // Чередование раз в секунду: чётная секунда - имя первого
                    // груза шрифтом matrix1, нечётная - второго шрифтом matrix2.
                    const int32 second = static_cast<int32>(GameTimeMs() * 0.001);
                    if (second % 2 == 0) {
                        DrawMenuText(surface, panelX + 3, panelY + 0x34, gMatrix1Font, order.mMerchNameText, 4, 0);
                    } else {
                        DrawMenuText(surface, panelX + 3, panelY + 0x34, gMatrix2Font, order.mMerchName2Text, 4, 0);
                    }
                } else {
                    DrawMenuText(surface, panelX + 3, panelY + 0x34, gMatrix1Font, order.mMerchNameText, 4, 0);
                }
                DrawMenuText(surface, panelX + 3, panelY + 0x40, gMatrix1Font, order.mDestTownText, 4, 0);
            }
            firstDone = 1;
        }

        // --- шкалы состояния машины ---
        // Левая колонка: масса груза / износ материала / момент вращения.
        const int32 loadRowY = panelY + 0x88;
        const int32 wearRowY = panelY + 0xA6;
        const int32 lastRowY = panelY + 0xC4;

        bar.left   = panelX;
        bar.top    = loadRowY;
        bar.right  = panelX + loadBar + 1;
        bar.bottom = loadRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        // Машина перечитывается из Viewer перед каждой шкалой
        CarVBase* car = gViewerInstance->mAttachedVehicle->mCarData;
        bar.right     = static_cast<int32>(car->mMaterialCurve.GetFraction() * 76.0f + bar.left) + 1;
        bar.top       = wearRowY;
        bar.bottom    = wearRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        car        = gViewerInstance->mAttachedVehicle->mCarData;
        bar.right  = static_cast<int32>(car->mRotMomentumCurve.GetFraction() * 76.0f + bar.left) + 1;
        bar.top    = lastRowY;
        bar.bottom = lastRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        // Правая колонка (X сдвигается на 0x4F): объём груза / износ подвески /
        // остаток ресурса режима привода.
        const int32 rightColX = panelX + 0x4F;
        bar.left              = rightColX;
        bar.top               = loadRowY;
        bar.right             = rightColX + volumeBar + 1;
        bar.bottom            = loadRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        car        = gViewerInstance->mAttachedVehicle->mCarData;
        bar.right  = static_cast<int32>(car->mBrakeDamageCurve.GetFraction() * 76.0f + bar.left) + 1;
        bar.top    = wearRowY;
        bar.bottom = wearRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        car       = gViewerInstance->mAttachedVehicle->mCarData;
        bar.right = static_cast<int32>(
                        (1.0 - car->DriveModeDecayFraction()) * 76.0f + bar.left) +
                    1;
        bar.top    = lastRowY;
        bar.bottom = lastRowY + 9;
        DrawFillRect(surface, bar, SurfaceColor::Index(5));

        // --- лампы состояния и подложка ---
        DrawVehicleStatusHud(surface, gBackF2PosX, gBackF2PosY, 0);
        DrawTexture2(surface, gBackF2PosX + 0x11, gBackF2PosY + 0x1A6, gMenuInGameMy->GetF3Background());
    }

    // --- верхнее зеркало ----------------------------------------------------
    {
        const DrawTransformScope frame(1.0f, 0, 0);
        gMirrorObj.DrawTopMirror();
    }
}

// Решения DrawTheHud для DrawHudAfterInput
static bool sRightPanelDue = false;
static bool sMessagesDue   = false;

// Панели и карта рисуются, только когда активный экранный элемент - сама игра
static bool IsGameHudScreen() {
    return gGameApp.mInputScreen == gTheGame;
}

// Сканер груза пищит, пока панель F3 показывает первый заказ со вторым грузом
void UpdateStatusPanelSound() {
    if (!IsGameHudScreen() || !gMenuControls->IsHudStatusPanelOpen()) {
        return;
    }
    const PlayerId self = GetCurrentPlayerId();
    OrderInfo order;
    if (GetOrderInfo(self, 0, &order) != 0 || order.mMerchName2Text == nullptr) {
        return;
    }
    VehCoeff systems[19];
    for (int32 i = 0; i < 19; ++i) {
        systems[i].mCoeff = 1.0;
        systems[i].mId    = 0;
    }
    GetVehicleSystemsState(self, systems);
    if (systems[kSystemCargoScanner].mId != 0) {
        gTaskPager->mEmptyTankSound->UpdateSoundVoice(1.0f, 1.0f, 1);
    }
}

// 0x56CDD0 - верхний композитор 2D-слоя HUD.
void DrawTheHud() {

    TheGame* game = gTheGame;

    const bool gameScreen = IsGameHudScreen();
    sRightPanelDue        = gameScreen && !gMenuControls->IsAnyHudPanelOpen();
    if (gameScreen) {
        DrawMapAndEtc();
        game = gTheGame;
    }

    // Пейджер с верхней строкой приборов рисуется и под меню заезда
    TaskPager* pager = gTaskPager;
    if (pager != nullptr && (game->bFlags & ScreenElement::kScreenVisible) != 0 && gPendingMovieRequest == 0 && game->mSessionEndPending == 0) {
        pager->Draw();
        game = gTheGame;
    }

    sMessagesDue = gTaskMess != nullptr && (game->bFlags & ScreenElement::kScreenVisible) != 0;

    // На третьем тике сессии в режиме записи сбросить превью реплея.
    if (gMenuControls->GetRecordPlayState() == kRecordOn && game->mTaskManager.mTickCount == 3 && !game->IsRedrawFrame()) {
        WriteReplayPreviewMvp(gMenuRecord->GetRecordName());
    }

    // --- всплывающий тултип под курсором ------------------------------------

    Sprite* tip = gTooltipSprite;
    if (tip == nullptr) {
        // Ранний выход идёт мимо блока сброса: gTooltipVisible остаётся 1 при обнулённом
        // gTooltipSprite.
        return;
    }

    // Тултип всплывает не раньше, чем через 500 мс после последнего ввода: рисуем только при
    // строго больше, равенство и NaN уходят в гашение.
    if (!(GameTimeMs() - gGameApp.mLastInputTime > 500.0)) {
        // Блок сброса
        if (gTooltipVisible != 0) {
            gTooltipVisible = 0;
            gTooltipSprite  = nullptr;
        }
        return;
    }

    ScreenElement* screen = gGameApp.mRootScreen;

    // Строка тултипа по SpriteId; сравнения знаковые
    const int32 spriteId = tip->GetSpriteId();
    const char* text;
    if (spriteId >= MainMenu::kBtnRecord && spriteId < MenuControls::kBtnBindingFirst) {
        text = GetLocaleString(spriteId + 26);
    } else if (spriteId == Menu::kBtnCancel) {
        text = GetLocaleString(kStrIgnoreChange);
    } else if (spriteId == Menu::kBtnOk) {
        // Спрайт с id 1 уходит сразу на выход мимо блока сброса: тултип не рисуется и не гаснет,
        // gTooltipSprite висит навсегда.
        return;
    } else if (spriteId >= MenuControls::kBtnBindingFirst) {
        text = GetLocaleString(kStrClickToRebind);
    } else {
        text = nullptr;
    }
    if (text == nullptr || *text == '\0') {
        text = kTooltipFallbackText;
    }

    // Ширина текста меряется шрифтом меню, а сам текст ниже может рисоваться другим шрифтом
    Font* const menuFont  = static_cast<Font*>(gGameApp.mMenuFont);
    const int32 textWidth = menuFont->GetProportionalTextLen(text);

    // Ширина средней плитки - без знака
    const int32 middWidth = static_cast<uint16>(tip1_middMsk->mWidth);

    // Деление на ширину маски tip1_middMsk без проверки нуля: незагруженная маска или нулевая
    // ширина - деление на ноль.
    const int32 middCount = textWidth / middWidth + 1;
    const int32 middSpan  = middCount * middWidth;
    const int32 boxWidth  = middSpan + 0x14;
    const int32 textPad   = (middSpan - textWidth) / 2;

    int32 boxY = gGameApp.mMousePosY - 30;
    int32 boxX = gGameApp.mMousePosX;
    if (boxY < 0) {
        boxY += 0x28; // у верхней кромки коробка прыгает под курсор
    }
    if (boxX + boxWidth >= gGameApp.mWidth) {
        boxX = gGameApp.mWidth - boxWidth;
    }

    // Левая плитка ставится левее boxX на свою ширину
    Mask* const leftMask = tip1_leftMsk;
    DrawMask2(screen->pGraphicsData, boxX - static_cast<uint16>(leftMask->mWidth), boxY, leftMask, -1);

    // Средние плитки. Счётчик плиток для правой кромки обнуляется, если цикл не выполнялся ни разу
    int32 drawnSpan = 0;
    if (middCount > 0) {
        int32 midX      = boxX;
        int32 tilesLeft = middCount;
        do {
            DrawMask2(screen->pGraphicsData, midX, boxY, tip1_middMsk, -1);
            midX += middWidth;
            --tilesLeft;
        } while (tilesLeft != 0);
        drawnSpan = middSpan;
    }

    // Правая плитка
    DrawMask2(screen->pGraphicsData, boxX + drawnSpan, boxY, tip1_rightMsk, -1);

    // В 16-битном режиме текст рисуется шрифтом меню, иначе - menublk
    Font* textFont = menuFont;
    if (gTheGame->GetDepth() != 1) {
        textFont = gMenublkFont;
    }

    // Базовая линия текста - от высоты левой плитки, тоже без знака
    const int32 textY = static_cast<uint16>(leftMask->mHeight) + boxY - 5;
    DrawMenuText(screen->pGraphicsData, boxX + textPad, textY, textFont, text, 0, 0);

    gTooltipVisible = 1;
}

void DrawHudAfterInput() {
    const bool rightPanel = sRightPanelDue && gGameApp.mInputScreen == gTheGame;
    const bool messages   = sMessagesDue && (gTheGame->bFlags & ScreenElement::kScreenVisible) != 0;
    sRightPanelDue        = false;
    sMessagesDue          = false;
    if (rightPanel || messages) {
        gGameApp.mRootScreen->SetupViewport();
    }

    // Под стоящим миром заявку на панель никто не обновляет
    if (gTaskInfo != nullptr && rightPanel && !gTheGame->IsWorldStopped()) {
        GfxSurface* const surface = gTheGame->pGraphicsData;
        const HudSpace space      = GetSideHudSpaceForSurface(surface->GetWindowRect().top);
        const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);
        gTaskInfo->DrawRightSideHud();
    }
    if (messages && gTaskMess != nullptr) {
        gTaskMess->DrawHudLine();
    }
}
