#include "game/ai/AiRec08.h"

#include "net/InetDataRead.h"

// 0x471D60 - 8 байт отметки побитово.
void AiRec08::ReadInetData(char** data) {
    InetReadRaw(data, &mExpiryTime);
}
