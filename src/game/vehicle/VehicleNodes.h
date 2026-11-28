#pragma once
#include "core/common.h"
#include "math/Matrix.h"

class BlockBase;
class BlockContainer;
class BlockSpace;
class OvlBase;
class GameApp;
class TheGame;

// Пер-tech таблица узлов техники, ёмкость 80 (столько же, сколько gTechData). Наполняет её из
// геометрии .b3d InitVehicleNodes, читают конструкторы Vehicle и Viewer::SetupVehicleCab.

struct VehicleNodes {
    BlockContainer* mCarNode {};      // 0x000 - узел машины (techData.mCarNode); корень поиска ключей
    BlockSpace* mWheelSpace[8] {};    // 0x004 - "%sWheel%dSpace", при промахе "%sAddWheel%dSpace"
    BlockSpace* mBoothSpace {};       // 0x024 - "%sBoothSpace" (кроме классов 3/4)
    BlockBase* mStopFaraL {};         // 0x02C - "StopFaraKeyL" внутри "%sBFaraL"
    BlockBase* mStopFaraR {};         // 0x030 - "StopFaraKeyR" внутри "%sBFaraR"
    BlockBase* mBackFaraL {};         // 0x03C - "BackFaraKeyL"
    BlockBase* mBackFaraR {};         // 0x040 - "BackFaraKeyR"
    BlockContainer* mHitNode {};      // 0x044 - "hit_%s"
    BlockBase* mCollisionKey {};      // 0x048 - "CollisionKey" внутри mHitNode
    int mWheelDamageState[8] {};      // 0x04C - обнуляется по числу найденных колёс
    BlockBase* mDamageWheelKey[8] {}; // 0x06C - "DamageWheel%dKey"
    BlockBase* mFaraLamp {};          // 0x094 - "lamp" внутри "%sFFaraL"
    BlockBase* mFaraLamp1 {};         // 0x098 - "lamp1" там же
    BlockBase* mGlowKey[4] {};        // 0x09C - FGLKey / FGRKey / BGLKey / BGRKey
    BlockBase* mReflFaraKeyBL {};     // 0x0B4 - "ReflFaraKeyB" (левая группа)
    BlockBase* mReflFaraKeyBR {};     // 0x0B8 - "ReflFaraKeyB" (правая)
    BlockBase* mReflFaraKeyL {};      // 0x0BC - "ReflFaraKey"
    BlockBase* mReflFaraKeyBGL {};    // 0x0C0 - "ReflFaraKeyBG"
    BlockBase* mReflFaraKeyR {};      // 0x0C4
    BlockBase* mReflFaraKeyBGR {};    // 0x0C8
    BlockBase* mReflFaraBWL {};       // 0x0E4 - "ReflFaraBW"
    BlockBase* mReflFaraBWR {};       // 0x0E8
    BlockBase* mReflFaraBL {};        // 0x0EC - "ReflFaraB"
    BlockBase* mReflFaraBGL {};       // 0x0F0 - "ReflFaraBG"
    BlockBase* mReflFaraBR {};        // 0x0F4
    BlockBase* mReflFaraBGR {};       // 0x0F8
    BlockBase* mGlowFLKey {};         // 0x0FC - "GlowFLKey" внутри mCarNode
    BlockBase* mGlowFRKey {};         // 0x100 - "GlowFRKey"
    BlockBase* mTestKey {};           // 0x104 - "TestKey"
    BlockBase* mSupportKey {};        // 0x108 - "SupportKey"
    Matrix mWheelMatrix[8];           // 0x110 - позы найденных колёсных пространств
    Matrix mBoothMatrix;              // 0x290 - поза booth (Identity, если узла нет)
    Matrix mCenterMassMatrix;         // 0x2C0 - матрица центра масс
    Matrix mCenterMassMatrixInv;      // 0x2F0 - обратная к ней
    Vector3 mCollisionCenter;         // 0x320 - копия techData.mCollisionCenter
    BlockContainer* mCabNode {};      // 0x32C - "%sCab"; корень ключей кабины (GearKey/AvtoKey/...)
    BlockSpace* mTachoSpace {};       // 0x330 - "%sTachoSpace"
    BlockSpace* mSpeedSpace {};       // 0x334 - "%sSpeedSpace"
    BlockSpace* mFuelArrowSpace {};   // 0x338 - "%sFuelArrowSpace"
    Matrix mTachoMatrix;              // 0x33C - поза стрелки тахометра
    Matrix mSpeedMatrix;              // 0x36C - спидометра
    Matrix mFuelArrowMatrix;          // 0x39C - топливной стрелки
    int mTachoMatrixValid {};         // 0x3CC - 1, если пространство найдено (иначе матрица = Identity)
    int mSpeedMatrixValid {};         // 0x3D0
    int mFuelArrowMatrixValid {};     // 0x3D4
    OvlBase* mCarClassRes[6] {};      // 0x3D8 - "%s_car_cl"; если его нет - "%s1_car_cl".."%s6_car_cl"
    int mCarClassFlag[6] {};          // 0x3F0 - всегда обнуляются (рантайм-состояние)
    BlockSpace* mCgRedSpace[3] {};    // 0x408 - "%scgRedSpace%d" (1..3)
    BlockSpace* mCgBlueSpace[3] {};   // 0x414 - "%scgBlueSpace%d"
    BlockSpace* mClRedSpace {};       // 0x420 - "%sclRedSpace"
    BlockSpace* mClBlueSpace {};      // 0x424 - "%sclBlueSpace"
    BlockBase* mCopSirenKey {};       // 0x428 - "CopSirenKey" внутри mCarNode
    BlockBase* mCopLightKey {};       // 0x42C - "CopLightKey"
    BlockBase* mIconKey {};           // 0x430 - "IconKey" (глобальный поиск)
    Vector3 mCgRedPos[3];             // 0x434 - позиции из матриц cgRedSpace (иначе gZeroVector)
    Vector3 mCgBluePos[3];            // 0x458
    Vector3 mClRedPos;                // 0x47C
    Vector3 mClBluePos;               // 0x488
    BlockSpace* mHlrSpaceL {};        // 0x494 - "%sHLRSpaceL" (отражение головного света)
    BlockSpace* mHlrSpaceR {};        // 0x498
    BlockSpace* mBlrSpaceL {};        // 0x49C - "%sBLRSpaceL" (заднего)
    BlockSpace* mBlrSpaceR {};        // 0x4A0
    BlockSpace* mSlrSpaceL {};        // 0x4A4 - "%sSLRSpaceL" (стоп-сигнала)
    BlockSpace* mSlrSpaceR {};        // 0x4A8
    Matrix mHlrMatrixL;               // 0x4AC - позы тех же пространств (Identity при промахе)
    Matrix mHlrMatrixR;               // 0x4DC
    Matrix mBlrMatrixL;               // 0x50C
    Matrix mBlrMatrixR;               // 0x53C
    Matrix mSlrMatrixL;               // 0x56C
    Matrix mSlrMatrixR;               // 0x59C
    BlockBase* mTextureMirrorKey {};  // 0x5CC - "TextureMirrorKey" внутри mCarNode
};

