#pragma once
#include "core/common.h"

// Стат-счётчики и профайлер кадра.

// Счётчик граней: сбрасывается на каждый .b3d (Face::mGlobalId) и в
// BeginRenderPass, инкремент в draw-путях
inline int32 gFacesCount = 0; // 0x72008C

// Суммарное число протестированных convex-граней запросов коллизий;
// EndRenderPass копирует снимок в Renderer::mColFacesTested
inline int32 gColFacesTested = 0; // 0x702E94

// Аккумуляторы таймингов кадра (мс): сброс в старте Process, накопление
// рендером по ходу кадра, чтение в конце (*0.001 -> поля профайлера)
inline double gFacesTimeAcc  = 0.0; // 0x71F818
inline double gSceneTimeAcc  = 0.0; // 0x71F828
inline double gRasterTimeAcc = 0.0; // 0x720040

// Стат-счётчики кадра: сброс в BeginRenderPass, инкремент в draw-путях,
// печать в статистике кадра GameBase::ProcessKeyEvent ("faces : %ld tex %ld gou %ld")
inline int32 gTextureCount = 0; // 0x720090
inline int32 gGouraudCount = 0; // 0x720094
// Счётчик нарисованных за кадр масок
inline int32 gMasksCount = 0; // 0x720098
inline int32 gRastrCount = 0; // 0x72009C
// Счётчик отрисованных пикселей (сброс в начале кадра BeginFrame)
inline uint32 gPixelsCount = 0; // 0x702EB0

// Счётчик отладочных "тест-инфо" за кадр: DrawFrame обнуляет, инкрементит BlockBase
inline int32 gTestInfoCount = 0; // 0x720740

// ini RENDER/showfacemode (отладочная раскраска граней)
inline int32 gShowFaceMode = 0; // 0x721790
