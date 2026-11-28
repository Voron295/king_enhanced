#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

class BlockRoom;
class ColPoint;
class GameModule;

// Привязка точки следа к земле: снимок геометрии, на которой стояло колесо в момент контакта;
// по нему при построении квада считается Z каждой вершины. mShapeType - ShapeData::mType: пригодны
// kShapePlane, kShapeFaces и kShapeTerrain, прочее - kShapeNone ("привязки нет").
// mShapeGeometry для kShapeTerrain - сам Terrain*
struct TraceGroundRef {
    Vector3 mHitPoint;
    Vector3 mHitNormal;
    int32 mShapeType {};
    int32 mHitFaceId {};        // индекс грани от единицы (для kShapeFaces)
    void* mShapeGeometry {};    // ShapeData::mData попавшего примитива
    Matrix mMatrix;             // трансформ "пространство блока -> мир"
    BlockRoom* mRoomBlock {};
    GameModule* mRoomModule {}; // mRoomBlock->mModule

    // 0x4BD6A0 - сброс привязки: точка, нормаль, тип, грань и геометрия в ноль, матрица в единичную.
    // mRoomBlock и mRoomModule не трогаются и переживают сброс устаревшими
    void Clear();

    // 0x4BD730 - заполнить из результата коллизии колеса. При непригодном типе формы пишет
    // mShapeType = 0 и поля комнаты, оставляя mHitFaceId/mShapeGeometry прежними
    void SetFromContact(const ColPoint* contact);
};
