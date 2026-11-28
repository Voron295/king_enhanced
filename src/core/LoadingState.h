#pragma once
#include "core/common.h"

namespace platform {
struct WindowEvent;
}

// Загрузка игры идёт синхронно внутри одного обработчика меню. Пока она идёт,
// окно обслуживается из тика полосы загрузки: управление окном работает, ввод
// в игру не попадает, закрытие окна откладывается до конца загрузки.
void BeginGameLoading();
// Конец загрузки: отложенные закрытие окна и запрос завершения ставятся в очередь заново
void EndGameLoading();
bool IsGameLoading();

// Разобрать очередь событий окна
void PumpLoadingMessages();

// Событие окна на время загрузки. true - событие поглощено
bool HandleLoadingWindowEvent(const platform::WindowEvent& event);
