#include "graphics/TreeNode.h"

#include "core/KingRand.h"

// Свой поток случайных чисел: кадр, в котором построена первая крона, не сдвигает VisualRand
// дождя, капель и частиц
static uint32 sBranchRandState = 0x43524F57u;

static int32 BranchRand() {
    return MsvcRandNext(sBranchRandState);
}

// 0x5CB9C0
TreeNode::TreeNode(const TreeNode* parent) {
    wobbleBase = (float)(BranchRand() * (double)kKingRandScale);
    // 0.1/32767
    leafBright = (float)(BranchRand() * (double)3.051851e-06f);
    if (!parent) {
        // 0.5/32767
        vigor = (float)(BranchRand() * (double)1.5259255e-05f + 1.0f);
    } else {
        vigor = (float)(parent->vigor - BranchRand() * (double)kKingRandScale * vigorDecay);
    }
}

// 0x5CBA80
TreeNode::~TreeNode() {
    delete left;
    delete right;
    delete next;
}

// 0x5CBAF0. Рост только при упорядоченном vigor >= 0.
TreeNode* TreeNode::GrowLeft() {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!left) {
        left = new TreeNode(this);
    }
    return left;
}

// 0x5CBB40
TreeNode* TreeNode::GrowRight() {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!right) {
        right = new TreeNode(this);
    }
    return right;
}

// 0x5CBB90
TreeNode* TreeNode::Advance() {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!next) {
        next        = new TreeNode(this);
        next->vigor = 1.0f;
    }
    return next;
}

// 0x5CBBF0 - ветровое колебание узла: cos(time) * 0.1 + база угла узла. cos времени общий для
// всех узлов кадра, его считает вызывающий
double TreeNode::Wobble(double cosTime) const {
    return cosTime * 0.1 + wobbleBase;
}
