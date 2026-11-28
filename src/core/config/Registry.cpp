#include "core/config/Registry.h"

#include "core/Version.h"
#include "third_party/imgui/imgui.h"

#include <string>

namespace config {

namespace {

constexpr const char kVersionKey[] = "version";

struct RegistryState {
    std::string mDirectory {"config"};
    std::vector<Registry::Entry> mEntries;
};

RegistryState& State() {
    static RegistryState sState;
    return sState;
}

void LoadEntry(const Registry::Entry& entry) {
    File data(Registry::PathOf(entry.mFile));
    data.Load();
    entry.mLoad(entry.mInstance, data.Root(), Context {data.GetPath()});
}

bool SaveEntry(const Registry::Entry& entry) {
    File data(Registry::PathOf(entry.mFile));
    data.Load();
    data.Root().Erase(kVersionKey);
    entry.mSave(entry.mInstance, data.Root());
    if (entry.mScope == Scope::Dev && detail::IsEmptyObject(data.Root()) && !data.Exists()) {
        return true;
    }
    // Версия игры, записавшей файл: по ней будущие версии переносят старые ключи
    data.Root().Slot(kVersionKey) = Value(kGameVersion);
    return data.Save();
}

} // namespace

void Registry::SetDirectory(std::string directory) {
    State().mDirectory = std::move(directory);
}

std::string Registry::PathOf(std::string_view file) {
    return State().mDirectory + "/" + std::string(file);
}

std::string Registry::DevFile(std::string_view name) {
    return "dev/" + std::string(name) + ".json";
}

void Registry::AddEntry(Entry entry) {
    State().mEntries.push_back(std::move(entry));
}

const std::vector<Registry::Entry>& Registry::Entries() {
    return State().mEntries;
}

const Registry::Entry* Registry::Find(const void* instance) {
    const auto* const address = static_cast<const uint8*>(instance);
    for (const Entry& entry : State().mEntries) {
        const auto* const begin = static_cast<const uint8*>(entry.mInstance);
        if (address >= begin && address < begin + entry.mSize) {
            return &entry;
        }
    }
    return nullptr;
}

void Registry::LoadAll() {
    for (const Scope scope : {Scope::User, Scope::Dev}) {
        for (const Entry& entry : State().mEntries) {
            if (entry.mScope == scope) {
                LoadEntry(entry);
            }
        }
    }
}

void Registry::Load(const void* instance) {
    if (const Entry* const entry = Find(instance)) {
        LoadEntry(*entry);
    }
}

bool Registry::Save(const void* instance) {
    const Entry* const entry = Find(instance);
    return entry && SaveEntry(*entry);
}

bool Registry::SaveUser() {
    bool saved = true;
    for (const Entry& entry : State().mEntries) {
        if (entry.mScope == Scope::User) {
            saved &= SaveEntry(entry);
        }
    }
    return saved;
}

Context Registry::ContextOf(const void* instance, TypeKey type) {
    const Entry* const entry = Find(instance);
    if (!entry) {
        return {};
    }
    Context context {PathOf(entry->mFile)};
    if (instance != entry->mInstance || type != entry->mType) {
        entry->mFindPath(entry->mInstance, instance, type, context.path);
    }
    return context;
}

namespace detail {

Context ContextOf(const void* instance, TypeKey type) {
    return Registry::ContextOf(instance, type);
}

ButtonAction DrawSectionButtons(std::span<const void* const> parts) {
    static const void* sStatusOwner = nullptr;
    static std::string sStatus;
    std::vector<const Registry::Entry*> entries;
    std::string files;
    for (const void* part : parts) {
        const Registry::Entry* const entry = Registry::Find(part);
        if (!entry || std::find(entries.begin(), entries.end(), entry) != entries.end()) {
            continue;
        }
        entries.push_back(entry);
        files += (files.empty() ? "" : ", ") + Registry::PathOf(entry->mFile);
    }
    if (entries.empty()) {
        return ButtonAction::None;
    }
    const void* const owner = parts.front();
    ButtonAction action     = ButtonAction::None;
    ImGui::PushID(owner);
    if (ImGui::Button("Сохранить")) {
        bool saved = true;
        for (const Registry::Entry* entry : entries) {
            saved &= Registry::Save(entry->mInstance);
        }
        sStatus      = (saved ? "Сохранено в " : "Не удалось записать ") + files;
        sStatusOwner = owner;
        action       = ButtonAction::Saved;
    }
    ImGui::SetItemTooltip("Отличия от умолчаний - в %s", files.c_str());
    ImGui::SameLine();
    if (ImGui::Button("Сбросить")) {
        sStatus      = "Умолчания; файлы не изменены";
        sStatusOwner = owner;
        action       = ButtonAction::Reset;
    }
    ImGui::SetItemTooltip("Все поля - к умолчаниям");
    if (sStatusOwner == owner && !sStatus.empty()) {
        ImGui::SameLine();
        ImGui::TextDisabled("%s", sStatus.c_str());
    }
    ImGui::PopID();
    return action;
}

} // namespace detail

} // namespace config
