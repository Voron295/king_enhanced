#include "game/road/RoadSegment.h"

dVector3 dRoadSegment::GetPointAt(double t, int id) {
    const dVector3& cur  = mData.mVectors[id];
    const dVector3& next = mData.mVectors[id + 1];
    double omt           = 1.0 - t;
    dVector3 out;
    out.x = cur.x * omt + next.x * t;
    out.y = cur.y * omt + next.y * t;
    out.z = cur.z * omt + next.z * t;
    return out;
}

dVector3 dRoadSegment::GetTangentAt(double /*t_ignored*/, int id) {
    const dVector3& cur  = mData.mVectors[id];
    const dVector3& next = mData.mVectors[id + 1];
    dVector3 out;
    out.x = next.x - cur.x;
    out.y = next.y - cur.y;
    out.z = next.z - cur.z;
    return out;
}

int dRoadSegment::VectorCount() {
    return (int)mData.mVectors.size() - 1;
}

// --- Форвардеры слотов класса A в тела dRoadSegmentData ---

int dRoadSegment::FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) {
    return mData.FindNearestInRange(v, ioMinDist, outT, outVectorId, tLo, vecLo, tHi, vecHi);
}

int dRoadSegment::FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) {
    return mData.FindNearest(v, ioMinDist, outT, outVectorId);
}

int dRoadSegment::GetNearestVector(double* t, double* offset, double* accuracy, int* vectorId) {
    return mData.GetNearestVector(t, offset, accuracy, vectorId);
}

int dRoadSegment::StepVector(double* t, double dir, int* vectorId) {
    return mData.StepVector(t, dir, vectorId);
}

// Вызыватель - сборщик дорог Way::BuildRoadFromAnchors (сегмент против
// направления дороги).
void dRoadSegment::Reverse() {
    int bit4 = mFlags & kFlagOneWayForward;
    int bit8 = mFlags & kFlagOneWayBackward;
    mFlags &= ~kFlagOneWayMask;
    if (bit4) {
        mFlags |= kFlagOneWayBackward;
    }
    if (bit8) {
        mFlags |= kFlagOneWayForward;
    }
    mData.Reverse();
}

double dRoadSegment::PartialLength(double t0, int i0, double t1, int i1) {
    return mData.PartialLength(t0, i0, t1, i1);
}

double dRoadSegment::TotalLength() {
    return mData.TotalLength();
}
