#pragma once
#include "core/common.h"
#include "io/CompoundFile.h"

#include <memory>

// Хэндл потока составного файла. Позиция начинается с 0; запись поверх
// существующих данных не укорачивает поток.
class CfbStream {
public:
    CfbStream(std::shared_ptr<CompoundFile> file, std::shared_ptr<CfbEntry> entry);

    // Возврат - сколько байт реально прочитано / записано
    uint32 Read(void* buffer, uint32 size);
    uint32 Write(const void* buffer, uint32 size);

    void Seek(uint32 position) { mPosition = position; }
    uint32 Tell() const { return mPosition; }
    uint32 Size() const;

private:
    std::shared_ptr<CompoundFile> mFile;
    std::shared_ptr<CfbEntry> mEntry;
    uint32 mPosition = 0;
};
