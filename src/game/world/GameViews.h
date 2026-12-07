#pragma once
#include "graphics/frame/FrameRenderer.h"

// Трёхмерные виды кадра игры в порядке рисования
enum class GameView : uint8 {
    Main,
    MirrorSide,
    Cab,
    MirrorTop,
};

// area - область кадра, которую занимает вид со своей целью
inline FrameViewDesc DescribeGameView(GameView view, const Rect* area = nullptr) {
    FrameViewDesc desc;
    desc.mLabel = static_cast<uint8>(view);
    switch (view) {
        case GameView::Main:
            desc.mPrimary = true;
            break;
        case GameView::MirrorSide:
            break;
        case GameView::Cab:
            // Кабина рисуется поверх всех видов в цели сцены, после стекла - без глубины
            desc.mDepthExpendable = true;
            break;
        case GameView::MirrorTop:
            desc.mOwnTarget = true;
            desc.mArea      = *area;
            break;
    }
    return desc;
}
