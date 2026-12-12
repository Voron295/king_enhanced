#pragma once
#include "core/DoubleLinkedNode.h"

#include <cstdio>
#include <cstring>

class BlockRoom;
class BlockSpace;
class Matrix;
class Renderer;

// "Наблюдатель" комнаты: создаётся GameModule::LoadB3D для спец-типа 1 (блок при этом не
// создаётся). Хранит отложенные ссылки на пространство и комнату по именам из файла (разрешаются в ProcessLink)
class Room : public DoubleLinkedNode {
private:
    char mName[32] {};
    char mRoomName[32] {};

    BlockRoom* mRoom {};
    BlockSpace* mSpace {};
    // Множители масштаба проекции вида: LoadFromFile ставит 0.8/0.6 (4:3, не зависит от разрешения);
    // до загрузки - 1.0
    float mViewScaleY {1.0f}; // вертикальный
    float mViewScaleX {1.0f}; // горизонтальный
    // Зеркальный рендер комнаты: негатив X-масштаба проекции и cull CW; ctor и LoadFromFile ставят 0
    int mRenderMirrored {};

public:
    Room() = default;
    Room(BlockSpace* space);

    BlockRoom* GetRoom() { return mRoom; }
    BlockSpace* GetSpace() { return mSpace; }

    // 0x5EB450 - матрицы вида и проекции комнаты в Renderer: view = inverse(матрицы пространства
    // комнаты), при стерео домножается на сдвиг и наклон текущего глаза; proj - масштаб по пропорциям окна;
    // зеркальная комната инвертирует знак X
    void SetupCamera(Renderer* renderer);
    // Те же матрицы без записи в Renderer
    void BuildCamera(const Renderer* renderer, Matrix* view, Matrix* proj);
    // Камера, которую рендерер поставил для этой комнаты, - отладочному слою
    void CaptureDebugCamera(const Renderer& renderer) const;
    // Переселение наблюдателя в комнату, найденную запросом вида (GameBase::UpdateView)
    void SetRoom(BlockRoom* room) { mRoom = room; }

    // Имена, по которым ProcessLink разрешает пространство и комнату; их переписывает загрузчик
    // уровня в сетевом режиме "tball"
    void SetName(const char* name) { snprintf(mName, sizeof(mName), "%s", name); }
    void SetRoomName(const char* name) { snprintf(mRoomName, sizeof(mRoomName), "%s", name); }
    // Те же имена на чтение: модуль и комната, в которые сессия грузится при
    // старте без готового блока комнаты (GameBase::PreLoadGame)
    char* GetName() { return mName; }
    char* GetRoomName() { return mRoomName; }

    // FOV-множители проекции и флаг зеркального рендера - для построителя камеры комнаты
    float GetViewScaleX() const { return mViewScaleX; }
    float GetViewScaleY() const { return mViewScaleY; }
    int GetMirrorFlag() const { return mRenderMirrored; } // cull CW и инверсия X

    // Вне загрузчика множители пишет только CabChan::Init (вид из кабины: 1.6 x 1.2 вместо 0.8 x 0.6)
    void SetViewScaleX(float v) { mViewScaleX = v; }
    void SetViewScaleY(float v) { mViewScaleY = v; }
    void SetMirrorFlag(int v) { mRenderMirrored = v; }

    // Углы обзора из тех же множителей: 2*atan(scale*0.5). MarineNode::DrawHorizonQuad получает
    // через tan(fov/2)*farPlane полуразмеры дальней плоскости
    double GetFovX() const;    // 0x5EB430
    double GetFovY() const;    // 0x5EB440

    int LoadFromFile(FILE* f); // 0x5EB640
};

extern Room* gRootRoom;
