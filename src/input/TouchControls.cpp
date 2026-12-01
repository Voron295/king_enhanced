#include "input/TouchControls.h"

#include "core/GameApp.h"
#include "core/LoadingState.h"
#include "core/Log.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "graphics/DisplayState.h"
#include "input/ControlsSettings.h"
#include "input/InputDevices.h"
#include "input/InputManager.h"
#include "platform/Joystick.h"
#include "platform/Window.h"
#include "third_party/imgui/imgui.h"
#include "ui/hud/HudLayout.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>

TouchControls gTouchControls;

namespace {

// Наклон телефона до полного поворота руля, градусы
constexpr float kTiltFullAngle = 35.0f;
// Педаль под пальцем у нижнего края даёт этот ход, у верхнего - полный
constexpr float kPedalMinTravel = 0.35f;
// Касание короче кадра держит кнопку нажатой, пока опрос её не увидит
constexpr uint8 kTapFrames = 2;

// Нижний край полосы приборов в координатах окна: кадр может стоять в окне с полями
// и в других единицах, чем окно
float TopBarBottomInWindow(SDL_Window* window) {
    int32 width       = 0;
    int32 height      = 0;
    int32 pixelWidth  = 0;
    int32 pixelHeight = 0;
    SDL_GetWindowSize(window, &width, &height);
    SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
    if (gDHeight <= 0 || pixelHeight <= 0) {
        return 0.0f;
    }
    const float frameTop    = gFrameViewHeight > 0 ? static_cast<float>(gFrameViewY) : 0.0f;
    const float frameHeight = gFrameViewHeight > 0 ? static_cast<float>(gFrameViewHeight) : static_cast<float>(pixelHeight);
    const float barBottom   = frameTop + static_cast<float>(GetTopBarBottom()) * frameHeight / static_cast<float>(gDHeight);
    return barBottom * static_cast<float>(height) / static_cast<float>(pixelHeight);
}

constexpr ImU32 kFill        = IM_COL32(255, 255, 255, 38);
constexpr ImU32 kFillPressed = IM_COL32(255, 255, 255, 110);
constexpr ImU32 kOutline     = IM_COL32(255, 255, 255, 150);
constexpr ImU32 kText        = IM_COL32(255, 255, 255, 210);
constexpr ImU32 kGasLevel    = IM_COL32(90, 220, 90, 130);
constexpr ImU32 kBrakeLevel  = IM_COL32(235, 75, 60, 130);

struct ControlDesc {
    const char* mLabel;
    int32 mPadButton; // -1 - не кнопка геймпада
};

const ControlDesc kControls[] = {
    {"", -1},
    {"GAS", -1},
    {"BRAKE", -1},
    {"GEAR+", platform::kPadButtonRightShoulder},
    {"GEAR-", platform::kPadButtonLeftShoulder},
    {"HAND", platform::kPadButtonSouth},
    {"HORN", platform::kPadButtonEast},
    {"ENG", platform::kPadButtonWest},
    {"LIGHT", platform::kPadButtonDpadUp},
    {"WIPER", platform::kPadButtonDpadDown},
    {"TRAIL", platform::kPadButtonDpadRight},
    {"PAGER", platform::kPadButtonDpadLeft},
    {"MAP", platform::kPadButtonBack},
    {"CAM", platform::kPadButtonNorth},
    {"+", platform::kPadButtonRightStick},
    {"-", platform::kPadButtonLeftStick},
    {"", -1},
};

SDL_Window* Window() {
    return static_cast<SDL_Window*>(platform::MainWindowSdlWindow());
}

// Escape целиком, нажатием и отпусканием: пауза закрывает управление раньше,
// чем палец поднимется
void PushEscape() {
    SDL_Window* const window = Window();
    for (const bool down : {true, false}) {
        SDL_Event event {};
        event.type         = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        event.key.windowID = window ? SDL_GetWindowID(window) : 0;
        event.key.scancode = SDL_SCANCODE_ESCAPE;
        event.key.key      = SDLK_ESCAPE;
        event.key.down     = down;
        SDL_PushEvent(&event);
    }
}

void DrawLabel(ImDrawList* list, ImFont* font, const TouchRect& rect, const char* text, float maxSize) {
    if (!font || !text[0]) {
        return;
    }
    const float unitWidth = font->CalcTextSizeA(1.0f, FLT_MAX, 0.0f, text).x;
    float size            = maxSize;
    if (unitWidth > 0.0f) {
        size = std::min(size, rect.mW * 0.84f / unitWidth);
    }
    const ImVec2 extent = font->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
    const ImVec2 pos(rect.mX + (rect.mW - extent.x) * 0.5f, rect.mY + (rect.mH - extent.y) * 0.5f);
    list->AddText(font, size, pos, kText, text);
}

} // namespace

