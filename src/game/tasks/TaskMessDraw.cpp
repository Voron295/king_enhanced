// TaskMess::DrawHudLine: плашка "MessTop" с одной-двумя строками текста, экран результата
// заезда (kMessRaceResult) и панель бонуса (kMessBanner).
#include "game/tasks/TaskMess.h"

#include "audio/Sound.h"  // Sound::Play
#include "core/GameApp.h" // gGameApp
#include "core/StringHelpers.h"
#include "core/TruckConfig.h"
#include "game/ai/Player.h"                  // GetCurrentPlayerId / GetPlayerFlags
#include "game/core/SceneElement.h"          // GetDepthModeForRes
#include "game/core/ScreenElement.h"         // pGraphicsData
#include "game/core/TheGame.h"
#include "game/tasks/TaskPager.h"            // gTaskPager->mMatrixFont
#include "game/vehicle/PassCar.h"
#include "game/world/NamedResourceStorage.h" // GetByName<Mask>/<Sound>
#include "graphics/GfxSurface.h"             // DrawTexture2 / DrawMask2
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "net/InetMessage.h"
#include "net/NetSession.h"
#include "ui/Font.h"            // DrawMenuText / DrawMenuTextClipped
#include "ui/Locale.h"          // GetLocaleString
#include "ui/hud/HudLayout.h"
#include "ui/menu/MenuDriver.h" // gMenuDriver->GetLastDriverName()

#include <cstdio>

// 0x6F34A0 / 0x6F34A4 - счётчики экрана результата (состояние 5); пишет RacePlayerEvents
int32 gResultScreenValueA = 0;
int32 gResultScreenValueB = 0;

namespace {

// Коэффициент пересчёта сумм панели бонуса: мили (gUseKmph == 0) -> 0.75, иначе 1.0.
inline double BonusScale() {
    return gUseKmph == 0 ? 0.75 : 1.0;
}

} // namespace

