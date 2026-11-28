#pragma once
#include "core/common.h"
#include "game/economy/AiTown.h"
#include "game/road/Road.h"

// Запуск AI-мира: сброс игровых массивов, посев мирового ran3, загрузка
// конфигов уровня, спавн техники или чтение сохранения, пересчёт счётчиков
// игроков и регистрация 20 периодических job'ов карьеры и трафика.

class CfbStorage;

// Стартовый пакет мира (третий аргумент xAiStartWorld).
struct AiWorldStartInfo {
    double mDifficulty;           // 0x00 -> gDifficulty
    const char* mLiveVehicleName; // 0x08 -> gLiveVehicleName
    const char* mPlayerName;      // 0x0C -> дописывается в вектор имён name_start
    int32 mRaceStage;             // 0x10 -> этап гонки для SetStartKeySwitch (только gGameMode 1)
    uint8 mLiveJeepStart;         // 0x18 -> gLiveJeepStart
};

// 0x66F62A - "эта станция - сервер": она создаёт AI-население мира и читает его
// из сохранения (бит 1 флагов xAiStartWorld). Вне сетевой игры 1, у клиента 0.
inline uint8 gMpRestoreFromSave = 1;

class PeriodicJob;
// 0x68D140 - job провайдера соревнований
inline PeriodicJob* gCompetitionJob = nullptr;
// 0x66C60A - в этом тике стримить дважды
inline uint8 gByte66C60A = 1;

// 0x68D33C - идёт сетевая игра
inline uint8 gIsMultiplayerRunning = 0;
// 0x68D16C - счётчик записей рода 0x101 (машины в аренде)
inline int32 gRentedVehicleCount = 0;
// 0x68D17C - квота участников соревнования, разыгрывает RollNextCompetition.
// Сравнения с ней беззнаковые.
inline int32 gCompetitionQuota = 0;
// 0x68D1B8 - время старта сессии
inline double gSessionStartTime = 0.0;
// 0x66C6A0 - сглаженная скорость главного игрока; едет в сохранение
inline double gMainPlayerSmoothedSpeed = 2e+01;
// 0x68D7E0 - копия последней строки displayScreenMessage (с завершающим NUL)
inline std::vector<char> gScreenMessage;

// 0x68D110 - время прошлого тика мира: хвост updateWorld переписывает его
// каждый кадр, по разнице с ним считается dt. Старт мира и загрузка уровня
// засевают его текущим временем.
inline double gPrevTickTime = 0.0;

// 0x68D118 - время текущего тика мира; уходит клиентам в сетевом пакете GLBL.
inline double gCurTickTime = 0.0;

// 0x66C6F0 - сложность мира из стартового пакета, сброс мира кладёт 1.0.
// Множитель квот и периодов.
inline double gDifficulty = 1.0;

// 0x66C6E4 - номер этапа гонки. Пишет только SetStartKeySwitch; подставляется в
// имена узлов стартовой решётки "start<этап>_<слот>" и "finish<этап>_<слот>".
inline int32 gRaceStage = 1;

// Скаляры гоночного планировщика карьеры: пишут сброс и старт мира, двигает job
// provideRacesRegular.

// Состояние гонки (gRaceState):
//   kRaceStateFinished   - гонка только что кончилась (вместе с ней пишется gRaceEndTime);
//   kRaceStateRecruiting - идёт набор соперников;
//   kRaceStateCountdown  - кворум набран, идёт обратный отсчёт до старта;
//   kRaceStateRunning    - гонка идёт.
enum : int32 {
    kRaceStateRecruiting = 0,
    kRaceStateRunning    = 1,
    kRaceStateCountdown  = 2,
    kRaceStateFinished   = 3
};

// 0x66C6E0
inline int32 gRaceState = kRaceStateFinished;

// 0x66C6D8 - момент запуска обратного отсчёта (сброс мира кладёт DBL_MAX).
inline double gRaceCountdownStart = 1.7976931348623157e+308;

// 0x66C6F8 - длительность обратного отсчёта, с: всегда кратна 60, её же
// пейджер показывает игроку.
inline double gRaceCountdownSeconds = 3e+02;

// 0x68D190 - момент окончания гонки; гейт "прошло больше 300 с" в
// provideRacesRegular. При посеве мира сюда кладут псевдо-прошлое
// (now + gRaceOfferDelay - 300), чтобы первое предложение гонки пришло с
// задержкой.
inline double gRaceEndTime = 0.0;

// 0x68D188 - назначение не установлено: взводят старт мира (режимы 1/2) и
// кворум соперников, снимает фактический старт гонки.
inline uint8 gByte68D188 = 0;

// 0x68D164 - имя техники главного игрока в обход game.cnf (сетевая игра), nullptr - нет
inline const char* gLiveVehicleName = nullptr;
// 0x68D198 - cartruck.ini: главный игрок стартует на JEEP_TOYOTA_GREEN
inline uint8 gLiveJeepStart = 0;