void TouchControls::Init() {
    mEnabled = gControlsSettings.touch;
    platform::VirtualPadEnable(mEnabled);
    if (!mEnabled) {
        return;
    }
#if !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS)
    // Проверка мышью на настольной системе: левая кнопка - палец
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "1");
#endif
    if (gControlsSettings.steer != ControlsSettings::Steer::Tilt) {
        return;
    }
    if (!SDL_InitSubSystem(SDL_INIT_SENSOR)) {
        DebugLog("Touch controls: no sensors, steering by touch");
        return;
    }
    SDL_SetEventEnabled(SDL_EVENT_SENSOR_UPDATE, false);
    int32 count             = 0;
    SDL_SensorID* const ids = SDL_GetSensors(&count);
    for (int32 i = 0; ids && i < count && !mSensor; ++i) {
        if (SDL_GetSensorTypeForID(ids[i]) == SDL_SENSOR_ACCEL) {
            mSensor = SDL_OpenSensor(ids[i]);
        }
    }
    SDL_free(ids);
    mTilt = mSensor != nullptr;
    if (!mTilt) {
        DebugLog("Touch controls: no accelerometer, steering by touch");
    }
}

bool TouchControls::IsVisible() const {
    if (!mEnabled || IsGameLoading() || !gTheGame || !gViewerInstance || !gViewerInstance->mAttachedVehicle) {
        return false;
    }
    if (gGameApp.mInputScreen != gTheGame || gGameApp.mGamePause != 0) {
        return false;
    }
    return IsTouchControlsRecord(gCurrentInputDevice);
}

void TouchControls::UpdateLayout() {
    SDL_Window* const window = Window();
    if (!window) {
        return;
    }
    int32 width  = 0;
    int32 height = 0;
    SDL_GetWindowSize(window, &width, &height);
    SDL_Rect safe {0, 0, width, height};
    if (!SDL_GetWindowSafeArea(window, &safe) || safe.w <= 0 || safe.h <= 0) {
        safe = SDL_Rect {0, 0, width, height};
    }
    mWindowW = static_cast<float>(width);
    mWindowH = static_cast<float>(height);

    // Размеры - в сотых долях высоты: на телефоне в альбомной ориентации она
    // меньше всего меняется от модели к модели
    const float u      = static_cast<float>(safe.h) / 100.0f;
    const float left   = static_cast<float>(safe.x);
    const float top    = static_cast<float>(safe.y);
    const float right  = left + static_cast<float>(safe.w);
    const float bottom = top + static_cast<float>(safe.h);
    const float margin = 3.0f * u;
    const float gap    = 3.0f * u;
    mUnit              = u;

    TouchRect& gas   = mRects[kGas];
    gas              = {right - margin - 17.0f * u, bottom - margin - 40.0f * u, 17.0f * u, 40.0f * u};
    TouchRect& brake = mRects[kBrake];
    brake            = {gas.mX - gap - 17.0f * u, bottom - margin - 30.0f * u, 17.0f * u, 30.0f * u};

    const float gear  = 15.0f * u;
    const float gearY = gas.mY - gap - gear;
    mRects[kGearUp]   = {gas.mX + (gas.mW - gear) * 0.5f, gearY, gear, gear};
    mRects[kGearDown] = {brake.mX + (brake.mW - gear) * 0.5f, gearY, gear, gear};

    const float side   = 14.0f * u;
    mRects[kHandbrake] = {brake.mX - gap - side, bottom - margin - side, side, side};
    mRects[kHorn]      = {brake.mX - gap - side, bottom - margin - 2.0f * side - gap, side, side};

    // Ряд кнопок - под верхней полосой приборов
    const int32 topRow[] = {kPause, kCamera, kMap, kPager, kTrailer, kWiper, kLights, kEngine, kSell, kBuy};
    const float button   = 11.0f * u;
    const float rowTop   = std::max(top + 11.0f * u, TopBarBottomInWindow(window) + 2.0f * u);
    float x              = right - margin - button;
    for (const int32 control : topRow) {
        mRects[control] = {x, rowTop, button, button};
        x -= button + 2.0f * u;
    }

    // Руль: палец ставится в любом месте левой части, ход отсчитывается от точки касания
    const float steerTop = top + 0.22f * static_cast<float>(safe.h);
    mRects[kSteer]       = {left, steerTop, 0.45f * static_cast<float>(safe.w), bottom - steerTop};
    mSteerHalf           = 20.0f * u;
    mSteerRestX          = left + margin + mSteerHalf + 7.0f * u;
    mSteerRestY          = bottom - margin - 10.0f * u;
}

