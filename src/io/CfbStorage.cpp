#include "io/CfbStorage.h"

#include "io/CfbName.h"
#include "io/CfbStream.h"

namespace {

void Detach(CfbEntry& entry) {
    entry.mDetached = true;
    for (const std::shared_ptr<CfbEntry>& child : entry.mChildren) {
        Detach(*child);
    }
}

} // namespace

CfbStorage::CfbStorage(std::shared_ptr<CompoundFile> file, std::shared_ptr<CfbEntry> entry)
    : mFile(std::move(file)), mEntry(std::move(entry)) {
}

int32 CfbStorage::FindChild(const std::u16string& name) const {
    const std::vector<std::shared_ptr<CfbEntry>>& children = mEntry->mChildren;
    for (size_t i = 0; i < children.size(); i++) {
        if (CfbNamesEqual(children[i]->mName, name)) {
            return static_cast<int32>(i);
        }
    }
    return -1;
}

bool CfbStorage::CanModify() const {
    return !mEntry->mDetached && mFile->IsWritable();
}

std::shared_ptr<CfbEntry> CfbStorage::Replace(const std::u16string& name, CfbType type) {
    std::vector<std::shared_ptr<CfbEntry>>& children = mEntry->mChildren;
    int32 index                                      = FindChild(name);
    if (index >= 0) {
        // COM не заменяет элемент другого типа
        if (children[index]->mType != type) {
            return nullptr;
        }
        Detach(*children[index]);
        children.erase(children.begin() + index);
    }
    auto entry   = std::make_shared<CfbEntry>();
    entry->mName = name;
    entry->mType = type;
    // дети упорядочены по CfbCompareNames - вставка на своё место
    size_t pos = 0;
    while (pos < children.size() && CfbCompareNames(children[pos]->mName, name) < 0) {
        pos++;
    }
    children.insert(children.begin() + pos, entry);
    mFile->MarkDirty();
    return entry;
}

std::unique_ptr<CfbStorage> CfbStorage::OpenStorage(const char* name) {
    if (mEntry->mDetached) {
        return nullptr;
    }
    int32 index = FindChild(CfbNameFromAnsi(name));
    if (index < 0 || mEntry->mChildren[index]->mType != CfbType::Storage) {
        return nullptr;
    }
    return std::make_unique<CfbStorage>(mFile, mEntry->mChildren[index]);
}

std::unique_ptr<CfbStorage> CfbStorage::CreateStorage(const char* name) {
    std::u16string wide = CfbNameFromAnsi(name);
    if (!CanModify() || !CfbIsValidName(wide)) {
        return nullptr;
    }
    std::shared_ptr<CfbEntry> entry = Replace(wide, CfbType::Storage);
    if (!entry) {
        return nullptr;
    }
    return std::make_unique<CfbStorage>(mFile, entry);
}

std::unique_ptr<CfbStream> CfbStorage::OpenStream(const char* name) {
    if (mEntry->mDetached) {
        return nullptr;
    }
    int32 index = FindChild(CfbNameFromAnsi(name));
    if (index < 0 || mEntry->mChildren[index]->mType != CfbType::Stream) {
        return nullptr;
    }
    return std::make_unique<CfbStream>(mFile, mEntry->mChildren[index]);
}

std::unique_ptr<CfbStream> CfbStorage::CreateStream(const char* name) {
    std::u16string wide = CfbNameFromAnsi(name);
    if (!CanModify() || !CfbIsValidName(wide)) {
        return nullptr;
    }
    std::shared_ptr<CfbEntry> entry = Replace(wide, CfbType::Stream);
    if (!entry) {
        return nullptr;
    }
    return std::make_unique<CfbStream>(mFile, entry);
}

bool CfbStorage::DestroyElement(const char* name) {
    if (!CanModify()) {
        return false;
    }
    int32 index = FindChild(CfbNameFromAnsi(name));
    if (index < 0) {
        return false;
    }
    Detach(*mEntry->mChildren[index]);
    mEntry->mChildren.erase(mEntry->mChildren.begin() + index);
    mFile->MarkDirty();
    return true;
}

std::vector<CfbElementInfo> CfbStorage::Enumerate() const {
    std::vector<CfbElementInfo> out;
    if (mEntry->mDetached) {
        return out;
    }
    out.reserve(mEntry->mChildren.size());
    for (const std::shared_ptr<CfbEntry>& child : mEntry->mChildren) {
        CfbElementInfo info;
        info.mName      = CfbNameToAnsi(child->mName);
        info.mIsStorage = child->mType == CfbType::Storage;
        info.mSize      = child->mData.size();
        out.push_back(std::move(info));
    }
    return out;
}

bool CfbStorage::Flush() {
    return mFile->Flush();
}
