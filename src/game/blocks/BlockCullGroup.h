#pragma once
#include "BlockContainer.h"

// Группа с предвычисленной bounding-сферой (файловый тип 26, внутренний 19). Из файла читаются три вектора
// (первый не используется, два - углы AABB), из них считается сфера. Поведение - обычный контейнер
class BlockCullGroup : public BlockContainer {
public:
    Vector3 mSphereCenter;
    float mSphereRadius;

    BlockCullGroup(const char* name);

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FA2F0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5FA440
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0
};
