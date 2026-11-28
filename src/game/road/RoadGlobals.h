#pragma once
#include "game/road/Road.h" // dRoad, dNode

#include <string.h>
#include <vector>

// Глобальные векторы модели дорожной сети. Пишет только загрузчик
// Way::LoadAllFiles, остальной дорожный код читает и индексирует. Индексация -
// строго в границах: mRoadId/mNodeId == -1 проверяется до обращения.
inline std::vector<dRoad*> gRoads; // 0x68CF58
inline std::vector<dNode*> gNodes; // 0x68CF20

// 0x66C730 - бегущий CRC-32 (seed -1) всех .way: заполняет crc32File,
// сбрасывает LoadAllFiles; ридер сейва сверяет по нему дорожную сеть
inline uint32 gWayCrc = 0xFFFFFFFF;

// Каталог-префикс дорожных ресурсов (std::vector<char> без завершающего NUL, всегда
// с '\' на конце). Пишет загрузчик мира TheGame_LoadResourcesFromPath, читает
// Way::LoadAllFiles (дописывает "*.way" и имена файлов).
inline std::vector<char> gWayDirPrefix; // 0x68BAE8

// Линейный поиск узла по имени; возвращает last, если не нашлось. Совпадение:
// имя узла непустое, указатель не null, strcmp == 0. name == nullptr роняет strcmp.
inline dNode** FindRoadNodeByName(dNode** first, dNode** last, const char* name) {
    for (; first != last; ++first) {
        const char* s = (*first)->mName.data();
        if (!(*first)->mName.empty() && s && strcmp(s, name) == 0) {
            break;
        }
    }
    return first;
}
