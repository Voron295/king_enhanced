#pragma once
#include "core/common.h"

// 0x5DD050 - создать главное окно. Полноэкранный режим - окно без рамки размером в экран игры;
// оконный - рамка с заголовком и иконкой игры, окно скрыто до центрирования
void CreateGameWindow();

// Сторона рамки для AdjustWindow
enum : int32 {
    kFrameLeft   = 1,
    kFrameRight  = 2,
    kFrameTop    = 3,
    kFrameBottom = 4,
};

// 0x5D8490 - поправка размера окна на рамку: kFrameRight - вся добавка по ширине, kFrameBottom -
// по высоте, kFrameLeft/kFrameTop - ноль
int32 AdjustWindow(int32 part);

// 0x5ACA80 - поставить системный курсор в координаты кадра игры. Возврат 0,
// если окна нет или курсор не переставился.
int32 WinSetCursorPosition(int32 x, int32 y);

// 0x72179C - поток, который крутит кадры: запоминается на первом тике таймера окна
extern uint32 gFrameThreadId;
