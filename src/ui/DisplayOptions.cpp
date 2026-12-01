#include "ui/DisplayOptions.h"

#include "game/tasks/viewer/CameraSettings.h"
#include "game/vehicle/TrafficSettings.h"
#include "third_party/imgui/imgui.h"
#include "ui/hud/HudSettings.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

const DisplayLabels kDisplayLabelsRussian = {
    "Монитор:",
    "Разрешение:",
    "В окне",
    "Вертикальная синхронизация",
    "Улучшенная графика",
    "Без LOD (модели всегда в полной детализации)",
    "Больше не показывать (Shift при запуске - показать)",
    "Играть",
    "Выход",
    "Как у монитора (%d x %d)",
    "Из настроек графики игры",
    " (основной)",
    "Исходный код и новости проекта",
    "Тени:",
    "Отражения:",
    {"Выкл", "Низко", "Средне", "Высоко", "Ультра"},
    "Отражения по экрану (SSR)",
    "применится после перезапуска",
    "после перезапуска",
    "Верт. синхронизация",
    "Без LOD",
    "SSR",
    "Отражения на машинах",
    "Детализация",
    "Качество графики",
    "Назад",
    "Графика",
    "Геймплей",
    "Отставание камеры",
    "Насколько внешняя камера отстаёт от машины: 0 - жёстко за машиной, больше - плавнее и дальше. В оригинале 0.85",
    "Поворот камеры",
    "Скорость поворота внешней камеры клавишами, радиан в секунду. В оригинале 1.05 (60 градусов в секунду)",
    "Глаз в высокой кабине на месте водителя",
    "У высоких кабин вид из кабины - с высоты водителя из техданных машины. Выключено - как в оригинале: глаз опущен до 1 м ниже, вид слишком низкий",
    "Зум в кабине приближает и саму кабину",
    "Клавиши зума в кабине (Home и End) приближают и отдаляют кабину вместе с миром за стеклом, пределы шире. Выключено - как в оригинале: зум меняет только мир за стеклом",
    "Как в оригинале",
    "По умолчанию",
    "Трафик переходит на полную физику с 150 м",
    "Машины трафика переходят на полную физику в 150 м от игрока, а не в 80 м, как в оригинале: переход не виден, машины меньше дёргаются и реже едут задом",
    "Камера охватывает автопоезд",
    "С полуприцепом внешняя камера отходит за его конец и поднимается над крышей: дорогу впереди видно поверх прицепа. Выключено - как в оригинале: камера над серединой прицепа",
    "Плотность трафика",
    "Во сколько раз больше попутных машин может ездить вокруг игрока и во сколько раз чаще они появляются. 1 - как в оригинале. Частота появления меняется со следующей загрузки игры",
    "Ролик о лицензиях один раз",
    "Ролик, который идёт, когда за победу в соревновании выдают лицензии, показывается только в первый раз за прохождение. Выключено - как в оригинале: при каждой выдаче, с паузой на перезагрузку сцены после него",
    "Дым из-под шин при заносе и буксовании",
    "Шины дымят, когда колесо скользит по асфальту: в заносе, при развороте на месте, при пробуксовке и блокировке. Выключено - как в оригинале: дым только у передних колёс при нажатом на ходу тормозе, скользят они или нет",
    "Интерфейс",
    "HUD",
    "Карта",
    "Верхняя строка приборов",
    "Размер верхней строки приборов в заезде. 100% - автоматически: на экранах выше 1200 точек строка растёт вместе с экраном, на остальных - как в оригинале. Изображение начинается под строкой. Строка, которой не хватает ширины экрана, складывается, как в оригинале на 1024x768 и меньше",
    "Боковые панели и меню",
    "Размер боковых панелей, панелей F1-F3 и меню заезда (пауза, сохранение, заправка, сервис, радио). 100% - автоматически: панели растянуты на высоту экрана под верхней строкой. Больше - панели и меню крупнее: левые у левого края, правые у правого, по высоте - по середине экрана под строкой, верх и низ их фона уходят за край. Предел зависит от экрана: панели не крупнее, чем в оригинале на 640x480 (на 1920x1080 - 165%, на 1920x1200 и больше - 265%)",
    "Строка сообщений внизу",
    "Размер строки сообщений внизу экрана (подсказки, круги, ожидание игроков в сети). 100% - автоматически: на экранах шире 1600 точек строка во всю ширину, на остальных - как в оригинале. Больше - строка крупнее, у нижнего края по центру, края её фона уходят за край. Предел зависит от экрана: строка не крупнее, чем в оригинале на 640x480 (на 1920x1080 - 250%)",
    "Размер карты",
    "Размер полной карты. 100% - вписана в экран, меньше - карта в левом верхнем углу и закрывает меньше дороги",
    "Размер мини-карты",
    "Размер рамки мини-карты. Масштаб дорог в ней не меняется: видно больше или меньше окрестностей",
    "Толщина линий",
    "Толщина дорог и рамки на карте. 100% - автоматически: на экранах выше 1200 точек линии растут вместе с экраном",
    "Иконки и подписи",
    "Размер иконок и подписей на карте. 100% - автоматически: на экранах выше 1200 точек они растут вместе с экраном",
};

