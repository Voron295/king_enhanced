#pragma once
#include "core/common.h"
#include "graphics/CpuSurface.h"
#include "graphics/rhi/Device.h"

#include <cstdio>

struct RGB;
struct SurfaceLock;

// Доступ к памяти кадра игры
enum class FrameAccess : uint8 {
    // Кадр сцены переносится в память кадра; синхронно ждёт видеокарту
    Read,
    // Память кадра после UnlockFrame рисуется поверх кадра сцены
    Write,
};

// Устройство поверх rhi::Device: окно и видеорежим, память кадра игры, вывод
// кадра. Целями и проходами кадра владеет FrameRenderer, поверхностями - SurfaceStore
class GraphicsDevice {
public:
    // --- кадр ---
    // Вывести кадр на экран
    void PresentFrame();
    // Игра дорисовала кадр: до вывода в нём только курсор, кадр можно снимать
    void MarkFrameComplete();
    // false - вывод кадра без ожидания обновления экрана
    void SetPresentVsync(bool enabled) { mPresentVsync = enabled; }
    // Память кадра игры в её формате пикселя; false - кадра нет
    bool LockFrame(SurfaceLock* lock, FrameAccess access);
    void UnlockFrame();
    // Аппаратная палитра 8-битного режима: записи [0, count)
    void SetPaletteColors(const RGB* colors, uint32 count);
    // Кадр в файл PNG, 24 бита на пиксель; false - кадра нет или запись не удалась
    bool WritePhotoPng(FILE* file);

    // --- видеорежим ---
    void ActivateDisplay(int flags);
    void ChangeDisplayMode(uint32 width, uint32 height, int depth, int flags);
    // Переключить полноэкранный и оконный вывод без смены режима игры; false - не поддержано
    bool ToggleFullscreen();
    bool IsWindowed() const { return mWindowed; }
    // Оконный или полноэкранный вывод на мониторе gDisplaySettings без смены режима игры
    void ApplyWindowSettings(bool windowed);
    void Shutdown();

private:
    bool CreateDevice();
    void RevealWindow();
    void ApplyWindowMode();
    void ResizeFrame();
    bool PrepareBackBuffer();
    void UpdateFrameView();

    void UploadFrame();
    void DrawFrameToScene();
    void ReadSceneToFrame();

    rhi::Device* mDevice {};
    bool mPresentVsync = true;

    // Память кадра, переведённая в BGRA
    rhi::Texture mFrameTexture;

    uint32 mWindowWidth {};
    uint32 mWindowHeight {};
    int32 mActiveFlags {};
    bool mFrameWritePending {};
    // Кадр игры в её формате пикселя: 1 байт - индекс палитры, 2 - 565, 4 - BGRX
    CpuSurface mFrame;
    uint32 mPalette[256] {};

    bool mWindowed {};
    // Стартовый выбор окна применён; дальше окно переключает игрок
    bool mWindowModeChosen {};
    // Размер кадра, под который выставлено окно в оконном режиме
    int32 mWindowFrameWidth {};
    int32 mWindowFrameHeight {};
    // Окно создаётся скрытым от вывода на экран и открывается при включении видеорежима
    bool mWindowRevealed {};
};

extern GraphicsDevice gGraphicsDevice;
