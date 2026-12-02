# Сторонние компоненты

Все библиотеки лежат в `src/third_party` вместе с текстами своих лицензий и собираются вместе с проектом.

| Компонент | Версия | Лицензия | Текст лицензии |
|---|---|---|---|
| [SDL3](https://libsdl.org) | 3.4.18 | zlib | `src/third_party/SDL3/LICENSE.txt` |
| [FreeType](https://freetype.org) | 2.14.3 | FreeType License (FTL) | `src/third_party/freetype/LICENSE.TXT`, `src/third_party/freetype/docs/FTL.TXT` |
| [ENet](http://enet.bespin.org) | 1.3.18 | MIT | `src/third_party/enet/LICENSE` |
| [Dear ImGui](https://github.com/ocornut/imgui) | 1.91.8 | MIT | `src/third_party/imgui/LICENSE.txt` |
| [miniaudio](https://miniaud.io) | 0.11.25 | Public Domain или MIT-0 | `src/third_party/miniaudio/LICENSE` |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.11.3 | MIT | `src/third_party/nlohmann/LICENSE.MIT` |
| [SimpleIni](https://github.com/brofield/simpleini) | - | MIT | `src/third_party/simpleini/LICENCE.txt` |
| [FFmpeg](https://ffmpeg.org) (libavcodec, libavutil) | 7.1.1 | LGPL 2.1 или новее | `src/third_party/ffmpeg/COPYING.LGPLv2.1` |
| [Noto Sans](https://notofonts.github.io) | - | SIL Open Font License 1.1 | `src/third_party/fonts/OFL.txt` |

Заголовки FFmpeg 7.1.1 (публичные, нужные распаковщику, и сгенерированный `avconfig.h`) лежат в `src/third_party/ffmpeg` с текстом LGPL 2.1 и на Windows используются при сборке. Сама библиотека в репозиторий не входит и в exe не вшита: игра загружает отдельную динамическую библиотеку (`avcodec-61.dll` и `avutil-59.dll` на Windows, `libavcodec.so.N` и `libavcodec.N.dylib` на Linux и macOS, N - старшая версия заголовков), чтобы распаковывать ролики Indeo 5 и Cinepak. Сборка без GPL и nonfree (`tools/ffmpeg/build.sh`: только распаковщики `indeo5` и `cinepak`); исходный код - https://ffmpeg.org/releases/ffmpeg-7.1.1.tar.xz. Подменить библиотеку можно своей сборкой той же старшей версии, у которой из зависимостей только libavutil. Файлы библиотеки поставляются с текстом LGPL 2.1 и исходниками FFmpeg.

FreeType используется под лицензией FTL:

> Portions of this software are copyright © The FreeType Project (www.freetype.org). All rights reserved.

Сборка для Android включает Java-классы SDL3 (`android/app/src/main/java/org/libsdl`, лицензия zlib) и Gradle Wrapper (Apache License 2.0).

Инструменты сборки шейдеров (Slang, SPIRV-Cross, fxc) в репозиторий не входят; их лицензии на сгенерированные шейдеры не распространяются.

Числа, перенесённые в код без файлов: задержки гребёнок и фазовращателей ревербератора `src/platform/miniaudio/SpaceReverb.cpp` - настройка Freeverb (Jezar at Dreampoint, общественное достояние); параметры двух мест отражений - значения EAX-пресетов "driving tunnel" и "city streets" (Creative Technology; значения из публичного описания EAX без кода).
