#include "game/tasks/TaskPager.h"

#include "audio/Sound.h"
#include "core/GameClock.h"
#include "game/ai/AiWorldStart.h"     // LooseSemitrailer
#include "game/ai/Player.h"           // GetCurrentPlayerId, PlayerId
#include "game/core/SceneElement.h"   // GetDepthModeForRes
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h" // gViewerInstance
#include "game/vehicle/Tractor.h"     // Tractor::mTrailer - сцепленный полуприцеп
#include "game/vehicle/Vehicle.h"
#include "game/world/NamedResourceStorage.h"
#include "ui/Font.h"
#include "ui/hud/HudDraw.h"

#include <cstring>

TaskPager* gTaskPager = nullptr; // 0x6F3458

// Момент (мс, GameTimeMs) отцепки полуприцепа игроком.
static double gSemitrailerDropMs = 0.0;
// Остаток (мс) от предыдущего шага анимации пейджера: то, что не уложилось в целые 50 мс,
// переносится в следующий кадр.
static double gPagerAnimCarryMs = 0.0;

// 0x5696F0. Планирование (TaskManager::Add + Start) - внутри конструктора.
TaskPager::TaskPager(TheGame* game)
    : Task("pager", TaskPhase::kHud) {
    mTheGame = game;

    game->mTaskManager.Add(this);
    Task::Start();

    mSpriteData            = Sprite::gDefaultStateDataTmp4;
    mSpriteData.mFillColor = 5;

    mMatrixFont = Font::LoadFromFile("matrix.fon");
    mIconFont   = Font::LoadFromFile("icon.fon");

    // Каталог в именах без подчёркивания ("m15\" / "m16\"), в отличие от TaskMess ("m_15\").
    const char* tabloName;
    if (GetDepthModeForRes() == kResDepth15) {
        mPagerBlinkMask = NamedResourceStorage::GetByName<Mask>("m15\\pager_a.msk");
        mPagerPanelMask = NamedResourceStorage::GetByName<Mask>("m15\\pager_p.msk");
        tabloName       = "m15\\tablo.txr";
    } else {
        mPagerBlinkMask = NamedResourceStorage::GetByName<Mask>("m16\\pager_a.msk");
        mPagerPanelMask = NamedResourceStorage::GetByName<Mask>("m16\\pager_p.msk");
        tabloName       = "m16\\tablo.txr";
    }
    mTabloTexture = NamedResourceStorage::GetByName<Texture>(tabloName);

    mPagerSound     = NamedResourceStorage::GetByName<Sound>("pagerSound");
    mEmptyTankSound = NamedResourceStorage::GetByName<Sound>("emptytankSound");

    // Усечение к нулю
    mLastPushTimeMs = static_cast<int32>(static_cast<int64>(GameTimeMs()));
}

// 0x5698C0. Оба шрифта - собственность задачи.
TaskPager::~TaskPager() {
    if (gTaskPager == this) {
        gTaskPager = nullptr;
    }
    delete mMatrixFont;
    delete mIconFont;
}

// 0x569940 - поставить строку в очередь пейджера. Строка длиннее 127 символов и занятый слот
// отбрасываются; повтор последней принятой строки - только через 10 с (NaN тоже давит повтор).
void TaskPager::PushMessage(const char* text) {
    if (strlen(text) >= 0x80) {
        return;
    }
    if (mMessageQueue[mQueueWriteIndex][0]) {
        return;
    }
    int32 prev = mQueueWriteIndex - 1;
    if (prev < 0) {
        prev += 4;
    }
    if (strcmp(text, mMessageQueue[prev]) == 0 && !(GameTimeMs() - mLastPushTimeMs >= 10000.0)) {
        return;
    }
    mLastPushTimeMs = static_cast<int32>(static_cast<int64>(GameTimeMs()));
    strcpy(mMessageQueue[mQueueWriteIndex++], text);
    mQueueWriteIndex %= 4;
}

// 0x56A990. Индекс истории крутится знаковым % 4.
void TaskPager::RecallLastMessage() {
    strcpy(mCurrentMessage, mShownMessages[mHistoryReadIndex]);
    mHistoryReadIndex = (mHistoryReadIndex + 1) % 4;
    mRecallShown      = 1;
    mShowTimeStart    = GameTimeMs();
}

