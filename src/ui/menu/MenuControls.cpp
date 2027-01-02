#include "MenuControls.h"

#include "MainMenu.h"
#include "MenuDriver.h"
#include "PlayerProfile.h"
#include "audio/MidiPlaylist.h"
#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/core/ScreenElement.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "input/GamepadLayout.h"
#include "input/InputDevices.h"
#include "input/InputManager.h"
#include "input/TouchControls.h"
#include "io/ConfigHelpers.h"
#include "io/Ini.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteTextBtn.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

// 0x675470 - имена клавиш по коду. Ячейки 37..40 (стрелки) конструктор подменяет
// глифами кастомного шрифта.
const char* gKeyNames[kKeyNameCount] = {};

// Начальное содержимое таблицы - имена буквенных клавиш; у 'X' имени нет
static const int32 sKeyNameLettersSet = [] {
    static const char* const kLetters[26] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", nullptr, "Y", "Z"};
    for (int32 i = 0; i < 26; ++i) {
        gKeyNames['A' + i] = kLetters[i];
    }
    return 0;
}();

// Коды привязок: <259 - клавиатура (mBindings), >=259 - кнопки и оси
// устройства (mBindingsAlt)
enum {
    kFirstDeviceCode = input::kCodeJoyButtonFirst,
    kFirstAxisCode   = input::kCodeAxisFirst,
};

// Действия 0..3 (газ, руль, тормоз) принимают оси устройства
constexpr int32 kAxisActionCount = 4;

// 0x514984 - для каких из первых 28 действий привязанная клавиша помечается
// "задействована" (0 - помечать, 1 - пропустить); действия 28..46 пропускаются
static const uint8 kSkipUsedFlag[28] = {0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0};

// 0x5137B0. Перечитать привязки из рантайм-таблиц ввода в поля меню: сначала
// переинициализировать устройство (оно расставит указатели таблиц), затем
// свернуть указатели обратно в коды. Действия 0..3 сидят на осях и собираются
// из индекса оси + флага инверсии.
void MenuControls::ResetControlBinding() {
    SelectInputDevice(mInputId);

    // Немецкая раскладка QWERTZ и французская AZERTY: передачи и дворники на клавишах с теми же местами
    if (gGameApp.mLanguage == GameApp::kLangGerman) {
        gKeyBindPtrs[kActionGearDown] = &gKeyEntries[89];
    } else if (gGameApp.mLanguage == GameApp::kLangFrench) {
        gKeyBindPtrs[kActionGearUp]   = &gKeyEntries[81];
        gKeyBindPtrs[kActionGearDown] = &gKeyEntries[87];
        gKeyBindPtrs[kActionWiper]    = &gKeyEntries[90];
    }

    for (int i = 0; i < 47; ++i) {
        KeyEntry* key = gKeyBindPtrs[i];
        mBindings[i]  = key ? (int)(key - gKeyEntries) : -1;

        if (i == 0) {
            AxisEntry* axis = gAxisPtr2060;
            if (axis) {
                int index       = (int)(axis - gAxisEntries);
                mBindingsAlt[0] = axis->inverted + 2 * (gSteerAxesDiffer + 2 * index + 150);
            } else {
                mBindingsAlt[0] = -1;
            }
        } else if (i == 3) {
            AxisEntry* axis = gAxisPtr205C;
            if (axis) {
                int index       = (int)(axis - gAxisEntries);
                int code        = (gSteerAxesDiffer == 0) + 2 * (gSteerAxesDiffer + 2 * index + 150);
                mBindingsAlt[3] = code ^ axis->inverted;
            } else {
                mBindingsAlt[3] = -1;
            }
        } else if (i == 1) {
            AxisEntry* axis = gAxisPtr2058;
            if (axis) {
                int index       = (int)(axis - gAxisEntries);
                mBindingsAlt[1] = axis->inverted + 4 * index + kFirstAxisCode;
            } else {
                mBindingsAlt[1] = -1;
            }
        } else if (i == 2) {
            AxisEntry* axis = gAxisPtr2058;
            if (axis) {
                int index       = (int)(axis - gAxisEntries);
                mBindingsAlt[2] = (axis->inverted ^ 1) + 4 * index + kFirstAxisCode;
            } else {
                mBindingsAlt[2] = -1;
            }
        } else {
            KeyEntry* alt   = gKeyBindAltPtrs[i];
            mBindingsAlt[i] = alt ? (int)(alt - gKeyEntries) : -1;
        }
    }

    if (IsGamepadRecord(gCurrentInputDevice)) {
        FillGamepadDefaultBindings(mBindingsAlt, kActionCount);
    }
}

