#include "game/road/WayRegistry.h"

#include <string.h>

// Глобальные реестры; индекс элемента - его mId.
static std::vector<dRoom*> gRooms;          // 0x68D0F8
static std::vector<WayModule*> gWayModules; // 0x68D0E8

// Доступ к реестру комнат.
dRoom* GetRoom(int index) {
    return gRooms[index];
}

int RoomCount() {
    return (int)gRooms.size();
}

WayModule* GetWayModule(int index) {
    return gWayModules[index];
}

int WayModuleCount() {
    return (int)gWayModules.size();
}

// Сброс реестров.
void DeleteAllRooms() {
    for (dRoom* room : gRooms) {
        delete room;
    }
    gRooms.clear();
}

void DeleteAllWayModules() {
    for (WayModule* module : gWayModules) {
        delete module;
    }
    gWayModules.clear();
}

dRoom* GetOrCreateDRoom(const char* name) {
    for (dRoom* room : gRooms) {
        if (!room->mName.empty() && strcmp(room->mName.data(), name) == 0) {
            return room;
        }
    }
    dRoom* room = new dRoom(name);
    gRooms.push_back(room);
    return room;
}

WayModule* GetOrCreateWayModule(const char* name) {
    for (WayModule* module : gWayModules) {
        if (!module->mName.empty() && strcmp(module->mName.data(), name) == 0) {
            return module;
        }
    }
    WayModule* module = new WayModule(name);
    gWayModules.push_back(module);
    return module;
}
