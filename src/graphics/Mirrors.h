#pragma once
#include "game/core/SceneElement.h"
#include "game/world/GameViews.h"
#include "game/world/RoomRenderParams.h"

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

    // Подготовка бокового зеркала
    void PrepareRender() override;
    // Подготовка зеркала прохода sidePass (иначе верхнего): раскладка, описание вида, сбор слоёв
    void PrepareMirror(bool sidePass);
    // 0x595230 - кадр бокового зеркала со стороны взгляда: вид в подпрямоугольнике сцены, рамка
    void Render() override;
    // Кадр верхнего зеркала, если он подготовлен; frame - его рамка
    bool RenderTop(MirrorFrame* frame);
    // 0x5951E0 - события уходят игре
    int ProcessEvents(void* controllerData) override;

private:
    enum class Pass : uint8 {
        None,
        Side,
        Top,
    };

    // Раскладка зеркала прохода sidePass (иначе верхнего): параметры вида, комната,
    // прямоугольник. false - зеркала в этом кадре нет
    bool PrepareView(MirrorFrame* frame, bool sidePass);
    void RenderView(GameView view, const MirrorFrame& frame);

    Pass mPrepared {};
    MirrorFrame mFrame;
};

// 0x6F6A64 - верхнее зеркало включено; переключает клавиша kActionTv в
// TaskTvCameraMonitor::OnPostCamera.
inline int32 gTopMirrorOn = 0;
