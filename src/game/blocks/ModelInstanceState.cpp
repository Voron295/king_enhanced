#include "game/blocks/ModelInstanceState.h"

#include "game/blocks/BlockBase.h"

void ModelInstanceState::SetList(BlockBase* key, int32 list) {
    if (!key || key->mType != BlockType::Ref || list < 0 || list >= key->GetSubBlocksCount()) {
        return;
    }
    for (KeyList& entry : mLists) {
        if (entry.mKey == key) {
            entry.mList = list;
            return;
        }
    }
    mLists.push_back({key, list});
}

int32 ModelInstanceState::FindList(const BlockBase* key) const {
    for (const KeyList& entry : mLists) {
        if (entry.mKey == key) {
            return entry.mList;
        }
    }
    return -1;
}

void ModelInstanceState::SetMatrix(BlockBase* space, const Matrix& matrix) {
    if (!space || space->mType != BlockType::Space) {
        return;
    }
    for (SpaceMatrix& entry : mMatrices) {
        if (entry.mSpace == space) {
            entry.mMatrix = matrix;
            return;
        }
    }
    mMatrices.push_back({space, matrix});
}

const Matrix* ModelInstanceState::FindMatrix(const BlockBase* space) const {
    for (const SpaceMatrix& entry : mMatrices) {
        if (entry.mSpace == space) {
            return &entry.mMatrix;
        }
    }
    return nullptr;
}
