# Настройки

Настройки Enhanced хранятся в файлах JSON каталога `config`, ключи оригинала (`[ENV]`, `[RENDER]` оригинала, `[EFFECTS]`, `[CAR]`, `[INSTALL]`, `[JOYSTICK]`, `[DRVn]`) - в `truck.ini` ([platform.md](platform.md#настройки)). Пути даны от `src/`. Обзор всей архитектуры - [architecture.md](architecture.md).

## Два вида настроек

- **Выбор игрока** (`config::Scope::User`) - то, что меняет игрок: вывод, улучшенная графика, уровни теней и отражений, SSR, камера, экранное управление, порт сети. Один файл `config/settings.json`, его пишут окно выбора при старте, окно настроек графики и отладочная панель.
- **Параметры разработчика** (`config::Scope::Dev`, по умолчанию) - то, что подбирается при разработке в отладочной панели: огни машин, погода, пыль, тонкие параметры теней и отражений, отложенное освещение, отладочные ключи рендера, частота рассылки сети. По файлу на подсистему, `config/dev/<раздел>.json`; файлы можно положить в поставку, игрок их обычно не трогает.

Вид задаётся на всю структуру настроек: параметр шаблона `config::Section<T, config::Scope::User>`. Подсистема, у которой есть и то и другое, держит две структуры: `ShadowUserSettings` и `ShadowSettings`, `ReflectionUserSettings` и `ReflectionSettings`, `NetSettings` и `NetDevSettings`.

Каталог `config` лежит рядом с `truck.ini`, в рабочем каталоге игры; на Android и iOS - в каталоге данных. Корень каждого файла - объект его корневой структуры.

### config/settings.json

Корень - `UserSettings` (`core/UserSettings.h`), группы - вложенные структуры:

| Группа | Структура | Поля | Ключи |
|---|---|---|---|
| `graphics.display` | `DisplaySettings` (`core/DisplaySettings.h`) | монитор, размер кадра, окно, vsync, окно выбора при старте, бэкенд, без LOD | [graphics.md](graphics.md#вывод) |
| `graphics.quality` | `GraphicsQualitySettings` (`core/UserSettings.h`) | `lighting` - улучшенная графика (deferred) | [graphics.md](graphics.md#вывод) |
| `graphics.shadows` | `ShadowUserSettings` (`graphics/frame/ShadowUserSettings.h`) | `enabled`, `quality` | [shadows.md](shadows.md#ключи) |
| `graphics.reflections` | `ReflectionUserSettings` (`graphics/frame/ReflectionUserSettings.h`) | `enabled`, `quality`, `ssr`, `paint` | [reflections.md](reflections.md#ключи) |
| `camera` | `CameraSettings` (`game/tasks/viewer/CameraSettings.h`) | внешняя камера и глаз в высокой кабине | [game-core.md](game-core.md#камера-и-ввод-игрока) |
| `traffic` | `TrafficSettings` (`game/vehicle/TrafficSettings.h`) | переход трафика в подробный режим | [game-core.md](game-core.md#камера-и-ввод-игрока) |
| `career` | `CareerSettings` (`game/ai/CareerSettings.h`) | ролик о лицензиях | [game-core.md](game-core.md#камера-и-ввод-игрока) |
| `effects` | `EffectsUserSettings` (`game/effects/EffectsUserSettings.h`) | дым из-под шин | ниже |
| `controls` | `ControlsSettings` (`input/ControlsSettings.h`) | экранное управление | [platform.md](platform.md#джойстик-руль-геймпад-сенсорное-управление) |
| `net` | `NetSettings` (`net/NetSettings.h`) | `port` | [state-and-network.md](state-and-network.md#сетевая-игра) |

Код обращается к группам через ссылки на них: `gDisplaySettings`, `gGraphicsQuality`, `gShadowUserSettings`, `gReflectionUserSettings`, `gCameraSettings`, `gTrafficSettings`, `gCareerSettings`, `gEffectsUserSettings`, `gControlsSettings`, `gNetSettings` (`core/UserSettings.cpp`).

### config/dev

| Файл | Структура | Ключи |
|---|---|---|
| `dev/render.json` | `RenderSettings` (`graphics/RenderSettings.h`) | [graphics.md](graphics.md#устройство-и-отладка), [deferred.md](deferred.md#ключи) |
| `dev/shadows.json` | `ShadowSettings` (`graphics/frame/ShadowSettings.h`) | [shadows.md](shadows.md#ключи) |
| `dev/reflections.json` | `ReflectionSettings` (`graphics/frame/ReflectionSettings.h`) | [reflections.md](reflections.md#ключи) |
| `dev/net.json` | `NetDevSettings` (`net/NetDevSettings.h`) | [state-and-network.md](state-and-network.md#сетевая-игра) |
| `dev/headlights.json` | `HeadlightSettings` (`graphics/frame/HeadlightSettings.h`) | [deferred.md](deferred.md#файл-headlightsjson-и-debug-ui) |
| `dev/weather.json` | `WeatherSettings` (`game/weather/WeatherSettings.h`) | ниже |
| `dev/dust.json` | `DustSettings` (`game/effects/DustSettings.h`) | ниже |
| `dev/abs.json` | `AbsSettings` (`game/vehicle/carv/AbsSettings.h`) | ниже |
| `dev/clods.json` | `ClodSettings` (`game/vehicle/ClodSettings.h`) | ниже |
| `dev/cabview.json` | `CabViewSettings` (`game/tasks/viewer/CabViewSettings.h`) | [game-core.md](game-core.md#камера-и-ввод-игрока) |
| `dev/tyreSmoke.json` | `TyreSmokeSettings` (`game/effects/TyreSmokeSettings.h`) | ниже |

В файлах лежат только значения, отличные от умолчаний, поэтому у свежей установки `settings.json` почти пуст, а файлов `dev` нет. Пример:

```json
// config/settings.json
{
    "graphics": {
        "display": {"monitor": 1, "frameSize": "custom", "width": 1920, "height": 1080},
        "quality": {"lighting": "forward"},
        "shadows": {"quality": "ultra"}
    }
}
// config/dev/shadows.json
{
    "slopeBias": 2.5,
    "ultra": {"atlasSize": 2048}
}
```

`weather.json`: профили погоды отложенного освещения. Поле `profiles` - массив из 8 объектов (профили `[WEATHER1]`..`[WEATHER8]` файла `weather.ini`), у каждого `rain`, `sun`, `thunder`, цветовые группы `fog`, `sunEnv`, `sunSky`, `sunCloud`, `skyAmbient`, `envAmbient`, `moon` (слоты `badNight`, `badSunrise`, `badDay`, `badSunset`, `goodNight`, `goodSunrise`, `goodDay`, `goodSunset` - `[R, G, B]`, 0..255) и скаляры `farPlane`, `fogNear`, `fogFar` (слоты `badNight`, `badDay`, `goodNight`, `goodDay`). Отсчёт - `weather.ini` оригинала: в файле только отличия от него, пустой объект `{}` - профиль как в `weather.ini`. При создании задачи погоды в режиме deferred профили ставятся в таблицы погоды (`WeatherSettings::ApplyToTables`); в forward профили - сам `weather.ini`.

`abs.json`: ABS, купленный на СТО - доля сцепления, на которой он держит тормозное усилие, и скорость, ниже которой он не вмешивается. Смысл и пределы полей - в подсказках раздела "Машина" отладочной панели.

`clods.json`: комья грязи из-под буксующих колёс - предел числа струй в секунду на колесо. Смысл и предел поля - в подсказке раздела "Эффекты" отладочной панели.

`dust.json`: пыль из-под колёс на грунте - тряска полной пыли, клубов в секунду, время жизни, высота клуба при рождении и в конце, разброс размера, снос и вращение. Смысл и пределы полей - в подсказках раздела "Эффекты" отладочной панели.

`effects.tyreSmoke` (по умолчанию `true`): дым из-под шин по проскальзыванию колеса (`game/vehicle/TyreSmoke.cpp`) вместо пара оригинала у передних колёс при торможении на ходу (тот шёл, скользят колёса или нет). Дымят машины, отрисованные в последние полсекунды и с расчётом колёс: дальние машины трафика едут по позе без расчёта, их контакты и флаги скольжения устарели. Проскальзывание колеса, м/с: поперёк - скорость контакта на синус угла увода; вдоль - у заблокированного колеса (тормоз сильнее сцепления) вся продольная скорость, у буксующего (тяга сильнее сцепления) превышение окружной скорости обода над скоростью земли; скорость обода - из оборотов двигателя (не выше красной зоны тахометра: при буксовке всех ведущих колёс сырые обороты растут до утроенных оборотов красной зоны) через передачу и радиус колеса. Колесо дымит, пока проходит проверка следа на дороге (`CarVBase::IsWheelSkidding`: скольжение с углом увода больше 10 градусов или буксование), проскальзывание не меньше `minSlip`, покрытие твёрдое (виды 1, 5, 8; остальные, в том числе 10 - пыльный вид оригинала и земля ландшафта, не дымят) и это длится `holdTime` с (перерывы короче 0.25 с выдержку не сбрасывают); клубов в секунду - `puffsPerSecond`, от пятой части у `minSlip` до всех у `fullSlip`; размер клуба - пара оригинала (больше при изношенных шинах). Стоящая машина не дымит. `false` - пар оригинала.

`tyreSmoke.json`: пороги дыма из-под шин - `minSlip`, `fullSlip` (проскальзывание, м/с), `puffsPerSecond` (клубов на колесо в секунду), `holdTime` (выдержка, с); правятся в разделе "Эффекты" отладочной панели.

## Модуль `core/config`

| Файл | Что внутри |
|---|---|
| `Value` | дерево значения JSON: bool, целое, вещественное, строка, массив, объект; члены объекта хранятся в порядке файла |
| `File` | один файл JSON: разбор и запись |
| `Meta` | описание поля для файла и панели (`config::Meta`, вид в панели `config::Ui`) |
| `Traits` | типы полей (`config::Traits<T>`) |
| `Field` | описание поля без типа: `config::Field`, `MemberField`, `InheritedField` |
| `Section` | база структуры настроек `config::Section<T, Scope, Base>`, вид `config::Scope` и макрос `CONFIG_FIELD` |
| `Registry` | реестр корневых структур: файл и экземпляр |

Регистрация, `LoadSettings` и `SaveSettings` - `core/Settings`. Разбор и запись JSON - nlohmann/json 3.11.3 (`third_party/nlohmann`), он подключается только в `File.cpp`.

## Структура и поля

Структура настроек наследует `config::Section<T>` (параметр разработчика) или `config::Section<T, config::Scope::User>` (выбор игрока) и объявляет поля макросом `CONFIG_FIELD(тип, имя, умолчание[, {meta}])`. Поля структур настроек - без префикса `m`:

```cpp
// Пыль из-под колёс на грунте: файл config/dev/dust.json
struct DustSettings : config::Section<DustSettings> {
    CONFIG_FIELD(float, fullShake, 0.4f, {.min = 0.01, .max = 2.0, .label = "Тряска полной пыли", .format = "%.2f"})
    CONFIG_FIELD(float, ratePerWheel, 12.0f, {.min = 0.0, .max = 100.0, .label = "Клубов в секунду", .format = "%.1f"})
    CONFIG_FIELD(float, startHeight, 1.0f, {.min = 0.05, .max = 20.0, .label = "Высота при рождении, м", .format = "%.2f"})
};

inline DustSettings gDustSettings;
```

Корневая структура регистрируется в `core/Settings.cpp`: разработчика - `Registry::AddDev("dust", gDustSettings)` (файл `dev/dust.json`), игрока - `Registry::AddUser(gUserSettings)`; новая группа игрока - поле-структура в `UserSettings` или в её группе.

- Поле - обычный член структуры с умолчанием; код игры читает его напрямую (`gDustSettings.startHeight`).
- Ключ файла - имя поля.
- Порядок полей в файле и панели - порядок строк в классе (поля упорядочены по `__LINE__`, поэтому на строке одно поле). Умолчание с запятыми берётся в скобки.
- `Meta`: `min`, `max` - допустимый диапазон; `label`, `tooltip` - подпись и подсказка панели; `names` - имена значений перечисления в файле; `ui` - вид в панели (`Auto`, `Slider`, `Log`, `Drag`, `Input`, `Combo` - у перечисления по умолчанию, `Radio`, `Color`, `Hidden` - только в файле); `format` - printf-формат числа; `sliderMin`, `sliderMax` - края ползунка, когда рабочий диапазон уже допустимого; `width` - ширина элемента в высотах шрифта.
- `config::Section<T, Scope, Base>`: `Base` - структура настроек-предок, её поля идут первыми (`LowBeamSettings` наследует поля `BeamSettings`).
- Поле с типом-структурой настроек - вложенный объект JSON (`graphics.shadows`, `lowBeam`), массив структур - массив объектов (`profiles`). Вложенная структура пишется в файл своего корня, её вид совпадает с видом корня. При копировании значения вложенной структуры (загрузка, сброс) переносятся только её поля: прочие члены (`DisplaySettings::activeLighting`, `monitorRect`) остаются.
- `T::Sanitize()` корневой структуры, если он есть, зовётся после загрузки, сброса и правки в панели (у вложенных структур не зовётся): правит значения, которые зависят друг от друга или от пределов кода.

## Загрузка и запись

Отсчёт - значения, относительно которых пишется файл: `T::MakeBaseline()`, если он есть, иначе `T{}` (умолчания `CONFIG_FIELD`).

- `Registry::LoadAll` читает сначала `settings.json`, затем файлы `dev`.
- `Load`: значение = отсчёт, поверх - ключи файла. Отсчёт строится по значениям файла: у `UserSettings` SSR по умолчанию - по уровню отражений в файле. Ключ, которого нет в файле, оставляет значение отсчёта; ключ файла без поля пропускается.
- Ошибка типа или диапазона - значение отсчёта и строка в `king_debug.log`: `Config: config/dev/shadows.json: slopeBias: значение 40 вне диапазона [0, 16], взято умолчание`. Путь в строке - файл и путь ключа в нём, у элемента массива - с номером; ошибка в элементе отвергает весь массив, он остаётся значением отсчёта.
- `Save`: в объект пишутся поля, отличные от отсчёта; поля, равные отсчёту, из объекта удаляются, чужие ключи остаются. Вложенная структура пишется так же - отличиями от того же поля отсчёта (набор `ultra` - от умолчания поля `ultra`), пустая удаляется; массив пишется целиком, его элементы-структуры - отличиями от своего элемента отсчёта. Пустой корень разработчика несуществующий файл не создаёт.
- `ResetToDefaults` - отсчёт умолчаний `T{}`, файл не меняется. `IsDefault` - структура равна отсчёту.

`File::Load` разбирает текст с комментариями (`//`, `/* */`). Нет файла - пустой корень; ошибка разбора или корень не объект - пустой корень (структура получает отсчёт), файл переименовывается в `<файл>.bad` и в журнал идёт строка `Config: <файл>: <ошибка>, файл не прочитан и переименован в <файл>.bad`. Если файл есть, но не открылся на чтение или не переименовался, запись в него отклоняется до следующей загрузки: иначе она стёрла бы его содержимое. `File::Save` пишет UTF-8 с отступом в 4 пробела во временный `<файл>.tmp` и переименовывает его в файл; каталог создаётся при необходимости.

Запись (`Registry::Save`, `SaveUser`) перечитывает файл с диска и пишет корень поверх: ключи, которых игра не знает, сохраняются, комментарии - нет. В каждый записанный файл идёт ключ `"version"` - версия игры, которая его записала (`core/Version.h`): по нему будущая версия поймёт, что ключи старые, и перенесёт их. При загрузке он не читается.

## Типы

`config::Traits<T>` задаёт для типа четыре операции: `Parse` (значение файла в поле; при ошибке поле не меняется, текст ошибки - в журнал), `Store` (поле в файл; для вложенных структур - отличиями от значения отсчёта), `Equal` и `Draw` (элемент панели; true - значение изменено).

| Тип | В файле |
|---|---|
| `bool` | `true` / `false` |
| целые, `float`, `double` | конечное число; у целого поля без дробной части; вне `min`..`max` - ошибка |
| `std::string` | строка |
| `enum` с `Meta::names` | строка из `names` по порядку значений |
| `enum` без `names` | целое |
| `Vector3`, `std::array<T, N>` | массив из ровно N элементов |
| структура настроек | объект |

Новый тип - одна специализация `Traits` с этими четырьмя функциями.

## Реестр

`config::Registry` хранит корневые структуры (файл от каталога настроек, вид, экземпляр, его размер и функции загрузки, записи и поиска пути) и каталог настроек (`config`). `Find` находит корень по адресу самой структуры или любой вложенной в неё, поэтому запись и загрузка (`Save`, `Load`) принимают и вложенную группу (`&gShadowUserSettings` - файл `settings.json`). `ContextOf` даёт файл и путь вложенной группы (`graphics.shadows`) для журнала и подсказок.

`SaveSettings` - запись `config/settings.json` (`Registry::SaveUser`): её зовут окно выбора при старте и окно настроек графики, файлы `dev` они не трогают.

## Наборы качества

У теней и отражений уровень `quality` (`low`, `medium`, `high`, `ultra`; по умолчанию `high`) - выбор игрока (`graphics.shadows.quality`, `graphics.reflections.quality`). Значения, которые зависят от уровня, - структура набора (`ShadowPreset`, `ReflectionPreset`); у структуры разработчика четыре поля-набора `low`, `medium`, `high`, `ultra` со своими умолчаниями, остальные её поля общие для всех уровней. Умолчания наборов заданы в `graphics/frame/ShadowSettings.h` и `graphics/frame/ReflectionSettings.h` и видны в отладочной панели: разделы "Тени" и "Отражения", группы наборов. Код читает набор уровня игрока: `gShadowSettings.Active().atlasSize`, `gReflectionSettings.Active().probeSize`; набор любого уровня - `Preset(quality)`.

```json
// config/dev/reflections.json
{"paintF0": 0.05, "high": {"probeFar": 350.0}, "ultra": {"probeSize": 512}}
```

- Набор - вложенный объект файла с именем уровня; в файл идут только его отличия от умолчания своего поля, пустой набор удаляется.
- Смена уровня (окно выбора при старте, окно настроек графики, кнопки качества отладочной панели, `ApplyShadowLevel`, `ApplyReflectionLevel`) меняет только поле игрока: наборы не копируются, правки всех наборов остаются. Атлас теней, каскады и куб отражений сверяют размер с набором каждый кадр и пересоздаются в следующем кадре после смены.
- У отражений SSR - поле игрока; при смене уровня оно получает значение уровня (`ReflectionUserSettings::kQualitySsr`: у `low` выключено), окна затем ставят выбор игрока.
- Уровень окон (`GetShadowLevel`, `ApplyShadowLevel` и пара для отражений): 0 - `enabled=false`, 1-4 - набор от `low` до `ultra`.
- `Sanitize` корневой структуры проверяет и поля всех четырёх наборов (`ShadowPreset::Sanitize`, `ReflectionPreset::Sanitize`).

## Время загрузки

Ключи оригинала читаются при статической инициализации (конструктор `gGameApp`, `GameApp::ReadConfig`). Настройки загружаются в `GameMain` (`LoadSettings`) до окна выбора, когда каталог данных уже выбран на всех платформах: на Android `PrepareProcess` может войти в каталог данных уже после статических конструкторов. `render` сразу после загрузки расходится по глобалам подсистем (`RenderSettings::Apply`), до создания устройства. Окно выбора меняет структуры в памяти и пишет `settings.json`, перечитывания нет. Порядок запуска - [lifecycle.md](lifecycle.md#запуск).

## Debug UI

`DrawUi` рисует все поля структуры по их `Meta` (вложенные структуры - раскрывающимися группами) и кнопки "Сохранить" и "Сбросить" (умолчания, файлы не меняются) - так устроены разделы "Эффекты" (`DustSettings`) и "Игрок" (всё дерево `settings.json`). Ручные панели рисуют отдельные поля через `DrawField(s.x)` и кнопки через `DrawButtons(also...)`: "Сохранить" пишет структуру и структуры `also` каждую в файл своего корня, "Сбросить" сбрасывает их все - "Тени" и "Отражения" пишут `dev/shadows.json` и `dev/reflections.json` вместе с `settings.json` (включение, уровень, SSR). Подсказка каждого поля кончается файлом и путём ключа в нём (`config/dev/shadows.json: high.atlasSize`); ручные элементы берут его у `KeyPath(s.x)`. В "Тени" и "Отражения" кнопки качества меняют уровень игрока, а наборы четырёх уровней - раскрывающиеся группы: группа уровня игрока помечена "(текущий)" и раскрывается при смене уровня, любой набор правится без смены уровня, правка текущего действует сразу.

- "Фары": "Сохранить" в `config/dev/headlights.json`, "Загрузить", "Сбросить к умолчанию".
- "Погода" в deferred: "Сохранить" пишет в `config/dev/weather.json` отличия от `weather.ini`, "Отменить изменения" перечитывает файл; в forward та же кнопка пишет `weather.ini`.
- Флажки раздела "Рендер" (лампы, экспозиция и т.п.) меняют глобалы подсистем на лету и в файл не пишутся.

## Пути

Пути файлов задаются от каталога настроек (`Registry::PathOf`: `config/settings.json`, `Registry::DevFile`: `dev/<имя>.json`), открытие, проверка, создание каталога и переименование идут через `io/FilePath`: на POSIX имена ищутся без учёта регистра ([platform.md](platform.md#файлы-и-пути)).

## Test harness

В сборке с harness каталог настроек - `KING_HARNESS_CONFIG`, без неё - `<KING_HARNESS_OUT>/config` (`harness::MapConfigDirectory`). `tools/harness/run.py` собирает `config/settings.json` прогона из `tools/harness/settings.json` и ключей прогона, а `config/dev` - из файлов `--dev` и ключей рендера прогона (`dev/render.json`); подробно - [tools/harness/README.md](../tools/harness/README.md).
