#ifdef __ANDROID__

#include "platform/Platform.h"

#include <SDL3/SDL.h>
#include <android/log.h>
#include <cstdlib>
#include <unistd.h>

namespace platform {

namespace {

const char kLogTag[] = "king";

// Каталог данных игры текущий до статических конструкторов: gGameApp читает
// truck.ini при загрузке библиотеки. Путь кладёт в окружение MainActivity
__attribute__((constructor(101))) void EnterDataDirectory() {
    const char* const directory = getenv("KING_DATA_DIR");
    if (directory && chdir(directory) != 0) {
        __android_log_print(ANDROID_LOG_ERROR, kLogTag, "chdir %s failed", directory);
    }
}

} // namespace

void PrepareProcess() {
    const char* const external = SDL_GetAndroidExternalStoragePath();
    // Без KING_DATA_DIR truck.ini к этому моменту уже прочитан мимо каталога данных
    if (!getenv("KING_DATA_DIR") && external && chdir(external) != 0) {
        __android_log_print(ANDROID_LOG_ERROR, kLogTag, "chdir %s failed", external);
    }
    char directory[512];
    CurrentDirectory(directory, sizeof(directory));
    __android_log_print(ANDROID_LOG_INFO, kLogTag, "data directory %s", directory);

    // Кнопка "назад" приходит игре клавишей, а не закрывает активность
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
}

} // namespace platform

#endif
