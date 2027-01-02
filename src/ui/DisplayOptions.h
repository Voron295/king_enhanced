#pragma once

#include "core/GameplayValues.h"
#include "core/IntTypes.h"
#include "input/AxisSettings.h"
#include "input/FeedbackSettings.h"
#include "platform/Window.h"

#include <string>
#include <vector>

struct HudSettings;

// Подписи и списки настроек вывода: общие у окна выбора при старте и окна
// настроек графики в паузе

struct DisplayLabels {
    const char* mMonitor;
    const char* mMode;
    const char* mWindowed;
    const char* mVsync;
    const char* mDeferred;
    const char* mNoLod;
    const char* mHide;
    const char* mPlay;
    const char* mExit;
    const char* mMonitorSize;
    const char* mGameMenu;
    const char* mPrimary;
    const char* mRepository;
    const char* mShadows;
    const char* mReflections;
    const char* mLevels[5];
    const char* mSsr;
    const char* mAfterRestart;
    const char* mAfterRestartShort;
    const char* mVsyncShort;
    const char* mNoLodShort;
    const char* mSsrShort;
    const char* mPaint;
    const char* mDetail;
    const char* mQuality;
    const char* mBack;
    const char* mGraphicsTab;
    const char* mGameplayTab;
    const char* mOriginalValues;
    const char* mDefaultValues;
    // Подписи вкладки "Геймплей" берутся английские (GameplayRow), когда шрифт без кириллицы
    bool mEnglish;
    const char* mInterfaceTab;
    const char* mHudGroup;
    const char* mMapGroup;
    const char* mTopBarScale;
    const char* mTopBarScaleTip;
    const char* mSideScale;
    const char* mSideScaleTip;
    const char* mBottomScale;
    const char* mBottomScaleTip;
    const char* mMapSize;
    const char* mMapSizeTip;
    const char* mMinimapSize;
    const char* mMinimapSizeTip;
    const char* mMapLineScale;
    const char* mMapLineScaleTip;
    const char* mMapIconScale;
    const char* mMapIconScaleTip;
    const char* mControlsTab;
    const char* mSteerResponse;
    const char* mSteerResponseTip;
    const char* mSteerResponses[static_cast<size_t>(AxisSettings::SteerResponse::Count)];
    const char* mFeedbackGroup;
    const char* mFeedbackStrength;
    const char* mFeedbackStrengthTip;
    const char* mFeedbackWheel;
    const char* mFeedbackWheelTip;
    const char* mFeedbackSlip;
    const char* mFeedbackSlipTip;
    const char* mFeedbackRoad;
    const char* mFeedbackRoadTip;
    const char* mFeedbackImpacts;
    const char* mFeedbackImpactsTip;
    const char* mAdaptiveTriggers;
    const char* mAdaptiveTriggersTip;
    const char* mGasWall;
    const char* mGasWallTip;
    const char* mGasWallForce;
    const char* mGasWallForceTip;
    const char* mBrakeResistance;
    const char* mBrakeResistanceTip;
    const char* mDeadZoneGroup;
    const char* mStickDeadZone;
    const char* mStickDeadZoneTip;
    const char* mTriggerDeadZone;
    const char* mTriggerDeadZoneTip;
    const char* mWheelDeadZone;
    const char* mWheelDeadZoneTip;
    const char* mPedalDeadZone;
    const char* mPedalDeadZoneTip;
};

extern const DisplayLabels kDisplayLabelsRussian;
// Подписи без кириллицы, если шрифт с ней не загрузился
extern const DisplayLabels kDisplayLabelsEnglish;

// Строки списка мониторов: номер, размер, пометка основного
std::vector<std::string> MakeMonitorItems(const std::vector<platform::MonitorInfo>& monitors, const DisplayLabels& labels);
// Строки уровней теней и отражений: выкл и четыре набора качества
std::vector<std::string> MakeLevelItems(const DisplayLabels& labels);

// Список разрешений монитора: его размер, режимы, режим из настроек графики игры
struct DisplayModeList {
    std::vector<Size> mModes;
    std::vector<std::string> mItems;
};
// Заполнить список; возврат - строка, совпадающая с выбором frameSize, width x height
int32 FillDisplayModes(const platform::MonitorInfo& monitor, const DisplayLabels& labels, platform::DisplayFrameSize frameSize, int32 width, int32 height, DisplayModeList& list);
// То же по уже перечисленным режимам монитора: перечисление у ОС занимает сотни мс
int32 FillDisplayModes(const std::vector<Size>& modes, const platform::MonitorInfo& monitor, const DisplayLabels& labels, platform::DisplayFrameSize frameSize, int32 width, int32 height, DisplayModeList& list);
// Выбор по строке списка
void ReadDisplayMode(const DisplayModeList& list, int32 index, platform::DisplayFrameSize& frameSize, int32& width, int32& height);

// Подсказка к последнему элементу с переносом строк по ширине экрана imgui
void ItemTooltip(const char* text);

// true - выбрана другая строка
bool DisplayCombo(const char* id, const std::vector<std::string>& items, int32& selected);

// Вкладка "Геймплей" окна настроек: колонка шириной width от текущей позиции курсора; text рисует
// подпись; true - значение изменено
bool DrawGameplayOptions(const DisplayLabels& labels, GameplayValues& values, float width, void (*text)(const char*));

// Вкладка "Интерфейс" окна настроек (HudSettings)
struct InterfaceValues {
    double topBarScale  = 1.0;
    double sideScale    = 1.0;
    double bottomScale  = 1.0;
    double mapLineScale = 1.0;
    double mapIconScale = 1.0;
    double mapSize      = 1.0;
    double minimapSize  = 1.0;

    bool operator==(const InterfaceValues&) const = default;
};
InterfaceValues ReadInterfaceValues(const HudSettings& settings);
void WriteInterfaceValues(const InterfaceValues& values, HudSettings& settings);
// Колонка шириной width, как у DrawGameplayOptions; sideScaleMax и bottomScaleMax - пределы
// поправок боковых панелей и строки сообщений на кадре заезда. true - значение изменено
bool DrawInterfaceOptions(const DisplayLabels& labels, InterfaceValues& values, double sideScaleMax, double bottomScaleMax, float width, void (*text)(const char*));

// Вкладка "Управление" окна настроек, колонка - как у DrawGameplayOptions
bool DrawControlsOptions(const DisplayLabels& labels, FeedbackSettings& feedback, AxisSettings& axes, float width, void (*text)(const char*));
