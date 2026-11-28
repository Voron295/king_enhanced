#pragma once
#include "core/common.h"

#include <cstdio>

class BlockBase;
class GameModule;

// 0x5EF7E0 - диспетчер загрузки блока из .b3d: читает имя и файловый тип, создаёт блок нужного класса
// и вызывает его ReadFromFile. Возвращает блок или nullptr; для типов 0/1 блок не создаётся - заполняются
// outFileType и outName (указатель на глобальный буфер имени)
BlockBase* LoadBlock(FILE* f, GameModule* module, int32* outFileType, void* data1, void* data2, char** outName);
