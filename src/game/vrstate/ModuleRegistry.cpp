#include "game/vrstate/ModuleRegistry.h"

#include "core/Log.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "io/CfbStream.h"

#include <cstdio>
#include <cstring>
#include <string>

// 0x5E4A70 - обнулить весь реестр
ModuleRegistry* ModuleRegistry::Init() {
    memset(mClassBlocks, 0, sizeof(mClassBlocks));
    mMemBudget = 0;
    mLoadCb    = nullptr;
    mUnloadCb  = nullptr;
    memset(mBuckets, 0, sizeof(mBuckets));
    return this;
}

// 0x5E4D80 - снести всё содержимое (блоки экземпляров и узлы модулей)
void ModuleRegistry::Destroy() {
    for (int c = 0; c < 400; ++c) {
        if (mClassBlocks[c]) {
            for (int i = 0; i < 500; ++i) {
                VrStateObj* rec = mClassBlocks[c][i];
                delete rec;
            }
            delete[] mClassBlocks[c];
            mClassBlocks[c] = nullptr;
        }
    }
    for (int b = 0; b < 100; ++b) {
        VrStateMod* node = mBuckets[b];
        while (node) {
            VrStateMod* next = static_cast<VrStateMod*>(node->mNext);
            node->Remove();
            delete node;
            node = next;
        }
        mBuckets[b] = nullptr;
    }
}

// 0x5E4CB0 - очистка под переиспользование: Destroy и сброс callback
ModuleRegistry* ModuleRegistry::Clear() {
    gTexOpCounter = 0;
    for (int c = 0; c < 400; ++c) {
        if (mClassBlocks[c]) {
            for (int i = 0; i < 500; ++i) {
                VrStateObj* rec = mClassBlocks[c][i];
                if (rec) {
                    delete rec;
                    mClassBlocks[c][i] = nullptr;
                }
            }
            delete[] mClassBlocks[c];
            mClassBlocks[c] = nullptr;
        }
    }
    for (int b = 0; b < 100; ++b) {
        VrStateMod* node = mBuckets[b];
        if (node) {
            while (node) {
                VrStateMod* next = static_cast<VrStateMod*>(node->mNext);
                node->ClearRecords();
                node->Remove();
                delete node;
                node = next;
            }
            mBuckets[b] = nullptr;
        }
    }
    mLoadCb   = nullptr;
    mUnloadCb = nullptr;
    return this;
}

// 0x5E4E40 - найти модуль по 2-символьному имени (хэш = sum(chars) % 100)
VrStateMod* ModuleRegistry::FindByName(const char* name) {
    if (!name) {
        return nullptr;
    }
    int hash = 0;
    for (const char* p = name; *p; ++p) {
        hash += static_cast<uint8>(*p);
    }
    VrStateMod* node = mBuckets[hash % 100];
    if (node) {
        while (strcmp(name, node->mName)) {
            if (!node->mNext) {
                return nullptr;
            }
            node = static_cast<VrStateMod*>(node->mNext);
        }
    }
    return node;
}

// 0x5E52F0 - запись по id (class*1000 + obj). Порог класса - "> 400", а не ">= 400":
// id вида 400xxx читает mClassBlocks[400], то есть первое слово mBuckets
VrStateObj* ModuleRegistry::GetById(int32 id) {
    if (id < 0) {
        return nullptr;
    }
    int slot = id % VrStateObj::kIdClassStride;
    if (id / VrStateObj::kIdClassStride > 400) {
        return nullptr;
    }
    VrStateObj** block = mClassBlocks[id / VrStateObj::kIdClassStride];
    if (!block) {
        return nullptr;
    }
    if (slot < 500) {
        return block[slot];
    }
    return nullptr;
}

// 0x5E5050 - лениво выделить блок из 500 слотов под класс
int ModuleRegistry::AllocClassBlock(int32 classIndex) {
    if (classIndex >= 400) {
        LogError("Index of class(anmobj) too large", nullptr);
    }
    if (mClassBlocks[classIndex]) {
        return 0;
    }
    mClassBlocks[classIndex] = new VrStateObj*[500];
    for (int i = 0; i < 500; ++i) {
        mClassBlocks[classIndex][i] = nullptr;
    }
    return 1;
}

