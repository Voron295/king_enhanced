#include "net/NetLog.h"

#include "core/GameClock.h"
#include "io/FilePath.h"
#include "net/InetMessage.h"
#include "net/NetDevSettings.h"
#include "platform/Platform.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

namespace {

FILE* gLogFile     = nullptr;
bool gLogChecked   = false;
int32 gRepeatCount = 0;
std::string gLastLine;

FILE* LogFile() {
    if (!gLogChecked) {
        gLogChecked = true;
        if (gNetDevSettings.log) {
            char name[64];
            std::snprintf(name, sizeof(name), "net_log_%u.txt", platform::ProcessId());
            gLogFile = FilePath::OpenFile(name, "w");
        }
    }
    return gLogFile;
}

void WriteLine(const std::string& line, bool collapse) {
    FILE* const file = LogFile();
    if (!file) {
        return;
    }
    if (collapse && line == gLastLine) {
        ++gRepeatCount;
        return;
    }
    if (gRepeatCount > 0) {
        std::fprintf(file, "            ... x%d\n", gRepeatCount + 1);
    }
    gRepeatCount = 0;
    gLastLine    = collapse ? line : std::string();
    std::fprintf(file, "%10.0f  %s\n", GameTimeMs(), line.c_str());
    std::fflush(file);
}

} // namespace

void NetLog(const char* format, ...) {
    char text[512];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    WriteLine(text, false);
}

void NetLogPacket(const char* direction, int32 player, const char* data, int32 size) {
    if (!LogFile()) {
        return;
    }
    char text[64];
    std::snprintf(text, sizeof(text), "%s player %d:", direction, player);
    std::string line = text;

    // Состав: тег блока и его тип, одинаковые подряд - со счётчиком
    int32 offset   = 8;
    int32 lastTag  = -1;
    int32 lastType = 0;
    int32 count    = 0;
    for (;;) {
        int32 tag  = -1;
        int32 type = 0;
        int32 next = size;
        if (offset + 5 <= size) {
            tag = static_cast<uint8>(data[offset]);
            std::memcpy(&type, data + offset + 1, 4);
            int32 length = tag == InetMessage::kPoseBlock ? 0x1E : 9;
            if (tag == InetMessage::kDataBlock && offset + 9 <= size) {
                int32 dataSize;
                std::memcpy(&dataSize, data + offset + 5, 4);
                length = 9 + dataSize;
            }
            next = length > 0 ? offset + length : size;
        }
        if (count > 0 && (tag != lastTag || type != lastType)) {
            std::snprintf(text, sizeof(text), " %02X:%d x%d", lastTag, lastType, count);
            line += text;
            count = 0;
        }
        if (tag < 0) {
            break;
        }
        lastTag  = tag;
        lastType = type;
        ++count;
        offset = next;
    }
    WriteLine(line, true);
}
