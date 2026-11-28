# Платформа

Слой между операционной системой и игрой: процесс и точка входа, окно и события, ввод, звук, музыка, ролики, время, файлы и настройки. Пути даны от `src/`. Обзор всей архитектуры - [architecture.md](architecture.md).

Два этажа. `platform` - интерфейсы ОС (`platform/*.h`) и их реализации: SDL3 (окно, события, клавиатура, мониторы, джойстики, force feedback), miniaudio (звук и музыка), Win32 и POSIX (процесс, отображение файлов, распаковка видео), Android и iOS (каталог данных). Над ним - каталоги `core`, `io`, `input`, `audio`: приложение `gGameApp`, игровая обработка событий окна, файлы и настройки, таблицы ввода, звуковой движок игры. Игровой код ОС и SDL напрямую не зовёт; исключения - бэкенд OpenGL (контекст SDL), экранное управление (`input/TouchControls`: события SDL и датчики), debug UI и `io/FilePath` (WinAPI на Windows).

| Подсистема | Что делает | Где |
|---|---|---|
| Точка входа | `main` (на Windows `WinMain` даёт SDL), подготовка процесса, `GameMain` | `platform/sdl/SdlMain.cpp`, `core/GameAppStartup.cpp` |
| Процесс | Путь exe, каталог данных, журнал отладчика, обработчик падения, потоки, динамические библиотеки | `platform/Platform.h`, `platform/sdl/SdlPlatform.cpp`, `platform/win32/Win32Platform.cpp`, `platform/posix/PosixPlatform.cpp`, `platform/android`, `platform/ios` |
| Приложение | Главный цикл, кадр, список экранов, получатель ввода, смена видеорежима | `core/GameApp.*`, `core/GameAppStartup.cpp` |
| Окно и события | Главное окно SDL, очередь событий, активность, курсор, мониторы | `platform/Window.h`, `platform/Events.h`, `platform/sdl/SdlWindow.cpp`, `SdlKeyboard.*`, `SdlDisplay.cpp` |
| События окна в игре | Создание окна, перевод событий в кольцо ввода, фокус, размер, выход | `core/MainWindow.*`, `input/InputEvents.*` |
| Выбор вывода | Окно выбора монитора, разрешения и освещения при старте (ImGui) | `core/DisplaySettings.*`, `platform/sdl/SdlDisplayDialog.cpp` |
| Часы | Время кадра и шаг времени | `core/GameClock.*` |
| Память | Пуловый аллокатор мелких блоков | `core/GameHeap.*` |
| Журналы | Ошибки, предупреждения, фатальный выход, журнал отладки | `core/Log.*`, `core/KingLog.cpp` |
| Настройки | Чтение и запись ini, `truck.ini` и техданные, настройки Enhanced в JSON | `io/Ini.*`, `io/IniDocument.*`, `io/ConfigHelpers.*`, `core/TruckConfig.*`, `core/config/*`, `core/Settings.*` |
| Файлы | Пути без учёта регистра, примитивы чтения, текущая папка ресурсов, потоки упакованных ресурсов, отображение в память, составные файлы профилей | `io/FilePath.*`, `io/GameFile.h`, `io/FileManager.*`, `io/StreamManager.*`, `core/MappedFile.*`, `platform/FileMapping.h`, `io/CompoundFile.*`, `io/Cfb*` |
| Ввод | Кольцо событий, таблицы клавиш и осей, профили джойстиков, раскладка геймпада, экранное управление | `input/*` |
| Джойстик и отдача | Перечисление и выбор устройства, захват, эффекты отдачи руля, вибрация геймпада | `platform/Joystick.h`, `platform/ForceFeedback.h`, `platform/sdl/SdlJoystick.cpp`, `SdlFfb.cpp`, `io/Joystick.*`, `io/JoystickSetup.cpp`, `io/Ffb*`, `io/GamepadRumble.*` |
| Звук | Устройство, голоса, каналы, звуковые файлы | `platform/AudioDevice.h`, `AudioVoice.h`, `platform/miniaudio/*`, `audio/Sound*` |
| Музыка | Поток плеера, список треков, проигрывание файла | `audio/MidiPlayer.*`, `audio/MidiPlaylist.*`, `core/WorkerThread.*`, `platform/MusicPlayer.h`, `platform/miniaudio/MaMusicPlayer.*` |
| Ролики | Контейнер AVI, распаковка кадров, звук ролика | `ui/menu/movie/MoviePlayer.*`, `io/AviFile.*`, `platform/VideoDecoder.h`, `platform/win32/Win32VideoDecoder.cpp`, `platform/posix/NullVideoDecoder.cpp`, `platform/AudioStream.h` |
| Математика | `Matrix` (строки right/front/up/pos), `Vector3`, `Plane`, версии двойной точности | `math/*` |
| Отладка | Debug UI на ImGui: меню инструментов (клавиша `~`), рисование по точкам мира | `debug/*` |
| Steam | Загрузка steam_api, статистика и достижения | `platform/steam/Steam.*`, `game/achievements/Achievements.*` |

