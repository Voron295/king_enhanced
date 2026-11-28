#include "game/vehicle/VehicleParamSlots.h"

#include <cstring>

VehicleParamSlots::~VehicleParamSlots() {
    if (mNodes[0]) {
        if (mNodes[0]->mData) {
            delete[] mNodes[0]->mData;
        }
        delete mNodes[0];
    }
    if (mNodes[1]) {
        if (mNodes[1]->mData) {
            delete[] mNodes[1]->mData;
        }
        delete mNodes[1];
    }
}

void VehicleParamSlots::Set(const VehicleParamNode* src, uint32 idx) {
    if (idx >= 2) {
        return;
    }
    VehicleParamNode* old = mNodes[idx];
    if (old) {
        if (old->mData) {
            delete[] old->mData;
        }
        delete old;
    }
    if (!src) {
        mNodes[idx] = nullptr;
        return;
    }
    VehicleParamNode* node = new VehicleParamNode;
    node->mTypeTag         = src->mTypeTag;
    node->mPassAllowed     = src->mPassAllowed;
    node->mCount           = src->mCount;
    node->mData            = new int[src->mCount];
    std::memcpy(node->mData, src->mData, 4 * src->mCount);
    mNodes[idx] = node;
}
