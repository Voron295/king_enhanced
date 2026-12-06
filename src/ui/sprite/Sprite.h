#pragma once
#include "core/DoubleLinkedNode.h"
#include "math/Rect.h"
#include "ui/sprite/SpriteData.h"

class Font;
class Texture;
class Mask;
class GfxSurface;

// 0x64DC84
class Sprite : public DoubleLinkedNode {
public:
    enum State {
        StateDefault,
        StateHover,
        StateActive,
        StatePressed,
        StateDisabled,
        StateUnknown,

        StateEnumSize
    };

    // Биты mFlags. Оформление рисует первый подходящий бит заливки/картинки
    // и отдельно рамку
    enum : int {
        kDrawFillTranslucent  = 0x1,
        kDrawFill             = 0x2,
        kDrawTexture          = 0x4,
        kDrawMask             = 0x8,
        kDrawFrame            = 0x100,
        kDrawFrameTranslucent = 0x200,
        kDrawFrameAny         = kDrawFrame | kDrawFrameTranslucent,
        kTextAlignLeft        = 0x1000,
        kTextAlignRight       = 0x2000,
        kNotFocusable         = 0x10000,
        // Наведение мыши не делает спрайт активным
        kNoHoverActivate = 0x40000000,
        // Поле ввода очищается при первом введённом символе
        kClearOnFirstInput = static_cast<int>(0x80000000u),
    };

    // Биты mStateFlags; младшие два бита - индекс в mSpriteData
    enum : int {
        kStateFocused   = 0x1,
        kStateActive    = 0x2, // нажат, отмечен или выбран
        kStateMouseDown = 0x4,
        kStateIndexMask = kStateFocused | kStateActive,
    };

    // Биты результата ProcessEvent/KeyPressed поверх id спрайта или кода клавиши
    enum : int {
        kEventReleasedOutside = 0x2000,
        kEventPressed         = 0x4000,
        kEventHandled         = 0x8000,
    };

protected:
    char* mText;
    Font* mFont1;
    Font* mFont2;
    // Рисовать спрайт даже при mIsDisabled; взводит только конструктор SpriteScroll
    int mDrawWhenDisabled {};
    int mSpriteId {-1};
    int mFlags;

public:
    int mCapturedMouse {};
    int mIsDisabled {};

    static SpriteData gDefaultStateDataTmp;
    static SpriteData gDefaultStateDataTmp2;
    static SpriteData gDefaultStateDataTmp3;
    static SpriteData gDefaultStateDataTmp4;
    static SpriteData gDefaultStateDataTmp5;
    static SpriteData gDefaultStateDataTmp6;
    static SpriteData gDefaultStateDataTmp7;

public:
    Rect mRect;
    // Отступ содержимого от всех рёбер прямоугольника (0 или 1): 1 у спрайтов с рамкой
    // (mFlags & kDrawFrameAny), рамка - один пиксель
    int mFrameInset {};
    // Высота, съеденная содержимым сверху: SpriteScroll::RebuildLayout накапливает в нём высоту
    // многострочного заголовка и смещает вниз всех детей
    int mContentTopOffset {};
    SpriteData mSpriteData[State::StateEnumSize];
    // Биты kState*, они же индекс в mSpriteData[]: mSpriteData[mStateFlags & kStateIndexMask]
    int mStateFlags {};

public:
    Sprite(const char* text, int flags);
    ~Sprite();

    bool IsDisabled() const { return mIsDisabled; }
    const char* GetText() const { return mText; }
    int GetSpriteId() const { return mSpriteId; }
    void SetSpriteId(int id) { mSpriteId = id; }
    int GetFlags() const { return mFlags; }
    void SetFlags(int f) { mFlags = f; }

    virtual void UpdateRect();
    virtual int AreCoordsOn(int x, int y);
    // Покадровая логика спрайта; идёт до отрисовки и только в кадрах, где экран обновляется
    virtual void UpdateState() {}
    virtual int Draw(GfxSurface* a2, int x, int y, bool ignoreDisabled);

    virtual int ProcessEvent(int eventId, int x, int y) { return eventId; }
    virtual int HitTest(int x, int y) { return 0; }
    virtual int KeyPressed(int keyId, int flags) { return keyId; }

    virtual int IsContainer() { return 0; }

    virtual int Unknown5() { return 1; }
    virtual int RenderMenu(GfxSurface* data) { return 1; }

    static Sprite* CreateRoundButton(const char* texture, int id, int x, int y);
    static Sprite* CreateButtonAtPos(const char* texture, int id, int x, int y);
    static Sprite* CreateSmallButton(const char* texture, int id, int x, int y, bool isActive);
    static Sprite* CreateControls(const char* text);
};

extern Font* gMenuFont;
extern Font* gMenuFont2;

// Спрайт, захвативший мышь (нажатие произошло на нем)
extern Sprite* gCapturedSprite;
extern int gCaptureOffsetX;
extern int gCaptureOffsetY;

// Текущие координаты курсора: пишутся в ProcessInput (kEvMouseMove, клик), читаются при захвате спрайта
extern int gCursorX;
extern int gCursorY;

// 0x5BD6A0 - рисует оформление одного состояния спрайта в rect, ветку выбирают флаги
// (Sprite::mFlags). Границы rect включаются: рамка идёт по крайним столбцам и строкам
void DrawSpriteState(GfxSurface* surface, Rect* rect, int flags, SpriteData state);

// Захватывает мышь спрайтом: запоминает спрайт и смещение точки нажатия
void SetCapturedSprite(Sprite* sprite, int x, int y);
// Освобождает захват мыши
void ClearCapturedSprite();