## Точка входа и главный цикл

`main` (`platform/sdl/SdlMain.cpp`) зовёт `platform::PrepareProcess`, склеивает аргументы в строку и передаёт её в `GameMain` (`core/GameAppStartup.cpp`). До этого статический `gGameApp("truck.ini")` уже вошёл в каталог данных (`platform::EnterDataDirectory`) и прочитал ключи оригинала из `truck.ini` (`GameApp::ReadConfig`); настройки Enhanced `GameMain` загружает первым делом (`LoadSettings`). Порядок запуска - в [lifecycle.md](lifecycle.md#запуск).

`PrepareProcess`: на Windows - DPI per monitor v2 (размеры окна и мониторов в физических пикселях) и подавление системных окон ошибок; на Android и iOS - вход в каталог данных и альбомная ориентация.

Главный цикл `GameMain`: пока очередь событий пуста (`platform::HasPendingEvents`), гонятся кадры (`GameApp::OnIdle` -> `ProcessFrame` -> `DrawFrame`), после каждого обрабатываются колбэки Steam и сбрасывается журнал отладки; затем `platform::DispatchEvents` разбирает очередь. Запрос завершения прерывает цикл, дальше `GameApp::DestroyGameLevel` и код выхода. Ограничителя частоты нет: темп задаёт вертикальная синхронизация (`display.vsync`). Без фокуса окна кадры не гонятся (`mFrameEnabled` снят событием `Activate`), звук глушится, цикл спит до события или тика таймера окна (20 мс).

## Окно и события

Окно одно - главное окно SDL (`platform/sdl/SdlWindow.cpp`). Оно создаётся невидимым и показывается, когда готов первый кадр. Для `render.renderApi=gl` и `gles` до создания задаётся контекст OpenGL или OpenGL ES (`SetMainWindowGraphics`). Полноэкранный режим - окно без рамки размером в монитор, оконный - окно с рамкой; Alt+Enter переключает режим (`GraphicsDevice::ToggleFullscreen`). Все размеры и координаты платформы - в физических пикселях.

События SDL переводятся в `platform::WindowEvent` и отдаются обработчику игры `OnWindowEvent` (`core/MainWindow.cpp`) синхронно, внутри разбора очереди. Коды событий ввода и клавиш совпадают с `WM_*` и `VK_*` Windows (`platform/Events.h`): их сравнивает весь интерфейс. `SdlKeyboard` переводит клавиши SDL в эти коды, а символы - в CP1251; нажатие идёт перед своим символом. Сырые события SDL до перевода видят экранное управление и debug UI (`SetPlatformEventHook`) и могут их забрать; во время загрузки debug UI событий не получает.

Загрузка заезда идёт синхронно внутри обработчика меню; окно в это время обслуживает тик полосы загрузки (`core/LoadingState`): окно отвечает системе, мышь и клавиатура в игру не попадают, закрытие окна и Alt+F4 откладываются до конца загрузки.

Курсор меню показывается курсором системы (`core/SystemCursor`): маска курсора переводится в пиксели окна с масштабом кадра. Если курсор системы создать не удалось или курсор рисует debug UI, маска рисуется в кадре.

Активность окна (`Activate`) приходит игре только при смене фокуса. На Android SDL в фоне блокирует поток игры внутри опроса событий, перед этим игра отпускает графику (`SetAppLifecycleHandler`); на iOS поток игры ждёт возврата сам, рисование GL в фоне завершило бы процесс.

## Как ввод доходит до игры

```
событие SDL
  -> экранное управление, debug UI (могут забрать)
  -> SdlWindow: перевод в WindowEvent (коды WM_*/VK_*, символы CP1251)
  -> OnWindowEvent (MainWindow) -> кольцо на 100 событий (PushInputEvent)
       координаты мыши переводятся из окна в кадр игры (прямоугольник gFrameView*)
  -> насос в DrawFrame (ProcessInputEvents):
       мышь       -> экран под указателем (GetElementOnCoords) либо mInputScreen
       клавиатура -> mInputScreen
  -> ProcessEvents экрана
       TheGame: ProcessKeyEvent -> ViewerHandleMessage -> gKeyEntries[код].pressed
       Menu:    разбор дерева спрайтов -> SpriteClicked(id)
Игровая логика читает GetActionKeyState(действие) и оси gAxisEntries.
Джойстик и экранное управление опрашиваются раз в кадр в Draw2D (PollDeviceInput)
и раскладываются в те же таблицы.
```

## Джойстик, руль, геймпад, сенсорное управление

Устройства перечисляются один раз при старте (`InitJoysticks` в `io/JoystickSetup.cpp`, горячего подключения нет); выбирается устройство с известным подтипом, иначе с force feedback, иначе с наибольшим числом осей. Выбор хранит `truck.ini [EFFECTS] control` (индекс в порядке перечисления), профиль раскладки - `kmjin.ini` по имени устройства (`input/JoyProfile`).

Реализация - `platform/sdl/SdlJoystick.cpp`: геймпады идут через раскладку `SDL_Gamepad` (XInput, RawInput, HIDAPI), рули и прочие устройства - сырыми осями джойстика SDL (на Windows - DirectInput), оси в диапазоне и с мёртвой зоной в единицах DirectInput. Отдача руля (`io/Ffb*`) - эффекты SDL haptic (`SdlFfb.cpp`), у геймпада - вибрация (`io/GamepadRumble`) по тем же сигналам. Отклик стиков и курков и раскладка геймпада по умолчанию - `input/GamepadLayout`.

Экранное управление (`input/TouchControls`): руль, педали и кнопки поверх кадра, видны игре виртуальным геймпадом `Touch Controls`; показываются только за рулём, когда этот геймпад выбран. Руль - касанием или наклоном устройства (датчик SDL). На настольной системе левая кнопка мыши работает как палец.

| Ключ группы `controls` (`config/settings.json`) | Смысл |
|---|---|
| `touch` | экранное управление, по умолчанию включено на Android и iOS, на остальных платформах выключено |
| `steer` | руль: `touch` (по умолчанию) - касанием, `tilt` - наклоном устройства; без датчика - касанием |

## Звук

`audio/SoundDevice` поднимает `platform::AudioDevice` (miniaudio, `platform/miniaudio/MaAudioDevice.cpp`): разовая проба при старте (`[ENV] sound=on`; неудача выключает звук), затем открытие. Звуковой движок игры - голоса с приоритетом (`audio/SoundVoice`), каналы с разбором WAV (`audio/SoundChannel`), звуковые файлы модулей (`audio/SoundFile`), копии образцов (`audio/SoundCopy`); каждый голос - `platform::AudioVoice`. Громкость голосов и мастер-громкость задаются в шкале DirectSound (сотые доли дБ, -10000 - тишина) и переводятся в амплитуду (`MaEngine.h`): уровни те же, что у исходной игры. Без фокуса окна звук глохнет (`AudioDevice::SetFocusMuted`).

## Музыка

`audio/MidiPlayer` - свой поток (`core/WorkerThread`), который выбирает случайный трек из списка `audio/MidiPlaylist` с весами против повторов и следит за громкостью из меню. Список - файлы `*.wav`, `*.mid`, `*.mp3` каталога `[INSTALL] music` (по умолчанию `.`), сканируется на каждой сессии, если музыка включена в меню. Файл играет `platform::MusicPlayer` - потоковый звук miniaudio на своём движке (`MaMusicPlayer`): mp3, wav и flac; MIDI не открывается. Музыка не зависит от мастер-громкости эффектов, но глохнет вместе с ними без фокуса.

## Ролики

`MoviePlayer` (`ui/menu/movie`, поле экрана `ScreenElementMovie`) читает AVI 1.0 (`io/AviFile`, без OpenDML), распаковывает кадры `platform::VideoDecoder` в BGR 24 и выводит их в кадр игры (`FrameAccess::Write`); звук ролика - очередь PCM `platform::AudioStream`, её пополняет свой поток подкачки. Распаковщик на Windows - установленный в системе кодек Video for Windows (ICM, ролики игры сжаты Indeo); на остальных ОС распаковщика нет (`NullVideoDecoder`), и ролики пропускаются.

## Время

Источник - `platform::PerfCounter` / `PerfFrequency` (счётчик SDL) и `platform::CoarseTicksMs` (миллисекунды с шагом 1 мс от настенных часов: на них держатся зёрна генераторов случайных чисел и бюджеты ROAM воды и террейна). Шкалы игры, не взаимозаменяемые:

- `GameTimeMs()` - миллисекунды высокоточного счётчика; тайминг кадра.
- `mGlobalRate` и `mTimePassed` в `GameBase` - шаг и накопленное время игры; их читают через `GetClampedFrameDt()` (потолок 0.25 с) и `GetGameTickCount()`.
- Время мира AI в секундах (`GetAiGameTime`), кэш от времени игры.
- Номер кадра планировщика (`mTickCount`), в нём заданы задержки задач.

Часы читаются по дорожке потока (`platform::ClockTrack`: логика или рендер). В игре дорожки показывают одно время; в test harness время подставляет прогон, и чтения дорожки рендера не сдвигают время логики.

## Файлы и пути

Игра пишет пути в CP1251, с `\` или `/` и в любом регистре. Все открытия идут через `io/FilePath` (`FilePath::OpenFile`, `ResolvePath`, `ListFiles`): разделители приводятся к родным, на POSIX каждый компонент пути ищется в каталоге без учёта регистра (ASCII и кириллица, листинги каталогов кэшируются), а имена переводятся из CP1251 в UTF-8 и обратно. На Windows поиск без учёта регистра выключен (его делает ОС; `gForceCaseResolve` включает его для тестов). Ненайденный компонент и всё после него остаются как заданы - так собирается путь создаваемого файла. Порядок `ListFiles` без учёта регистра - как у NTFS.

Поверх этого - примитивы чтения ресурсов (`io/GameFile.h`), текущая папка модуля (`io/FileManager`), блочное чтение упакованных `.res`/`.rmp` (`io/StreamManager`), файлы, отображённые в память (`core/MappedFile` поверх `platform::FileMapping`), и составные файлы OLE CFB профилей и сохранений (`io/CompoundFile`, версии 3 и 4 на чтение, 3 на запись). Составной файл записывается целиком во временный `<имя>.tmp` и заменяет старый переименованием: сбой посреди записи не портит профиль.

Данные игры - текущий каталог процесса:

- **Windows, Linux, macOS** - текущий каталог запуска; исполняемый файл собирается в папку игры и запускается из неё.
- **Android** - внешний каталог файлов приложения (`Android/data/com.king.enhanced/files`): `MainActivity` до загрузки библиотеки игры кладёт его путь в переменную окружения `KING_DATA_DIR`, вход в него идёт в конструкторе библиотеки до статических объектов (`platform/android/AndroidPlatform.cpp`). Без переменной `PrepareProcess` входит в `SDL_GetAndroidExternalStoragePath`, но ключи оригинала из `truck.ini` к этому моменту уже прочитаны; настройки Enhanced загружаются позже, в `GameMain`. Кнопка "назад" приходит игре клавишей.
- **iOS** - `Documents` приложения (данные кладут через "Файлы" и общий доступ к файлам Finder); вход повторяется в `PrepareProcess`, потому что SDL перед `main` переходит в каталог пакета.

Где лежат файлы и как их подложить на устройство - [building.md](building.md).

## Снимки экрана

F6 в заезде (`GameApp::MakeScreenshot`) снимает готовый кадр целиком, с HUD и открытыми окнами imgui, в `screenshots\ddphotoNNNN.png` в каталоге данных: PNG 24 бита в разрешении кадра (`GraphicsDevice::WritePhotoPng`, кодирование - `platform::EncodePngBgrx` на SDL). Номер - следующий за наибольшим среди `ddphoto*` в папке, выбирается при первом снимке запуска: снимки прошлых запусков не перезаписываются.

## Настройки

Ключи оригинала лежат в `truck.ini` в каталоге данных, настройки Enhanced - в файлах JSON каталога `config` рядом с ним ([config.md](config.md)).

`truck.ini` читают два десятка файлов через `io/Ini` (`IniReadString`, `IniReadInt`, `GetPrivateProfileInt2`, `GetPrivateProfileFloat`): семантика `GetPrivateProfileString` - секции и ключи без учёта регистра, побеждает первое вхождение ключа, файлы кэшируются и перечитываются при изменении на диске. Секции оригинала: `[ENV]` (начальный размер кадра, полный экран, звук, MIDI, язык, мышь, растяжение окна, мёртвая зона джойстика, диагностическая печать), `[RENDER]` (статистика и очистка кадра, сцена - [graphics.md](graphics.md#ключи)), `[EFFECTS]` (эффекты и устройство ввода), `[CAR]` (техданные, обзор из кабины), `[INSTALL]` (каталоги), `[JOYSTICK]`, `[DRVn]`. Пишут в него меню оригинала (графика, звук, управление, водитель).

Настройки Enhanced - выбор игрока в `config/settings.json` (группы `graphics` - вывод, улучшенная графика, уровни теней и отражений, `camera`, `controls`, `net`) и параметры разработчика в `config/dev/*.json` (рендер, тени, отражения, сеть, огни машин, профили погоды deferred, пыль). Ключи описаны в [graphics.md](graphics.md#ключи), [deferred.md](deferred.md#ключи), [shadows.md](shadows.md#ключи), [reflections.md](reflections.md#ключи), [game-core.md](game-core.md), [state-and-network.md](state-and-network.md#сетевая-игра) и выше (экранное управление).

Прочие файлы: `kmjin.ini` (профили джойстиков), `weather.ini` (профили погоды; в forward отладочная панель погоды пишет его через `IniDocument`, правятся только значения), `debug_ui.ini` (окна debug UI).

Журналы пишутся в каталог данных: `warn.log` (предупреждения и фатальные ошибки), `aimsg.log` (ассерты мира AI), `king_debug.log` (журнал отладки, сбрасывается каждый кадр и при падении), `load_times.log`, `net_log_<pid>.txt` (`net.log`), `render_commands.log` (`render.commandLogFrames`), `shader_variants.txt` (`render.dumpShaders`).

## Steam

Steam подключается без сборочного флага: при запуске `GameMain` ищет библиотеку steam_api в каталоге исполняемого файла (`steam_api.dll` в 32-битной сборке Windows, `steam_api64.dll` в 64-битной, `libsteam_api.so` на Linux, `libsteam_api.dylib` на macOS) и загружает её по полному пути (`platform/steam/Steam.*`). Нет библиотеки, не запущен клиент Steam или игра не куплена - игра работает без Steam, все вызовы пустые. Заголовки Steamworks SDK не нужны: функции flat API берутся по имени, нужна библиотека SDK 1.61 или новее (`SteamAPI_InitFlat`, интерфейс `ISteamUserStats` версии 013); у старых библиотек инициализация идёт через `SteamAPI_InitSafe` или `SteamAPI_Init`.

- Инициализация - до окна выбора вывода и до создания устройства рендера: от этого зависит оверлей Steam. Сам оверлей встраивает клиент Steam.
- Вне Steam (запуск exe напрямую) Steam находит игру по `steam_appid.txt` рядом с exe, в нём AppID `4487840`.
- Каждый кадр главного цикла - `SteamAPI_RunCallbacks` и отложенные операции статистики, при выходе - отправка накопленного и `SteamAPI_Shutdown`.
- В `king_debug.log` пишется результат инициализации (строки `Steam: ...`) и каждое открытое достижение (`Steam: открыто достижение ACH_...`).
- В сборке test harness (`KING_TEST_HARNESS`) Steam не подключается.

Мастерская Steam работает без участия игры: Steam запускает `WorkshopModSync.exe`, он копирует моды подписки поверх папки игры и запускает `king.exe`.

### Достижения

Условия собраны в `game/achievements/Achievements.*`: игровой код сообщает о событиях (`OnCargoLoaded`, `OnDelivery`, `OnNodePass` и другие), модуль решает, какое достижение открыть. Прогресс хранит Steam - статистики `stat_pickups`, `stat_deliveries`, `stat_total_earned`, `stat_peak_cash`; своего файла нет. Пока статистика пользователя не получена от Steam, операции ждут в очереди до 600 кадров, затем выполняются как есть. Засчитываются действия главного игрока (локальная запись `kRoleHuman`) в одиночной и сетевой игре; при просмотре реплея события не обрабатываются.

Поездка - отрезок от погрузки до сдачи груза. Погрузка обнуляет её счётчики (повреждения груза, нарушения, прибытия соперников); неустойка, просрочка, разбитый или конфискованный заказ поездку закрывают. Качество поездки (`ACH_DELIVER_AS_LEADER`, `ACH_PERFECT_TRIP`, `ACH_LAW_ABIDING`) судится только для поездки, погрузка которой прошла в этом запуске игры.

| Достижение | Условие |
|---|---|
| `ACH_NEW_GAME` | Погрузка при наличных, равных стартовому капиталу (`gStartMoney`, 40000) |
| `ACH_PICKUP_FIRST`, `_10`, `_50`, `_100` | `stat_pickups` (погрузки) достигла 1, 10, 50, 100 |
| `ACH_TWO_ORDERS`, `ACH_THREE_ORDERS` | После погрузки в кузове 2 или 3 заказа |
| `ACH_DELIVER_FIRST`, `_10`, `_50`, `_100` | `stat_deliveries` (сдачи) достигла 1, 10, 50, 100 |
| `ACH_DELIVER_AS_LEADER` | Сдача, за поездку ни одного сообщения о прибытии соперника |
| `ACH_PERFECT_TRIP` | Сдача, целость всех сданных заказов 100% |
| `ACH_LAW_ABIDING` | Сдача, за поездку ни одного штрафного баннера (превышение, радар, взятка, светофор, авария, список штрафов) |
| `ACH_CASH_50K`, `_250K`, `_500K`, `_1M` | `stat_total_earned` (сумма выручки сдач в целых долларах) достигла 50000, 250000, 500000, 1000000 |
| `ACH_BIG_PROFIT_5K`, `ACH_BIG_PROFIT_10K` | Выручка одной сдачи не меньше 10000 и 25000 |
| `ACH_MAX_CASH` | Наличные не меньше 100000 при пересчёте загрузки; `stat_peak_cash` держит максимум |
| `ACH_PENTIUM_DESTROYED` | Разбит заказ, который был единственным в кузове, груз `PENTIUM_III` |
| `ACH_DIAMOND_RUN` | Пустым (без заказов на последнем узле трассы и по приезде) доехать по горной трассе (узлы 1141, 1144, 1168-1171, 696) до Алмазного (узлы 0-4); последний пройденный узел трассы ближе к Алмазному, чем самый дальний, хотя бы на 100 м |
| `ACH_SPEED_88MPH` | Скорость машины главного игрока на спидометре не ниже 142 км/ч |
| `ACH_TANKER_BOOM` | Загорелась цистерна (`trailer_type` 3) - машина камеры или её полуприцеп; не засчитывается при зажатых Ctrl+I (отладочный поджог) |
| `ACH_USED_CAR_SERVICED` | Оплата в меню сервиса показала "Вам продали подержанную машину" |
| `ACH_BUY_PETERBILT`, `ACH_BUY_GAZELLE_1C` | Куплена машина с витрины, `car_node` начинается с `Peterbilt` или `Gazelle1C` (без учёта регистра) |
| `ACH_RACE_WON` | Первое место в кольцевой гонке карьеры, в одиночной игре |
| `ACH_MONOPOLY_ON_ZIL` | Карьера выиграна на машине, `car_node` которой начинается с `Zil` |
| `ACH_MAFIA_PAID_OFF` | Сделка с мафией по радио "оставить в покое" прошла |
