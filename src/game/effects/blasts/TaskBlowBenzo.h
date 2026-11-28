#pragma once
#include "game/tasks/Task.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <stddef.h>

class ItemBenzo;
class TheGame;

// Callback колонки заправки: mode 0 - колонка взорвана, 1 - сгорела, 2 - только запрос.
// Возврат != 0 - колонка была взорвана или сгорела ещё до вызова
using BenzoPumpCallback = int32 (*)(int32 pump, int32 mode, ItemBenzo* benzo);

// 0x64D554 - взрыв колонок заправки: первой рвётся задетая колонка, соседние -
// примерно через 4 и 8 с
class TaskBlowBenzo : public Task {
public:
    float mBlowTimes[3] {};  // i * 4 + разброс +-1.5
    int32 mBlowStarted[3] {};
    Vector3 mOffsets[3];     // колонки в осях заправки, в порядке подрыва
    int32 mPumpIds[3] {};
    int32 mBlowFrames[3] {}; // кадры после взрыва колонки
    float mMaxBlowTime;      // не читается
    float mEndTime;
    float mElapsed {};
    TheGame* mGame;
    Matrix mPose; // поза заправки
    BenzoPumpCallback mCallback;
    // Заправка - по записи реестра: взрыв и пожар переживают выгрузку её модуля
    int32 mBenzoVrIndex;

    // 0x4DD320 - pump вне 0..1 - как 2
    TaskBlowBenzo(TheGame* game, const Matrix* pose, int32 pump, BenzoPumpCallback callback, ItemBenzo* benzo);

    // 0x4DD690
    void Process() override;
};

// 0x4BA220 - взрыв колонки pump заправки benzo в позе pose
TaskBlowBenzo* CreateTaskBlowBenzo(const Matrix* pose, int32 pump, BenzoPumpCallback callback, ItemBenzo* benzo);

// Колбэк колонки заправки записи benzoVrIndex. Выгруженная заправка считается уже взорванной: колбэк не зовётся
int32 CallBenzoPump(BenzoPumpCallback callback, int32 pump, int32 mode, int32 benzoVrIndex);
