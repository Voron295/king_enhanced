#pragma once
#include "SpriteText.h"

// Кнопка-переключатель с двумя состояниями (вкл/выкл).
// Состояние хранится в kStateActive, kStateMouseDown - "нажата мышью".
// При переключении возвращает из обработчиков id | kEventHandled:
// mSpriteId - если включили, mSpriteId + 1 - если выключили.
//
// 0x64DCB8
class SpriteCheckbox : public SpriteText {
public:
    SpriteCheckbox(const char* text, int flags, int id)
        : SpriteText(text, flags, id) {
    }

    int ProcessEvent(int eventId, int x, int y) override;
    int KeyPressed(int keyId, int flags) override;

    bool IsChecked() const { return (mStateFlags & kStateActive) != 0; }

    // Создает чекбокс из текстур texture_p/_a/_pp/_ap/_ph.txr в позиции (x, y)
    static SpriteCheckbox* Create(const char* texture, int id, int x, int y, bool checked);
};
