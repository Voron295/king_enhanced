#pragma once

#include "audio/SoundDevice.h"      // SetMasterVolumeScaled (общий хелпер меню)
#include "core/common.h"
#include "ui/sprite/SpriteScroll.h" // SpriteScrollCallback + SpriteScroll

class ScreenElement;
struct MenuMouse;
class Sprite;
class SpriteContainerMenu;
class GfxSurface;
class Mask;
class SpriteScroll;
class Texture;

// 0x6CE514 - замороженный скриншот паузы (текстура фона внутриигровых меню):
// пишет его MenuInGamePause::Preload (DoScreenshot), читают фоновые RenderMenu,
// снимает CloseFrozenPause.
extern Texture* gPauseScreenshot;

// 0x6CED2C / 0x6CED30 - экранная позиция подложки панели F2. Значение всегда 0,
// но читают их и внутриигровые меню, и HUD заезда.
extern int32 gBackF2PosX;
extern int32 gBackF2PosY;

// 0x6CED34 / 0x6CED38 - смещение левой боковой панели внутриигровых меню
// (ставит SetupSideBarOffsets)
extern int32 gSideBarOffsetX;
extern int32 gSideBarOffsetY;
// 0x6CED58 - маска надписи "PAUSE" ("m_15\pause.msk" при режиме ресурсов 2, иначе
// "m_16\pause.msk"): ставит InitInGameMenus, восстанавливает копией из
// источника RestoreGraphicsForMainMenu
extern Mask* gPauseMask;
// 0x6CED8C - левое меню внутриигровых экранов
extern ScreenElement* gInGameLeftMenu;
// 0x675460 / 0x675464 - центр курсора в координатах 640x480 (запоминается при
// входе в меню, восстанавливает PutMouseAt320x240)
extern int32 gMouseX_320;
extern int32 gMouseY_240;

// Хелперы, общие для семейства внутриигровых меню (пауза/сохранение/сервис/
// заправка/радио/конец гонки/попап видеорежима).

// 0x511090 - прямоугольник внутриигрового меню: окно экрана, опущенное на 50
// пикселей сверху.
Rect MakeInGameMenuRect(ScreenElement* screen);

// 0x50C8D0 - курсор внутриигровых меню: "m_15\\cursor.msk" при режиме
// ресурсов 2, иначе "m_16\\cursor.msk"
MenuMouse* GetCursorMask();

// 0x50DE60 - текстурная кнопка внутриигрового меню: текстуры
// "<m_15|m_16>\\<texture>_a/_p/_ap/_f.txr", SpriteText с флагами 4 и данным id
Sprite* CreateInGameMenuBtn(const char* texture, int id);

// Снимок кадра на весь кадр без масштаба панелей; снимок другого размера (кадр
// сменил размер после съёмки) растягивается с обрезкой краёв
void DrawFrameSnapshot(Texture* snapshot);
// Замороженный снимок кадра под панелями и меню заезда
void DrawPauseScreenshot();

// 0x51EC80 - общий RenderMenu меню, у которых фон - замороженный скриншот паузы
// (Exit/Load/Save/Sound/Ctrl): блит gPauseScreenshot (если есть) + контейнер.
int InGameMenuRenderBackdrop(SpriteContainerMenu* self, GfxSurface* data);

// 0x50BDE0 - вернуть курсор в (gMouseX_320, gMouseY_240) = центр 640x480.
void PutMouseAt320x240();

// 0x50D7D0 - горизонтальный слайдер внутриигрового меню: стрелка
// (маски "<m_1x>\<leftMask>_a/_ap/_p.msk"), ползунок ("runner_*"), стрелка
// (rightMask); колбэк cb дёргается при протаскивании, value - хранилище значения.
SpriteScroll* CreateSpriteScrollH_(const char* leftMask, const char* rightMask, int16* value, SpriteScrollCallback cb, int length);

// 0x50DB70 - назначить трём элементам вертикального скроллера текстуры
// "<m_15|m_16>\<имя>_p/_ap/_f.txr": элемент 0 - topName, элемент 1 - всегда
// "mrun" (ползунок), элемент 2 - bottomName. Состояния default/hover берут "_p"
// (шаблон Tmp3), active/pressed - "_ap" (Tmp2), disabled - "_f". Скроллер уже
// создан, здесь он только раскрашивается.
void SetupScrollerArrowMasks(SpriteScroll* scroller, const char* topName, const char* bottomName);

// 0x50D170 - чекбокс внутриигрового меню из текстур
// "<m_1x>\<texture>_a/_p/_ap/_pp/_n.txr"; checked -> взводит Sprite::kStateActive.
Sprite* CreateSpriteCheckbox(const char* texture, int id, bool checked);

// 0x50D4A0 - вариант CreateSpriteCheckbox, 5-е состояние "_ok" вместо "_n"
// (чекбоксы группы расходников меню сервиса).
Sprite* CreateSpriteCheckbox_(const char* texture, int id, bool checked);

// 0x50BDB0 - запомнить позицию курсора (для возврата после меню), но
// только если активный экран - игра (gTheGame == gGameApp.mInputScreen).
void SaveMousePosForPause();

// 0x52FFC0 - обнулить состояния клавиш/осей в таблице gKeyEntries перед показом
// внутриигрового меню.
void ResetInGameKeyStates();

// 0x50C090 - захватить текущий кадр back-буфера в текстуру
// *slot (удалив прежнюю): замороженный фон внутриигровых меню. Возврат -
// результат Texture::AllocSurface.
int DoScreenshot(Texture** slot);

// 0x56ADF0 - показать строку в пейджере игрока (сообщение поверх игры).
// Без задачи-пейджера - ничего.
void ShowSomeMessageToPlayer(const char* text);

// 0x5696A0 - сбросить счётчик отрисовки задачи-пейджера; зовётся всюду, где меню
// отпускает управление обратно в игру.
void ResetPagerFlag();

// Пролог "меню отпускает управление": снять замороженный скриншот паузы, вернуть
// игре флаги отрисовки (bFlags |= kScreenShown) и сбросить пейджер.
void CloseFrozenPause();

// 0x511780 - глубокий teardown при выходе в главное меню (MirrorObj::Init,
// DestroyMultiplayer, InitGameArrays, RestoreGraphicsForMainMenu и ~10 чужих
// подсистем).
void ResetGameInterfacesAndVars();

// --- Платная техпомощь (два входа: меню паузы, база 1000; радио, база 500) ---

// 0x511870 - счёт за вызов техпомощи: base + износ*5000 +
// невыкупленная скидка на тягач (флаг игрока 0x2000000) + доплата за долив
// бака, если топлива меньше 30%.
double CalcRoadAssistCost(double base);

// 0x511940 - оплатить и применить техпомощь: телепорт к
// точке события, полное восстановление машины, долив бака до 30% (если было
// меньше), списание денег и сообщение по строке локали localeId.
// Денег не хватает - сообщение 12, машину не чинят, но телепорт всё равно
// выполняется.
void PayRoadAssist(double cost, int localeId);