const DisplayLabels kDisplayLabelsEnglish = {
    "Monitor:",
    "Resolution:",
    "Windowed",
    "Vertical sync",
    "Enhanced graphics",
    "No LOD (models always at full detail)",
    "Do not show again (hold Shift at startup to show)",
    "Play",
    "Exit",
    "Monitor size (%d x %d)",
    "From game graphics settings",
    " (primary)",
    "Source code and project news",
    "Shadows:",
    "Reflections:",
    {"Off", "Low", "Medium", "High", "Ultra"},
    "Screen space reflections (SSR)",
    "applies after restart",
    "after restart",
    "V-sync",
    "No LOD",
    "SSR",
    "Reflections on vehicles",
    "Detail",
    "Graphics quality",
    "Back",
    "Graphics",
    "Gameplay",
    "Camera lag",
    "How far the chase camera lags behind the vehicle: 0 - rigidly behind, more - smoother and farther. Original: 0.85",
    "Camera turn",
    "Chase camera turn speed with keys, radians per second. Original: 1.05 (60 degrees per second)",
    "Driver eye height in tall cabs",
    "In tall cabs the cab view is at the driver eye height from vehicle data. Off - as in the original: the eye is lowered by up to 1 m",
    "Cab zoom also zooms the cab",
    "Zoom keys in the cab (Home and End) zoom the cab together with the world outside, with wider limits. Off - as in the original: zoom changes only the world outside",
    "As in original",
    "Defaults",
    "Traffic switches to full physics at 150 m",
    "Traffic vehicles switch to full physics 150 m from the player instead of 80 m as in the original: the switch is out of sight, less jerking and reversing",
    "Chase camera frames the whole rig",
    "With a semitrailer the chase camera moves back past its end and rises over its roof: the road ahead shows over the trailer. Off - as in the original: the camera sits over the middle of the trailer",
    "Traffic density",
    "How many times more traffic vehicles may drive around the player and how many times more often they appear. 1 - as in the original. The spawn rate changes from the next game load",
    "Licence movie only once",
    "The movie played when a competition win grants licences is shown only the first time in a playthrough. Off - as in the original: at every grant, with a pause to reload the scene after it",
    "Tyre smoke in slides and wheelspin",
    "Tyres smoke when a wheel slides on asphalt: in a slide, a donut, wheelspin or a locked wheel. Off - as in the original: smoke only at the front wheels while braking on the move, sliding or not",
    "Interface",
    "HUD",
    "Map",
    "Top instrument bar",
    "Size of the top instrument bar in a race. 100% - automatic: on screens taller than 1200 pixels the bar grows with the screen, otherwise as in the original. The 3D view starts below the bar. A bar too wide for the screen folds up the way the original does at 1024x768 and below",
    "Side panels and menus",
    "Size of the side panels, F1-F3 panels and race menus (pause, save, refuelling, service, radio). 100% - automatic: the panels fill the screen height below the top bar. Larger - the panels and menus grow: left ones stay at the left edge, right ones at the right, vertically centred below the bar, the top and bottom of their backgrounds go off screen. The limit depends on the screen: the panels are never larger than in the original at 640x480 (165% at 1920x1080, 265% at 1920x1200 and above)",
    "Bottom message line",
    "Size of the message line at the bottom of the screen (hints, laps, waiting for network players). 100% - automatic: on screens wider than 1600 pixels the line spans the full width, otherwise as in the original. Larger - the line grows, centred at the bottom edge, the ends of its background go off screen. The limit depends on the screen: the line is never larger than in the original at 640x480 (250% at 1920x1080)",
    "Map size",
    "Size of the full map. 100% - fits the screen, smaller - the map stays in the top left corner and covers less of the road",
    "Minimap size",
    "Size of the minimap frame. The scale of the roads in it does not change: more or less of the surroundings is visible",
    "Line width",
    "Width of the roads and the frame on the map. 100% - automatic: on screens taller than 1200 pixels the lines grow with the screen",
    "Icons and labels",
    "Size of the icons and labels on the map. 100% - automatic: on screens taller than 1200 pixels they grow with the screen",
};