void MenuControls::SelectDeviceWithDefaults(int32 id) {
    mInputId = id;
    ResetControlBinding();
}

// 0x514710. Применить привязки из полей меню в рантайм-таблицы ввода:
// расставить указатели записей, разложить коды осей обратно на индекс + инверсию
// и отметить задействованные клавиши.
void MenuControls::RebuildControlsList() {
    gInputFromDevice1 = mInputId ? 1 : 0;
    gInputFromDevice2 = gInputFromDevice1;

    for (int code = 0; code < input::kKeyEntryCount; ++code) {
        gKeyEntries[code].used = 0;
    }
    gKeyEntries[16].used = 1; // Shift всегда задействован

    for (int i = 0; i < 47; ++i) {
        int inverted = 0;
        switch (i) {
            case 3:
                inverted = 1;
                // fallthrough
            case 0:
                if (input::IsAxisCode(mBindingsAlt[i])) {
                    // половины руля на разных осях?
                    gSteerAxesDiffer = ((mBindingsAlt[3] - kFirstAxisCode) / 4) != ((mBindingsAlt[0] - kFirstAxisCode) / 4);

                    int code  = mBindingsAlt[i] - kFirstAxisCode;
                    int index = code / 4;
                    if (!gSteerAxesDiffer) {
                        gAxisPtr2060 = &gAxisEntries[index];
                        if (code % 4 == 1 || code % 4 == 3) {
                            inverted ^= 1;
                        }
                        gAxisEntries[index].inverted = inverted;
                    } else {
                        gAxisEntries[index].inverted = (code % 4 == 1 || code % 4 == 3) ? 1 : 0;
                        if (i) {
                            gAxisPtr205C = &gAxisEntries[index];
                        } else {
                            gAxisPtr2060 = &gAxisEntries[index];
                        }
                    }
                }
                break;
            case 2:
                inverted = 1;
                // fallthrough
            case 1:
                if (input::IsAxisCode(mBindingsAlt[i])) {
                    int code     = mBindingsAlt[i] - kFirstAxisCode;
                    int index    = code / 4;
                    gAxisPtr2064 = &gAxisEntries[index];
                    if (code % 4 == 1 || code % 4 == 3) {
                        inverted ^= 1;
                    }
                    gAxisEntries[index].inverted = inverted;
                }
                break;
            default:
                break;
        }

        // Неназначенное действие (-1) встаёт на нулевую запись gKeyEntries[-1]
        if (input::IsKeyCode(mBindings[i])) {
            gKeyBindPtrs[i] = &gKeyEntries[mBindings[i]];
        }
        if (input::IsKeyCode(mBindingsAlt[i])) {
            gKeyBindAltPtrs[i] = &gKeyEntries[mBindingsAlt[i]];
        }

        if (i < 28 && !kSkipUsedFlag[i]) {
            if (gKeyBindPtrs[i]) {
                gKeyBindPtrs[i]->used = 1;
            }
            if (gKeyBindAltPtrs[i]) {
                gKeyBindAltPtrs[i]->used = 1;
            }
        }
    }
}

// 0x5151D0. Назначить нажатую клавишу/кнопку выбранному действию (mEditedSlot).
// Возврат: -2 код не подходит, >= 0 индекс конфликтующего действия (у которого
// нет своей кнопки в списке), -1 назначено успешно.
int MenuControls::MapKeyToControl(int keyId) {
    if (mEditedSlot < 0) {
        return -2;
    }
    if (!GetKeyName(keyId)) {
        return -2; // код без имени не назначается
    }
    if (gInputDeviceType == 1) {
        // на этом устройстве часть кодов зарезервирована
        if (keyId >= 291 && keyId <= 294) {
            return -2;
        }
        if (keyId == 259 || keyId == 260 || keyId == 264 || keyId == 265) {
            return -2;
        }
    }

    Sprite* button = m_pSpriteControlsContainer->GetChildById(mEditedSlot + kBtnBindingFirst);
    if (!button) {
        char buf[100];
        sprintf(buf, "%d", mEditedSlot);
        LogError("Incorrect code for redefinition", buf);
    }

    const int altValue = mBindingsAlt[mEditedSlot];
    for (int i = 0; i < 47; ++i) {
        const bool clash = mBindings[i] == keyId || (altValue >= 0 && mBindingsAlt[i] == altValue) || mBindingsAlt[i] == keyId;
        if (clash && i != mEditedSlot) {
            if (!m_pSpriteControlsContainer->GetChildById(i + kBtnBindingFirst)) {
                return i;
            }
        }
    }

    if (keyId < kFirstDeviceCode) {
        mBindings[mEditedSlot] = keyId;
    } else {
        mBindingsAlt[mEditedSlot] = keyId;
    }
    button->mStateFlags &= ~Sprite::kStateActive;
    mEditedSlot = -1;
    return -1;
}

