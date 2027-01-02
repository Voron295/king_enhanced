#pragma once
#include "Sprite.h"

// 0x64DC50
class SpriteContainer : public Sprite {
protected:
    Sprite* mChildren {};
    Sprite* mActive {};

public:
    SpriteContainer(const char* name, int flags);
    ~SpriteContainer() override;

    Sprite* GetChildren() const { return mChildren; }
    Sprite* GetActive() const { return mActive; }
    Sprite* GetChildOnCoords(int x, int y);
    // Рекурсивно найти дочерний спрайт по id (спускается в под-контейнеры)
    Sprite* GetChildById(int id);

    void AddChild(Sprite* child, Sprite* after = nullptr);
    void SetChildActive(Sprite* child);
    // Сброс активного элемента и захвата мыши без callback - для отпускания залипшего меню-капчура
    void ResetSelection() {
        mActive        = nullptr;
        mCapturedMouse = 0;
    }

    // Задает SpriteData состояния StateDisabled дочернему элементу childIndex
    void SetChildDisabledData(const SpriteData* data, int childIndex);
    void SplitChildrenToCols(int columns, int xOffset, int yOffset);
    void RecalculatePos();
    void ShiftX(int offset);
    void ShiftY(int offset);

    // 0x5BDC10 - пересчёт собственного прямоугольника по содержимому (текстура, маска или текст
    // первого SpriteData) и расширение до объединённых границ детей; ShiftX/ShiftY/SplitChildrenToCols
    // зовут его напрямую в конце
    void RecalcBoundsFromContent();

    // overrides
    void UpdateRect() override;
    int AreCoordsOn(int x, int y) override;
    void UpdateState() override;
    int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled) override;
    int ProcessEvent(int eventId, int x, int y) override;
    int HitTest(int x, int y) override;
    int KeyPressed(int keyId, int flags) override;

    int IsContainer() override { return 1; }
};

// 0x702F5C - последний спрайт под курсором (hover-подсветка меню)
extern Sprite* gMenuHoverSprite;

// 0x702F6C - callback "мышь навелась/ушла с элемента меню" (озвучка, подсветка); результат
// не читается. Смена активного при клике и навигации - gSetActiveSpriteCb
using MenuHoverCb = int (*)(SpriteContainer*, Sprite*);
extern MenuHoverCb gSetMenuActiveCb;