std::vector<std::string> MakeMonitorItems(const std::vector<platform::MonitorInfo>& monitors, const DisplayLabels& labels) {
    std::vector<std::string> items;
    for (size_t i = 0; i < monitors.size(); ++i) {
        char text[96];
        snprintf(text, sizeof(text), "%d: %d x %d%s", static_cast<int32>(i) + 1, monitors[i].rect.Width(), monitors[i].rect.Height(), monitors[i].primary ? labels.mPrimary : "");
        items.push_back(text);
    }
    return items;
}

std::vector<std::string> MakeLevelItems(const DisplayLabels& labels) {
    std::vector<std::string> items;
    for (const char* level : labels.mLevels) {
        items.push_back(level);
    }
    return items;
}

int32 FillDisplayModes(const platform::MonitorInfo& monitor, const DisplayLabels& labels, platform::DisplayFrameSize frameSize, int32 width, int32 height, DisplayModeList& list) {
    return FillDisplayModes(platform::EnumerateDisplayModes(monitor), monitor, labels, frameSize, width, height, list);
}

int32 FillDisplayModes(const std::vector<Size>& modes, const platform::MonitorInfo& monitor, const DisplayLabels& labels, platform::DisplayFrameSize frameSize, int32 width, int32 height, DisplayModeList& list) {
    list.mModes = modes;
    list.mItems.clear();

    char text[96];
    snprintf(text, sizeof(text), labels.mMonitorSize, monitor.rect.Width(), monitor.rect.Height());
    list.mItems.push_back(text);
    int32 selected = 0;
    for (size_t i = 0; i < list.mModes.size(); ++i) {
        snprintf(text, sizeof(text), "%d x %d", list.mModes[i].width, list.mModes[i].height);
        list.mItems.push_back(text);
        if (frameSize == platform::DisplayFrameSize::Custom && list.mModes[i].width == width && list.mModes[i].height == height) {
            selected = static_cast<int32>(i) + 1;
        }
    }
    list.mItems.push_back(labels.mGameMenu);
    if (frameSize == platform::DisplayFrameSize::GameMenu) {
        selected = static_cast<int32>(list.mModes.size()) + 1;
    }
    return selected;
}

void ReadDisplayMode(const DisplayModeList& list, int32 index, platform::DisplayFrameSize& frameSize, int32& width, int32& height) {
    frameSize = platform::DisplayFrameSize::Monitor;
    width     = 0;
    height    = 0;
    if (index >= 1 && static_cast<size_t>(index) <= list.mModes.size()) {
        frameSize = platform::DisplayFrameSize::Custom;
        width     = list.mModes[static_cast<size_t>(index) - 1].width;
        height    = list.mModes[static_cast<size_t>(index) - 1].height;
    } else if (index > 0) {
        frameSize = platform::DisplayFrameSize::GameMenu;
    }
}

