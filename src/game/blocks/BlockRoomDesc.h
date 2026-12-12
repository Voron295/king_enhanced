#pragma once
#include "BlockBase.h"

// Портал/граница комнат (файловый тип 30, внутренний 14): вертикальный или
// горизонтальный квад, отмечающий проем между комнатами. Два режима по имени
// ссылки из файла:
// - link-режим: имя соседнего блока -> mLinkedBlock (SetLink), через портал
//   рисуется соседняя комната (portal culling); имена "mirror*" дают зеркало;
// - name-режим "модуль:комната": флаг PortalNamed; пока модуль не загружен, портал
//   не рисуется, при пересечении
//   коллизией игра получает строку "модуль::комната" (детект перехода комнат).
class BlockRoomDesc : public BlockBase {
public:
    // Нормаль плоскости портала
    Vector3 mPlaneNormal;
    // Углы квада: [0] = start, [2] = end (диагональ из файла), [1]/[3] - производные
    Vector3 mCorners[4];
    // 1 если имя блока начинается с "mirror"
    int32 mIsMirror {};
    // Центр + радиус для теста видимости
    BoundSphere mCenter {};
    // Соседний блок (link-режим), разрешается через gNamedResourceStorage
    BlockBase* mLinkedBlock {};
    char mRoomName0[32] {};
    char mRoomName1[32] {};

    BlockRoomDesc(const char* name);

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FC2D0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5FB790
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5FC230
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FBC00

private:
    // Тело коллизии: пересечение сегмента с квадом портала; бит 4 результата - пересечение при отсутствии
    // mLinkedBlock
    int ProcessColPointBody(int colFlags, ColPoint& point);
};
