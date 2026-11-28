#pragma once
#include "core/config/File.h"
#include "core/config/Section.h"

#include <string>
#include <string_view>
#include <vector>

namespace config {

// Реестр корневых разделов настроек: файл и экземпляр. Корень раздела - корень своего
// файла; раздел игрока один, файл config/settings.json, разделы разработчика - по файлу
// config/dev/<имя>.json. Файлы задаются путём от каталога настроек
class Registry {
public:
    static constexpr const char* kUserFile = "settings.json";

    struct Entry {
        std::string mFile;
        Scope mScope;
        void* mInstance;
        size_t mSize;
        void (*mLoad)(void* instance, const Value& root, const Context& context);
        void (*mSave)(const void* instance, Value& root);
        TypeKey mType;
        bool (*mFindPath)(const void* instance, const void* target, TypeKey type, std::string& path);
    };

    static void SetDirectory(std::string directory);
    // Путь файла от рабочего каталога
    static std::string PathOf(std::string_view file);
    // "dev/<name>.json"
    static std::string DevFile(std::string_view name);

    template <class T>
    static void AddUser(T& section) {
        static_assert(T::kScope == Scope::User, "AddUser: раздел разработчика");
        AddEntry(MakeEntry(kUserFile, section));
    }

    template <class T>
    static void AddDev(std::string_view name, T& section) {
        static_assert(T::kScope == Scope::Dev, "AddDev: раздел игрока");
        AddEntry(MakeEntry(DevFile(name), section));
    }

    static const std::vector<Entry>& Entries();
    // Корень, внутри которого лежит instance (сам корень или вложенный раздел)
    static const Entry* Find(const void* instance);

    // Все корни из своих файлов: сначала раздел игрока - от его уровней качества
    // зависят отсчёты разделов разработчика. Файла нет - умолчания
    static void LoadAll();
    // Перечитать файл корня, в котором лежит instance
    static void Load(const void* instance);
    // Файл перечитывается с диска, поля корня пишутся поверх, прочие ключи остаются.
    // Пустой корень разработчика несуществующий файл не создаёт
    static bool Save(const void* instance);
    static bool SaveUser();
    // Файл и путь раздела для журнала и подсказок
    static Context ContextOf(const void* instance, TypeKey type);
    template <class T>
        requires std::is_base_of_v<SectionTag, T>
    static Context ContextOf(const T& section) {
        return ContextOf(&section, TypeKeyOf<T>());
    }

private:
    template <class T>
    static Entry MakeEntry(std::string file, T& section) {
        Entry entry {std::move(file), T::kScope, &section, sizeof(T), nullptr, nullptr, TypeKeyOf<T>(), nullptr};
        entry.mLoad     = [](void* instance, const Value& root, const Context& context) { static_cast<T*>(instance)->Load(root, context); };
        entry.mSave     = [](const void* instance, Value& root) { static_cast<const T*>(instance)->Save(root); };
        entry.mFindPath = [](const void* instance, const void* target, TypeKey type, std::string& path) { return T::FindSectionPath(*static_cast<const T*>(instance), target, type, path); };
        return entry;
    }

    static void AddEntry(Entry entry);
};

} // namespace config