// 0x56AA00. Остатки % 4 у обоих индексов знаковые, порог закрытия 1100 - знаковое сравнение.
void TaskPager::OnHud() {
    // --- 1. Автомат "полуприцеп отцепился" -------------------------------
    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    // Гейт означает "мы за рулём тягача"
    if (vehicle && vehicle->GetTowRole() == Vehicle::kTowTractor) {
        Tractor* const tractor =
            static_cast<Tractor*>(gViewerInstance->mAttachedVehicle);
        if (tractor->mTrailer) {
            mSemitrailerState = 1;
        } else if (mSemitrailerState == 1) {
            // Полуприцеп только что пропал - оформить "брошен игроком".
            PlayerId player = GetCurrentPlayerId();
            LooseSemitrailer(player);
            mSemitrailerState  = 2;
            gSemitrailerDropMs = GameTimeMs();
        } else if (mSemitrailerState == 2) {
            const double deadline = gSemitrailerDropMs + 10000.0;
            if (GameTimeMs() > deadline) {
                mSemitrailerState = 0;
            }
        }
    } else {
        mSemitrailerState = 0;
    }

    // --- 2. Анимация пейджера --------------------------------------------
    if (mShowingCounter == 1) {
        // Пейджер закрыт: ждём новую строку в очереди
        const char* const slot = mMessageQueue[mQueueReadIndex];
        if (*slot) {
            strcpy(mCurrentMessage, slot);
            mMessageQueue[mQueueReadIndex][0] = 0;
            mQueueReadIndex                   = (mQueueReadIndex + 1) % 4;

            const double now   = GameTimeMs();
            Sound* const sound = mPagerSound; // прочитан до записи полей
            mShowingCounter    = 2;
            mShowTimeStart     = now;
            mRecallShown       = 0;
            if (sound) {
                sound->Play(0.2f, 0.2f);
            }
        } else if (mRecallShown) {
            // Режим "перечитать" (взводит RecallLastMessage) живёт 10 секунд
            const double deadline = mShowTimeStart + 10000.0;
            if (GameTimeMs() > deadline) {
                mRecallShown = 0;
            }
        }
    } else {
        // Шаг анимации не чаще, чем раз в 50 мс
        const double deadline = mShowTimeStart + 50.0;
        if (GameTimeMs() > deadline) {
            const double now     = GameTimeMs();
            const int32 counter  = mShowingCounter;
            const double elapsed = now - mShowTimeStart + gPagerAnimCarryMs;
            if (counter) {
                // counter + elapsed * 0.02 с усечением
                mShowingCounter =
                    static_cast<int32>(static_cast<int64>(elapsed * 0.02 + static_cast<double>(counter)));
                // Остаток от целых 50 мс (знаковый) уходит в перенос
                const int32 whole = static_cast<int32>(static_cast<int64>(elapsed));
                gPagerAnimCarryMs = static_cast<double>(whole % 50);
            } else {
                // elapsed выбрасывается
                mShowingCounter   = 1;
                mRefreshCounter   = 0;
                gPagerAnimCarryMs = 0.0;
            }
            mShowTimeStart = now;
        }
    }

    // Строка короче напечатанного - доматываем счётчик до конечного значения
    if (mShowingCounter > 1 && mShowingCounter < 0x3E8 && static_cast<int32>(strlen(mCurrentMessage)) < mShowingCounter - 1) {
        mShowingCounter = 0x3E8;
    }

    // --- 3. Строка добежала до конца - в историю --------------------------
    if (mShowingCounter > 1100) {
        mShowingCounter   = 0;
        const double now  = GameTimeMs();
        const int32 index = mShownWriteIndex;
        mShowTimeStart    = now;
        // Приёмник берётся по старому значению индекса, % 4 - к новому, уже после копирования
        mShownWriteIndex = index + 1;
        strcpy(mShownMessages[index], mCurrentMessage);
        mShownWriteIndex %= 4;
        mCurrentMessage[0] = 0;
    }

    UpdateHud();
    UpdateStatusPanelSound();
}