static const int kVehicleNodesCapacity = 80;

inline VehicleNodes gVehicleNodes[kVehicleNodesCapacity] = {}; // 0x6D2110

// 0x4E47F0 - FindBlockByName либо фатальная ошибка: при промахе собирает сообщение
// (prefix + "\n", если prefix не null) и уходит в WriteLogError, который не возвращается.
BlockBase* FindNodeByName(BlockContainer* container, const char* name, const char* prefix);

// 0x4E46AB - собрать "\n %s (type==%d) %s\n" (или "\n node==NULL/%s\n") и уйти в
// WriteLogError (не возвращается).
void PrintBlockNameType(BlockBase* block, const char* what);

// 0x4E48AC - выставить активный список блоку-ссылке ("case") с тремя фатальными
// диагностиками: null-узел, тип не BlockType::Ref, индекс вне [0, GetSubBlocksCount).
void SetCaseSwitch(BlockBase* node, int32 index);

// 0x5E1960 - поза BlockSpace в out. Пишет только если тип блока == 6; иначе out остаётся
// нетронутым (вызыватели этим пользуются).
void GetBlockSpaceMatrix(BlockSpace* space, Matrix* out);

// 0x4E4A1A - то же плюс две диагностические печати (null-блок и блок не того типа).
void BlockSpaceGetTheMatrix(BlockSpace* space, Matrix* out);

// 0x53FD60 - наполнение gVehicleNodes из .b3d и добор полей gTechData, которых парсер .tch не
// пишет (mNumWheels/mNumWheelSlots, mRs[] сверх заданных, mAuxWheelRs). Возврат - последний
// найденный блок ("BLRKeyR").
BlockBase* InitVehicleNodes();

// 0x53FCA0 - вход сессии: сетевые id, sin-таблица, CabChan и узлы машин. Единственный
// вызыватель - TheGame::OnSessionStart.
void InitGameSessionVehicles(TheGame* game, int32 netIdBase);

// 0x53FCF0 - выход сессии: реестр движущихся предметов, голова списка машин, gDword6EF220 и
// рантайм-состояние кабины. Единственный вызыватель - TheGame::OnSessionEnd.
void ShutdownGameSessionVehicles();
