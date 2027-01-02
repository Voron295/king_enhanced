#include "MenuNode.h"

#include "MainMenu.h"
#include "MenuDriver.h"
#include "MenuGameStart.h"
#include "MenuGraphics.h"
#include "MenuHost.h"
#include "MenuMultiplayer.h"
#include "MenuStart.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "game/core/ScreenElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "net/InetMessage.h"
#include "net/MpPlayersData.h"
#include "net/NetSession.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteTextBox.h"

#include <cstdio>
#include <cstring>
#include <stddef.h>

MenuNode* gStartMenuNode         = nullptr; // 0x6CECE0
MenuNode* gMenuNode1             = nullptr; // 0x6CECE4
MenuNode* gMenuNode2             = nullptr; // 0x6CECE8
MenuNode* gMenuNode3             = nullptr; // 0x6CECEC
MenuNode* gMenuMultiplayerScreen = nullptr; // 0x6CECF0
MenuNode* gMenuNode5             = nullptr; // 0x6CECF4

MenuNode::MenuNode(ScreenElement* screen, int id)
    : Menu(screen, ScreenElement::DefaultPos, 0, gMatrix1Font, nullptr) {

    mNodeId = id;
    SetCursors(new MenuMouse("cursor.msk"));
    SpriteContainer* const page  = new SpriteContainer("MENU", 0);
    SpriteContainer* const frame = new SpriteContainer("MENU", Sprite::kDrawMask);

    const char* maskName;
    switch (id) {
        case kNodeMessage:
            frame->AddChild(Sprite::CreateButtonAtPos("p\\2ok", kBtnOk, 197, 96));
            maskName = "p\\MenuPopupA2.msk";
            break;
        case kNodeWaitOrCancel:
            frame->AddChild(Sprite::CreateButtonAtPos("p\\3wait", kBtnWait, 124, 96));
            frame->AddChild(Sprite::CreateButtonAtPos("p\\3canc", kBtnAbort, 240, 96));
            maskName = "p\\MenuPopupA3.msk";
            break;
        case kNodeClient:
            frame->AddChild(Sprite::CreateButtonAtPos("p\\0canc", kBtnAbort, 182, 96));
            maskName = "p\\MenuPopupA0.msk";
            break;
        case kNodeHost:
            frame->AddChild(Sprite::CreateButtonAtPos("p\\1ok", kBtnStartGame, 138, 96));
            frame->AddChild(Sprite::CreateButtonAtPos("p\\1canc", kBtnAbort, 226, 96));
            maskName = "p\\MenuPopupA1.msk";
            break;
        case kNodeAddress: {
            frame->AddChild(Sprite::CreateButtonAtPos("p\\4ok", kBtnOk, 197, 108));
            mIpAddress[0]            = 0;
            SpriteTextBox* const box = new SpriteTextBox(mIpAddress, 62);
            // Enter в поле - тот же id, что у OK
            box->SetSpriteId(kBtnOk);
            box->mSpriteData[StateDefault] = gDefaultStateDataTmp2;
            box->mSpriteData[StateHover]   = gDefaultStateDataTmp3;
            box->mSpriteData[StateActive]  = gDefaultStateDataTmp6;
            box->mSpriteData[StatePressed] = gDefaultStateDataTmp7;
            box->mRect.left                = 118;
            box->mRect.top                 = 86;
            box->mRect.right               = 401;
            box->mRect.bottom              = 100;
            frame->AddChild(box);
            maskName = "p\\MenuPopupB.msk";
            break;
        }
        default:
            frame->AddChild(Sprite::CreateButtonAtPos("p\\1ok", kBtnWideModeYes, 138, 96));
            frame->AddChild(Sprite::CreateButtonAtPos("p\\1canc", kBtnWideModeNo, 226, 96));
            maskName = "p\\MenuPopupA1.msk";
            break;
    }

    // В общем шаблоне меняется только маска, текстура остаётся от прошлого меню
    Mask* const mask                 = NamedResourceStorage::GetByName<Mask>(maskName);
    gDefaultStateDataTmp.mMask       = mask;
    mFrameWidth                      = mask ? static_cast<uint16>(mask->mWidth) : 100;
    frame->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    frame->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    frame->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    frame->mSpriteData[StatePressed] = gDefaultStateDataTmp;
    page->AddChild(frame);
    page->UpdateRect();

    frame->mRect.right += 153 - frame->mRect.left;
    frame->mRect.bottom += 249 - frame->mRect.top;
    frame->mRect.left = 153;
    frame->mRect.top  = 249;
    mParent->AddChild(page);
}

void MenuNode::InitMultiplayer(int status) {
    mStatusCode = status;
    switch (mNodeId) {
        case kNodeHost:
            gNetSession.Init(nullptr);
            if (!gNetSession.mIsOn) {
                gMenuMain->Preload();
                return;
            }
            gNetSession.mTryToAddPlayer = TryToAddPlayerMp;
            Preload();
            return;
        case kNodeClient:
            gNetSession.Init(gMenuMultiplayerScreen->mIpAddress);
            if (!gNetSession.mIsOn) {
                gMenuMain->Preload();
                return;
            }
            mConnectStartTime = GameTimeMs();
            Preload();
            return;
        default:
            Preload();
            return;
    }
}

