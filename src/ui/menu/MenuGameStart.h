#pragma once
#include "core/common.h"

class Texture;
struct MenuMouse;

// Общие хелперы запуска игры из меню. Собраны в один юнит, потому что их зовут
// сразу несколько экранов: MainMenu (демо-ролик), MenuStart, MenuRecord,
// MenuHost, MenuMultiplayer.

// 0x50C880 - подготовка к запуску игры: фиксирует тип установки (GetInstallType) и
// привязывает процесс к одному CPU. Всегда 1.
int PrepareForGameStart();

// 0x510B20 - оркестровка запуска игры из меню: защёлкнуть имя
// сохранёнки, PrepareStartGame, чёрный кадр, ресурс-модуль "IND", деактивация
// меню, полоса загрузки, внутриигровые маски/курсор и всплывающий экран (или
// боковая панель). saveName - имя сохранёнки (nullptr = новая игра);
// a2 != 0 - сетевой запуск (уходит в узел сетевого меню и возвращается).
void StartGameFromMenu(const char* saveName, int a2);

// 0x6F2D38 - имя сохранёнки, которое читает загрузчик уровня (PreLoadGame);
// пишет StartGameFromMenu, перечитывает MenuPopup при откате видеорежима
extern char gSaveGameToLoad[128];

// 0x512880 - общие ресурсы уровня + панель реплея либо загрузка мира,
// детализация, бюджет видеопамяти, файл реплея.
void InitSomeLoadingAndRecordPlayData();

// 0x510E80 - разложить боковую панель HUD под текущее разрешение
// (альтернатива всплывающему диалогу в "узком" режиме).
void SetupSideBarOffsets(int mode);

// Положение боковых панелей и меню заезда по размеру кадра; false - ступень
// графики интерфейса вне таблицы, положение не меняется
bool LayoutSideBars();

// 0x6CED7C - картинка фона загрузки (грузит InitLoadingBar, рисует и
// MenuPopup::RenderMenu)
extern Texture* loadpixTxr;

// 0x6CEC84 - курсор внутриигрового HUD (маска зависит от режима глубины); его же
// ставит меню при наведении на пункт. Не путать с курсором 8-битного меню.
extern MenuMouse* cursor_aMsk;

// 0x6CED3C / 0x6CED40 - положение правой боковой панели HUD (ставит
// PrepareStartGame, читает DrawRightSideHud)
extern int32 gRightSideBarOffsetX;
extern int32 gRightSideBarOffsetY;

// 0x512680
void OpenRecordReplayFile();
