#include "game/weather/TaskThunders.h"

#include "core/KingRand.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/weather/ThunderFlash.h"
#include "game/world/Room.h"
#include "math/Matrix.h"

#include <cstring>

// 0x5A51F0
TaskThunders::TaskThunders(TheGame* game, const char* flashMaterial, const char* thunderSound, double interval, double soundVolume)
    : Task(100, "thunders") {
    mTheGame = game;
    mFlags   = 0;

    // Обе строки - собственные копии; освобождает их деструктор
    mFlashMaterial = new char[strlen(flashMaterial) + 1];
    strcpy(mFlashMaterial, flashMaterial);
    mThunderSound = new char[strlen(thunderSound) + 1];
    strcpy(mThunderSound, thunderSound);

    // Отсчёт до первой вспышки идёт от момента создания задачи
    mLastFlashTime = game->mTimePassed;
    mInterval      = interval;
    mSoundVolume   = soundVolume;

    mTheGame->mTaskManager.Add(this);
}

// 0x5A5320. Сперва освобождается материал, потом звук
TaskThunders::~TaskThunders() {
    delete[] mFlashMaterial;
    delete[] mThunderSound;
}

// 0x5A5380
void TaskThunders::Process() {
    TheGame* game = mTheGame;

    // NaN тоже заходит в ветку
    if (!(mInterval + mLastFlashTime >= game->mTimePassed) && (mFlags & kFlagDisabled) == 0) {
        mLastFlashTime = game->mTimePassed;

        BlockBase* parent = game->mBackgroundObject;

        // Разброс вспышки поперёк взгляда: [-300, +300)
        const float side = (float)(VisualRand() % 600 - 300);

        const Matrix vm = mTheGame->GetViewMatrix();
        // Точка вспышки: 300 единиц вперёд, 20 вверх, side вправо от камеры;
        // высота - константа, из матрицы вида НЕ берётся
        Vector3 flashPos = vm.TransformPoint({side, 300.0f, 20.0f});
        flashPos.z       = 20.0f;

        if (!parent) {
            // Фона сцены нет - вешаем вспышку на блок текущей комнаты
            Room* room = game->mCurrentRoom;
            parent     = room ? room->GetRoom() : nullptr;
        }

        ThunderFlash* flash = new ThunderFlash(mTheGame, parent, flashPos, 20.0, mFlashMaterial, mThunderSound);
        flash->SetSoundVolume(mSoundVolume);
        flash->Activate(1);
        mFlags |= kFlagFlashActive;
    }

    // Признак "вспышка активна" живёт ровно секунду от момента спавна
    if (!(mLastFlashTime + 1.0 >= mTheGame->mTimePassed)) {
        mFlags &= ~kFlagFlashActive;
    }
    AddNodeToManager(1);
}