bool DisplayCombo(const char* id, const std::vector<std::string>& items, int32& selected) {
    bool changed = false;
    if (ImGui::BeginCombo(id, items[static_cast<size_t>(selected)].c_str())) {
        for (size_t i = 0; i < items.size(); ++i) {
            const bool current = static_cast<int32>(i) == selected;
            if (ImGui::Selectable(items[i].c_str(), current)) {
                changed  = !current;
                selected = static_cast<int32>(i);
            }
            if (current) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    return changed;
}

void ItemTooltip(const char* text) {
    if (!ImGui::BeginItemTooltip()) {
        return;
    }
    // Тултип не выходит за экран imgui: в окне при запуске экран - само небольшое окно
    const float padding = ImGui::GetStyle().WindowPadding.x * 2.0f;
    const float wrap    = std::min(ImGui::GetFontSize() * 24.0f, ImGui::GetIO().DisplaySize.x - padding * 2.0f);
    ImGui::PushTextWrapPos(std::max(wrap, ImGui::GetFontSize() * 8.0f));
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
}

namespace {

float GameplayLabelsWidth(const DisplayLabels& labels) {
    return std::max({ImGui::CalcTextSize(labels.mChaseSmoothing).x, ImGui::CalcTextSize(labels.mChaseRotate).x, ImGui::CalcTextSize(labels.mTrafficDensity).x}) + ImGui::GetStyle().ItemSpacing.x * 2.0f;
}

float CheckboxWidth(const char* label) {
    return ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x + ImGui::CalcTextSize(label).x;
}

} // namespace

float GameplayOptionsWidth(const DisplayLabels& labels, float sliderWidth) {
    return std::max({GameplayLabelsWidth(labels) + sliderWidth, CheckboxWidth(labels.mHighCabinEye), CheckboxWidth(labels.mCabZoom), CheckboxWidth(labels.mEarlyTraffic), CheckboxWidth(labels.mTrailerFraming), CheckboxWidth(labels.mLicenceMovieOnce), CheckboxWidth(labels.mTyreSmoke)});
}

bool DrawGameplayOptions(const DisplayLabels& labels, GameplayValues& values, float width, void (*text)(const char*)) {
    const float startX     = ImGui::GetCursorPosX();
    const float fieldX     = startX + GameplayLabelsWidth(labels);
    const float fieldWidth = std::max(startX + width - fieldX, ImGui::GetFontSize() * 4.0f);
    bool changed           = false;
    float lag              = static_cast<float>(values.chaseSmoothing);
    ImGui::AlignTextToFramePadding();
    text(labels.mChaseSmoothing);
    ItemTooltip(labels.mChaseSmoothingTip);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(fieldWidth);
    if (ImGui::SliderFloat("##chaseSmoothing", &lag, 0.0f, 0.95f, "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
        values.chaseSmoothing = lag;
        changed               = true;
    }
    ItemTooltip(labels.mChaseSmoothingTip);
    float turn = static_cast<float>(values.chaseRotateSpeed);
    ImGui::AlignTextToFramePadding();
    text(labels.mChaseRotate);
    ItemTooltip(labels.mChaseRotateTip);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(fieldWidth);
    if (ImGui::SliderFloat("##chaseRotate", &turn, 0.1f, 3.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
        values.chaseRotateSpeed = turn;
        changed                 = true;
    }
    ItemTooltip(labels.mChaseRotateTip);
    ImGui::SetCursorPosX(fieldX);
    if (ImGui::Button(labels.mOriginalValues)) {
        values.chaseSmoothing   = CameraSettings::kOriginalChaseSmoothing;
        values.chaseRotateSpeed = CameraSettings::kOriginalChaseRotateSpeed;
        changed                 = true;
    }
    ImGui::SameLine();
    if (ImGui::Button(labels.mDefaultValues)) {
        const CameraSettings defaults {};
        values.chaseSmoothing   = defaults.chaseSmoothing;
        values.chaseRotateSpeed = defaults.chaseRotateSpeed;
        changed                 = true;
    }
    ImGui::Spacing();
    // Подпись флажка рисует text: у текста флажка imgui тени нет
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##highCabinEye", &values.highCabinEye)) {
        changed = true;
    }
    ItemTooltip(labels.mHighCabinEyeTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mHighCabinEye);
    ItemTooltip(labels.mHighCabinEyeTip);
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##cabZoom", &values.cabZoom)) {
        changed = true;
    }
    ItemTooltip(labels.mCabZoomTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mCabZoom);
    ItemTooltip(labels.mCabZoomTip);
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##earlyTraffic", &values.earlyTraffic)) {
        changed = true;
    }
    ItemTooltip(labels.mEarlyTrafficTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mEarlyTraffic);
    ItemTooltip(labels.mEarlyTrafficTip);
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##trailerFraming", &values.trailerFraming)) {
        changed = true;
    }
    ItemTooltip(labels.mTrailerFramingTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mTrailerFraming);
    ItemTooltip(labels.mTrailerFramingTip);
    float trafficDensityValue = static_cast<float>(values.trafficDensity);
    ImGui::SetCursorPosX(startX);
    ImGui::AlignTextToFramePadding();
    text(labels.mTrafficDensity);
    ItemTooltip(labels.mTrafficDensityTip);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(fieldWidth);
    if (ImGui::SliderFloat("##trafficDensity", &trafficDensityValue, static_cast<float>(TrafficSettings::kMinDensity), static_cast<float>(TrafficSettings::kMaxDensity), "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
        values.trafficDensity = trafficDensityValue;
        changed               = true;
    }
    ItemTooltip(labels.mTrafficDensityTip);
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##licenceMovieOnce", &values.licenceMovieOnce)) {
        changed = true;
    }
    ItemTooltip(labels.mLicenceMovieOnceTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mLicenceMovieOnce);
    ItemTooltip(labels.mLicenceMovieOnceTip);
    ImGui::SetCursorPosX(startX);
    if (ImGui::Checkbox("##tyreSmoke", &values.tyreSmoke)) {
        changed = true;
    }
    ItemTooltip(labels.mTyreSmokeTip);
    ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
    ImGui::AlignTextToFramePadding();
    text(labels.mTyreSmoke);
    ItemTooltip(labels.mTyreSmokeTip);
    return changed;
}

