#include "graphics/frame/ViewRecorder.h"

#include <cassert>

ViewRecorder gViewRecorder;

bool ViewRecorder::Init(rhi::Device* device) {
    return mScene.Init(device, &mCommands, this);
}

void ViewRecorder::Shutdown() {
    mCommands.Reset();
    mScene.Shutdown();
}

Renderer& ViewRecorder::Begin(const OffscreenView& view) {
    assert(mCommands.GetCommands().IsEmpty());
    mView = view;
    mScene.CopyState(gScene3D);
    mRenderer.SetOverlaySurface(gRenderer.GetOverlaySurface());
    if (gRenderer.mCurrentGameModule) {
        mRenderer.SetupFromGameModule(gRenderer.mCurrentGameModule);
    }
    return mRenderer;
}

void ViewRecorder::End() {
    mScene.FlushBatch();
    gFrameRenderer.DrawRecordedView(mView, mCommands);
}

// Кадр сжимается в участок цели
bool ViewRecorder::Bind3D(const Rect* viewport) {
    const Rect region   = mView.GetArea();
    const uint32 width  = static_cast<uint32>(region.right - region.left);
    const uint32 height = static_cast<uint32>(region.bottom - region.top);
    rhi::Viewport out;
    out.mX      = static_cast<float>(region.left);
    out.mY      = static_cast<float>(region.top);
    out.mWidth  = static_cast<float>(width);
    out.mHeight = static_cast<float>(height);
    // Вьюпорт рендерера - окно 3D кадра (под панелью интерфейса); вид, заполняющий
    // цель, иначе получил бы сверху пустую полосу. Тени вьюпорт учитывают в выборке
    if (viewport && !mView.mFill) {
        const float scaleX = static_cast<float>(width) / static_cast<float>(gFrameRenderer.GetWidth());
        const float scaleY = static_cast<float>(height) / static_cast<float>(gFrameRenderer.GetHeight());
        out.mX += static_cast<float>(static_cast<uint32>(viewport->left)) * scaleX;
        out.mY += static_cast<float>(static_cast<uint32>(viewport->top)) * scaleY;
        out.mWidth  = static_cast<float>(static_cast<uint32>(viewport->right - viewport->left)) * scaleX;
        out.mHeight = static_cast<float>(static_cast<uint32>(viewport->bottom - viewport->top)) * scaleY;
    }
    mCommands.SetViewport(out);
    return true;
}
