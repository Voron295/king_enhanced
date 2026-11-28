#include "game/ai/PlayerGuilt.h"

#include "core/GameHeap.h"
#include "game/ai/Player.h" // PrintAimsLog + пара (kAiPlayFile, kAiPlayId)
#include "net/InetDataRead.h"
#include "net/InetDataWrite.h"

// 0x472780
void GuiltCharge::WriteInetData(std::vector<char>* out) {
    InetSubBlock block(*out, "CGLT");

    InetWriteRaw(*out, mViolationMask);
    InetWriteRaw(*out, mAmount);
}

// 0x472910
void PlayerGuilt::WriteInetData(std::vector<char>* out) {
    InetSubBlock block(*out, "GILT");

    mPoliceCharge.WriteInetData(out);
    mMafiaDebt.WriteInetData(out);
    InetWriteRaw(*out, mHasContraband);
    InetWriteRaw(*out, mSpeedingFine);
    InetWriteRaw(*out, mRedLightFine);
    InetWriteRaw(*out, mBriberyFine);
    InetWriteRaw(*out, mIsTractorStolen);
    InetWriteRaw(*out, mHasMafiaCargo);
}

// Чтение из потока побитовое: double в "GILT" лежат невыровненно.
static const int32 kTagCGLT = InetMakeTag('C', 'G', 'L', 'T');
static const int32 kTagGILT = InetMakeTag('G', 'I', 'L', 'T');

// 0x472830. Чужой тег - фатальный ассерт (severity 100), только на порченом
// сохранении.
void GuiltCharge::ReadInetData(char** data) {
    InetReadSubBlock block(data);

    if (block.tag() == kTagCGLT) {
        InetReadRaw(data, &mViolationMask);
        InetReadRaw(data, &mAmount);
    } else {
        PrintAimsLog(0, 100, kAiPlayFile, kAiPlayId, 225, "Game load error 0678", gPoolFreeListsText, gPoolFreeListsText);
    }
}

// 0x472A50
void PlayerGuilt::ReadInetData(char** data) {
    InetReadSubBlock block(data);

    if (block.tag() == kTagGILT) {
        mPoliceCharge.ReadInetData(data);
        mMafiaDebt.ReadInetData(data);
        InetReadRaw(data, &mHasContraband);
        InetReadRaw(data, &mSpeedingFine);
        InetReadRaw(data, &mRedLightFine);
        InetReadRaw(data, &mBriberyFine);
        InetReadRaw(data, &mIsTractorStolen);
        InetReadRaw(data, &mHasMafiaCargo);
    } else {
        PrintAimsLog(0, 100, kAiPlayFile, kAiPlayId, 257, "Game load error 0679", gPoolFreeListsText, gPoolFreeListsText);
    }
}
