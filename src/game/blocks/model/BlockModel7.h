#pragma once
#include "game/blocks/BlockContainer.h"
#include "game/blocks/model/MeshData.h"

// Статичный меш-контейнер в локальных координатах родителя (файловые типы 7 и 37, внутренний 3): без привязки
// к пространству и с единственным именем в файле (прокси коллизии)
class TaskTouch;
class BlockModel7 : public BlockContainer {
public:
    int32 mVerticesCount;
    // Массив, созданный new[]
    MeshVertex* mVertices;
    // Нормали (режимы 1/2) или интенсивности в .x (режим 3); count + 1 элементов
    Vector3* mVertexNormals;
    MeshPrimitiveData mPrimData;
    // Блок-прокси коллизии (имя из файла)
    BlockBase* mLinkedBlock;
    int32 mFormatFlag;
    // Задача-владелец блока (TaskTouch::AttachBlock): уходит в ColPoint::mHitOwner
    TaskTouch* mCollisionOwner;

    BlockModel7(const char* name, int32 hasFormat);
    ~BlockModel7() override;                                      // 0x5A7270

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F27C0
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5F2660
    int GetViewVisibility(RenderCollector& collector) override;
    int RenderListed(int renderFlags, Renderer* renderer) override;
    // Дети под контекстом меша; у модели с пространством - под её мировой матрицей
    void RenderMesh(int renderFlags, Renderer* renderer);
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F2DC0
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F2750
    BlockBase* GetLinkedBlock() override;                                                                // 0x5A7260 - возвращает mLinkedBlock
    // Запекает HW render-данные меша при загрузке (обёртка BuildMeshRenderData)
    void BuildRenderData(RenderBuildContext* ctx); // 0x5F2D90
};
