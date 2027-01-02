#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

struct TreeNode;

// Лист кроны - ромб; длины в долях длины пуфа, смещения углов - от нижнего
struct CrownLeaf {
    Vector3 mOffset; // нижний угол от места пуфа
    Vector3 mLeft;
    Vector3 mTop;
    Vector3 mRight;
    float mBright {}; // добавка к цвету листа
};

// Форма кроны кадра: пять пуфов листвы, каждый - ветка, которая раздваивается до
// предельной глубины. Повороты веток зависят только от узлов и времени качания, поэтому форма
// одна у всех деревьев; у дерева свои места и длины пуфов
class CrownBuilder {
public:
    static constexpr uint32 kPuffCount  = 5;
    static constexpr int32 kDepth       = 4;
    static constexpr uint32 kPuffLeaves = 1u << kDepth;

    struct Puff {
        CrownLeaf mLeaves[kPuffLeaves];
        uint32 mCount {};
    };

    CrownBuilder(); // 0x5CC8F0
    ~CrownBuilder();
    CrownBuilder(const CrownBuilder&)            = delete;
    CrownBuilder& operator=(const CrownBuilder&) = delete;

    // Время качания на кадр, игровые часы в секундах
    void SetSwayTime(float time);
    // Массив из kPuffCount пуфов
    const Puff* GetPuffs();

private:
    void AddLeaf(Puff& puff, const Matrix& branch, float bright) const;                                 // 0x5CC5E0
    void GrowBranch(Puff& puff, int32 depth, const Matrix& parent, TreeNode* node, float length) const; // 0x5CC670

    TreeNode* mRoot;
    float mTime {};
    double mTimeCos {1.0};
    Matrix mBranchTilt;
    Puff mPuffs[kPuffCount];
    bool mBuilt {};
};
