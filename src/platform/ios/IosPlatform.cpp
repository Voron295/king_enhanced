#include <SDL3/SDL.h>

#ifdef SDL_PLATFORM_IOS

#include "platform/Platform.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>

namespace platform {

// Данные игры лежат в Documents приложения: туда их кладут через "Файлы" и
// общий доступ к файлам Finder. Конструктор gGameApp входит в каталог первым,
// но SDL перед main переходит в каталог пакета, и вход повторяет PrepareProcess
void EnterDataDirectory() {
    const char* const home = getenv("HOME");
    if (!home) {
        return;
    }
    const std::string documents = std::string(home) + "/Documents";
    if (chdir(documents.c_str()) != 0) {
        fprintf(stderr, "chdir %s failed\n", documents.c_str());
    }
}

void PrepareProcess() {
    EnterDataDirectory();
    char directory[512];
    CurrentDirectory(directory, sizeof(directory));
    fprintf(stderr, "data directory %s\n", directory);
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
}

} // namespace platform

#endif
