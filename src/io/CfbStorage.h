#pragma once
#include "core/common.h"
#include "io/CompoundFile.h"

#include <memory>
#include <vector>

class CfbStream;

struct CfbElementInfo {
    std::string mName; // CP1251
    bool mIsStorage = false;
    uint64 mSize    = 0;
};

// Хэндл хранилища составного файла. Имена - CP1251, поиск без учёта регистра.
// Отсутствующий элемент или неверный режим - nullptr / false.
class CfbStorage {
public:
    CfbStorage(std::shared_ptr<CompoundFile> file, std::shared_ptr<CfbEntry> entry);

    std::unique_ptr<CfbStorage> OpenStorage(const char* name);
    // Хранилище с тем же именем заменяется пустым; поток с тем же именем - отказ
    std::unique_ptr<CfbStorage> CreateStorage(const char* name);
    std::unique_ptr<CfbStream> OpenStream(const char* name);
    // Поток с тем же именем заменяется пустым; хранилище с тем же именем - отказ
    std::unique_ptr<CfbStream> CreateStream(const char* name);
    // Хранилище удаляется вместе с содержимым
    bool DestroyElement(const char* name);

    std::vector<CfbElementInfo> Enumerate() const;

    // Сохраняет весь файл
    bool Flush();

private:
    int32 FindChild(const std::u16string& name) const;
    std::shared_ptr<CfbEntry> Replace(const std::u16string& name, CfbType type);
    bool CanModify() const;

    std::shared_ptr<CompoundFile> mFile;
    std::shared_ptr<CfbEntry> mEntry;
};
