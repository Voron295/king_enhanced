#pragma once
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class GameModule;

// Хранилище именованных ресурсов: имя -> ресурсы с этим именем, новый раньше старого; Get отдаёт
// самый новый. AddResource(name, ptr) регистрирует ресурс текущего модуля.
// Имена с "$$" - опциональные ресурсы. Очередь отложенных запросов SetLink(name, &target):
// ProcessLink() вызывает Get() для каждого, записывает результат и удаляет разрешённые запросы.
// Хранилище меняет поток фоновой загрузки, а Get зовёт главный поток, поэтому каждая операция
// берёт mMutex; ForEachByName вызывает visit уже без блокировки

class NamedResourceStorage {
private:
    // Запись ресурса. Соответствует NamedResource: конструктор 0x5D2810, деструктор 0x5D28C0, пул gResourcePool 0x71E850
    struct Resource {
        void* mData {};
        GameModule* mModule {};
    };

    // Запрос на запись ресурса по адресу mTarget
    struct Link {
        std::string mName;
        void* mTarget {};
        GameModule* mModule {};
    };

    // Имя -> записи; хеш-таблица по имени
    std::unordered_map<std::string, std::vector<Resource>> mResources;
    std::vector<Link> mLinks;  // порядок постановки
    GameModule* mCurrentModule {};
    mutable std::mutex mMutex; // защищает mResources, mLinks и mCurrentModule

    // Get без блокировки: для вызова из методов, которые уже держат mMutex
    bool FindResource(const char* name, void** data) const;

    static bool mIsInitialized;

public:
    NamedResourceStorage();
    ~NamedResourceStorage();

    // 0x71E864 - хранилище построено (его проверяют перед Flush)
    static bool IsInitialized() { return mIsInitialized; }

    // Удаляет все ресурсы в storage
    void Flush();

    // Модуль, ресурсы которого сейчас грузятся: AddResource привязывает
    // к нему добавляемые ресурсы
    void SetCurrentModule(GameModule* module);
    GameModule* GetCurrentModule() const;

    void AddResource(const char* name, void* data);

    bool Get(const char* name, void** data) const;
    // Все ресурсы с этим именем (Get отдаёт только первый): visit(data, context)
    void ForEachByName(const char* name, void (*visit)(void* data, void* context), void* context);

    // Регистрирует ожидающий запрос: при вызове ProcessLink() запишет
    // найденный ресурс по адресу outPtr. false - имя пустое, запроса нет
    bool SetLink(const char* name, void* outPtr);

    // Обходит запросы от новых к старым и записывает найденные ресурсы по их адресам.
    // Возвращает имя первого неразрешённого ресурса или nullptr при успехе.
    const char* ProcessLink();

    // Удаляет все ресурсы и ожидающие запросы, принадлежащие указанному модулю
    void RemoveByModule(GameModule* module);

    static void* GetByName(const char* name);

    template <typename T>
    static T* GetByName(const char* name) {
        return static_cast<T*>(GetByName(name));
    }
};

extern NamedResourceStorage gNamedResourceStorage;
