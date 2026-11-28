#include "game/ai/DsstData.h"

#include "net/InetDataRead.h"
#include "net/InetDataWrite.h"

// 0x471D80. Поток (36 байт): mDirFlags(4), mNodeId(4), mRoadId(4), mT(8, битовая
// копия double), mVectorId(4), mSegmentId(4), mHopIndex(4), mFlag(4).
void DsstData::WriteInetData(std::vector<char>* out) {
    InetWritePositionId(*out, mPosition);
    InetWriteRaw(*out, mFlag);
}

// 0x471E80 - mT копируется побитово.
void DsstData::ReadInetData(char** data) {
    InetReadRaw(data, &mPosition.mDirFlags);
    InetReadRaw(data, &mPosition.mNodeId);
    InetReadRaw(data, &mPosition.mRoadId);
    InetReadRaw(data, &mPosition.mT);
    InetReadRaw(data, &mPosition.mVectorId);
    InetReadRaw(data, &mPosition.mSegmentId);
    InetReadRaw(data, &mPosition.mHopIndex);
    InetReadRaw(data, &mFlag);
}
