#pragma once
#include "core/common.h"

class BlockContainer;
class BlockCollisionShape;
class BlockSpace;
class Vector3;

// Запрос "sharp"-узлов вокруг точки. Sharp-узлы - BlockCollisionShape с именем "sharp*"
// и полилинией (mShape.mType == 7): столбы, деревья и прочие точечные препятствия у дороги
// (генератор деревьев создаёт их как "sharpTerrainTree"). Потребители - AI-объезд препятствий

// 0x56F380 - собрать sharp-узлы комнаты вокруг точки (x,y,z) в радиусе radius (плюс допуск
// каждого узла); возвращает общий массив собранных блоков (лимит 30), *outCount - их число
BlockCollisionShape** QuerySharpNodesNear(BlockContainer* room, float x, float y, float z, float radius, int32* outCount);

// 0x56F5E0 - распаковать собранный узел idx: число вершин полилинии (mShape.mCount) либо -1,
// если узел не sharp-полилиния. outPoints - вершины (Vector3, локальные), outFlags - mParams.mFlags,
// outRadius - радиус узла = mParams.mParam * 0.01, outValuesTail - &mParams.mValues[1],
// outValueCount - mParams.mValueCount - 1, outSpace - пространство-аниматор узла
int32 DecodeSharpNode(int32 idx, Vector3** outPoints, int32* outFlags, double* outRadius, int32** outValuesTail, int32* outValueCount, BlockSpace** outSpace);
