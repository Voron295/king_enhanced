#include "game/config/SchemeConfigLoad.h"

#include "game/ai/Player.h"                // PrintAimsLog
#include "game/scheme/SchemeError.h"       // Scheme_AssertNonNull
#include "game/scheme/SchemeFilePort.h"    // Scheme_OpenInputPort
#include "game/scheme/SchemeInterpreter.h" // gSchemeInterpreter (ctx ридера)
#include "game/scheme/SchemeItem.h"
#include "game/scheme/SchemePort.h"
#include "game/scheme/SchemeReader.h" // Scheme_ReadDatum

// Открыть .sch каталога уровня как input-порт (тег 11); mAux порта остаётся 0.
bool SchemeConfig_OpenFileOptional(SchemeValue& port, const char* fileName) {
    int flags = SchemeFilePort::kOpenRead;
    {
        SchemeValue opened = Scheme_OpenInputPort(0, fileName, &flags);
        port               = SchemePortPtr(opened);
    }

    if (!port.mObj) {
        Scheme_AssertNonNull(0, 1);
    }
    if (port.IsImmediate()) {
        Scheme_AssertNonNull(4, 1);
    }
    return !static_cast<SchemePort*>(port.mObj)->IsNotOpen();
}

SchemeValue SchemeConfig_OpenFile(const char* fileName, int aimsLine) {
    SchemeValue port;
    // Severity 100 завершает игру, поэтому дальше порт всегда валиден.
    if (!SchemeConfig_OpenFileOptional(port, fileName)) {
        PrintAimsLog(23, 100, kAiMainFile, kAiMainId, aimsLine, "Cannot open", fileName, "");
    }
    return port;
}

// Прочитать одно выражение из порта; копию handle'а потребляет Scheme_ReadDatum.
SchemeValue SchemeConfig_ReadDatum(SchemeValue& port) {
    return Scheme_ReadDatum(&gSchemeInterpreter, port);
}
