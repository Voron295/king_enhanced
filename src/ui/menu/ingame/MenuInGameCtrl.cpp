#include "ui/menu/ingame/MenuInGameCtrl.h"

#include "core/GameApp.h"
#include "core/Settings.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Texture.h"
#include "input/FeedbackSettings.h"
#include "io/ConfigHelpers.h"
#include "io/Ini.h"
#include "io/Joystick.h"
#include "ui/Font.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/InGameMenu.h" // gBackF2PosX/Y
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteScroll.h"

#include <cmath>
#include <cstring>
#include <new>

static int16 FeedbackPercent() {
    return static_cast<int16>(std::lround(gFeedbackSettings.strength * 100.0));
}

// 0x5173F0. Подложка BackEscCtrl + 3 слайдера + кнопки canc/ok + чекбокс agear;
// active-значения читаются из truck.ini при создании, обратная связь - из FeedbackSettings.
MenuInGameCtrl::MenuInGameCtrl(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    const char* cfg = gGameApp.mConfigFileName;

    // внешний контейнер-подложка "MENU"(4) с текстурой BackEscCtrl во всех состояниях
    SpriteContainer* backdrop     = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackEscCtrl.txr" : "m_16\\BackEscCtrl.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    // контейнер слайдеров "MENU"(0): force / center / sens
    SpriteContainer* sliders = new SpriteContainer("MENU", 0);

    SpriteScroll* forceScroll = CreateSpriteScrollH_("forcel", "forcer", &mForce, nullptr, 140);
    sliders->AddChild(forceScroll);
    forceScroll->SetSpriteId(kScrollForce);

    SpriteScroll* centerScroll = CreateSpriteScrollH_("centerl", "centerr", &mPower, nullptr, 140);
    sliders->AddChild(centerScroll);
    centerScroll->SetSpriteId(kScrollCentering);

    SpriteScroll* sensScroll = CreateSpriteScrollH_("sensl", "sensr", &mSens, nullptr, 140);
    sliders->AddChild(sensScroll);
    int shiftX = sensScroll->mRect.top - sensScroll->mRect.bottom + 70;
    sensScroll->SetSpriteId(kScrollSensitivity);
    sliders->ShiftX(shiftX);

    int32 sTop    = sliders->mRect.top;
    int32 sBottom = sliders->mRect.bottom;
    sliders->mRect.right += 22 - sliders->mRect.left;
    sliders->mRect.left   = 22;
    sliders->mRect.bottom = 511 - sTop + sBottom;
    sliders->mRect.top    = 511;
    backdrop->AddChild(sliders);

    // текстовые настройки "on"/"off"
    char buf[20];
    IniReadString("EFFECTS", "autgb", "on", buf, 15, cfg);
    mAutGb = static_cast<int16>(strcmp(buf, "on") == 0);
    IniReadString("EFFECTS", "mhor", "on", buf, 15, cfg);
    mMhor = static_cast<int16>(strcmp(buf, "on") == 0);

    // кнопки canc / ok
    Sprite* cancelBtn = CreateInGameMenuBtn("canc", kBtnCancel);
    backdrop->AddChild(cancelBtn);
    cancelBtn->mRect.right += 77 - cancelBtn->mRect.left;
    cancelBtn->mRect.left   = 77;
    cancelBtn->mRect.bottom = 762 - cancelBtn->mRect.top + cancelBtn->mRect.bottom;
    cancelBtn->mRect.top    = 762;

    Sprite* okBtn = CreateInGameMenuBtn("ok", kBtnApply);
    backdrop->AddChild(okBtn);
    okBtn->mRect.right += 21 - okBtn->mRect.left;
    okBtn->mRect.left   = 21;
    okBtn->mRect.bottom = 762 - okBtn->mRect.top + okBtn->mRect.bottom;
    okBtn->mRect.top    = 762;

    // чекбокс "agear" (автокоробка)
    mCheckbox = CreateSpriteCheckbox("agear", kBtnAutoGearOn, mAutGb != 0);
    backdrop->AddChild(mCheckbox);
    mCheckbox->mRect.right += 141 - mCheckbox->mRect.left;
    mCheckbox->mRect.left = 141;
    mCheckbox->mRect.bottom += 700 - mCheckbox->mRect.top;
    mCheckbox->mRect.top = 700;

    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по gBackF2PosX/Y
    backdrop->mRect.right += gBackF2PosX - backdrop->mRect.left;
    backdrop->mRect.bottom += gBackF2PosY - backdrop->mRect.top;
    backdrop->mRect.left = gBackF2PosX;
    backdrop->mRect.top  = gBackF2PosY;

    mParent->AddChild(backdrop);

    int value;
    GetPrivateProfileInt2("EFFECTS", "sens", 50, &value, cfg);
    mSens = static_cast<int16>(value);
    GetPrivateProfileInt2("EFFECTS", "power", 50, &value, cfg);
    mPower = static_cast<int16>(value);
    mForce = FeedbackPercent();
}

