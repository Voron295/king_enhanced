#pragma once
#include "graphics/CrownBuilder.h"
#include "graphics/TreeVertex.h"

class BlockGenerator;

constexpr uint32 kCrownMaxLeaves   = CrownBuilder::kPuffCount * CrownBuilder::kPuffLeaves;
constexpr uint32 kCrownMaxVertices = 4 * kCrownMaxLeaves;
constexpr uint32 kCrownMaxIndices  = 6 * kCrownMaxLeaves;

// Крона одного дерева на кадр в координатах его блока. От вида не зависит: вид выбирает
// только цвет
class TreeCrown {
public:
    // puffs - форма кроны кадра (CrownBuilder::GetPuffs)
    void Build(const BlockGenerator& gen, const CrownBuilder::Puff* puffs);

    // По 4 вершины на лист; цвет - тон листвы при белом свете
    const TreeVertex* GetVertices() const { return mVertices; }
    uint32 GetVertexCount() const { return 4 * mLeafCount; }
    // Те же вершины при цвете листвы RGB
    void Colorize(const float* color, TreeVertex* out) const;
    // Середина высоты кроны
    const Vector3& GetCenter() const { return mCenter; }

private:
    Vector3 mCenter;
    uint32 mLeafCount {};
    TreeVertex mVertices[kCrownMaxVertices];
    // Яркость вершины по высоте и добавка листа
    float mRamps[kCrownMaxVertices];
    float mBrights[kCrownMaxLeaves];
};
