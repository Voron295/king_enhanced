#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Rect.h"

class BlockBase;
class BlockSpace;
class BlockRoom;
class TheGame;
class Vehicle;
class Mirrors;
class Room;
class TaskTvCamera;
class Mask;
class Viewer;

enum class MirrorSide : uint8 {
    None,
    Top,
    Left,
    Right,
};

// Зеркало кадра: выбирает расчёт камеры, рисует отрисовка
struct MirrorView {
    MirrorSide side {MirrorSide::None};
    // Точка камеры зеркала в осях машины
    Vector3 cameraPos {};
    // Машина легковая: верхнее зеркало видит её салон
    bool isCar {};
};

// 0x6F68D0 - зеркало заднего вида, синглтон gMirrorObj.
class MirrorObj {
private:
    Rect mRect;                                                          // 0x00
    BlockSpace* mOwnSpace {};                                            // 0x10 - пространство, созданное Init
    BlockSpace* mSpace {};                                               // 0x14 - текущее пространство вида (SetupView: = mOwnSpace)
    Matrix mViewMatrix {Vector3 {}, Vector3 {}, Vector3 {}, Vector3 {}}; // 0x18 - Rebuild отдаёт &mViewMatrix в TaskTvCamera
    BlockRoom* mRoomBlock {};                                            // 0x48 - Rebuild отдаёт его же в TaskTvCamera
    Mask* mMaskLeft {};                                                  // 0x50 - маска левого зеркала (mirrL?.msk)
    Mask* mMaskRight {};                                                 // 0x54 - маска правого зеркала (mirrR?.msk)
    Mask* mMaskTop {};                                                   // 0x58 - маска верхнего зеркала (mirrT?.msk)
    TheGame* mTheGame {};                                                // 0x5C
    Vehicle* mVehicle {};                                                // 0x60
    int32 mCameraMode {};                                                // 0x64 - режим ТВ-камеры (SetCameraMode)
    // 0x68 - 0 выключено, иначе аргумент SetEnabled; значение 2 SetRoomBlock,
    // Disable и Init2 обходят стороной.
    int32 mMode {};
    Mirrors* mMirrors {}; // 0x6C
    // 0x70 - экран 2D-зеркал, тот же объект Mirrors (SetupView: = mMirrors).
    Mirrors* mMirrorsScreen {};
    Room* mOwnRoom {};              // 0x74 - наблюдатель комнаты, созданный Init
    Room* mRoom {};                 // 0x78 - текущий (SetupView: = mOwnRoom)
    TaskTvCamera* mTaskTvCamera {}; // 0x7C
    MirrorView mView;
    // Верхнее зеркало этого кадра нарисовано в свою цель и ждёт вывода в HUD:
    // прямоугольник кадра, рамка и её позиция
    bool mTopMirrorDrawn {};
    Rect mTopArea {};
    Mask* mTopMask {};
    int32 mTopX {};
    int32 mTopY {};

    // 0x598BC0 - режим 0: камера за машиной, развёрнутая на 180 градусов вокруг Z; иначе
    // заготовка камеры 0.
    void SetCameraMode(int32 mode);

public:
    // 0x594D70 - объект нулевой целиком, включая матрицу вида
    MirrorObj() = default;
    // 0x598C70
    void Disable(int32 mode);
    // 0x598CC0
    void SetRoomBlock(BlockRoom* room, Matrix* matrix);

    TheGame* GetTheGame() const { return mTheGame; }
    // Машина зеркала. Её, а не gPlayerVehicle, читают TaskTvCamera и клавиша верхнего зеркала:
    // смена машины в меню "Мои машины" переставляет только это поле.
    Vehicle* GetVehicle() const { return mVehicle; }
    int32 GetCameraMode() const { return mCameraMode; }
    int32 GetMode() const { return mMode; }
    Mask* GetMaskLeft() const { return mMaskLeft; }
    Mask* GetMaskRight() const { return mMaskRight; }
    Mask* GetMaskTop() const { return mMaskTop; }
    TaskTvCamera* GetTaskTvCamera() const { return mTaskTvCamera; }
    const MirrorView& GetView() const { return mView; }
    // Зеркало по взгляду из кабины; зовётся после того, как камера кабины встала на кадр
    void SelectView(const Viewer& viewer);
    // Выбор заново после расчёта камеры: камера зеркала встаёт в новую точку в том же кадре
    void ReselectView(const Viewer& viewer);
    void ClearView() { mView = {}; }
    // Обзор наблюдателя зеркала по форме выбранного зеркала
    void ApplyViewShape();
    // Камера сообщает о своём удалении
    void ForgetTaskTvCamera(const TaskTvCamera* camera);

    // 0x5973A0 - своё пространство и наблюдатель комнаты, прямоугольник зеркала и экран зеркал,
    // вписанный в список экранов приложения.
    void Init();
    // 0x598D10
    void Init2();

    // 0x5979B0 - пересобрать подзадачи зеркала.
    void Rebuild();

    // 0x597500 - привязать зеркало к машине и её комнате.
    void UpdateVehicleRoom(Vehicle* vehicle);
    // 0x597570 - настроить вид зеркала. Третий аргумент не читается.
    void SetupView(BlockRoom* room, Matrix* viewMatrix, int32 unused);
    // Маски и раскладка 2D-зеркал по набору графики интерфейса и ширине кадра
    void ApplyHudLayout();
    // 0x598B60 - включить зеркало (mMode = on, если было 0)
    void SetEnabled(int32 on);
    // 0x598CF0 - переустановить зеркала (меню конца заезда)
    void Reinstall();

    // 0x5974F0 - привязать игровой объект при входе в игру
    void SetTheGame(TheGame* game) { mTheGame = game; }

    // 0x598D30
    Mirrors* GetMirrors() const { return mMirrors; }

    // Экран 2D-зеркал
    Mirrors* GetMirrorsScreen() const { return mMirrorsScreen; }
    // Наблюдатель вида зеркала
    Room* GetRoom() const { return mRoom; }

    // Подготовка верхнего зеркала: после подготовки главного вида, до отрисовки
    void PrepareTopMirror();
    // 0x595200 - верхнее зеркало: вид в свою цель после кабины, до 2D. Кадр получает
    // его в DrawTopMirror, в прежнем месте HUD
    void RenderTopMirror();
    // Вывод верхнего зеркала этого кадра и его рамки
    void DrawTopMirror();
};

extern MirrorObj gMirrorObj;

// Раскладка 2D-зеркал под разрешение экрана (пишет SetupView): сдвиг
// прямоугольника зеркала от спроецированной точки, его размер и у верхнего
// фиксированная позиция.
extern int32 gMirrorLeftDX;
extern int32 gMirrorLeftDY;
extern int32 gMirrorLeftW;
extern int32 gMirrorLeftH;
extern int32 gMirrorRightDX;
extern int32 gMirrorRightDY;
extern int32 gMirrorRightW;
extern int32 gMirrorRightH;
extern int32 gMirrorTopDX;
extern int32 gMirrorTopDY;
extern int32 gMirrorTopW;
extern int32 gMirrorTopH;
extern int32 gMirrorTopX;
extern int32 gMirrorTopY;