// Нажатая кнопка устройства (по фронту) или ось с наибольшим отклонением от
// опорного значения. Стики и курки геймпада действиям 0..3 назначаются осями,
// остальным - кнопками. Возврат - как у MapKeyToControl от последнего кода.
int32 MenuControls::CaptureDeviceInput() {
    using namespace input;
    const bool axisAction = mEditedSlot >= 0 && mEditedSlot < kAxisActionCount;
    int32 mapped          = -1;

    for (int32 i = 0; i < kDeviceKeyCount; ++i) {
        const int32 code      = DeviceKeyCode(i);
        const bool pressed    = gKeyEntries[code].pressed != 0;
        const bool padAxisKey = code >= kCodePadTriggerFirst && code < kCodePadEnd;
        if (pressed && !mDeviceKeyPrev[i] && !(padAxisKey && axisAction)) {
            mapped = MapKeyToControl(code);
        }
        mDeviceKeyPrev[i] = pressed;
    }

    for (int32 i = 0; i < kAxisSlotCount; ++i) {
        const double v = gAxisEntries[i].value;
        mAxisValues[i] = gAxisEntries[i].inverted ? -v : v;
    }
    double delta = 0.0;
    int32 axis   = -1;
    for (int32 i = 0; i < kAxisSlotCount; ++i) {
        if (i >= kJoyAxisSlotCount && !axisAction) {
            continue;
        }
        const double d = mAxisValues[i] - mAxisBase[i];
        if (axis < 0 || !(fabs(delta) >= fabs(d))) {
            delta = d;
            axis  = i;
        }
    }
    if (axis >= 0) {
        // От центра (база < 0.7) - половина оси, от края - полный ход
        const double base = fabs(mAxisBase[axis]);
        if (!(base >= 0.7) && fabs(delta) > 0.55) {
            mapped        = MapKeyToControl(AxisCode(axis, delta > 0.0 ? kAxisPlus : kAxisMinus));
            mAxisCaptured = 1;
        } else if (base > 0.7 && fabs(delta) > 1.4) {
            mapped        = MapKeyToControl(AxisCode(axis, delta > 0.0 ? kAxisPlusFull : kAxisMinusFull));
            mAxisCaptured = 1;
        }
    }
    if (mAxisCaptured) {
        memcpy(mAxisBase, mAxisValues, sizeof(mAxisBase));
        mAxisCaptured = 0;
    }
    return mapped;
}

// 0x513410. Прочитать привязки водителя из его профиля: если версия профиля
// не 4 (или потока привязок для текущего устройства нет) - откатиться на
// дефолты рантайма (ResetControlBinding) и записать их обратно.
void MenuControls::WriteControlsToProfile() {
    std::unique_ptr<CfbStorage> file = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileRead);

    int32 version = 0;
    if (std::unique_ptr<CfbStream> stream = file->OpenStream("ver")) {
        stream->Read(&version, 4);
    }

    if (version == 4) {
        std::unique_ptr<CfbStream> stream = OpenDeviceBindingsStream(file.get(), gCurrentInputDevice.mName, kBindingsFind);
        if (!stream) {
            // профиль есть, но привязок для этого устройства ещё нет
            file.reset();
            ResetControlBinding();
            WriteControlsToProfile_();
            return;
        }
        stream->Read(mBindings, 0x178);

        // Геймпадом без единой привязки управлять нельзя: такой профиль получает раскладку по умолчанию
        const bool unbound = std::all_of(std::begin(mBindingsAlt), std::end(mBindingsAlt), [](int32 code) { return code == input::kCodeUnbound; });
        if (unbound && IsGamepadRecord(gCurrentInputDevice)) {
            FillGamepadDefaultBindings(mBindingsAlt, kActionCount);
        }
    } else {
        // старый (или пустой) профиль - перезалить дефолтами и проставить версию
        file.reset();
        ResetControlBinding();
        WriteControlsToProfile_();

        file    = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileReadWrite);
        version = 4;
        file->CreateStream("ver")->Write(&version, 4);
    }

    file.reset();
    RebuildControlsList();
}

