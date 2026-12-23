#pragma once
#include "graphics/CrownBuilder.h"
#include "graphics/TreeVertex.h"

class BlockGenerator;

constexpr uint32 kCrownMaxLeaves   = CrownBuilder::kPuffCount * CrownBuilder::kPuffLeaves;
constexpr uint32 kCrownMaxVertices = 4 * kCrownMaxLeaves;
constexpr uint32 kCrownMaxIndices  = 6 * kCrownMaxLeaves;

// Крона одного дерева на кадр в координатах его блока. От вида не зависит: вид выбирает
// только цвет и долю листьев по дальности
class TreeCrown {
public:
    void Build(const BlockGenerator& gen, CrownBuilder& builder);

    // Вершины листьев для доли fade (1 - все); color - цвет листвы RGB, nullptr - тон при
    // белом свете. Возвращает число вершин, по 4 на лист
    uint32 Emit(float fade, const float* color, TreeVertex* out) const;

    // Низ кроны на стволе и середина её высоты
    const Vector3& GetBase() const { return mBase; }
    const Vector3& GetCenter() const { return mCenter; }

private:
    float Ramp(float z) const;

    Vector3 mBase;
    Vector3 mCenter;
    float mHeight {};
    // Доля высоты кроны, ниже которой листва темнеет быстрее
    float mDarkPart {};
    uint32 mLeafCount {};
    // Листья группами: внутри группы - в порядке, в котором они остаются вдали
    TreeVertex mVertices[kCrownMaxVertices];
    // Яркость вершины по высоте и добавка листа
    float mRamps[kCrownMaxVertices];
    float mBrights[kCrownMaxLeaves];
};
