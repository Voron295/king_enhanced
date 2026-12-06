#pragma once
#include "core/common.h"

class CfbStream;

// 0x50C420 - миниатюра кадра в поток сохранёнки: 100-байтовый заголовок (размер, дата и
// время), затем width x height индексов палитры уровня. Источник - задний буфер либо
// кадр на момент открытия меню паузы (useFrozenScreenshot); каждый пиксель - среднее четырёх соседних
// 16-битных пикселей с шагом (размер экрана - 2) / размер миниатюры.
void WriteSaveThumbnail(CfbStream* stream, int32 width, int32 height, int32 useFrozenScreenshot);

// 0x56CD20 - превью реплея: составной файл "<имя>.mvp" с потоком "cont", в котором миниатюра
// 72x54 текущего кадра.
void WriteReplayPreviewMvp(const char* recordName);