// 0x513560. Записать текущие привязки (обе группы, 0x178 байт) в поток
// текущего устройства ввода и применить их к рантайм-таблицам.
void MenuControls::WriteControlsToProfile_() {
    {
        std::unique_ptr<CfbStorage> file  = OpenFileForPlayer(gMenuDriver->GetLastDriverName(), kProfileReadWrite);
        std::unique_ptr<CfbStream> stream = OpenDeviceBindingsStream(file.get(), gCurrentInputDevice.mName, kBindingsRewrite);
        if (!stream) {
            stream = OpenDeviceBindingsStream(file.get(), gCurrentInputDevice.mName, kBindingsWrite);
        }
        stream->Write(mBindings, 0x178);
    }
    RebuildControlsList();
}

MenuControls* gMenuControls = nullptr; // 0x6CEC8C

// Глифы стрелок в шрифте меню (0x80..0x83) для kKeyLeft..kKeyDown
static const char** const gArrowKeyGlyphs = gKeyNames + platform::kKeyLeft;
enum {
    ARROW_LEFT  = platform::kKeyLeft - platform::kKeyLeft,
    ARROW_UP    = platform::kKeyUp - platform::kKeyLeft,
    ARROW_RIGHT = platform::kKeyRight - platform::kKeyLeft,
    ARROW_DOWN  = platform::kKeyDown - platform::kKeyLeft
};

// Имена клавиш, зависящие от языка
static const char*& gKeyNameSpace = gKeyNames[32];
static const char*& gKeyNameDel   = gKeyNames[46];
static const char*& gKeyNamePgDn  = gKeyNames[34];
static const char*& gKeyNamePgUp  = gKeyNames[33];
static const char*& gKeyNameIns   = gKeyNames[45];
static const char*& gKeyNameHome  = gKeyNames[36];
static const char*& gKeyNameEnd   = gKeyNames[35];
static const char*& gKeyNameEnter = gKeyNames[13];
static const char*& gKeyNameGt    = gKeyNames[190];
static const char*& gKeyNameLt    = gKeyNames[188];

// Имена клавиш цифрового блока и служебных
static const char*& gKeyNameNumPlus  = gKeyNames[107];
static const char*& gKeyNameNumMinus = gKeyNames[109];
static const char*& gKeyNameNumMul   = gKeyNames[106];
static const char*& gKeyNameNumDiv   = gKeyNames[111];
static const char*& gKeyNameTab      = gKeyNames[9];

// Имя кнопки мыши
static const char*& gKeyNameLMouse = gKeyNames[256];

// Кнопки джойстика J B1..J B32 - коды 259..290
static const char** const gJoyButtonNames = gKeyNames + input::kCodeJoyButtonFirst;

// POV - коды 291..294
static const char** const gPovNames = gKeyNames + input::kCodeJoyPovFirst;

// Оси джойстика: 8 осей x 4 варианта (+, -, +F, -F), коды 300 + 4 * ось + вариант
static const char** const gJoyAxisNames = gKeyNames + input::kCodeAxisFirst;
enum {
    JOY_AXIS_POS   = 0,
    JOY_AXIS_NEG   = 1,
    JOY_AXIS_POS_F = 2,
    JOY_AXIS_NEG_F = 3
};

// Имена кодов геймпада. Глифы 0x80..0x83 - стрелки вверх, вниз, влево, вправо
// шрифта меню; ширина имени - не больше колонки привязки (около 35 точек).
static void SetGamepadKeyNames() {
    using namespace input;
    static const char* const kButtonNames[kPadNamedButtonCount] = {
        "A", "B", "X", "Y", "Back", "Guide", "Start", "L3", "R3", "LB", "RB", "D\x80", "D\x81", "D\x82", "D\x83", "Misc", "P1", "P3", "P2", "P4", "Touch", "M2", "M3", "M4", "M5", "M6"};
    static const char* const kStickNames[kPadStickDirCount]  = {"LS\x80", "LS\x81", "LS\x82", "LS\x83", "RS\x80", "RS\x81", "RS\x82", "RS\x83"};
    static const char* const kTriggerNames[kPadTriggerCount] = {"LT", "RT"};

    for (int32 i = 0; i < kPadNamedButtonCount; ++i) {
        gKeyNames[PadButtonCode(i)] = kButtonNames[i];
    }
    for (int32 i = 0; i < kPadTriggerCount; ++i) {
        gKeyNames[PadTriggerCode(i)]                                = kTriggerNames[i];
        gKeyNames[AxisCode(kSlotPadLeftTrigger + i, kAxisPlusFull)] = kTriggerNames[i];
    }
    for (int32 stick = 0; stick < 2; ++stick) {
        const char* const* const names = kStickNames + 4 * stick;
        for (int32 dir = 0; dir < 4; ++dir) {
            gKeyNames[PadStickCode(stick, static_cast<PadStickDir>(dir))] = names[dir];
        }
        gKeyNames[AxisCode(kSlotPadLeftX + 2 * stick, kAxisPlus)]  = names[kStickRight];
        gKeyNames[AxisCode(kSlotPadLeftX + 2 * stick, kAxisMinus)] = names[kStickLeft];
        gKeyNames[AxisCode(kSlotPadLeftY + 2 * stick, kAxisPlus)]  = names[kStickDown];
        gKeyNames[AxisCode(kSlotPadLeftY + 2 * stick, kAxisMinus)] = names[kStickUp];
    }
}

