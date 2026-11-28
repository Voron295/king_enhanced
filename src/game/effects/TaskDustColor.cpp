#include "game/effects/TaskDustColor.h"

#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/GfxSurface.h"

TaskDustColor* gTaskDustColor = nullptr; // 0x6F6A94

namespace {

// Множители трёх триплетов - точные целые; промежуточное double даёт тот же результат,
// что и extended, без лишнего округления до float
inline uint8 ScaleChannel(float brightness, double factor) {
    // Усечение к нулю, в байт палитры уходит младший байт
    return static_cast<uint8>(static_cast<int32>(static_cast<double>(brightness) * factor));
}

} // namespace

// 0x59DA80
TaskDustColor::TaskDustColor(TheGame* game)
    : Task(kTaskIdEffects, "DustColor") {
    mTheGame = game;
}

// 0x59D990 - перекраска трёх слотов палитры под освещение суток
// Зелёный слота 253 не пересчитывается: туда идёт байт слота 252 (численно то же самое)
void TaskDustColor::Process() {
    const float b = GetDaylightBrightness();

    RGB* c        = &mTheGame->pGraphicsData->GetPalette()->mColors[kDustColorSlot0];
    c->r          = ScaleChannel(b, 189.0);
    const uint8 g = ScaleChannel(b, 164.0);
    c->g          = g;
    c->b          = ScaleChannel(b, 109.0);

    c    = &mTheGame->pGraphicsData->GetPalette()->mColors[kDustColorSlot1];
    c->r = ScaleChannel(b, 179.0);
    c->g = g; // байт слота 252
    c->b = ScaleChannel(b, 134.0);

    c    = &mTheGame->pGraphicsData->GetPalette()->mColors[kDustColorSlot2];
    c->r = ScaleChannel(b, 178.0);
    c->g = ScaleChannel(b, 152.0);
    c->b = ScaleChannel(b, 106.0);

    AddNodeToManager(1); // перепланирование на следующий кадр
}

// 0x59DA80 - идемпотентно: повторный вызов при живом gTaskDustColor ничего не делает
void InitTaskDustColor(TheGame* game) {
    if (gTaskDustColor) {
        return;
    }

    TaskDustColor* const task = new TaskDustColor(game);
    gTaskDustColor            = task;
    gTheGamePtr->mTaskManager.Add(task);
    gTaskDustColor->Activate(1);
}

// 0x4B88A0 - базовые цвета трёх слотов без освещения: 252 = (189,164,109),
// 253 = (179,164,134), 254 = (178,152,106) - совпадают с множителями Process
void SetDustPaletteBaseColors() {
    RGB* c = &gTheGamePtr->pGraphicsData->GetPalette()->mColors[kDustColorSlot0];
    c->r   = 189;
    c->g   = 164;
    c->b   = 109;

    c    = &gTheGamePtr->pGraphicsData->GetPalette()->mColors[kDustColorSlot1];
    c->r = 179;
    c->g = 164;
    c->b = 134;

    c    = &gTheGamePtr->pGraphicsData->GetPalette()->mColors[kDustColorSlot2];
    c->r = 178;
    c->g = 152;
    c->b = 106;
}
