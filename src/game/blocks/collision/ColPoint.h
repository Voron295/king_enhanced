#pragma once
#include "core/common.h"
#include "math/Matrix.h"

class ModelInstanceState;

class BlockRoom;
class TaskTouch;
struct ShapeParams;
struct ShapeData;

// Биты colFlags запроса ProcessColPoint
enum : int {
    // Запрос уже внутри коллизионного прокси: контейнеры не делегируют повторно,
    // листья-формы отвечают только с этим битом
    kColQueryInProxy = 1,
    // Заметаемая сфера радиуса mRadius; без бита - тонкий луч
    kColQuerySweep = 2,
    // Проверять геометрию объектов; без бита ищутся только комнаты
    kColQueryGeometry = 4,
    // Обойти всех детей и взять ближайшее попадание; без бита - первое
    kColQueryNearest = 8,
};

// Биты результата ProcessColPoint и трассировок поверх него
enum : int {
    kColHit = 1,
    // Найдена комната (mRoomBlock)
    kColHitRoom = 2,
    // Отрезок пересёк переход между комнатами без связанного блока (mRoomTransition)
    kColHitRoomTransition = 4,
};

// Запрос и результат коллизии (ctor 0x5EF570). Живёт на стеке вызывающего; ProcessColPointChildList в режиме
// "ближайшее" снимает и восстанавливает полные копии - тип должен оставаться тривиально копируемым.
// Внешние вызовы почти всегда передают kColQueryGeometry | kColQuerySweep; контейнеры с прокси добавляют kColQueryInProxy
class ColPoint {
public:
    // Радиус заметаемой сферы запроса
    float mRadius {};
    // Накопленный трансформ "пространство запроса -> пространство блока";
    // контейнеры домножают его на обратные матрицы своих пространств
    // (восстановление - только при промахе!)
    Matrix mMatrix;
    // Точка контакта (выход, в системе координат попавшего блока)
    Vector3 mHitPoint {};
    // Нормаль контакта (выход)
    Vector3 mHitNormal {};
    // Сегмент запроса (вход; в мир переводится текущей mMatrix)
    Vector3 mSegStart {};
    Vector3 mSegEnd {};
    // Параметры/данные формы попавшего примитива (BlockCollisionShape)
    ShapeParams* mHitShapeParams {};
    // Комната, в которой оказалась точка (валидна при результате & kColHitRoom)
    BlockRoom* mRoomBlock {};
    ShapeData* mHitShapeData {};
    // Код/индекс попавшей грани
    int32 mHitFaceId {};
    // Задача-владелец попавшего блока (его mCollisionOwner)
    TaskTouch* mHitOwner {};
    // Владелец запроса, self-ignore: BlockAnmObj сравнивает его со своим mCollisionOwner.
    // Кладут и задачи, и саму Vehicle (не её подобъект задачи), поэтому void*.
    void* mQueryObject {};
    // Состояние экземпляра, чья модель сейчас обходится
    const ModelInstanceState* mInstanceState {};
    // Строка перехода комнат "roomA::roomB" (пишет BlockRoomDesc)
    char mRoomTransition[0x44] {};
    // Счётчик convex-граней запроса и глубина рекурсии; грани суммируются в глобальную статистику
    int32 mConvexFaceCount {};
    int32 mDepthCounter {};

    // Пока область жива, модель обходится с состоянием экземпляра state; без него остаётся
    // состояние объемлющего экземпляра
    class InstanceStateScope {
    public:
        InstanceStateScope(ColPoint& point, const ModelInstanceState* state)
            : mPoint(point),
              mOuter(point.mInstanceState) {
            if (state) {
                mPoint.mInstanceState = state;
            }
        }
        ~InstanceStateScope() { mPoint.mInstanceState = mOuter; }
        InstanceStateScope(const InstanceStateScope&)            = delete;
        InstanceStateScope& operator=(const InstanceStateScope&) = delete;

    private:
        ColPoint& mPoint;
        const ModelInstanceState* mOuter;
    };
};