namespace {

// Шаг ползунков масштаба в процентах: каждое изменение в заезде пересобирает раскладку HUD
constexpr int32 kScaleStep = 5;

int32 ScaleToPercent(double scale) {
    return static_cast<int32>(std::lround(scale * 100.0));
}

float InterfaceLabelsWidth(const DisplayLabels& labels) {
    const float widest = std::max({ImGui::CalcTextSize(labels.mTopBarScale).x, ImGui::CalcTextSize(labels.mSideScale).x, ImGui::CalcTextSize(labels.mBottomScale).x, ImGui::CalcTextSize(labels.mMapLineScale).x, ImGui::CalcTextSize(labels.mMapIconScale).x, ImGui::CalcTextSize(labels.mMapSize).x, ImGui::CalcTextSize(labels.mMinimapSize).x});
    return widest + ImGui::GetStyle().ItemSpacing.x * 2.0f;
}

// Заголовок группы с линией до правого края колонки
void DrawGroupTitle(const char* title, float startX, float width, void (*text)(const char*)) {
    ImGui::AlignTextToFramePadding();
    text(title);
    const float gap   = ImGui::GetStyle().ItemSpacing.x;
    const ImVec2 min  = ImGui::GetItemRectMin();
    const ImVec2 max  = ImGui::GetItemRectMax();
    const float y     = std::floor((min.y + max.y) * 0.5f);
    const float right = ImGui::GetWindowPos().x - ImGui::GetScrollX() + startX + width;
    if (right > max.x + gap) {
        ImGui::GetWindowDrawList()->AddLine(ImVec2(max.x + gap, y), ImVec2(right, y), ImGui::GetColorU32(ImGuiCol_Separator));
    }
}

bool DrawScaleSlider(const char* id, const char* label, const char* tip, double& value, double min, double max, float fieldX, float fieldWidth, void (*text)(const char*)) {
    int32 percent = ScaleToPercent(value);
    ImGui::AlignTextToFramePadding();
    text(label);
    ItemTooltip(tip);
    ImGui::SameLine(fieldX);
    ImGui::SetNextItemWidth(fieldWidth);
    bool changed = false;
    // Верхний предел может быть не на шаге: ползунок доходит до последнего шага под ним
    const int32 maxPercent = static_cast<int32>(std::floor(max * 100.0 + 1e-6)) / kScaleStep * kScaleStep;
    if (ImGui::SliderInt(id, &percent, ScaleToPercent(min), maxPercent, "%d%%", ImGuiSliderFlags_AlwaysClamp)) {
        percent = (percent + kScaleStep / 2) / kScaleStep * kScaleStep;
        if (percent != ScaleToPercent(value)) {
            value   = percent / 100.0;
            changed = true;
        }
    }
    ItemTooltip(tip);
    return changed;
}

} // namespace

