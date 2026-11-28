#pragma once
#include "core/common.h"

// Состояние видеорежима, общее для всего кода

// Биты gRenderStateFlags и GameBase::mRenderFlags; ключи секции RENDER в ini
enum : uint32 {
    kRenderPOnly           = 0x2,        // "ponly"
    kRenderFog             = 0x4,        // "fog"
    kRenderShadow          = 0x8,        // "shadow"
    kRenderPalette8        = 0x20,       // 8-битный режим (глубина 1)
    kRenderIntensity       = 0x40,       // "intensity" - освещение граней
    kRenderAntialias       = 0x80,       // "antialiasing" - второй clear за кадр
    kRenderStereo          = 0x100,      // стерео-режим окна
    kRenderZBuffer         = 0x4000,     // "zbuf"
    kRenderAlphaMirror     = 0x1000000,  // "alphamir"
    kRenderNewKeying       = 0x4000000,  // "newkeying"
    kRenderViewInRoomSpace = 0x40000000, // вид привязан к пространству комнаты
};

// Флаги рендера (копия GameBase::mRenderFlags из ini). kRenderZBuffer для порталов
// BlockRoom - "сырой" загрузочный режим
inline uint32 gRenderStateFlags = 0; // 0x702EAC
// d3d_tex_size - суммарный размер D3D-текстур (только в диагностику)
inline int32 gD3DTexSize = 0;       // 0x702EBC

inline int32 gDisplayDepthMode = 0; // 0x7208B0 - глубина kDepth* (g_dDepth)
// 0x67FCF0 / 0x67FCF4 - растяжение окна относительно размера кадра
inline int32 gXStretch = 1; // 0x67FCF0
inline int32 gYStretch = 1; // 0x67FCF4
inline int32 gDWidth   = 0; // 0x7208BC
inline int32 gDHeight  = 0; // 0x7208C0

// Во сколько раз кадр шире 4:3. Множители обзора заданы для 4:3: вертикальный
// угол от формы кадра не зависит, горизонтальный растёт вместе с шириной.
inline float GetWideScreenFactor() {
    return gDHeight > 0 ? static_cast<float>(gDWidth) * 3.0f / (static_cast<float>(gDHeight) * 4.0f) : 1.0f;
}
// 16-битный кадр в формате 565 (иначе 555)
inline int32 gSurfaceIs565 = 0;  // 0x7208CC

inline int32 gCurrentDriver = 1; // 0x720904 - индекс выбранного адаптера
// Значения gDisplayState
enum : int32 {
    kDisplayOff    = 0,
    kDisplayDevice = 2,                   // видеорежим устройства включён
};
inline int32 gDisplayState = kDisplayOff; // 0x72090C

// Прямоугольник кадра игры внутри клиентской области окна. Нулевая ширина -
// кадр совпадает с окном, пересчёт координат мыши не нужен
inline int32 gFrameViewX      = 0;
inline int32 gFrameViewY      = 0;
inline int32 gFrameViewWidth  = 0;
inline int32 gFrameViewHeight = 0;

// HWND игрового окна (ставит обработчик события Created)
inline void* ghWnd = nullptr; // 0x720940

// Имя видеоустройства (заполняет GetDeviceName; печатает RenderMenu)
inline char gDeviceName[256] = {}; // 0x720790
