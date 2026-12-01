#include "debug/DebugPanel.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/CabViewSettings.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "third_party/imgui/imgui.h"

#include <cmath>

namespace {

constexpr double kRadToDeg = 57.29577951308232;

// Угол пирамиды шириной size на единице расстояния
double PyramidAngle(double size) {
    return 2.0 * std::atan(size * 0.5) * kRadToDeg;
}

} // namespace

void DrawCameraSection() {
    ImGui::SeparatorText("Обзор из кабины");
    if (gXpyramid >= 0.0) {
        const double height = gXpyramid * 0.75;
        // Горизонтальный угол - по форме окна вида под полосой приборов
        const GfxSurface* const view = gTheGame ? gTheGame->pGraphicsData : nullptr;
        const double aspect          = view && view->mHeight > 0 ? static_cast<double>(view->mWidth) / view->mHeight : 4.0 / 3.0 * GetWideScreenFactor();
        ImGui::Text("Сейчас: xpyramid %.2f, по вертикали %.0f гр, по горизонтали %.0f гр", gXpyramid, PyramidAngle(height), PyramidAngle(height * aspect));
    } else {
        ImGui::TextDisabled("Обзор кабины ещё не задан: войди в вид из кабины");
    }
    gCabViewSettings.DrawUi();
    ImGui::TextDisabled("Обзор меняют клавиши \"камера ближе/дальше\" в виде из кабины (Home/End)");
}
