#pragma once
#include "core/common.h"
#include "io/CfbStorage.h"
#include "io/CfbStream.h"

#include <memory>

class SpriteList;
class Texture;

// Профиль водителя - составной файл ".\<имя>.pl1". Хранит настройки
// (поток "settings"), версию ("ver"), привязки управления по устройствам
// ("$dev_%03d") и подхранилище сохранёнок ("listofgames").

// Режим open файла профиля; любое значение, кроме kProfileCreate и kProfileRead, -
// чтение-запись
enum : int {
    kProfileCreate    = 0,
    kProfileRead      = 1,
    kProfileReadWrite = 2,
};

// Режим mode потока привязок
enum : int {
    kBindingsWrite   = 0, // переоткрыть или создать и записать имя в начало
    kBindingsFind    = 1, // только найти (чтение)
    kBindingsRewrite = 2, // найти и переоткрыть на запись с перезаписью имени
};

// 0x51BF10 - открыть/создать файл профиля.
std::unique_ptr<CfbStorage> OpenFileForPlayer(const char* name, int open);

// 0x51BCC0 - поток "settings" профиля последнего водителя (gMenuDriver);
// файл профиля открыт, пока жив поток.
std::unique_ptr<CfbStream> OpenPlayerProfileSettings(int open);

// 0x5131D0 - поток привязок для устройства ввода deviceName: перебирает потоки
// "$dev_000", "$dev_001", ... пока имя внутри потока не совпадёт с deviceName.
// mode - kBindings*.
std::unique_ptr<CfbStream> OpenDeviceBindingsStream(CfbStorage* file, const char* deviceName, int mode);

// 0x51D070 - перечислить сохранёнки водителя (подхранилище "listofgames")
// и добавить их имена строками в список
void LoadSaveGamesToSpriteList(const char* driverName, SpriteList* list);

// 0x4D9140 - слить мировые позиции машин и имена блоков в объекты состояния
// ModuleRegistry. Зовут оба писателя сохранёнки - SaveGameByName и DeleteSaveGame.
void SyncVehiclesToStateObjects();

// 0x51D970 - удалить сохранёнку saveName из подхранилища "listofgames"
// профиля последнего водителя (gMenuDriver). Зовут оба меню со списком -
// Load (кнопка delgame) и Save.
void DeleteSaveGame(const char* saveName);

// 0x50C380 - прочитать превью из потока "cont" (сохранёнка или .mvp
// реплея): 100-байтовый заголовок в header ([0] ширина, [1] высота, дальше
// дата/время байтами) и палитровые пиксели в новую текстуру w x h x 1.
Texture* ReadSaveThumbnail(CfbStream* stream, uint8* header);
