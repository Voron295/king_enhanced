#include "graphics/TreeNode.h"

#include "core/KingRand.h"

// 0x5CB9C0
TreeNode::TreeNode(TreeNode* parentNode, float len) {
    parent     = parentNode;
    wobbleBase = (float)(VisualRand() * (double)kKingRandScale);
    // 0.1/32767
    leafBright = (float)(VisualRand() * (double)3.051851e-06f);
    if (!parent) {
        length = len;
        // 0.5/32767
        vigor = (float)(VisualRand() * (double)1.5259255e-05f + 1.0f);
    } else {
        length = len;
        vigor  = (float)(parent->vigor - VisualRand() * (double)kKingRandScale * vigorDecay);
    }
}

// 0x5CBA80. Порядок удаления детей: left, right, next; parent обнуляется последним
TreeNode::~TreeNode() {
    if (left) {
        delete left;
        left = nullptr;
    }
    if (right) {
        delete right;
        right = nullptr;
    }
    if (next) {
        delete next;
        next = nullptr;
    }
    parent = nullptr;
}

// 0x5CBAF0. Рост только при упорядоченном vigor >= 0.
TreeNode* TreeNode::GrowLeft(float len) {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!left) {
        left = new TreeNode(this, len);
    }
    return left;
}

// 0x5CBB40
TreeNode* TreeNode::GrowRight(float len) {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!right) {
        right = new TreeNode(this, len);
    }
    return right;
}

// 0x5CBB90
TreeNode* TreeNode::Advance(float len) {
    if (!(vigor >= 0.0f)) {
        return nullptr;
    }
    if (!next) {
        next        = new TreeNode(this, len);
        next->vigor = 1.0f;
    }
    return next;
}

// 0x5CBBF0 - ветровое колебание узла: cos(time) * 0.1 + база угла узла. cos времени общий для
// всех узлов кадра, его считает вызывающий
double TreeNode::Wobble(double cosTime) const {
    return cosTime * 0.1 + wobbleBase;
}