// 0x517C00. Сохраняет power/sens/autgb в config.
MenuInGameCtrl::~MenuInGameCtrl() {
    const char* cfg = gGameApp.mConfigFileName;
    WritePrivateProfileInt("EFFECTS", "power", mPower, cfg);
    WritePrivateProfileInt("EFFECTS", "sens", mSens, cfg);
    IniWriteString("EFFECTS", "autgb", mAutGb ? "on" : "off", cfg);
}

// 0x51EC80
int MenuInGameCtrl::RenderMenu(GfxSurface* data) {
    DrawContainer(data);
    return 1;
}

// 0x517990
void MenuInGameCtrl::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnCancel:
        case kBtnEscape: { // откатить к backup и вернуться в меню паузы
            mSens  = mBakSens;
            mPower = mBakPower;
            mForce = mBakForce;
            mAutGb = mBakAutGb;
            mMhor  = mBakMhor;
            SetActive();
            gInGameLeftMenu->ScreenElement::Preload();
            gViewerInstance->mAttachedVehicle->mCarData->SetAutoGearbox(mAutGb);
            gViewerInstance->mFlags &= ~Viewer::kViewerFollowHorizon;
            if (mMhor) {
                gViewerInstance->mFlags |= Viewer::kViewerFollowHorizon;
            }
            break;
        }

        case kBtnAutoGearOn: // agear включён
            mAutGb = 1;
            break;

        case kBtnAutoGearOff: // agear выключен
            mAutGb = 0;
            break;

        case kBtnApply: // применить и вернуться в игру (truck.ini пишет деструктор)
            if (mForce != mBakForce) {
                gFeedbackSettings.strength = mForce / 100.0;
                SaveSettings();
            }
            SetActive();
            CloseFrozenPause();
            gTheGame->Preload();
            gGameApp.SetInputScreen(mSavedScreen);
            PutMouseAt320x240();
            joySendFFBCommand(8);
            gViewerInstance->mAttachedVehicle->mCarData->SetAutoGearbox(mAutGb);
            gViewerInstance->mFlags &= ~Viewer::kViewerFollowHorizon;
            if (mMhor) {
                gViewerInstance->mFlags |= Viewer::kViewerFollowHorizon;
            }
            break;

        default:
            break;
    }
}

// 0x517900. Показать меню: запомнить экран возврата (до Preload), открыться
// виртуальным Preload, затем привести галку "автокоробка" к mAutGb и снять
// active-значения в backup.
void MenuInGameCtrl::Open(ScreenElement* returnTo) {
    mSavedScreen = returnTo;
    Preload();

    mCheckbox->mStateFlags |= Sprite::kStateActive;
    if (mAutGb == 0) {
        mCheckbox->mStateFlags &= ~Sprite::kStateActive;
    }

    mBakAutGb = mAutGb;
    mBakSens  = mSens;
    mBakPower = mPower;
    mForce    = FeedbackPercent();
    mBakForce = mForce;
    mBakMhor  = mMhor;
}
