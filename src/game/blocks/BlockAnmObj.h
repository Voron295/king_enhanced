#pragma once
#include "BlockBase.h"

class BlockSpace;
class ModelInstanceState;

// Анимированный объект (файловый тип 18, внутренний 17) - прокси-блок: ссылается на блок-модель (mModel)
// и на BlockSpace (mSpace) с анимированной матрицей; рисует и коллизит модель через матрицу пространства.
// Используется и в рантайме: CabChan::InitCabSpaces оборачивает кабину грузовика в "callCabNode"
class TaskTouch;
class BlockAnmObj : public BlockBase {
public:
    // Блок-модель (вторая ссылка из файла)
    BlockBase* mModel;
    // Пространство-аниматор (первая ссылка из файла)
    BlockSpace* mSpace;
    // Задача-владелец блока (TaskTouch::AttachBlock): уходит в ColPoint::mHitOwner,
    // а запрос этого же владельца блок пропускает
    TaskTouch* mCollisionOwner;
    // Переопределение прохода рендера; -1 = не задано
    int32 mRenderPass;
    // Прочитан из .b3d; машины, предметы и кабина создаются в игре
    bool mFromFile = false;

    BlockAnmObj(const char* name);
    BlockAnmObj(const char* name, BlockBase* model);              // 0x5518B0

    bool GetPos(Vector3& pos) override;                           // 0x5F96F0
    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F97E0
    // Состояние экземпляра для обхода модели; nullptr - модель обходится со своим
    virtual const ModelInstanceState* GetModelState() const { return nullptr; }
    // Модель в пространстве объекта скрыта или вне вида: проверка из Render
    bool IsModelOutOfView(Renderer* renderer);
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F9850
    bool CollectsChildren() const override { return true; }
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F9A90
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F9CB0

    // Части признанного видимым объекта режутся плоскостями всего вида, а не окном портала.
    // Нужно объекту, который торчит из своей комнаты в соседнюю
    virtual bool PartsIgnorePortalWindows() const { return false; }
};
