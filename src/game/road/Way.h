#pragma once
#include "core/common.h"
#include "game/road/WayRoom.h"
#include "game/road/WaySegmentRecord.h"
#include "math/dVector3.h"

#include <cstdio>
#include <list>
#include <vector>

// Парсер .way-файла. Строит временную in-memory модель Way, которую потребляет
// Way::LoadAllFiles: пер-комнатный проход создаёт настоящие dRoom/dRoadSegment/
// dNode из этих записей. Way - локал LoadAllFiles: ctor кладёт в список комнат
// "$$$DefaultRoom", парсер наполняет, dtor рушит.
//
// Формат (RIFF-подобный чанк: 4-байт тип + 4-байт size; offset = ftell
// после заголовка; блоки выровнены до dword):
//   WTWR -> { MNAM имя модуля, GDAT }        (либо GDAT в корне)
//   GDAT -> GROM (комната)
//   GROM -> { RNAM имя, блоки-сегменты }
//   сегмент = RSEG -> { ATTR, VDAT, WDTH, RTEN }  или
//             RNOD (узел-анкер) -> { NNAM, POSN, ORTN, FLAG }

// Верхнеуровневый загрузчик одного .way.
class Way {
public:
    std::vector<char> mModuleName; // MNAM
    std::vector<char> mRouteName;  // ctor пишет "DEFAULT_ROUTE"
    std::list<WayRoom> mRooms;     // комнаты в порядке файла; первая -
                                   // "$$$DefaultRoom" из ctor'а

    // 0x4889B0 - комната "$$$DefaultRoom" + mRouteName = "DEFAULT_ROUTE".
    Way();
    // 0x489440 - разбор всего файла. Возврат 0.
    int LoadFromFile(FILE* File);
    // 0x489940 - fopen(rb)/LoadFromFile/fclose; -1 при !fopen.
    int LoadFromFilename(char* filename);

private:
    // GROM-обработчик обеих веток LoadFromFile: читает
    // заголовок блока; если GROM - RNAM + вставка комнаты + цикл сегментов;
    // затем seek на следующий блок.
    void ReadGromEntry(FILE* File);
};

// 0x406750 - прочитать все .way каталога gWayDirPrefix. Возврат (счётчик)
// вызывателем игнорируется.
uint32 Way_LoadAllFiles();
