#pragma once
#include "core/DoubleLinkedNode.h"
#include "game/core/MenuMouse.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "math/Rect.h"

class ScreenElement : public DoubleLinkedNode {
public:
    GfxSurface* pGraphicsData {};
    enum : int32 {
        kScreenPresent = 0x1, // ClearDevice и SwapBuffers работают с поверхностью
        kScreenVisible = 0x2, // Render в кадре и попадание мыши
        kScreenShown   = kScreenPresent | kScreenVisible,
        kScreenCursor  = 0x4, // поверх кадра рисуется курсор элемента
        // Список модулей SceneElement чужой: деструктор только забывает его
        kScreenForeignModules = 0x8,
        // Привязка подокна к корневой поверхности при её пересоздании: Pin - край
        // прижимается к нулю, Stretch - подокно растягивается на всю сторону
        kScreenPinLeft       = 0x10,
        kScreenStretchWidth  = 0x20,
        kScreenPinTop        = 0x40,
        kScreenStretchHeight = 0x80,
        kScreenFillParent    = kScreenPinLeft | kScreenStretchWidth | kScreenPinTop | kScreenStretchHeight,
    };
    int bFlags {kScreenShown};
    double drawTime {};
    double unkTime {};
    double setupTime {};
    MenuMouse* cursor2 {};
    MenuMouse* cursor {};

    ScreenElement(uint16 width, uint16 height, uint16 depth, int flags);
    ScreenElement(ScreenElement* src, Rect* clipRect, int flags);

    virtual ~ScreenElement();

    virtual int GetWidth();
    virtual int GetHeight();
    virtual int GetDepth();
    // слот 8: снять биты kScreenShown
    virtual void SetActive();
    // слот 9: взвести активность и сделать элемент главным экраном приложения;
    // возврат - прежний главный экран
    virtual void Preload();
    // слот 10: пересоздать поверхность (корневой экран) либо подокно корневой
    virtual void InitGraphicsData(int width, int height, int depth, int flags);
    // слот 11: подокно корневой поверхности по rect, затем слот 15
    virtual void InitGraphicsRect(Rect rect);
    // Расчёт кадра экрана: кадр приложения зовёт его у всех видимых экранов до отрисовки
    virtual void Update() {}
    // Подготовка кадра трёхмерного вида: кадр приложения зовёт её у всех видимых видов до
    // отрисовки первого
    virtual void PrepareRender() {}
    virtual void Render();
    virtual int ProcessEvents(void* controllerData);
    // слот 14: вход оконного события (ControllerData*); база отдаёт его в слот 13
    virtual int Draw(void* controllerData);
    virtual int SetupViewport();
    // слот 16 - блок отладочной статистики профайлера на target со строки y;
    // возвращает следующую строку
    virtual int DrawProfilerStats(ScreenElement* target, int y) { return y; }
    // Слот 17; в цепочке TheGame переопределяется (сброс уровня)
    virtual int EndLevel() { return 0; }
    // Элемент рисует трёхмерный вид: кадр рисует такие элементы до 2D
    virtual bool IsSceneView() const { return false; }

    void SetCursors(MenuMouse* pCursor) { cursor = cursor2 = pCursor; }

    // 0x5D8580 - очистить устройство цветом mode, если взведён kScreenPresent и mode >= 0
    void ClearDevice(int mode);

    // 0x5D8840 - при kScreenPresent настроить viewport и
    // перевернуть (flip) поверхность графических данных
    void SwapBuffers();

    // 0x5D8540 - окно элемента (GfxSurface::GetWindowRect)
    Rect GetWinRect();

    static Rect DefaultPos;
};
