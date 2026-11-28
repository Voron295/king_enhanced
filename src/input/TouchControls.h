#pragma once
#include "core/IntTypes.h"

struct ImFont;
struct SDL_Sensor;

// Прямоугольник экранного управления в координатах окна
struct TouchRect {
    float mX = 0.0f;
    float mY = 0.0f;
    float mW = 0.0f;
    float mH = 0.0f;

    bool Contains(float x, float y, float margin) const {
        return x >= mX - margin && x < mX + mW + margin && y >= mY - margin && y < mY + mH + margin;
    }
};

// Экранное управление для сенсорного экрана: руль, педали и кнопки поверх
// кадра. Игре оно видно виртуальным геймпадом platform::kVirtualPadName с его
// раскладкой привязок; показывается только за рулём, когда этот геймпад -
// выбранное устройство ввода.
class TouchControls {
public:
    // truck.ini [CONTROLS]: touch=0|1 (по умолчанию включено только на
    // Android), steer=touch|tilt. Зовётся до перечисления джойстиков.
    void Init();
    // Раз в кадр до опроса устройства ввода
    void Update();
    // event - SDL_Event; true - событие забрало экранное управление
    bool HandleEvent(const void* event);
    // Видно ли управление сейчас (условие проверяется заново)
    bool IsVisible() const;
    // Внутри кадра imgui
    void Draw(ImFont* font);

private:
    enum Control : int32 {
        kSteer,
        kGas,
        kBrake,
        kGearUp,
        kGearDown,
        kHandbrake,
        kHorn,
        kEngine,
        kLights,
        kWiper,
        kTrailer,
        kPager,
        kMap,
        kCamera,
        kBuy,
        kSell,
        kPause,
        kControlCount,
    };

    struct Finger {
        uint64 mId     = 0;
        int32 mControl = -1;
    };
    static constexpr int32 kMaxFingers = 10;

    void UpdateLayout();
    void ReleaseAll();
    void PushState();
    int32 HitTest(float x, float y) const;
    Finger* FindFinger(uint64 id);
    void PressControl(int32 control, float x, float y);
    void MoveControl(Finger& finger, float x, float y);
    void ReleaseControl(int32 control);
    bool HandleMouse(const void* event);
    float ReadTilt() const;
    void DrawButton(ImFont* font, int32 control, bool round);
    void DrawPedal(ImFont* font, int32 control);
    void DrawSteer();

    bool mEnabled       = false;
    bool mTilt          = false;
    bool mWasVisible    = false;
    bool mSwallowMouse  = false;
    SDL_Sensor* mSensor = nullptr;

    float mWindowW = 0.0f;
    float mWindowH = 0.0f;
    float mUnit    = 1.0f;
    TouchRect mRects[kControlCount];
    float mSteerRestX   = 0.0f;
    float mSteerRestY   = 0.0f;
    float mSteerOriginX = 0.0f;
    float mSteerOriginY = 0.0f;
    float mSteerHalf    = 1.0f;

    float mValue[kControlCount] {};
    bool mHeld[kControlCount] {};
    uint8 mTapFrames[kControlCount] {};
    Finger mFingers[kMaxFingers];
};

extern TouchControls gTouchControls;