InterfaceValues ReadInterfaceValues(const HudSettings& settings) {
    return {
        .topBarScale  = settings.topBarScale,
        .sideScale    = settings.sideScale,
        .bottomScale  = settings.bottomScale,
        .mapLineScale = settings.mapLineScale,
        .mapIconScale = settings.mapIconScale,
        .mapSize      = settings.mapSize,
        .minimapSize  = settings.minimapSize,
    };
}

void WriteInterfaceValues(const InterfaceValues& values, HudSettings& settings) {
    settings.topBarScale  = values.topBarScale;
    settings.sideScale    = values.sideScale;
    settings.bottomScale  = values.bottomScale;
    settings.mapLineScale = values.mapLineScale;
    settings.mapIconScale = values.mapIconScale;
    settings.mapSize      = values.mapSize;
    settings.minimapSize  = values.minimapSize;
}

float InterfaceOptionsWidth(const DisplayLabels& labels, float sliderWidth) {
    return InterfaceLabelsWidth(labels) + sliderWidth;
}

bool DrawInterfaceOptions(const DisplayLabels& labels, InterfaceValues& values, double sideScaleMax, double bottomScaleMax, float width, void (*text)(const char*)) {
    const float startX     = ImGui::GetCursorPosX();
    const float fieldX     = startX + InterfaceLabelsWidth(labels);
    const float fieldWidth = std::max(startX + width - fieldX, ImGui::GetFontSize() * 4.0f);
    DrawGroupTitle(labels.mHudGroup, startX, width, text);
    bool changed = DrawScaleSlider("##topBarScale", labels.mTopBarScale, labels.mTopBarScaleTip, values.topBarScale, HudSettings::kTopBarScaleMin, HudSettings::kTopBarScaleMax, fieldX, fieldWidth, text);
    changed      = DrawScaleSlider("##sideScale", labels.mSideScale, labels.mSideScaleTip, values.sideScale, HudSettings::kSideScaleMin, sideScaleMax, fieldX, fieldWidth, text) || changed;
    changed      = DrawScaleSlider("##bottomScale", labels.mBottomScale, labels.mBottomScaleTip, values.bottomScale, HudSettings::kBottomScaleMin, bottomScaleMax, fieldX, fieldWidth, text) || changed;
    ImGui::Spacing();
    DrawGroupTitle(labels.mMapGroup, startX, width, text);
    changed = DrawScaleSlider("##mapSize", labels.mMapSize, labels.mMapSizeTip, values.mapSize, HudSettings::kMapSizeMin, HudSettings::kMapSizeMax, fieldX, fieldWidth, text) || changed;
    changed = DrawScaleSlider("##minimapSize", labels.mMinimapSize, labels.mMinimapSizeTip, values.minimapSize, HudSettings::kMinimapSizeMin, HudSettings::kMinimapSizeMax, fieldX, fieldWidth, text) || changed;
    changed = DrawScaleSlider("##mapLineScale", labels.mMapLineScale, labels.mMapLineScaleTip, values.mapLineScale, HudSettings::kMapLineScaleMin, HudSettings::kMapLineScaleMax, fieldX, fieldWidth, text) || changed;
    changed = DrawScaleSlider("##mapIconScale", labels.mMapIconScale, labels.mMapIconScaleTip, values.mapIconScale, HudSettings::kMapIconScaleMin, HudSettings::kMapIconScaleMax, fieldX, fieldWidth, text) || changed;
    ImGui::Spacing();
    ImGui::SetCursorPosX(fieldX);
    if (ImGui::Button(labels.mDefaultValues)) {
        const InterfaceValues defaults = ReadInterfaceValues(HudSettings {});
        changed                        = changed || values != defaults;
        values                         = defaults;
    }
    return changed;
}