// 0x5E50B0 - создать запись под id и связать её с модулем по имени
int ModuleRegistry::CreateById(int32 id, char* name) {
    int cls  = id / VrStateObj::kIdClassStride;
    int slot = id % VrStateObj::kIdClassStride;
    if (cls >= 400) {
        LogError("Index of class(anmobj) too large", nullptr);
    }
    if (!mClassBlocks[cls]) {
        return -1;
    }
    if (slot >= 500) {
        char buf[16];
        sprintf(buf, " n=%d", id);
        LogError("Index of obj(anmobj) too large", buf);
    }
    if (mClassBlocks[cls][slot]) {
        return -2;
    }
    VrStateObj* rec         = new VrStateObj(id);
    mClassBlocks[cls][slot] = rec;
    BindObjByName(name, rec);
    return rec->mState;
}

// 0x5E5190 - удалить запись по id (освободить дескриптор и сам объект)
int ModuleRegistry::RemoveById(int32 id) {
    int cls  = id / VrStateObj::kIdClassStride;
    int slot = id % VrStateObj::kIdClassStride;
    if (cls >= 400) {
        LogError("Index of class(anmobj) too large(1)", nullptr);
    }
    if (!mClassBlocks[cls]) {
        return -1;
    }
    if (slot >= 500) {
        LogError("Index of obj(anmobj) too large(1)", nullptr);
    }
    VrStateObj* rec = mClassBlocks[cls][slot];
    if (rec) {
        delete rec;
        mClassBlocks[cls][slot] = nullptr;
    }
    return 3;
}

// 0x5E5230 - записать дескриптор экземпляра по id и перепривязать к модулю
int ModuleRegistry::SetObjData(int32 id, char* moduleName, uint32 size, const void* data) {
    if (id < 0) {
        return -1;
    }
    VrStateObj** block = mClassBlocks[id / VrStateObj::kIdClassStride];
    if (!block) {
        return -1;
    }
    VrStateObj* rec = block[id % VrStateObj::kIdClassStride];
    if (!rec) {
        return -1;
    }
    if (rec->mPayload) {
        operator delete(rec->mPayload);
    }
    rec->mPayloadSize = size;
    // mPayload - сырой байтовый блоб, скалярные operator new/delete
    rec->mPayload = size ? operator new(size) : nullptr;
    rec->mSpawned = nullptr;
    memcpy(rec->mPayload, data, size);
    rec->mState = VrStateObj::kStateDeferred;
    return BindObjByName(moduleName, rec);
}

// 0x5E53A0 - привязать запись к модулю по имени (создав модуль при отсутствии)
int ModuleRegistry::BindObjByName(char* moduleName, VrStateObj* rec) {
    if (!rec) {
        return -1;
    }
    if (rec->mModule) {
        rec->mModule->DetachObj(rec);
    }
    if (!moduleName) {
        return -1;
    }
    VrStateMod* mod = FindByName(moduleName);
    if (!mod) {
        AddModule(moduleName);
        mod = FindByName(moduleName);
        if (!mod) {
            char buf[84];
            sprintf(buf, "Can not to create vrStateMod for %s", moduleName);
            LogError(buf, nullptr);
        }
    }
    return mod->AttachObj(rec);
}

// 0x5E5440 - привязать запись и синхронизировать её загруженность с модулем
int ModuleRegistry::BindAndSyncObj(char* moduleName, VrStateObj* rec, int hardUnload) {
    if (!rec) {
        return -1;
    }
    int result = BindObjByName(moduleName, rec);
    if (result != -1) {
        if (result == VrStateMod::kLoadStateActive) {
            if ((rec->mFlags & VrStateObj::kFlagPinned) == 0) {
                rec->StreamByBudget(this);
                return 1;
            }
        } else if (result == VrStateMod::kLoadStateInactive && rec->mState == VrStateObj::kStateLoaded) {
            if (hardUnload) {
                rec->Unload(this);
                return 2;
            }
            mMemBudget += rec->mMemSize;
            if (rec->mMemSize) {
                --gTexOpCounter;
            }
        }
    }
    return result;
}

