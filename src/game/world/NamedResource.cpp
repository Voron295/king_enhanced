#include "game/world/NamedResource.h"

void* NamedResource::operator new(size_t) {
    return gResourcePool.New();
}

void NamedResource::operator delete(void* ptr) {
    gResourcePool.Free(static_cast<NamedResource*>(ptr));
}

// 0x5D2810
NamedResource::NamedResource(const char* name) {
    mName = new char[strlen(name) + 1];
    strcpy(mName, name);
}

// 0x5D28C0
NamedResource::~NamedResource() {
    delete[] mName;
}
