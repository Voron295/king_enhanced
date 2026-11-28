#pragma once
#include "game/core/SyncGame.h"
#include "game/world/GameModule.h"
#include "math/Matrix.h"

// ItemSyncGame - уровень L3 цепочки TheGame: id и рождение динамических предметов для синхронизации,
// vtable 0x651B00. Новые слоты L3: 56 SpawnWorldObject, 57 SpawnWorldObjectById
class ItemSyncGame : public SyncGame {
public:
    // ---- поля L3 ----
    int mNetItemIdBase {};            // = 10000*cfg+1000
    uint8 mNetItemIdUsed[1000] {};    // занятость id: индекс (id - mNetItemIdBase) / 10
    float mXPyramidF {};              // = mXPyramid (OnSessionStart)
    float mYPyramidF {};              // = mYPyramid
    GameModule* mLoadScreenModule {}; // модуль экрана загрузки (палитра меню)

    // 0x5C52D0 - из полей уровня только база сетевых id
    explicit ItemSyncGame(Rect* rect)
        : SyncGame(rect) {
        ResetNetItemIdBase();
    }

    // 0x5C5340 (слот 35) - конец сессии на уровне L3: пересчёт базы локальных сетевых id и гашение таблицы
    // их занятости, затем прямой вызов тела L2
    void OnSessionEnd() override;

    // 0x5C5330 (слот 34) - тело L1
    void OnSessionStart() override { GameBase::OnSessionStart(); }

    // 0x5C5370 - база локальных сетевых id предметов из настроек приложения: 10000 * field_1B0 + 1000.
    // Пара к TheGame::AllocNetItemId, которая выдаёт mNetItemIdBase + idx * 10
    void ResetNetItemIdBase();

    // 0x5C58D0 (слот 53) - приёмник сообщений о предметах: 900/903 "предмет родился" (развернуть запись в спавнер
    // слота 56/57), 904 "предмет жив/умер" (правка бита Hidden у гостевой записи); запись короче своего формата пропускается
    int ProcessNetMessage(int msgId, char* data, int size) override;

    // Новые виртуалы L3 (слоты 56/57), базовое тело - заглушка. Аргументы: три строки-буфера, taskId, радиус,
    // vr-индекс, матрица позы по значению и netId
    virtual void SpawnWorldObject(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) {}
    virtual void SpawnWorldObjectById(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) {}
};
