#pragma once

class NamedResource;
class GameModule;

// Хранилище именованных ресурсов. Реестр mBuckets - хеш-таблица с mBucketsCount корзинами,
// каждая - односвязный список NamedResource; заполняется AddResource(name, ptr), поиск - Get(name).
// Имена с "$$" - опциональные ресурсы. Очередь mLinkList - отложенные запросы SetLink(name, &target):
// ProcessLink() вызывает Get() для каждого узла, записывает результат и удаляет разрешённые узлы

class NamedResourceStorage {
private:
    NamedResource* mLinkList {};
    int mBucketsCount {};
    NamedResource** mBuckets {};
    GameModule* mCurrentModule {};

    static bool mIsInitialized;

    int GetBucket(const char* name);

public:
    NamedResourceStorage(int bucketsCount);
    ~NamedResourceStorage();

    // 0x71E864 - хранилище построено (его проверяют перед Flush)
    static bool IsInitialized() { return mIsInitialized; }

    // Удаляет все ресурсы в storage
    void Flush();

    // Модуль, ресурсы которого сейчас грузятся: AddResource привязывает
    // к нему добавляемые ресурсы
    void SetCurrentModule(GameModule* module) { mCurrentModule = module; }
    GameModule* GetCurrentModule() const { return mCurrentModule; }

    void AddResource(const char* name, void* data);

    bool Get(const char* name, void** data);
    // Все ресурсы с этим именем (Get отдаёт только первый): visit(data, context)
    void ForEachByName(const char* name, void (*visit)(void* data, void* context), void* context);

    // Регистрирует ожидающий запрос: при вызове ProcessLink() запишет
    // найденный ресурс по адресу outPtr
    void SetLink(const char* name, void* outPtr);

    // Обходит mLinkList и записывает найденные ресурсы по их адресам.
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
