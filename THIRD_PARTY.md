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
| [Noto Sans](https://notofonts.github.io) | - | SIL Open Font License 1.1 | `src/third_party/fonts/OFL.txt` |

FreeType используется под лицензией FTL:

> Portions of this software are copyright © The FreeType Project (www.freetype.org). All rights reserved.

Сборка для Android включает Java-классы SDL3 (`android/app/src/main/java/org/libsdl`, лицензия zlib) и Gradle Wrapper (Apache License 2.0).

Инструменты сборки шейдеров (Slang, SPIRV-Cross, fxc) в репозиторий не входят; их лицензии на сгенерированные шейдеры не распространяются.
