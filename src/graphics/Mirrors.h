#pragma once
#include "game/core/SceneElement.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/frame/FrameRenderer.h"

class Mask;
class Room;

// Зеркало кадра: рамка и её позиция в кадре, машина - легковая
struct MirrorFrame {
    Mask* mMask {};
    int32 mX {};
    int32 mY {};
    int32 mIsCar {};
    // Масштаб рамки на экране: кабина при зуме
    float mScale {1.0f};
};

// 0x6509F8 - экран зеркал заднего вида (vtable) со своей копией параметров рендера сцены.
// Единственный экземпляр строит MirrorObj::Init.
class Mirrors : public SceneElement {
private:
    RoomRenderParams mOwnIniParams; // 0x220 - сюда смотрит mIniParams

public:
    // 0x595050
    Mirrors(ScreenElement* screen, Rect* rect, Room* room);

    // 0x595230 - кадр бокового зеркала со стороны взгляда: вид в подпрямоугольнике сцены, рамка,
    // возврат вида кабины
    void ProcessRender() override;
    // Выбор зеркала на кадр (при gMirrorSidePass == 0 верхнего, иначе бокового) и
    // все записи состояния: параметры, поза ТВ-камеры, комната, прямоугольник.
    // false - зеркала в этом кадре нет
    bool PrepareView(MirrorFrame* frame);
    // Вид зеркала; возврат - прежний признак вида кабины для RestoreCabView
    int32 RenderView(FrameView view, const MirrorFrame& frame);
    void RestoreCabView(int32 savedCabView);
    // 0x5951E0 - события уходят игре
    int ProcessEvents(void* controllerData) override;
};

// 0x6F6A64 - верхнее зеркало включено; переключает клавиша kActionTv в
// TaskTvCameraMonitor::OnPostCamera.
inline int32 gTopMirrorOn = 0;
