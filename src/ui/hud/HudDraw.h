#pragma once
#include "core/common.h"

class GfxSurface;
class Texture;

class Sprite;

// HUD игрового экрана: DrawTheHud рисует внутриигровые 2D-надстройки - панели F1/F2/F3 и
// карту (DrawMapAndEtc), пейджер (TaskPager), превью реплея и всплывающий тултип под курсором.
// Зовётся из GameApp::Draw2D.

// 0x56CDD0
void DrawTheHud();

// 0x575680 - панели F1/F2/F3, карта, зеркало.
void DrawMapAndEtc();

// Правая инфопанель (TaskInfo) и сообщения TaskMess - после насоса ввода: меню заезда,
// открытое клавишей, снимает фон раньше, и на снимке их нет. Рисуется то, что допустил
// DrawTheHud этого кадра: инфопанель - если ввод остался у игры, сообщения - если игровой
// экран виден
void DrawHudAfterInput();

// 0x6F3358 - счёт сетевого заезда по номеру игрока лобби: свой элемент копится и рассылается
// сообщением 0x3B9, приёмник 0x3B9 пишет любой элемент, старт заезда обнуляет. Таблица
// результатов F2 показывает его в tball.
extern double gNetRaceResults[8];

// 0x6F34B4 - спрайт, под которым сейчас "висит" курсор; его SpriteId выбирает
// строку локализации тултипа. Ставит его код наведения мыши, гасит DrawTheHud.
extern Sprite* gTooltipSprite;

// 0x6F34B0 - тултип нарисован в текущем кадре. Флаг и gTooltipSprite рассинхронизируются на
// двух путях выхода из DrawTheHud.
extern int32 gTooltipVisible;

// Фоновые текстуры панелей HUD; грузит их TheGame
inline Texture* gBackF1Txr      = nullptr; // 0x6F33F4
inline Texture* gBackF2Txr      = nullptr; // 0x6F33F8
inline Texture* gBackF2TballTxr = nullptr; // 0x6F33FC
inline Texture* gBackF3Txr      = nullptr; // 0x6F3400
// 0x6F3448 - запрос ролика: GameApp::ProcessFrame видит единицу, запускает "trirr.bne" и гасит
// флаг; DrawTheHud на время запроса подавляет пейджер
inline int32 gPendingMovieRequest = 0;

// Значения gMeWonRaceMp
enum : int32 {
    kNetRaceLost     = 0,
    kNetRaceWon      = 1,
    kNetRaceNoResult = 2, // в таблице никого
};

// 0x67B75C - итог сетевого заезда для экрана результата (пишет BuildNetRaceResults)
inline int32 gMeWonRaceMp = kNetRaceNoResult;

// 0x5742A0 - таблица мест панели F2 в одиночной игре: rows строк по убыванию доли рейтинга;
// если игрок не попал в таблицу, он дорисовывается в последнюю строку
void DrawHudF2(GfxSurface* surface, int32 x, int32 y, int32 rows);

// 0x5747A0 - таблица сетевого заезда (панель F2 в мультиплеере)
void DrawHudF2Multiplayer(GfxSurface* surface, int32 x, int32 y);

// 0x5744C0 - собрать и отсортировать таблицу сетевого заезда и решить, выиграл ли её игрок
// (gMeWonRaceMp)
void BuildNetRaceResults();