// 0x56B030
void TaskMess::DrawHudLine() {
    if (mMessageState == kMessNone) {
        return;
    }

    // Общий блок собирает до двух строк; ноль строк - рисуется только плашка MessTop.
    const char* lines[10];
    int32 lineCount = 0;
    char dest[80];

    switch (mMessageState) {
        case kMessWaitClients:
            lines[0]  = GetLocaleString(kStrWaitClientsLoad);
            lineCount = 1;
            break;

        case kMessWaitServer: {
            lines[0]  = GetLocaleString(kStrWaitServerLoad);
            lineCount = 1;

            InetMessage msg;

            // Пакет 951 - три байта, заполняются два; третий нулевой.
            uint8 payload[3] = {};
            payload[0]       = static_cast<uint8>(gNetSession.mLobbySlot);
            payload[1]       = 0;
            msg.AddDataBlock(kNetMsgPlayerLoaded, payload, static_cast<int32>(sizeof(payload)));

            // Транспорт - свободная функция, не SyncGame::SendMsgToAllPlayers.
            SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
            break;
        }

        case kMessLaps:
            // Формат берётся из локали; аргументы - mMessageArg, затем mMessageValue.
            FormatDataText(dest, GetLocaleString(kStrLapsPassed), mMessageArg, mMessageValue);
            lines[0]  = dest;
            lineCount = 1;
            break;

        case kMessRaceResult: {
            // ---- экран результата заезда; общий блок НЕ выполняется ------------
            PlayerId player = GetCurrentPlayerId();
            // !(флаги & 0x1000)
            const int32 flagClear = static_cast<int32>((GetPlayerFlags(player) & AI_Player::kFlagHasCrew) == 0);
            const int32 mode      = mMessageArg;

            const char* maskName;
            if (GetDepthModeForRes() == kResDepth15) {
                if (mode == 0) {
                    maskName = "m15\\mess4.msk";
                } else if (mode == 1 && flagClear) {
                    maskName = "m15\\mess1.msk";
                } else {
                    maskName = "m15\\mess2.msk";
                }
            } else {
                if (mode == 0) {
                    maskName = "m16\\mess4.msk";
                } else if (mode == 1 && flagClear) {
                    maskName = "m16\\mess1.msk";
                } else {
                    maskName = "m16\\mess2.msk";
                }
            }
            // Каталоги здесь без подчёркивания ("m15\"), в отличие от "m_15\MessTop.txr" в конструкторе.
            Mask* const mask = NamedResourceStorage::GetByName<Mask>(maskName);

            ScreenElement* const screen = gGameApp.mRootScreen;
            const HudSpace space        = GetSideHudSpace();
            const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);
            const int32 baseY = (space.mHeight - static_cast<int32>(mask->mHeight)) / 2;
            const int32 baseX = space.mWidth - static_cast<int32>(mask->mWidth);
            DrawMask2(screen->pGraphicsData, baseX, baseY + 20, mask, -1);

            Font* font;
            int32 lastX;
            int32 lastY;
            if (mMessageArg <= 0) {
                sprintf(dest, "%d", mMessageValue);
                DrawMenuText(screen->pGraphicsData, baseX + 209, baseY + 173, gTaskPager->mMatrixFont, dest, 6, 0);
                const int32 col = baseX + 172;
                sprintf(dest, "%d", gResultScreenValueA);
                DrawMenuText(screen->pGraphicsData, col, baseY + 236, gTaskPager->mMatrixFont, dest, 6, 0);
                sprintf(dest, "%d", gResultScreenValueB);
                DrawMenuText(screen->pGraphicsData, col, baseY + 215, gTaskPager->mMatrixFont, dest, 6, 0);
                sprintf(dest, "%d", gResultScreenValueA - gResultScreenValueB);
                font  = gTaskPager->mMatrixFont;
                lastX = col;
                lastY = baseY + 299;
            } else {
                sprintf(dest, "%d", mMessageValue % 100);
                DrawMenuText(screen->pGraphicsData, baseX + 165, baseY + 269, gTaskPager->mMatrixFont, dest, 6, 0);
                DrawMenuText(screen->pGraphicsData, baseX + 129, baseY + 294, gTaskPager->mMatrixFont, gMenuDriver->GetLastDriverName(), 6, 0);
                const int32 minutes = mMessageValue / 100 / 60;
                if (gGameApp.mLanguage != GameApp::kLangGerman) {
                    sprintf(dest, "%d", minutes);
                    lastX = baseX + 165;
                } else {
                    sprintf(dest, "%d min", minutes);
                    lastX = baseX + 125;
                }
                font  = gTaskPager->mMatrixFont;
                lastY = baseY + 319;
            }
            DrawMenuText(screen->pGraphicsData, lastX, lastY, font, dest, 6, 0);

            if (mRunCount == 2) {
                Sound* const snd = NamedResourceStorage::GetByName<Sound>("ovationSound");
                if (snd) {
                    snd->Play(1.0f, 1.0f);
                }
            }
            return;
        }

        case kMessRouteBroken:
            lines[0]  = GetLocaleString(kStrRouteOrderBroken);
            lines[1]  = GetLocaleString(kStrStartOver);
            lineCount = 2;
            break;

        case kMessCheckpoint:
            FormatDataText(dest, GetLocaleString(kStrCheckpoint), mMessageArg);
            lines[0]  = dest;
            lineCount = 1;
            break;

        case kMessHint:
        case kMessText:
            lines[0]  = mMessageText;
            lineCount = 1;
            break;

        case kMessBanner: {
            // ---- панель бонуса ------------------------------------------------
            char text[32];
            sprintf(text, GetDepthModeForRes() == kResDepth15 ? "m15\\mess%d.msk" : "m16\\mess%d.msk", mMessageArg);
            Mask* const mask = NamedResourceStorage::GetByName<Mask>(text);
            if (!mask) {
                // Маски нет - уходим в общий блок с пустым списком строк.
                break;
            }

            ScreenElement* const screen = gGameApp.mRootScreen;
            const HudSpace space        = GetSideHudSpace();
            const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY, space.mClipTop);
            const int32 baseX = space.mWidth - static_cast<int32>(mask->mWidth);
            const int32 top   = GetSideHudVisibleTop();
            DrawMask2(screen->pGraphicsData, baseX, top, mask, -1);

            sprintf(text, "$%d", mMessageValue);
            const int32 sumLen = gMatrix1Font->GetProportionalTextLen(text);
            const int32 sumX   = baseX + (static_cast<int32>(mask->mWidth) - sumLen) / 2;
            const int32 kind   = mMessageArg;
            if (kind < kBannerIllegalCargoFine || kind == kBannerMafiaDebtPaid) {
                DrawMenuText(screen->pGraphicsData, sumX, top + 98, gMatrix1Font, text, 6, 0);
            } else if (kind >= kBannerRedLightFine) {
                if (kind == kBannerRadarFine) {
                    DrawMenuText(screen->pGraphicsData, sumX, top + 211, gMatrix1Font, text, 6, 0);
                } else if (kind < kBannerMafiaDebtPaid) {
                    DrawMenuText(screen->pGraphicsData, sumX, top + 381, gMatrix1Font, text, 6, 0);
                }
                // kind > kBannerMafiaDebtPaid - строка не рисуется
            } else {
                DrawMenuText(screen->pGraphicsData, sumX, top + 107, gMatrix1Font, text, 6, 0);
            }

            switch (mMessageArg) {
                case kBannerSpeedingFine: {
                    const int32 col = baseX + 82;
                    sprintf(text, "%d", static_cast<int32>(gTicketSpeedLimit * BonusScale()));
                    DrawMenuText(screen->pGraphicsData, col, top + 222, gMatrix1Font, text, 6, 0);
                    sprintf(text, "%d", static_cast<int32>(gTicketSpeed * BonusScale()));
                    DrawMenuText(screen->pGraphicsData, col, top + 268, gMatrix1Font, text, 6, 0);
                    break;
                }
                case kBannerAccidentFine: {
                    const int32 len = gMatrix1Font->GetProportionalTextLen(mMessageText);
                    DrawMenuText(screen->pGraphicsData,
                        baseX + (static_cast<int32>(mask->mWidth) - len) / 2,
                        top + 110,
                        gMatrix1Font,
                        mMessageText,
                        6,
                        0);
                    break;
                }
                case kBannerFineList:
                    // Ширина клипа - константа 190.
                    DrawMenuTextClipped(screen->pGraphicsData, baseX + 45, top + 177, 0xBE, gMatrix1Font, mMessageText, 6, 0);
                    break;
                case kBannerRadarFine: {
                    const int32 col = baseX + 137;
                    sprintf(text, "%d", static_cast<int32>(gTicketSpeedLimit * BonusScale()));
                    DrawMenuText(screen->pGraphicsData, col, top + 92, gMatrix1Font, text, 6, 0);
                    sprintf(text, "%d", static_cast<int32>(gTicketSpeed * BonusScale()));
                    DrawMenuText(screen->pGraphicsData, col, top + 108, gMatrix1Font, text, 6, 0);
                    break;
                }
                default:
                    break;
            }
            return;
        }

        default:
            // Неизвестное состояние - только плашка MessTop, без строк.
            break;
    }

    // ---- общий блок ----
    ScreenElement* const screen = gGameApp.mRootScreen;
    const HudSpace space        = GetBottomHudSpace();
    const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY);
    const int32 screenW = space.mWidth;
    Texture* const top  = mMessTopTexture;
    const int32 topX    = (screenW - static_cast<int32>(top->mWidth)) / 2;
    const int32 topY    = space.mHeight - static_cast<int32>(top->mHeight);
    DrawTexture2(screen->pGraphicsData, topX, topY, top);

    if (lineCount > 0) {
        int32 lineY = topY + 20;
        for (int32 i = 0; i < lineCount; ++i) {
            const char* const line = lines[i];
            const int32 len        = gMatrix1Font->GetProportionalTextLen(line);
            DrawMenuText(screen->pGraphicsData, (screenW - len) / 2, lineY, gMatrix1Font, line, 6, 0);
            lineY += 10;
        }
    }

    // Состояние перечитывается из поля, а не из снимка в начале тела.
    // С фиксированным шагом подсказку гасит начало первого прохода кадра, а не отрисовка
    if (mMessageState == kMessHint && !gTheGame->IsFixedStepActive()) {
        mMessageState = kMessNone;
    }
}
