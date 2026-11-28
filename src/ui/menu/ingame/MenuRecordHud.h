#pragma once
#include "ui/menu/Menu.h"

class Mask;

// 0x64DD2C - панель управления воспроизведением реплея (видеомагнитофон внизу
// экрана): кнопки скорости/паузы/шага/выхода, индикатор режима камеры и таймер
// mm:ss по времени реплея. Создаёт InitSomeLoadingAndRecordPlayData при
// gMenuControls->GetRecordPlayState() > kRecordOn.
class MenuRecordHud : public Menu {
public:
    // id спрайтов меню
    enum : int {
        kBtnJumpRight   = 208,
        kBtnJumpLeft    = 209,
        kBtnForward     = 210,
        kBtnBack        = 211,
        kBtnStop        = 212,
        kBtnFastForward = 213,
        kBtnFastBack    = 214,
        kBtnRestart     = 215,
        kBtnOff         = 216,
    };

private:
    Mask* mLedMask;           // "msk\\vtrled1.msk": кадры индикатора с шагом 52 пикселя
    Mask* mDigitMasks[10] {}; // цифры таймера big0..big9
    Mask* mColonMask;
    // Кадр индикатора: 1 - вид из кабины, иначе режим камеры
    // gMirrorObj (0 -> 0, 1 -> 2, 2 -> 3)
    int32 mLedFrame {};

public:
    MenuRecordHud();                                  // 0x50F900

    void ProcessRender() override;                    // 0x50FF70
    int ProcessEvents(void* controllerData) override; // 0x50FEF0
    void SpriteClicked(int spriteId) override;        // 0x510120
};

// 0x6CECA4 - единственный экземпляр (пишут InitSomeLoadingAndRecordPlayData и выход из реплея)
extern MenuRecordHud* gMenuRecordHud;

class Viewer;
struct ControllerData;
// 0x532900 - оконные сообщения Viewer: клавиши, коды,
// мышь-руль и кнопки мыши. Зовут ProcessEvents панели реплея и TheGame.
void ViewerHandleMessage(Viewer* viewer, ControllerData* ev);