void TouchControls::ReleaseAll() {
    for (Finger& finger : mFingers) {
        finger = Finger {};
    }
    for (int32 i = 0; i < kControlCount; ++i) {
        mValue[i]     = 0.0f;
        mHeld[i]      = false;
        mTapFrames[i] = 0;
    }
}

void TouchControls::PushState() {
    float steer = mValue[kSteer];
    if (mTilt) {
        steer = ReadTilt();
    }
    platform::VirtualPadSetAxis(platform::kPadAxisLeftX, steer);
    platform::VirtualPadSetAxis(platform::kPadAxisRightTrigger, mValue[kGas]);
    platform::VirtualPadSetAxis(platform::kPadAxisLeftTrigger, mValue[kBrake]);
    for (int32 control = 0; control < kControlCount; ++control) {
        const int32 button = kControls[control].mPadButton;
        if (button < 0) {
            continue;
        }
        platform::VirtualPadSetButton(static_cast<platform::GamepadButton>(button), mHeld[control] || mTapFrames[control] > 0);
        if (mTapFrames[control] > 0) {
            --mTapFrames[control];
        }
    }
}

void TouchControls::Update() {
    if (!mEnabled) {
        return;
    }
    UpdateLayout();
    const bool visible = IsVisible();
    if (!visible && mWasVisible) {
        ReleaseAll();
    }
    mWasVisible = visible;
    if (visible) {
        PushState();
        return;
    }
    // Скрытое управление ничего не держит нажатым
    platform::VirtualPadSetAxis(platform::kPadAxisLeftX, 0.0f);
    platform::VirtualPadSetAxis(platform::kPadAxisRightTrigger, 0.0f);
    platform::VirtualPadSetAxis(platform::kPadAxisLeftTrigger, 0.0f);
    for (int32 button = 0; button < platform::kPadButtonCount; ++button) {
        platform::VirtualPadSetButton(static_cast<platform::GamepadButton>(button), false);
    }
}

float TouchControls::ReadTilt() const {
    float data[3] = {};
    if (!mSensor || !SDL_GetSensorData(mSensor, data, 3)) {
        return 0.0f;
    }
    SDL_Window* const window = Window();
    const SDL_DisplayOrientation orientation =
        window ? SDL_GetCurrentDisplayOrientation(SDL_GetDisplayForWindow(window)) : SDL_ORIENTATION_LANDSCAPE;
    // Наклон по часовой стрелке (руль вправо) - положительный угол
    const float angle = orientation == SDL_ORIENTATION_LANDSCAPE_FLIPPED ? std::atan2(-data[1], -data[0]) : std::atan2(data[1], data[0]);
    return std::clamp(angle * 57.29578f / kTiltFullAngle, -1.0f, 1.0f);
}

int32 TouchControls::HitTest(float x, float y) const {
    const float slop = mUnit;
    for (int32 control = kGearUp; control < kControlCount; ++control) {
        if (mRects[control].Contains(x, y, slop)) {
            return control;
        }
    }
    if (mRects[kGas].Contains(x, y, slop)) {
        return kGas;
    }
    if (mRects[kBrake].Contains(x, y, slop)) {
        return kBrake;
    }
    if (!mTilt && mRects[kSteer].Contains(x, y, 0.0f)) {
        return kSteer;
    }
    return -1;
}

TouchControls::Finger* TouchControls::FindFinger(uint64 id) {
    for (Finger& finger : mFingers) {
        if (finger.mControl >= 0 && finger.mId == id) {
            return &finger;
        }
    }
    return nullptr;
}

