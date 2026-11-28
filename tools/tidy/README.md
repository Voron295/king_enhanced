# clang-tidy

Проверки - `.clang-tidy` в корне: неинициализированные поля и локали, инициализаторы полей
в объявлениях, анализатор (`core.uninitialized`, `cplusplus`). Только `src` без `third_party`.

Нужен `compile_commands.json` от x86-сборки генератором Ninja (из окружения `vcvars32`):

```bash
cmake -S <папка с CMakeLists> -B <папка сборки> -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
python tools/tidy/run_tidy.py --build <папка сборки> --out <папка отчёта>   # весь src: <папка отчёта>/{tidy,summary}.txt
python tools/tidy/run_tidy.py --build <папка сборки> --out <папка отчёта> --files "game/economy/" --checks="-*,modernize-use-default-member-init" --fix
```

Цель i686 и встроенный `offsetof` скрипт добавляет сам. После `--fix` - clang-format и CRLF по
изменённым файлам. `--fix` правит и общие заголовки других подсистем, которые попали в отчёт.
