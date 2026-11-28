#pragma once
#include "core/common.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>

class SceneElement;
struct ModuleLoadContext;

// Фоновая подгрузка игрового модуля. Заявку подаёт GameBase::UpdateBackgroundStage по форме-маркеру под позицией
// стриминга: stage 0 слота 21 - в главном потоке, stage 1 - в рабочем, stage 2 (Finish) - снова в главном.
// Пока mPendingModuleName не пуст, загрузка считается идущей

class BackgroundModuleLoad {
public:
    double mRequestTime;             // время заявки либо прошлого подъёма приоритета
    int32 mRequestKey;               // ключ имени прошлой заявки (-1 - сброс)
    char* mPendingModuleName;        // имя догружаемого модуля (nullptr - нет)
    ModuleLoadContext* mLoadContext; // ctx для слота 21 LoadModuleStage
    SceneElement* mOwner;            // кому принадлежит загрузка

    // 0x5E4360 - поля и рабочий поток
    explicit BackgroundModuleLoad(SceneElement* owner);
    // 0x5E43D0: дождаться идущей загрузки и остановить поток
    ~BackgroundModuleLoad();

    // 0x5E4420 - завершающая стадия догрузки: stage 2 слота 21, активация записей модуля в реестре и сброс заявки
    void Finish();
    // Идущую загрузку довести до конца: дождаться stage 1 и выполнить Finish
    void CompletePending();
    // 0x5E4460 - заявка на фоновую догрузку модуля, чьё имя лежит в данных формы-маркера (kind 0xFFF из точечного
    // запроса UpdateBackgroundStage). Повтор при идущей загрузке через 6 с поднимает приоритет потока
    void Request(int32 kind, int32* data);

private:
    // 0x5E4310 - тело рабочего потока: ждать пробуждения (не дольше 30 с),
    // выполнить stage 1 заявки, при mStopRequested - выйти
    void ThreadMain();
    void WaitStage1Done();

    // Поля под mMutex: mWakeRequested, mStopRequested; mDone пишет рабочий
    // поток после stage 1 и сбрасывает главный в Finish
    std::mutex mMutex;
    std::condition_variable mWake;      // будит рабочий поток
    std::condition_variable mStageDone; // будит ждущий главный поток
    bool mWakeRequested = false;
    bool mStopRequested = false;        // просьба потоку завершиться
    std::atomic<bool> mDone {};         // поток закончил stage 1
    std::thread mThread;                // рабочий поток
};