void TouchControls::PressControl(int32 control, float x, float y) {
    switch (control) {
        case kSteer:
            mSteerOriginX  = x;
            mSteerOriginY  = y;
            mValue[kSteer] = 0.0f;
            break;
        case kPause:
            PushEscape();
            break;
        default:
            mTapFrames[control] = kTapFrames;
            break;
    }
    mHeld[control] = true;
}

void TouchControls::MoveControl(Finger& finger, float x, float y) {
    // Палец переезжает с газа на тормоз и обратно, не отрываясь
    if (finger.mControl == kGas || finger.mControl == kBrake) {
        const int32 other = finger.mControl == kGas ? kBrake : kGas;
        if (!mHeld[other] && mRects[other].Contains(x, y, 0.0f)) {
            ReleaseControl(finger.mControl);
            finger.mControl = other;
            mHeld[other]    = true;
        }
    }
    const int32 control = finger.mControl;
    if (control == kSteer) {
        mValue[kSteer] = std::clamp((x - mSteerOriginX) / mSteerHalf, -1.0f, 1.0f);
    } else if (control == kGas || control == kBrake) {
        const TouchRect& pedal = mRects[control];
        const float travel     = (pedal.mY + pedal.mH - y) / pedal.mH;
        mValue[control]        = std::clamp(kPedalMinTravel + (1.0f - kPedalMinTravel) * travel, kPedalMinTravel, 1.0f);
    }
}

void TouchControls::ReleaseControl(int32 control) {
    mHeld[control] = false;
    if (control == kSteer || control == kGas || control == kBrake) {
        mValue[control] = 0.0f;
    }
}

// Касание SDL сам дублирует мышью. Нажатие мыши в элементе управления и всё до
// её отпускания игре не уходит, иначе касание педали стало бы щелчком в игре.
bool TouchControls::HandleMouse(const void* event) {
    const SDL_Event& sdlEvent = *static_cast<const SDL_Event*>(event);
    switch (sdlEvent.type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (!mSwallowMouse && sdlEvent.button.button == SDL_BUTTON_LEFT && IsVisible() && HitTest(sdlEvent.button.x, sdlEvent.button.y) >= 0) {
                mSwallowMouse = true;
            }
            return mSwallowMouse;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (mSwallowMouse && sdlEvent.button.button == SDL_BUTTON_LEFT) {
                mSwallowMouse = false;
                return true;
            }
            return mSwallowMouse;
        case SDL_EVENT_MOUSE_MOTION:
            if (mSwallowMouse) {
                return true;
            }
            // Движение к точке касания приходит раньше нажатия
            return sdlEvent.motion.which == SDL_TOUCH_MOUSEID && IsVisible() && HitTest(sdlEvent.motion.x, sdlEvent.motion.y) >= 0;
        default:
            return false;
    }
}

bool TouchControls::HandleEvent(const void* event) {
    if (!mEnabled) {
        return false;
    }
    const SDL_Event& sdlEvent = *static_cast<const SDL_Event*>(event);
    switch (sdlEvent.type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_MOUSE_MOTION:
            return HandleMouse(event);
        case SDL_EVENT_FINGER_DOWN: {
            if (!IsVisible() || FindFinger(sdlEvent.tfinger.fingerID)) {
                return false;
            }
            const float x       = sdlEvent.tfinger.x * mWindowW;
            const float y       = sdlEvent.tfinger.y * mWindowH;
            const int32 control = HitTest(x, y);
            if (control < 0 || mHeld[control]) {
                return control >= 0;
            }
            for (Finger& finger : mFingers) {
                if (finger.mControl < 0) {
                    finger.mId      = sdlEvent.tfinger.fingerID;
                    finger.mControl = control;
                    PressControl(control, x, y);
                    MoveControl(finger, x, y);
                    break;
                }
            }
            return true;
        }
        case SDL_EVENT_FINGER_MOTION: {
            Finger* const finger = FindFinger(sdlEvent.tfinger.fingerID);
            if (!finger) {
                return false;
            }
            MoveControl(*finger, sdlEvent.tfinger.x * mWindowW, sdlEvent.tfinger.y * mWindowH);
            return true;
        }
        case SDL_EVENT_FINGER_UP:
        case SDL_EVENT_FINGER_CANCELED: {
            Finger* const finger = FindFinger(sdlEvent.tfinger.fingerID);
            if (!finger) {
                return false;
            }
            ReleaseControl(finger->mControl);
            *finger = Finger {};
            return true;
        }
        default:
            return false;
    }
}

