#pragma once
#include "Menu.h"

// 0x64E25C - узел меню сетевой игры: всплывающее окно с рамкой и кнопками, шесть
// узлов kNode*.
class MenuNode : public Menu {
public:
    // mNodeId, аргумент конструктора
    enum : int {
        kNodeMessage         = 0,
        kNodeWaitOrCancel    = 1,
        kNodeClient          = 2,
        kNodeHost            = 3,
        kNodeAddress         = 4,
        kNodeWideModeConfirm = 5,
    };

    // mStatusCode узла kNodeMessage: текст и маршрут OK
    enum : int {
        kStatusDiskNotFound     = 0,
        kStatusResolutionFailed = 2,
        kStatusNoTextureMemory  = 4,
        kStatusUnlicensed       = 9,
        kStatusChangePlayerName = 10,
        kStatusConnectionError  = 11,
        kStatusConnectionLost   = 12,
    };

    // id спрайтов меню
    enum : int {
        kBtnAbort       = 155,
        kBtnWait        = 156,
        kBtnStartGame   = 157,
        kBtnWideModeYes = 158,
        kBtnWideModeNo  = 159,
    };

private:
    int mStatusCode {};          // kStatus*, аргумент InitMultiplayer
    int mFrameWidth;             // ширина рамки, по ней центруется текст
    int mNodeId;                 // kNode*
    double mConnectStartTime {}; // kNodeClient: начало подключения (GameTimeMs)
    // Куда вернуть OK узла kNodeMessage; не задано - в главное меню
    Menu* mReturnMenu = nullptr;
    char mIpAddress[64] {}; // kNodeAddress: строка поля ввода IP

public:
    // 0x5191E0
    MenuNode(ScreenElement* screen, int id);

    // 0x519620 - войти в сетевую игру этим узлом и показать его
    void InitMultiplayer(int status);

    void ClearIpAddress() { mIpAddress[0] = 0; }

    // Части 0x5196D0: UpdateMenu - сетевой цикл подключения, RenderMenu - тексты узла
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;
    // 0x519FC0
    void SpriteClicked(int spriteId) override;

private:
    // Строка локализации, отцентрованная по рамке от left (формат - сама строка)
    void DrawCenteredString(int stringId, int left, int y);
};

// Глобальные узлы сетевого меню; все шесть создаёт MainMenu::Render при
// первом кадре меню.
extern MenuNode* gStartMenuNode;         // id 0, сообщения и ошибки
extern MenuNode* gMenuNode1;             // id 1, ждать или отмена
extern MenuNode* gMenuNode2;             // id 2, клиент подключается
extern MenuNode* gMenuNode3;             // id 3, хост
extern MenuNode* gMenuMultiplayerScreen; // id 4, ввод IP
extern MenuNode* gMenuNode5;             // id 5, подтверждение широкого режима