void MenuNode::DrawCenteredString(int stringId, int left, int y) {
    char text[64];
    std::snprintf(text, sizeof(text), "%s", GetLocaleString(stringId));
    const int length = gLargeFont->GetProportionalTextLen(text);
    DrawMenuText(pGraphicsData, (mFrameWidth - length) / 2 + left, y, gLargeFont, text, 4, 0);
}

// Часть 0x5196D0. Подключение клиента, приём настроек хоста и сбор игроков у хоста
void MenuNode::UpdateMenu() {
    SpriteContainerMenu::UpdateMenu();
    switch (mNodeId) {
        case kNodeClient:
            if (gNetSession.mRole != NetSession::kRoleClient) {
                // 10 секунд без ответа - предложить ждать или отменить
                if (GameTimeMs() > mConnectStartTime + 10000.0) {
                    SetActive();
                    gMenuNode1->InitMultiplayer(0);
                    return;
                }
                char address[64] = " ";
                gNetSession.InitAsClient(gMenuDriver->GetLastDriverName(), address);
                if (!gNetSession.mIsOn) {
                    SetActive();
                    gStartMenuNode->InitMultiplayer(kStatusChangePlayerName);
                }
            } else {
                char settings[200];
                int size;
                const int received = gNetSession.ReceiveHostSettings(settings, sizeof(settings), &size);
                if (received == 0) {
                    return;
                }
                if (received == 2) {
                    SetActive();
                    gStartMenuNode->InitMultiplayer(kStatusConnectionLost);
                } else {
                    gMenuHost->SetRaceType(static_cast<uint8>(settings[0]));
                    gMenuHost->SetTrafficSize(static_cast<uint8>(settings[1]));
                    gMenuHost->SetWeather(static_cast<uint8>(settings[2]));
                    gMenuHost->SetDaySize(static_cast<uint8>(settings[3]));
                    gNetSession.mPlayersCount = static_cast<uint8>(settings[4]);
                    const int count           = static_cast<uint8>(settings[5]) < 8 ? static_cast<uint8>(settings[5]) : 8;
                    gPlayersMpData.mCount     = 0;
                    for (int i = 0; i < count; ++i) {
                        settings[10 + 20 * i + 15] = 0;
                        gPlayersMpData.AddNewPlayer(settings + 10 + 20 * i);
                    }
                    SetActive();
                    StartGameFromMenu(nullptr, 1);
                }
            }
            break;
        case kNodeHost:
            if (gNetSession.mRole != NetSession::kRoleHost) {
                if (!gNetSession.InitAsHost()) {
                    gStartMenuNode->InitMultiplayer(kStatusConnectionError);
                    SetActive();
                    return;
                }
                if (gNetSession.mRole == NetSession::kRoleHost) {
                    gPlayersMpData.mCount                                                                      = 0;
                    gPlayersMpData.mLoadedFlags[gPlayersMpData.AddNewPlayer(gMenuDriver->GetLastDriverName())] = 1;
                }
            } else {
                gNetSession.AwaitForPlayers(gMenuDriver->GetLastDriverName());
            }
            break;
        default:
            break;
    }
}

// Часть 0x5196D0. Тексты узла
int MenuNode::RenderMenu(GfxSurface* data) {
    DrawContainer(data);
    switch (mNodeId) {
        case kNodeClient:
            DrawCenteredString(gNetSession.mRole == NetSession::kRoleClient ? kStrConnectedPleaseWait : kStrPleaseWait, 160, 292);
            break;
        case kNodeHost:
            if (gNetSession.mRole == NetSession::kRoleHost && gPlayersMpData.mCount > 0) {
                DrawMenuText(pGraphicsData, 260, 292, gLargeFont, GetLocaleString(kStrWaitAllPlayers), 4, 0);
                // Ники в две строки
                const int columnWidth = 300 / ((gPlayersMpData.mCount + 1) / 2);
                for (int i = 0; i < gPlayersMpData.mCount; ++i) {
                    DrawMenuTextClipped(data, i / 2 * columnWidth + 260, i % 2 * 15 + 307, columnWidth - 10, gLargeFont, gPlayersMpData.mNicknames[i], 4, 0);
                }
            }
            break;
        case kNodeWaitOrCancel:
            DrawMenuText(pGraphicsData, 260, 292, gLargeFont, GetLocaleString(kStrServerNotFound), 4, 0);
            break;
        case kNodeAddress:
            if (gNetSession.UsesAddress()) {
                DrawMenuText(pGraphicsData, 260, 292, gLargeFont, GetLocaleString(kStrEnterServerAddress1), 4, 0);
                DrawMenuText(pGraphicsData, 260, 307, gLargeFont, GetLocaleString(kStrEnterServerAddress2), 4, 0);
                DrawMenuText(pGraphicsData, 260, 322, gLargeFont, GetLocaleString(kStrEnterServerAddress3), 4, 0);
            } else {
                DrawMenuText(pGraphicsData, 260, 292, gLargeFont, GetLocaleString(kStrEnterServerPhone), 4, 0);
            }
            break;
        case kNodeWideModeConfirm:
            DrawCenteredString(kStrVideoModeWarn1, 160, 292);
            DrawCenteredString(kStrVideoModeWarn2, 160, 307);
            DrawCenteredString(kStrVideoModeWarn3, 160, 322);
            break;
        default:
            switch (mStatusCode) {
                case kStatusDiskNotFound:
                    DrawCenteredString(kStrDisk1NotFound, 160, 292);
                    break;
                case kStatusResolutionFailed:
                    DrawCenteredString(kStrCrashed, 157, 285);
                    DrawCenteredString(kStrResolutionUnsupported, 157, 300);
                    DrawCenteredString(kStrSetMode1024, 157, 315);
                    break;
                case kStatusNoTextureMemory:
                    DrawCenteredString(kStrNoTextureMemory, 157, 282);
                    DrawCenteredString(kStrNoTextureMemory2, 157, 297);
                    break;
                case kStatusUnlicensed:
                    DrawCenteredString(kStrUnlicensed, 160, 292);
                    DrawCenteredString(kStrUnlicensed2, 160, 312);
                    break;
                case kStatusChangePlayerName:
                    DrawCenteredString(kStrChangePlayerName, 160, 292);
                    break;
                case kStatusConnectionError:
                    DrawCenteredString(kStrConnectionError, 160, 292);
                    break;
                case kStatusConnectionLost:
                    DrawCenteredString(kStrConnectionLost, 160, 292);
                    break;
                default:
                    break;
            }
            break;
    }
    return 0;
}