// 0x513A90
MenuControls::MenuControls(ScreenElement* src)
    : MainMenuElement(src, ScreenElement::DefaultPos, Sprite::kDrawTexture, gMatrix1Font, nullptr) {
    SetCursors(new MenuMouse("cursor.msk"));

    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("c\\backCtrl.txr");
    mSpriteData[0]                = gDefaultStateDataTmp;
    mSpriteData[1]                = gDefaultStateDataTmp;
    mSpriteData[2]                = gDefaultStateDataTmp;
    mSpriteData[3]                = gDefaultStateDataTmp;

    char retStr[80];
    IniReadString("EFFECTS", "demo", "off", retStr, 60, gGameApp.mConfigFileName);
    if (!strcmp(retStr, "on")) {
        m_bShowDemo = 1;
    }

    int inputDeviceId = 0;
    GetPrivateProfileInt2("EFFECTS", "control", 0, &inputDeviceId, gGameApp.mConfigFileName);
    if (inputDeviceId >= gInputDeviceCount) {
        inputDeviceId = 0;
    }
    SelectDeviceWithDefaults(inputDeviceId);

    SpriteContainer* pageContainer = new SpriteContainer("MENU", 0);
    pageContainer->AddChild(Sprite::CreateButtonAtPos("c\\canc", kBtnCancel, 323, 490));

    SpriteContainer* optionsPage = new SpriteContainer("MENU", Sprite::kDrawTexture);
    optionsPage->AddChild(Sprite::CreateButtonAtPos("c\\def", kBtnDefaults, 350, 443));
    gDefaultStateDataTmp.mTexture = NamedResourceStorage::GetByName<Texture>("c\\backCtrlOpt.txr");
    optionsPage->mSpriteData[0]   = gDefaultStateDataTmp2;
    optionsPage->mSpriteData[1]   = gDefaultStateDataTmp;
    optionsPage->mSpriteData[2]   = gDefaultStateDataTmp2;
    optionsPage->mSpriteData[3]   = gDefaultStateDataTmp2;

    SpriteContainer* controlsContainer = new SpriteContainer("MENU", 0);
    m_pSpriteControlsContainer         = controlsContainer;

    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrMonitorToggle), kBtnBindingFirst + kActionTv));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrReturn), kBtnBindingFirst + kActionSell));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrBuy), kBtnBindingFirst + kActionBuy));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrMapZoomHide), kBtnBindingFirst + kActionMap));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrCamFar), kBtnBindingFirst + kActionCamFar));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrCamNear), kBtnBindingFirst + kActionCamNear));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrCamRight), kBtnBindingFirst + kActionCamRight));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrCamLeft), kBtnBindingFirst + kActionCamLeft));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrOutsideCamera), kBtnBindingFirst + kActionOutsideView));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrPager), kBtnBindingFirst + kActionPagerNext));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrWipers), kBtnBindingFirst + kActionWiper));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrHorn), kBtnBindingFirst + kActionHorn));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrSemitrailer), kBtnBindingFirst + kActionAttachTrailer));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrLights), kBtnBindingFirst + kActionBeams));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrIgnition), kBtnBindingFirst + kActionStartEngine));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrGearDown), kBtnBindingFirst + kActionGearDown));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrGearUp), kBtnBindingFirst + kActionGearUp));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrHandbrake), kBtnBindingFirst + kActionHandbrake));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrBrake), kBtnBindingFirst + kActionBrake));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrAccel), kBtnBindingFirst + kActionAccel));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrSteerRight), kBtnBindingFirst + kActionSteerRight));
    controlsContainer->AddChild(CreateTextButton(GetLocaleString(kStrSteerLeft), kBtnBindingFirst + kActionSteerLeft));

    controlsContainer->SplitChildrenToCols(2, -180, -20);

    int32 ctrlBottom = controlsContainer->mRect.bottom;
    int32 ctrlTop    = controlsContainer->mRect.top;
    controlsContainer->mRect.right += 221 - controlsContainer->mRect.left;
    controlsContainer->mRect.left   = 221;
    controlsContainer->mRect.bottom = 199 - ctrlTop + ctrlBottom;
    controlsContainer->mRect.top    = 199;

    optionsPage->AddChild(controlsContainer);
    optionsPage->AddChild(Sprite::CreateRoundButton("aright", kBtnNextDevice, 514, 157));
    optionsPage->AddChild(Sprite::CreateRoundButton("aleft", kBtnPrevDevice, 259, 157));

    int32 optBottom = optionsPage->mRect.bottom;
    int32 optTop    = optionsPage->mRect.top;
    optionsPage->mRect.right += 200 - optionsPage->mRect.left;
    optionsPage->mRect.left   = 200;
    optionsPage->mRect.bottom = 153 - optTop + optBottom;
    optionsPage->mRect.top    = 153;

    optionsPage->RecalculatePos();
    pageContainer->AddChild(optionsPage);
    mParent->AddChild(pageContainer);

    gArrowKeyGlyphs[ARROW_LEFT]  = "\x82";
    gArrowKeyGlyphs[ARROW_RIGHT] = "\x83";
    gArrowKeyGlyphs[ARROW_UP]    = "\x80";
    gArrowKeyGlyphs[ARROW_DOWN]  = "\x81";

    if (gGameApp.mLanguage == GameApp::kLangFrench) {
        gKeyNameSpace = "Espace";
        gKeyNameDel   = "Suppr";
        gKeyNamePgDn  = "PgSuiv";
        gKeyNamePgUp  = "PgPr\xe9\x63";
        gKeyNameIns   = "Inser";
        gKeyNameHome  = "Orig";
        gKeyNameEnd   = "Fin";
        gKeyNameEnter = "Entr\xe9\x65";
        gKeyNameGt    = "?";
        gKeyNameLt    = ";";
    } else {
        gKeyNameSpace = "Space";
        gKeyNameDel   = "Del";
        gKeyNamePgDn  = "PgDn";
        gKeyNamePgUp  = "PgUp";
        gKeyNameIns   = "Ins";
        gKeyNameHome  = "Home";
        gKeyNameEnd   = "End";
        gKeyNameEnter = "Enter";
        gKeyNameGt    = ">";
        gKeyNameLt    = "<";
    }

    gKeyNameNumPlus  = "Num +";
    gKeyNameNumMinus = "Num -";
    gKeyNameNumMul   = "Num *";
    gKeyNameNumDiv   = "Num /";
    gKeyNameTab      = "Tab";
    gKeyNameLMouse   = "LMouse";

    static char joyButtonBuf[32][8];
    for (int i = 0; i < 32; ++i) {
        snprintf(joyButtonBuf[i], sizeof(joyButtonBuf[i]), "J B%d", i + 1);
        gJoyButtonNames[i] = joyButtonBuf[i];
    }

    static char joyAxisBuf[8][4][8];
    for (int axis = 0; axis < 8; ++axis) {
        snprintf(joyAxisBuf[axis][JOY_AXIS_POS], 8, "J A%d+", axis + 1);
        snprintf(joyAxisBuf[axis][JOY_AXIS_NEG], 8, "J A%d-", axis + 1);
        snprintf(joyAxisBuf[axis][JOY_AXIS_POS_F], 8, "J A%d+F", axis + 1);
        snprintf(joyAxisBuf[axis][JOY_AXIS_NEG_F], 8, "J A%d-F", axis + 1);
        for (int v = 0; v < 4; ++v) {
            gJoyAxisNames[4 * axis + v] = joyAxisBuf[axis][v];
        }
    }

    gPovNames[0] = "POV 1";
    gPovNames[1] = "POV 2";
    gPovNames[2] = "POV 3";
    gPovNames[3] = "POV 4";

    SetGamepadKeyNames();

    GetPrivateProfileInt2("EFFECTS", "arcad", 0, &inputDeviceId, gGameApp.mConfigFileName);
    arcar_ini = inputDeviceId;
    GetPrivateProfileInt2("EFFECTS", "cartruck", 0, &inputDeviceId, gGameApp.mConfigFileName);
    cartruck_ini = inputDeviceId;

    IniReadString("EFFECTS", "vmode", "off", retStr, 4, gGameApp.mConfigFileName);
    vmode_ini = strcmp(retStr, "on") != 0;

    IniReadString("ENV", "music", "on", retStr, 30, gGameApp.mConfigFileName);
    m_bEnableMusic = strcmp(retStr, "on") == 0;
}