// 0x5E5380 - после загрузки .b3d-модуля активировать его записи
int ModuleRegistry::NotifyLoaded(const char* name) {
    VrStateMod* mod = FindByName(name);
    if (mod) {
        mod->LoadAll(this);
    }
    return mod != nullptr;
}

// 0x5E5360 - при выгрузке модуля деактивировать его записи
int ModuleRegistry::NotifyUnloaded(const char* name) {
    VrStateMod* mod = FindByName(name);
    if (mod) {
        mod->UnloadAll(this);
    }
    return mod != nullptr;
}

// 0x5E4EE0 - зарегистрировать модуль по 2-символьному имени
int ModuleRegistry::AddModule(char* name) {
    if (!name || strlen(name) != 2) {
        LogError("Illegal name of the module ", name);
    }
    int hash = 0;
    for (const char* p = name; *p; ++p) {
        hash += static_cast<uint8>(*p);
    }
    hash %= 100;

    VrStateMod* node = new VrStateMod(name);

    if (mBuckets[hash]) {
        VrStateMod* it = mBuckets[hash];
        while (strcmp(name, it->mName) && it->mNext) {
            it = static_cast<VrStateMod*>(it->mNext);
        }
        if (!strcmp(name, it->mName)) {
            delete node; // дубль - освободить только что созданный узел
        } else {
            node->InsertAfter(it);
        }
    } else {
        mBuckets[hash] = node;
    }
    return 1;
}

// 0x5E4AB0 - десериализация реестра из потока (загрузка сейва). На каждый из 400 классов:
// present (0/1); present==0 - следом терминатор -2; present==1 - записи до -2: id>=0 -> len, name,
// payload; -1 - пустой слот
int ModuleRegistry::LoadFromStream(CfbStream* stream) {
    int present;
    int id;
    for (int block = 0; block < 400; ++block) {
        stream->Read(&present, 4);
        if (!present) {
            stream->Read(&id, 4); // терминатор -2 пустого класса
            continue;
        }
        stream->Read(&id, 4);
        while (id != kStreamClassEnd) {
            if (id >= 0) {
                uint32 nameLen = 0;
                stream->Read(&nameLen, 4);
                // Имя пишется с завершающим нулём; длина берётся из файла
                std::string name(nameLen, '\0');
                name.resize(stream->Read(name.data(), nameLen));
                CreateById(id, name.data());
                GetById(id)->ReadPayload(stream);
            }
            // kStreamEmptySlot, просто читаем следующий
            stream->Read(&id, 4);
        }
    }
    return 0;
}

// 0x5E4B80 - сериализация реестра в поток (запись сейва), зеркало LoadFromStream: на класс -
// маркер present, при наличии 500 слотов (id/имя/дескриптор либо -1), затем терминатор -2
int ModuleRegistry::SaveToStream(CfbStream* stream) {
    int v;
    for (int block = 0; block < 400; ++block) {
        VrStateObj** table = mClassBlocks[block];
        if (table) {
            v = 1;
            stream->Write(&v, 4);
            for (int i = 0; i < 500; ++i) {
                VrStateObj* rec = table[i];
                if (rec) {
                    v = rec->mId;
                    stream->Write(&v, 4);
                    v = static_cast<int>(strlen(rec->mModule->mName)) + 1;
                    stream->Write(&v, 4);
                    stream->Write(rec->mModule->mName, v);
                    rec->WritePayload(stream);
                } else {
                    v = kStreamEmptySlot;
                    stream->Write(&v, 4);
                }
            }
        } else {
            v = 0;
            stream->Write(&v, 4);
        }
        v = kStreamClassEnd;
        stream->Write(&v, 4);
    }
    return 0;
}
