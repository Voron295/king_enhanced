#pragma once
#include "game/blocks/BlockContainer.h"
#include "game/blocks/model/MeshData.h"

class BlockSpace;

// Меш-контейнер, привязанный к пространству (файловые типы 6 и 36, внутренний 2).
// Держит массив вершин (+нормали/интенсивности для типа 36) и кэш D3D-примитивов;
// дети (элементы модели) получают массивы через data1/data2 LoadChildren и рисуют
// их. mSpace дает анимированную матрицу - GetPos/Render/коллизия идут через нее.
// Тип 36 читает packed-формат: младший байт - режим нормалей (0 - нет,
// 1/2 - Vector3 на вершину, 3 - float-интенсивность в .x), старшие байты -
// число доп. UV-наборов. Тип 6 - без формата.
class TaskTouch;
class BlockModel6 : public BlockContainer {
public:
    // Блок-прокси коллизии (второе имя из файла)
    BlockBase* mLinkedBlock;
    int32 mVerticesCount;
    // Массив, созданный new[]
    MeshVertex* mVertices;
    // Нормали (режимы 1/2) или интенсивности в .x (режим 3); count + 1 элементов
    Vector3* mVertexNormals;
    MeshPrimitiveData mPrimData;
    int32 mFormatFlag;
    // Пространство-аниматор (первое имя из файла)
    BlockSpace* mSpace;
    // Имя пространства задано в файле: блок подвижный ещё до связывания модуля
    bool mOnSpace {};
    // Задача-владелец блока (TaskTouch::AttachBlock): уходит в ColPoint::mHitOwner
    TaskTouch* mCollisionOwner;

    BlockModel6(const char* name, int32 hasFormat);
    ~BlockModel6() override;                                      // 0x5F0680

    bool GetPos(Vector3& pos) override;                           // 0x5F2E30
    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F3150
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5F2F00
    int GetViewVisibility(RenderCollector& collector) override;
    int RenderListed(int renderFlags, Renderer* renderer) override;
    // Дети под контекстом меша; у модели с пространством - под её мировой матрицей
    void RenderMesh(int renderFlags, Renderer* renderer);
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F33D0
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F3020
    BlockBase* GetLinkedBlock() override;                                                                // 0x5F0670 - возвращает mLinkedBlock
    // Запекает HW render-данные меша при загрузке (обёртка BuildMeshRenderData)
    void BuildRenderData(RenderBuildContext* ctx); // 0x5F33A0
};