// 0x68D180 - число слотов решётки соревнования (сброс мира кладёт 3, дальше его
// разыгрывает RollNextCompetition). Ширина решётки 400*n - 400, делитель шага n - 1.
inline int32 gDword68D180 = 0;

// 0x68CF90 - веса подэтапов гонки (индекс field_2CC): остаток маршрута от
// подэтапа до финиша.
inline double gRaceSubstateWeights[13] = {};

// 0x4167A0 - пересчитать gRaceSubstateWeights по трём чекпоинтам и gRaceStage.
void calculateWeigthsPerSubstate();

// 0x42ADF0 - ключи-триггеры препятствий, людей и засад загруженного модуля и
// шлагбаум старта "dr".
void onModuleLoadX(const char* moduleName);

// 0x4349E0
//   saveStorage - хранилище сохранения (nullptr - новая игра);
//   flags       - бит 0 "мультиплеер", бит 1 "мы хост, читаем состояние из сохранения";
//   info        - стартовый пакет (может быть 0).
int xAiStartWorld(CfbStorage* saveStorage, int flags, AiWorldStartInfo* info);

// 0x42DDF0 - ResetAllGameArrays и снос всех периодических job'ов карьеры.
void InitGameArrays();

// 0x436780 - индекс узла дорожной сети по имени, NodeId(-1), если имени нет.
NodeId SearchForNodeId(const char* name);

// 0x436700 - имя узла gNodes либо nullptr, если имя пустое.
const char* GetNodeName(int32 nodeId);

// 0x4367E0 - id модуля уровня по имени; не нашёлся - -1 и предупреждение
// "Module not found: " (severity 200).
int32 FindModuleIdByName(const char* name);

// 0x427BF0 - положить номер этапа в gRaceStage и поднять или опустить стартовый
// шлагбаум модуля "dr".
void SetStartKeySwitch(int32 stage);

// 0x4789F0 - сброс маршрута и VR-модуля записи с постановкой её на позицию.
void ResetPlayerRouteAndVr(PlayerId player, PositionId pos);

// 0x4878A0 - длина маршрута между двумя PositionId: прогон трассировщика в
// режиме mode и в режиме 1, второй перезаписывает *out, если он в 10 раз короче.
void RouteLengthBetweenPositions(int32 mode, PositionId from, PositionId to, double* out);

// 0x40B230 - проход записи через узел node (direction - смещение записи за
// шаг): погони копов и мафии за игроком, подсказка узла, финиш гонщиков.
void OnNodePass(PlayerId player, NodeId node, dVector3 direction);

// 0x40A7C0 / 0x40AB30 - два ближайших свободных копа / мафиози идут к записи p.
void CopsOnHim(PlayerId p);
void MafiaOnHim(PlayerId p);

// Поиск ближайшего города; возврат - позиция в gTowns.

// 0x4050D0 - ближайший город без фильтров; реестр пуст -> TownId(-1).
TownId FindNearestTown(const dVector3* pos);

// 0x405180 - ближайший город, пропуская помеченные kFlagGasStation.
TownId FindNearestTownFiltered(const dVector3* pos);

// 0x405240 - ближайший город, пропуская помеченные kFlagSellsFuel или kFlagGasStation.
TownId FindNearestTownForOrder(const dVector3* pos);

// 0x405300 - ближайший к городу townIndex другой город (без фильтров).
TownId FindNearestOtherTown(int32 townIndex);

// 0x423CE0 - фабрика начальных записей игроков по сценарию (gGameMode 1/2 ->
// createPlayersRaces, иначе createPlayersRegular).
void SpawnInitialPlayers();

// 0x42D940 - один тик AI-мира.
void updateWorld();

// 0x41AA40 - продвижение записи в карьере: field_1F0 = -(расстояние до узла
// сдачи активного заказа), дальше 100 - длина маршрута от pos; без заказа - 0.
void updateAdvancementRegular(AI_Player* ai, PositionId pos);

// 0x41FC50 - игрок отцепил полуприцеп: блок заказов SVEH уезжает в новый
// презент на месте кабины ("брошен игроком").
void LooseSemitrailer(PlayerId player);

// 0x483E10 - сделать v активным подсписком блока-переключателя switchName в
// модуле moduleName; все отказы молчаливые.
void UpdateSwitch(const char* moduleName, const char* switchName, int32 v);

// 0x477830 - выдать записи count лицензий сроком duration секунд
void AddPlayerLicences(PlayerId p, double duration, int32 count);

// 0x483DC0 - игровое время сессии
double FetchGameTimeFromTheGame();

// 0x40AE30 - гонщик на финише: снять бит заезда, зафиксировать время
void FinishRacingPlayer(PlayerId p);