MenuControls::~MenuControls() {
    if (m_bEnableMusic) {
        MidiPlayerDestroy();
        MidiPlaylistClear();
        m_bEnableMusic = 0;
    }
    gMenuControls = 0;
}

// 0x5135E0
Sprite* MenuControls::CreateTextButton(const char* text, int id) {
    SpriteTextBtn* btn  = new SpriteTextBtn(text, Sprite::kTextAlignLeft, id);
    btn->mSpriteData[0] = gDefaultStateDataTmp2;
    btn->mSpriteData[1] = gDefaultStateDataTmp3;
    btn->mSpriteData[2] = gDefaultStateDataTmp6;
    btn->mSpriteData[3] = gDefaultStateDataTmp7;
    btn->UpdateRect();
    btn->mRect.right = btn->mRect.left + 180;
    return btn;
}

// 0x513990
void MenuControls::Preload() {
    ScreenElement::Preload();

    // бэкап обеих групп привязок для отката по Cancel
    memcpy(mBindingsBackup, mBindings, 0x178);
    m_dwCurrentInputId_ = mInputId;

    for (int32 i = 0; i < input::kAxisSlotCount; ++i) {
        const double v = gAxisEntries[i].value;
        mAxisValues[i] = v;
        mAxisBase[i]   = v;
    }

    // Кнопки, зажатые при открытии экрана, не назначаются до отпускания
    mAxisCaptured = 0;
    for (int32 i = 0; i < input::kDeviceKeyCount; ++i) {
        mDeviceKeyPrev[i] = gKeyEntries[input::DeviceKeyCode(i)].pressed != 0;
    }
}

