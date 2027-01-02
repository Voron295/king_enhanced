# Сборка

Все платформы собираются одним `CMakeLists.txt` в корне. Сторонние библиотеки (SDL3, FreeType, ENet, Dear ImGui, miniaudio, stb_image, nlohmann/json) лежат в `src/third_party` и собираются вместе с игрой, отдельно ставить их не нужно. Сгенерированные шейдеры хранятся в репозитории, поэтому для обычной сборки инструменты Slang тоже не нужны.

## Данные игры

Игре нужны файлы оригинальной King of the Road. Ключи оригинала лежат в `truck.ini`, настройки Enhanced - в каталоге `config` рядом с ним ([config.md](config.md)), там же все остальные ресурсы.

Папка игры задаётся переменной CMake `KING_GAME_DIR`. Если её не передать при конфигурации, берётся переменная окружения `KING_GAME_DIR`. Если папка задана, exe собирается прямо в неё (конфигурации Debug и Release), а отладчик Visual Studio запускает игру с этой рабочей папкой. Если папка не задана, exe остаётся в папке сборки.

На Windows сборка называется `king.exe` и **заменяет оригинальный `king.exe`**. Сохраните копию оригинала до первой сборки. 64-битная сборка называется `king64.exe` и кладётся рядом.

## Windows

Нужны Visual Studio 2022 с компонентом "Разработка классических приложений на C++" и CMake 3.22 или новее (есть в составе Visual Studio).

```bash
# 32-битная
cmake -S . -B build -A Win32 -DKING_GAME_DIR="C:/Games/King of the Road"
cmake --build build --config Release

# 64-битная
cmake -S . -B build64 -A x64 -DKING_GAME_DIR="C:/Games/King of the Road"
cmake --build build64 --config Release
```

Решение для Visual Studio - `build/king_enhanced.sln`, запускаемый проект - `king`.

Библиотека времени выполнения C++ (CRT) собирается в exe статически (`CMAKE_MSVC_RUNTIME_LIBRARY`), Visual C++ Redistributable игрокам не нужен.

Рядом с exe появляется файл символов `.pdb`. Игрокам он не нужен, но без него не прочитать их дампы `king_crash.dmp`, а подходит он только к своей сборке: файл каждой выпущенной версии стоит сохранять.

Бэкенд рендера выбирается ключом `renderApi` в `config/dev/render.json`: `"d3d11"` (по умолчанию на Windows) или `"gl"`, например `{"renderApi": "gl"}`.

## Linux и macOS

Нужны компилятор с C++20 (GCC 11+, Clang 14+, Xcode 15+) и CMake. На Linux - заголовки X11 или Wayland и OpenGL для сборки SDL3 (пакеты разработки вашего дистрибутива).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DKING_GAME_DIR="$HOME/games/king"
cmake --build build -j
```

Рендер - OpenGL 3.3 (на macOS 4.1). Данные игра берёт из текущего каталога: собирайте прямо в папку игры через `KING_GAME_DIR` и запускайте игру из неё. Имена файлов игры на этих системах ищутся без учёта регистра, как на Windows.

## Ролики

Ролики распаковывает libavcodec, отдельная динамическая библиотека ([platform.md](platform.md#ролики)). Для сборки нужны её заголовки, для игры - libavcodec и libavutil той же старшей версии.

- Windows: заголовки лежат в `src/third_party/ffmpeg`. DLL лежат рядом с exe: `ffmpeg/x86` для `king.exe` и `ffmpeg/x64` для `king64.exe` (оба exe делят папку игры). С `-DKING_FFMPEG_ROOT=<папка>` CMake копирует DLL из `<папка>/bin` в нужную подпапку.
- Linux и macOS: пакет разработки ffmpeg или `-DKING_FFMPEG_ROOT=<префикс>`. Имя библиотеки содержит старшую версию заголовков (`libavcodec.so.N`, `libavcodec.N.dylib`), она записана в `king_debug.log`. Библиотеки лежат рядом с исполняемым файлом (не в рабочем каталоге), в `lib` найденного при конфигурации FFmpeg (после смены пакета конфигурацию повторить) или в системных папках.
- `tools/ffmpeg/build.sh <папка> [x86|x64]` собирает минимальный FFmpeg 7.1.1 (на Windows - из оболочки MSYS2 с MSVC в PATH).
- Без библиотеки или с `-DKING_MOVIES_LIBAVCODEC=OFF` ролики идут через системный кодек (Windows) или пропускаются.

## Android

Проект Gradle - в папке `android/`, он собирает игру через тот же `CMakeLists.txt` (NDK 28, CMake 3.22.1, `arm64-v8a`, Android 5.1+).

```bash
cd android
./gradlew assembleDebug
```

Можно открыть папку `android/` в Android Studio. Отладочная сборка компилирует нативный код как RelWithDebInfo: настоящая Debug на телефоне слишком медленная.

Данные игры копируются в `Android/data/com.king.enhanced/files` на внутренней памяти (папка приложения, создаётся при первом запуске). Рендер - OpenGL ES 3.0.

## iOS

Проект для Xcode генерирует CMake:

```bash
cmake -S . -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DKING_IOS_TEAM=<ID команды Apple>
```

Дальше сборка и подпись - в Xcode (`build-ios/king_enhanced.xcodeproj`). Данные игры кладутся в папку приложения через "Файлы" (папка `Documents` приложения). Рендер - OpenGL ES 3.0.

## Шейдеры

Исходники - `src/graphics/rhi/shaders/*.slang`. Из них скрипт `tools/shaders/build_shaders.py` получает HLSL и байткод DXBC для D3D11, GLSL 3.30 для OpenGL и GLSL ES 3.00 для OpenGL ES и кладёт всё в `src/graphics/rhi/shaders/generated`. Сгенерированные файлы вшиваются в exe при конфигурации CMake.

```bash
python tools/shaders/build_shaders.py           # перегенерировать всё
python tools/shaders/build_shaders.py --check   # сверить с исходниками
```

Генерация идёт только на Windows: нужны Vulkan SDK 1.3.296 (`slangc`, SPIRV-Cross, SPIRV-Tools) и `fxc` из Windows SDK. Подробности - [tools/shaders/README.md](../tools/shaders/README.md).

CMake сверяет штамп `generated/stamp.txt` с исходниками и предупреждает, если `.slang` правили без перегенерации. Сгенерированные файлы руками не правятся.

## Test harness

Отдельная сборка со сценарным прогоном игры: шаг времени фиксирован, сценарий задаёт ввод, на заданных кадрах снимаются кадры и хеш состояния. Собирается в свою папку и в папку игры не копируется:

```bash
cmake -S . -B build-harness -A Win32 -DKING_TEST_HARNESS=ON
cmake --build build-harness --config Release
python tools/harness/run.py --name tour --script tools/harness/scenarios/tour.txt --game-dir "C:/Games/King of the Road"
```

Подробности - [tools/harness/README.md](../tools/harness/README.md).

## Стиль кода

Соглашения и форматирование - [AGENTS.md](../AGENTS.md), проверки clang-tidy - `.clang-tidy` и `tools/tidy`.
