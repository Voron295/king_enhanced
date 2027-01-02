#include "game/world/NamedResourceStorage.h"

#include "core/Log.h"
#include "game/world/OffscreenLamps.h"

#include <algorithm>
#include <cstring>

bool NamedResourceStorage::mIsInitialized = false; // 0x71E864

NamedResourceStorage gNamedResourceStorage;        // 0x71E840

namespace {

// Имя из одних пробелов (или пустое) ресурсом не считается
bool IsBlankName(const char* name) {
    return name[std::strspn(name, " ")] == '\0';
}

} // namespace

NamedResourceStorage::NamedResourceStorage() {
    mIsInitialized = true;
}

NamedResourceStorage::~NamedResourceStorage() {
    Flush();
    mIsInitialized = false;
}

void NamedResourceStorage::Flush() {
    if (!mIsInitialized) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mMutex);
    mResources.clear();
    mLinks.clear();
}

void NamedResourceStorage::SetCurrentModule(GameModule* module) {
    const std::lock_guard<std::mutex> lock(mMutex);
    mCurrentModule = module;
}

GameModule* NamedResourceStorage::GetCurrentModule() const {
    const std::lock_guard<std::mutex> lock(mMutex);
    return mCurrentModule;
}

// 0x5D24B0
void NamedResourceStorage::AddResource(const char* name, void* data) {
    if (!name || IsBlankName(name) || !std::strcmp(name, "nil")) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mMutex);
    std::vector<Resource>& list = mResources[name];
    list.insert(list.begin(), Resource {data, mCurrentModule});
}

// 0x5D2690
void NamedResourceStorage::ForEachByName(const char* name, void (*visit)(void* data, void* context), void* context) {
    if (!name) {
        return;
    }
    std::vector<Resource> list;
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        const auto found = mResources.find(name);
        if (found == mResources.end()) {
            return;
        }
        // Копия: обход не должен зависеть от изменений хранилища из visit
        list = found->second;
    }
    for (const Resource& res : list) {
        visit(res.mData, context);
    }
}

bool NamedResourceStorage::Get(const char* name, void** data) const {
    const std::lock_guard<std::mutex> lock(mMutex);
    return FindResource(name, data);
}

bool NamedResourceStorage::FindResource(const char* name, void** data) const {
    *data = nullptr;
    if (!name) {
        return false;
    }
    const auto found = mResources.find(name);
    if (found == mResources.end() || found->second.empty()) {
        return false;
    }
    *data = found->second.front().mData;
    return true;
}

// 0x5D25C0
bool NamedResourceStorage::SetLink(const char* name, void* outPtr) {
    if (!name || IsBlankName(name)) {
        return false;
    }
    const std::lock_guard<std::mutex> lock(mMutex);
    mLinks.push_back(Link {name, outPtr, mCurrentModule});
    return true;
}

// 0x5D2730
const char* NamedResourceStorage::ProcessLink() {
    OffscreenLamps::Invalidate();
    const std::lock_guard<std::mutex> lock(mMutex);
    for (size_t i = mLinks.size(); i-- > 0;) {
        const Link& link = mLinks[i];
        if (FindResource(link.mName.c_str(), static_cast<void**>(link.mTarget))) {
            mLinks.erase(mLinks.begin() + static_cast<std::ptrdiff_t>(i));
        } else if (std::strncmp(link.mName.c_str(), "$$", 2) != 0) {
            return link.mName.c_str();
        }
    }
    return nullptr;
}

// 0x5D23A0
void NamedResourceStorage::RemoveByModule(GameModule* module) {
    if (!mIsInitialized) {
        return;
    }
    const std::lock_guard<std::mutex> lock(mMutex);
    for (auto it = mResources.begin(); it != mResources.end();) {
        std::vector<Resource>& list = it->second;
        list.erase(std::remove_if(list.begin(), list.end(), [module](const Resource& res) { return res.mModule == module; }), list.end());
        it = list.empty() ? mResources.erase(it) : std::next(it);
    }
    mLinks.erase(std::remove_if(mLinks.begin(), mLinks.end(), [module](const Link& link) { return link.mModule == module; }), mLinks.end());
}

// 0x5EF380
void* NamedResourceStorage::GetByName(const char* name) {
    void* ptr;
    gNamedResourceStorage.Get(name, &ptr);
    return ptr;
}
