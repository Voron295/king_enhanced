#include "graphics/CrownBuilder.h"

#include "graphics/TreeNode.h"

#include <cmath>

static constexpr float kDeg2Rad = 0.017453292f;

// Наклон ветки к родительской и поворот раздвоения: половина угла между
// ветками и размах качания узла, градусы
static constexpr float kBranchTiltAngle  = 45.0f;
static constexpr float kBranchSplitAngle = 45.0f;
static constexpr float kBranchSwayAngle  = 10.0f;
// Длина корневой ветки в долях длины пуфа и её убывание на уровень
static constexpr float kRootLength  = 0.05f / (CrownBuilder::kDepth + 1);
static constexpr float kLengthDecay = 0.95f;
// Высота листа в долях длины пуфа
static constexpr float kLeafSize = 0.75f;

CrownBuilder::CrownBuilder()
    : mRoot(new TreeNode(nullptr)), mBranchTilt(Matrix::RotationZ(kBranchTiltAngle * kDeg2Rad)) {
}

// 0x5CC9F0
CrownBuilder::~CrownBuilder() {
    delete mRoot;
}

void CrownBuilder::SetSwayTime(float time) {
    if (time != mTime) {
        mTime    = time;
        mTimeCos = std::cos(static_cast<double>(time));
        mBuilt   = false;
    }
}

const CrownBuilder::Puff* CrownBuilder::GetPuffs() {
    if (!mBuilt) {
        mBuilt         = true;
        TreeNode* node = mRoot;
        for (Puff& puff : mPuffs) {
            puff.mCount = 0;
            GrowBranch(puff, 0, Matrix::Translation(0.0f, 0.0f, 0.0f), node, kRootLength * kLengthDecay);
            node = node ? node->Advance() : nullptr;
        }
    }
    return mPuffs;
}

void CrownBuilder::AddLeaf(Puff& puff, const Matrix& branch, float bright) const {
    CrownLeaf& leaf = puff.mLeaves[puff.mCount++];
    leaf.mOffset    = branch.pos;
    leaf.mLeft      = (branch.up - branch.right) * (kLeafSize * 0.5f);
    leaf.mTop       = branch.up * kLeafSize;
    leaf.mRight     = (branch.up + branch.right) * (kLeafSize * 0.5f);
    leaf.mBright    = bright;
}

// Ветка раздваивается, пока узлу хватает запаса роста; на предельной глубине и
// без узла на её месте лист
void CrownBuilder::GrowBranch(Puff& puff, int32 depth, const Matrix& parent, TreeNode* node, float length) const {
    if (depth >= kDepth || !node) {
        AddLeaf(puff, parent, node ? node->leafBright : 0.0f);
        return;
    }
    const float sway       = static_cast<float>(node->Wobble(mTimeCos));
    const float leftAngle  = sway * kBranchSwayAngle + kBranchSplitAngle;
    const float rightAngle = (1.0f - sway) * kBranchSwayAngle + kBranchSplitAngle;
    const Matrix step      = Matrix::Translation(0.0f, 0.0f, length) * parent;
    GrowBranch(puff, depth + 1, mBranchTilt * Matrix::RotationY(leftAngle * kDeg2Rad) * step, node->GrowLeft(), length * kLengthDecay);
    GrowBranch(puff, depth + 1, mBranchTilt * Matrix::RotationY(-rightAngle * kDeg2Rad) * step, node->GrowRight(), length * kLengthDecay);
}
