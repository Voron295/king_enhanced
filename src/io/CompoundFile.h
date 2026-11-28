#pragma once
#include "core/common.h"

#include <memory>
#include <vector>

class CfbStorage;

enum class CfbType : uint8 {
    Storage = 1,
    Stream  = 2,
    Root    = 5,
};

// Узел дерева в памяти. Дети хранятся в порядке перечисления.
struct CfbEntry {
    std::u16string mName;
    CfbType mType = CfbType::Storage;
    std::vector<std::shared_ptr<CfbEntry>> mChildren;
    std::vector<uint8> mData;
    uint8 mClsid[16]  = {};
    uint32 mStateBits = 0;
    uint64 mCreated   = 0;
    uint64 mModified  = 0;
    // удалён из дерева, хотя на него ещё держат хэндлы
    bool mDetached = false;
};

// Составной файл (OLE Compound File Binary) целиком в памяти. Читаются версии
// 3 и 4, пишется версия 3. Изменённый файл сохраняется при Flush или когда
// отпускается последний хэндл: сначала во временный файл рядом, затем
// переименованием поверх. Хэндлы хранилищ и потоков держат файл живым, так что
// отпускать их можно в любом порядке. Совместный доступ к одному файлу из
// двух открытий не поддерживается.
class CompoundFile {
public:
    static std::unique_ptr<CfbStorage> Open(const char* path, bool writable);
    // Существующий файл затирается; пустой файл пишется сразу
    static std::unique_ptr<CfbStorage> Create(const char* path);

    CompoundFile(const CompoundFile&)            = delete;
    CompoundFile& operator=(const CompoundFile&) = delete;
    ~CompoundFile();

    bool Flush();

    bool IsWritable() const { return mWritable; }
    void MarkDirty() { mDirty = true; }

    // Разбор образа файла; nullptr при любой порче
    static std::shared_ptr<CfbEntry> Parse(const std::vector<uint8>& image);
    static void Serialize(const CfbEntry& root, std::vector<uint8>& image);

private:
    CompoundFile(const char* path, bool writable, std::shared_ptr<CfbEntry> root);

    std::string mPath;
    bool mWritable;
    bool mDirty = false;
    std::shared_ptr<CfbEntry> mRoot;
};
