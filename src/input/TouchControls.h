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
// кадра. Показывается только за рулём. Кнопки - готовые действия игры, минуя
// устройства ввода и привязки, поэтому работают вместе с любым устройством.
class TouchControls {
public:
    // Включение и руль - gControlsSettings
    void Init();
    // Раз в кадр до расчёта
    void Update();
    bool IsEnabled() const { return mEnabled; }
    // Нажато ли действие (GameAction) в этом кадре
    bool IsActionPressed(int32 action) const;
    // Руль -1..1, вправо - положительный; педали 0..1
    float GetSteer() const { return mSteer; }
    float GetThrottle() const { return mThrottle; }
    float GetBrake() const { return mBrake; }
    // Погасить действия кадра и ещё не прочитанные касания
    void ClearActions();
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
    bool mTapped[kControlCount] {};  // касание с прошлого Update
    bool mPressed[kControlCount] {}; // нажато для игры в этом кадре
    float mSteer    = 0.0f;
    float mThrottle = 0.0f;
    float mBrake    = 0.0f;
    Finger mFingers[kMaxFingers];
};

extern TouchControls gTouchControls;