void MenuNode::SpriteClicked(int spriteId) {
    switch (mNodeId) {
        case kNodeClient:
            if (spriteId == kBtnAbort) {
                SetActive();
                gMenuMain->Preload();
                gNetSession.Destroy();
            }
            break;
        case kNodeHost:
            if (spriteId == kBtnAbort) {
                SetActive();
                gMenuMain->Preload();
                gNetSession.Destroy();
            } else if (spriteId == kBtnStartGame && gNetSession.mRole == NetSession::kRoleHost) {
                // Настройки заезда и ники игроков всем клиентам
                char settings[200] {};
                settings[0] = static_cast<char>(gMenuHost->GetRaceType());
                settings[1] = static_cast<char>(gMenuHost->GetTrafficSize());
                settings[2] = static_cast<char>(gMenuHost->GetWeather());
                settings[3] = static_cast<char>(gMenuHost->GetDaySize());
                settings[4] = static_cast<char>(gNetSession.mPlayersCount);
                settings[5] = static_cast<char>(gPlayersMpData.mCount);
                for (int i = 0; i < gPlayersMpData.mCount; ++i) {
                    std::strcpy(settings + 10 + 20 * i, gPlayersMpData.mNicknames[i]);
                }
                InetMessage message;
                message.AddDataBlock(kNetMsgRaceSetup, settings, 200);
                SendMessageToAllPlayers(message.GetData(), message.GetDataLength());
                SetActive();
                StartGameFromMenu(nullptr, 1);
            }
            break;
        case kNodeWaitOrCancel:
            if (spriteId == kBtnAbort) {
                SetActive();
                gMenuMain->Preload();
                gNetSession.Destroy();
            } else if (spriteId == kBtnWait) {
                // Ждать дальше: переподключиться заново
                SetActive();
                gNetSession.Destroy();
                if (!gNetSession.UsesAddress()) {
                    gMenuMultiplayerScreen->ClearIpAddress();
                    gMenuNode2->InitMultiplayer(0);
                } else {
                    gMenuMultiplayerScreen->InitMultiplayer(0);
                }
            }
            break;
        case kNodeAddress:
            if (spriteId == kBtnOk) {
                SetActive();
                gMenuNode2->InitMultiplayer(0);
            }
            break;
        case kNodeWideModeConfirm:
            if (spriteId == kBtnWideModeYes) {
                SetActive();
                StartGameFromMenu(nullptr, 0);
            } else if (spriteId == kBtnWideModeNo) {
                gMenuMain->SetActiveMenu(gMenuStart);
                SetActive();
                gMenuStart->Preload();
            }
            break;
        default:
            if (spriteId != kBtnOk) {
                break;
            }
            switch (mStatusCode) {
                case kStatusResolutionFailed:
                case kStatusNoTextureMemory:
                    // Маскируется только младший байт
                    gMenuGraphics->SetVideoIni((gMenuGraphics->GetVideoIni() & ~0xE0) | MenuGraphics::kVideoResSmall);
                    SetActive();
                    gMenuGraphics->Preload();
                    break;
                case kStatusChangePlayerName:
                case kStatusConnectionError:
                case kStatusConnectionLost:
                    SetActive();
                    gMenuMain->SetActiveMenu(gMenuMultiplayer);
                    gNetSession.Destroy();
                    break;
                default:
                    SetActive();
                    gMenuMain->SetActiveMenu(mReturnMenu);
                    break;
            }
            break;
    }
}