// 0x515340. Радиальный хит-тест круга R=240 с ранним выходом в базу вне активного
// экрана и захватом клавиши при переназначении.
int MenuControls::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);

    if (data->id == platform::kEvMouseMove) {
        int dx = data->x - 400;
        int dy = data->y - 327;
        if (sqrt((double)(dx * dx + dy * dy)) > 240.0) {
            return gMenuMain->ProcessEvents(data);
        }
    }

    if (static_cast<ScreenElement*>(this) != gGameApp.mInputScreen) {
        return ScreenSprite::ProcessEvents(data);
    }

    if (data->id == platform::kEvKeyDown) { // во время переназначения привязки
        int slot = MapKeyToControl(data->keyPressed);
        if (slot >= 0) {
            mEditedSlot = slot;
        }
    }

    if (!ScreenSprite::ProcessEvents(data) && static_cast<ScreenElement*>(this) == gGameApp.mInputScreen && data->id != platform::kEvMouseMove) {
        return gMenuMain->ProcessEvents(data);
    }
    return 1;
}

// Мигание строки переназначаемого действия (период 500 мс)
static double gEditBlinkTime = 0.0;
static int32 gEditBlinkOff   = 0;

// Часть 0x514C70. При выбранном устройстве ввода опрашивает его кнопки, POV и оси и назначает
// сработавшее действию mEditedSlot
void MenuControls::UpdateMenu() {
    SpriteContainerMenu::UpdateMenu();
    if (mInputId != 0) {
        const int32 mapped = CaptureDeviceInput();
        if (mapped >= 0) {
            mEditedSlot = mapped;
        }
    }
}

