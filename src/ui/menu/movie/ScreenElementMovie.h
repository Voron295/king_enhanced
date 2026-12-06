#pragma once
#include "game/core/ScreenElement.h"
#include "ui/menu/movie/MoviePlayer.h"

// 0x64EB58 - экранный элемент-проигрыватель роликов: интро главного меню
// "\Kotr.avi", демо-ролик "\KotrDemo.avi" (кнопка 106), заставка новой игры
// "\KotrNewgame.avi" (режим 6) и внутриигровой "\trirr.bne" (режим 2).
// Синглтон gScreenMovie создаёт MainMenu::Update на первом кадре меню.
class ScreenElementMovie : public ScreenElement {
public:
    MoviePlayer mPlayer;

    // 0x528BA0. База - ScreenElement(src, DefaultPos, 0).
    ScreenElementMovie(ScreenElement* src);

    // Части 0x528C20: Update на mFrameIndex == 7 закрывает плеер, возвращает видеорежим
    // и уходит на экран по режиму ролика; Render - кадр ролика, пока mFrameIndex < 7.
    void Update() override;
    void Render() override;

    // 0x528FA0 - любой WM_CHAR прерывает ролик, кроме Enter в демо (MoviePlayer::kModeDemo).
    int ProcessEvents(void* controllerData) override;

    // 0x528F30 - пометить ролик законченным.
    void Finish() { mPlayer.mFrameIndex = 7; }

    // 0x528ED0 - запустить ролик: запомнить режим, открыть файл плеером и вернуть
    // результат виртуального Preload.
    void Play(const char* path, int mode);
};

// Единственный экран-проигрыватель. Создаёт MainMenu::Update,
// читают PlayMovie и ветка else того же Update.
extern ScreenElementMovie* gScreenMovie;

// 0x527970 - запустить ролик. Каталог роликов берётся из ini ([INSTALL] movie, по
// умолчанию "."), при mode > 1 && mode != 6 каталог принудительно сбрасывается в
// "." и заодно гасятся все внутриигровые экраны, звук и MIDI. Возврат 0 - ролика
// нет (нет экрана или файл не открылся).
int PlayMovie(const char* movieName, int mode);
