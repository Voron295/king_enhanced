#include "game/economy/VehCoeff.h"

#include "net/InetDataRead.h"
#include "net/InetDataWrite.h"

void VehCoeff::WriteInetData(std::vector<char>* out) {
    InetWriteRaw(*out, mId);
    InetWriteRaw(*out, mCoeff);
}

void VehCoeff::ReadInetData(char** data) {
    InetReadRaw(data, &mId);
    InetReadRaw(data, &mCoeff);
}