// Часть 0x514C70. Привязки (две колонки по 11 строк) и имя устройства
int MenuControls::RenderMenu(GfxSurface* data) {
    DrawContainer(data);

    const Rect& listRect = m_pSpriteControlsContainer->mRect;
    const int32 listX    = listRect.left + 200;
    const int32 listY    = listRect.top + 153;
    Sprite* row          = m_pSpriteControlsContainer->GetChildren();
    const int32 rowH     = row->mRect.bottom - row->mRect.top;
    const Rect& panel    = mParent->GetChildren()->mRect;
    const int32 panelX   = panel.left;
    const int32 panelY   = panel.top;

    const double now = GameTimeMs();
    if (now > gEditBlinkTime + 500.0) {
        gEditBlinkTime = now;
        gEditBlinkOff ^= 1;
    }

    for (int32 i = 0; row; ++i, row = static_cast<Sprite*>(row->mNext)) {
        const int32 slot = row->GetSpriteId() - 1000;
        if (mEditedSlot == slot && gEditBlinkOff) {
            continue;
        }
        const int32 y    = panelY + listY + 20 * (i % 11) + rowH;
        const int32 colX = panelX + 180 * (i / 11);
        if (const char* const keyName = GetKeyName(mBindings[slot])) {
            DrawMenuText(pGraphicsData, colX + listX + 107, y, gMatrix1Font, keyName, 4, 0);
        }
        if (const char* const altName = GetKeyName(mBindingsAlt[slot])) {
            DrawMenuText(pGraphicsData, colX + listX + 145, y, gMatrix1Font, altName, 4, 0);
        }
    }

    char name[32];
    if (strlen(gCurrentInputDevice.mName) > 29) {
        strncpy(name, gCurrentInputDevice.mName, 27);
        strcpy(name + 27, "...");
    } else {
        strcpy(name, gCurrentInputDevice.mName);
    }
    // Обрезка по 28 символам оставляет от "..." одну точку
    name[28]      = 0;
    const int len = gLargeFont->GetProportionalTextLen(name);
    DrawMenuText(pGraphicsData, (204 - len) / 2 + 299, 178, gLargeFont, name, 4, 0);
    return 0;
}

// Общий хвост переключения устройства для kBtnPrevDevice/kBtnNextDevice
void MenuControls::SwitchInputDevice(int deviceId) {
    mInputId = deviceId;
    SelectInputDevice(deviceId);
    WriteControlsToProfile();
    RebuildControlsList();
}

// 0x5149A0. Редактор привязок управления.
void MenuControls::SpriteClicked(int spriteId) {
    // На телефоне без внешней клавиатуры назначить клавишу нечем: касание прекращает ожидание, иначе из экрана не выйти
    if (mEditedSlot >= 0 && gTouchControls.IsEnabled()) {
        if (Sprite* const button = m_pSpriteControlsContainer->GetChildById(mEditedSlot + kBtnBindingFirst)) {
            button->mStateFlags &= ~Sprite::kStateActive;
        }
        mEditedSlot = -1;
    }

    switch (spriteId) {
        case kBtnOk: // применить и выйти
            if (mEditedSlot < 0) {
                if (gGameApp.mInputScreen == static_cast<ScreenElement*>(this)) {
                    gMenuMain->Preload();
                }
                SetActive();
                gMenuMain->m_pCurrentActiveMenu = nullptr;
                WriteControlsToProfile_();
                RebuildControlsList();
                WritePrivateProfileInt("EFFECTS", "control", mInputId, gGameApp.mConfigFileName);
            }
            break;
        case kBtnCancel: // откатить привязки и выйти
            if (mEditedSlot < 0) {
                SetActive();
                gMenuMain->m_pCurrentActiveMenu = nullptr;
                gMenuMain->Preload();
                mInputId = m_dwCurrentInputId_;
                memcpy(mBindings, mBindingsBackup, 0x178);
            }
            break;
        case 33: { // Tab - сделать активной следующую привязку в списке
            SpriteContainer* list = static_cast<SpriteContainer*>(GetChildren());
            Sprite* next          = static_cast<Sprite*>(list->GetActive()->mNext);
            if (!next) {
                next = list->GetChildren();
            }
            list->SetChildActive(next);
            break;
        }
        case kBtnDefaults: // начать переназначение выбранной привязки
            mEditedSlot = -1;
            ResetControlBinding();
            break;
        case kBtnPrevDevice: // предыдущее устройство ввода
            if (mInputId != 0) {
                WriteControlsToProfile_();
                SwitchInputDevice(mInputId - 1);
            }
            break;
        case kBtnNextDevice: // следующее устройство ввода
            if (mInputId < gInputDeviceCount - 1) {
                WriteControlsToProfile_();
                SwitchInputDevice(mInputId + 1);
            }
            break;
        default: // выбор оси/кнопки для привязки - загрузить дефолты оси
            if (mEditedSlot < 0 && spriteId >= kBtnBindingFirst && spriteId < kBtnBindingFirst + kActionCount) {
                mEditedSlot = spriteId - kBtnBindingFirst;
                for (int32 i = 0; i < input::kAxisSlotCount; ++i) {
                    double v       = gAxisEntries[i].value;
                    mAxisValues[i] = v;
                    mAxisBase[i]   = v;
                    if (gAxisEntries[i].inverted) { // инвертированная ось - оба значения со знаком минус
                        mAxisValues[i] = -v;
                        mAxisBase[i]   = -v;
                    }
                }
            }
            break;
    }
}
