#include "MainMenuElement.h"

#include "MainMenu.h"
#include "core/GameApp.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"

#include <cmath>

MainMenuElement::MainMenuElement(ScreenElement* src, Rect rect, int flags, Font* font1, Font* font2)
    : Menu(src, rect, flags, font1, font2) {
}

// 0x51B510. Радиальный хит-тест круглого главного меню:
// движение мыши (kEvMouseMove) вне круга R=240 вокруг центра (400, 327)
// перенаправляется в MainMenu::ProcessEvents.
int MainMenuElement::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);

    if (data->id == platform::kEvMouseMove) {
        // Знак после возведения в квадрат не важен
        int dx = data->x - 400;
        int dy = data->y - 327;
        if (sqrt((double)(dx * dx + dy * dy)) > 240.0) {
            return gMenuMain->ProcessEvents(data);
        }
    }

    if (!ScreenSprite::ProcessEvents(data) && static_cast<ScreenElement*>(this) == gGameApp.mInputScreen && data->id != platform::kEvMouseMove) {
        return gMenuMain->ProcessEvents(data);
    }
    return 1;
}