void TouchControls::DrawButton(ImFont* font, int32 control, bool round) {
    ImDrawList* const list = ImGui::GetBackgroundDrawList();
    const TouchRect& rect  = mRects[control];
    const ImVec2 a(rect.mX, rect.mY);
    const ImVec2 b(rect.mX + rect.mW, rect.mY + rect.mH);
    const float rounding = round ? rect.mW * 0.5f : 2.0f * mUnit;
    const bool pressed   = mHeld[control];
    list->AddRectFilled(a, b, pressed ? kFillPressed : kFill, rounding);
    list->AddRect(a, b, kOutline, rounding, 0, std::max(1.0f, 0.4f * mUnit));
    if (control == kPause) {
        const float barW = rect.mW * 0.13f;
        const float barH = rect.mH * 0.44f;
        const float cx   = rect.mX + rect.mW * 0.5f;
        const float cy   = rect.mY + rect.mH * 0.5f;
        list->AddRectFilled(ImVec2(cx - 1.8f * barW, cy - barH * 0.5f), ImVec2(cx - 0.6f * barW, cy + barH * 0.5f), kText);
        list->AddRectFilled(ImVec2(cx + 0.6f * barW, cy - barH * 0.5f), ImVec2(cx + 1.8f * barW, cy + barH * 0.5f), kText);
        return;
    }
    const char* const label = kControls[control].mLabel;
    DrawLabel(list, font, rect, label, (label[1] == '\0' ? 7.0f : 4.0f) * mUnit);
}

void TouchControls::DrawPedal(ImFont* font, int32 control) {
    ImDrawList* const list = ImGui::GetBackgroundDrawList();
    const TouchRect& rect  = mRects[control];
    const ImVec2 a(rect.mX, rect.mY);
    const ImVec2 b(rect.mX + rect.mW, rect.mY + rect.mH);
    const float rounding = 2.5f * mUnit;
    list->AddRectFilled(a, b, kFill, rounding);
    if (mValue[control] > 0.0f) {
        const float levelY = b.y - rect.mH * mValue[control];
        list->AddRectFilled(ImVec2(a.x, levelY), b, control == kGas ? kGasLevel : kBrakeLevel, rounding);
    }
    list->AddRect(a, b, kOutline, rounding, 0, std::max(1.0f, 0.4f * mUnit));
    DrawLabel(list, font, rect, kControls[control].mLabel, 4.5f * mUnit);
}

void TouchControls::DrawSteer() {
    ImDrawList* const list = ImGui::GetBackgroundDrawList();
    const bool active      = mHeld[kSteer];
    const float cx         = active ? mSteerOriginX : mSteerRestX;
    const float cy         = active ? mSteerOriginY : mSteerRestY;
    const float trackH     = 6.0f * mUnit;
    const float knob       = 7.0f * mUnit;
    const float value      = mTilt ? ReadTilt() : mValue[kSteer];
    list->AddRectFilled(ImVec2(cx - mSteerHalf, cy - trackH * 0.5f), ImVec2(cx + mSteerHalf, cy + trackH * 0.5f), kFill, trackH * 0.5f);
    list->AddRect(ImVec2(cx - mSteerHalf, cy - trackH * 0.5f), ImVec2(cx + mSteerHalf, cy + trackH * 0.5f), kOutline, trackH * 0.5f, 0, std::max(1.0f, 0.3f * mUnit));
    list->AddLine(ImVec2(cx, cy - trackH), ImVec2(cx, cy + trackH), kOutline, std::max(1.0f, 0.3f * mUnit));
    const ImVec2 center(cx + value * mSteerHalf, cy);
    list->AddCircleFilled(center, knob, active || mTilt ? kFillPressed : kFill);
    list->AddCircle(center, knob, kOutline, 0, std::max(1.0f, 0.4f * mUnit));
}

void TouchControls::Draw(ImFont* font) {
    if (!IsVisible()) {
        return;
    }
    DrawSteer();
    DrawPedal(font, kGas);
    DrawPedal(font, kBrake);
    for (int32 control = kGearUp; control < kControlCount; ++control) {
        DrawButton(font, control, control >= kEngine);
    }
}
