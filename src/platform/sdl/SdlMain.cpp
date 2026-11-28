#include "platform/Platform.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cstdlib>
#include <string>

// На Windows SDL_main.h даёт WinMain, который передаёт сюда аргументы в UTF-8
int main(int argc, char** argv) {
    platform::PrepareProcess();
    std::string commandLine;
    for (int i = 1; i < argc; ++i) {
        if (i > 1) {
            commandLine += ' ';
        }
        commandLine += argv[i];
    }
    const int exitCode = GameMain(commandLine.c_str());
#ifdef SDL_PLATFORM_IOS
    // SDL на iOS после main оставляет процесс жить на цикле UIKit с пустым экраном
    exit(exitCode);
#endif
    return exitCode;
}
