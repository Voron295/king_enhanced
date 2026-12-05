#include "game/effects/particles/TaskUnManager.h"

#include "core/Log.h"
#include "game/core/TheGame.h"
#include "game/effects/particles/NodePool.h"
#include "game/tasks/TaskManager.h"

namespace {

const char* const kSrcFile = "C:\\Nek\\VRAPPLVS\\TRUCK\\mmt.cpp";
const char* const kSrcDate = "Dec  4 2007";
const int32 kAssertCode    = 0x88762711;

} // namespace

TaskUnManager* gTaskUnManager = nullptr; // 0x6F4BF8

// 0x579500
TaskUnManager::TaskUnManager(TheGame* game)
    : Task("UnManager", TaskPhase::kPrepare) {
    // Пулы обновляются после всех, кто рождает частицы в этом кадре
    SetOrder(PrepareOrder::kLast);
    game->mTaskManager.Add(this);
}

// 0x5795E0 - разрушение всех пулов
TaskUnManager::~TaskUnManager() {
    // Счётчик перечитывается на каждой итерации
    for (uint32 i = 0; i < mPoolCount; ++i) {
        NodePool* pool = mPools[i];
        delete pool;
    }
    mPoolCount = 0;
}

// 0x579590 - проверка на равенство 100: недостижимо при 17 пулах
void TaskUnManager::AddPool(NodePool* pool) {
    const uint32 count = mPoolCount;
    if (count == kMaxPools) {
        KingReportError(kAssertCode, " File = %s, Line = #%ld, Date = %s ", kSrcFile, 142, kSrcDate);
        return; // пул просто теряется
    }
    mPools[count] = pool;
    ++mPoolCount;
}

// 0x579670 - двухфазный драйвер частиц. Фаза 1: Update по занятым узлам каждого пула;
// узлы вставляются в голову, поэтому внешняя петля прогоняет и новые узлы до прежней головы -
// частица, рождённая в Update, обновляется в том же кадре. Фаза 2: после всех Update - снос
// помеченных узлов (dtor наследника и PoolFree)
void TaskUnManager::OnPrepareFrame() {
    for (uint32 i = 0; i < mPoolCount; ++i) {
        NodePool* pool     = mPools[i];
        PoolNode* sentinel = nullptr;
        PoolNode* head     = nullptr;
        do {
            head = pool->Next(nullptr);
            for (PoolNode* cur = head; cur != sentinel;) {
                PoolNode* next = pool->Next(cur); // снимается до Update
                cur->Update();
                cur = next;
            }
            sentinel = head;
        } while (pool->Next(nullptr) != head);
    }

    for (uint32 i = 0; i < mPoolCount; ++i) {
        NodePool* pool = mPools[i];
        PoolNode* cur  = pool->Next(nullptr);
        while (cur) {
            PoolNode* next = pool->Next(cur); // снимается до сноса
            if (cur->mDead) {
                delete cur;                   // dtor узла и PoolFree
            }
            cur = next;
        }
    }
}
