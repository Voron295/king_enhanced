#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <vector>

class dRoom;
class WayModule;

// Класс движения сегмента дороги (int из ATTR .way). Код различает только
// перечисленные значения; 0 и 1 встречаются в данных, смысл не установлен.
enum RoadTrafficClass : int32 {
    kTrafficClassDefault = -1,
    kTrafficClassHalf    = 2, // спавн трафика x0.5, вес в стоимости маршрута 1.5
    kTrafficClassQuarter = 3, // спавн трафика x0.25, вес в стоимости маршрута 2.0
};

// Абстрактная база сегмента (vtable 0x64B62C). Заголовок общий обоим
// наследникам; ctor: mFlags=0, mRoadIdx=-1, mSegIdx=-1, mTrafficClass=0,
// mSideMargin=1.0, mWidthRange пуст. Наследники освобождают свою геометрию
// деструкторами членов, база - mWidthRange.
class dRoadSegmentBase {
public:
    // Биты mFlags; те же биты несёт LocalRoadParameters::mFlags
    enum : int32 {
        kFlagUsed            = 0x1, // сегмент уже вошёл в дорогу (сборщик дорог)
        kFlagOneWayForward   = 0x4, // проезд только по направлению сегмента
        kFlagOneWayBackward  = 0x8, // проезд только против направления сегмента
        kFlagOneWayMask      = 0xC,
        kFlagHighway         = 0x10,
        kFlagHidden          = 0x20, // не цель привязки позиций и спавна; у открытой игроком дороги снимается в LocalRoadParameters
        kFlagClosed          = 0x40, // проезд закрыт (завал или данные уровня)
        kFlagClosedPermanent = 0x80  // закрыт данными уровня: снятие завала его не открывает
    };

    int mFlags;                      // флаги сегмента (-> rp.mFlags); биты kFlagOneWayMask
                                     // свапаются при реверсе сегмента
    int mRoadIdx;                    // индекс дороги-владельца (init -1;
                                     // пишет Way::FinalizeRoads)
    dRoom* mRoom {};                 // комната (-> rp.mRoomId)
    WayModule* mModule {};           // модуль (-> rp.mModuleId)
    int mSegIdx;                     // индекс сегмента в дороге (init -1;
                                     // пишет Way::FinalizeRoads)
    int mTrafficClass;               // RoadTrafficClass (<- запись .way -> rp.mTrafficClass)
    double mSideMargin;              // запас сбоку сверх полуширины дороги (init 1.0;
                                     // -> rp.mSideMargin; RoadLateralOffset отдаёт x10)
    std::vector<double> mWidthRange; // ширина дороги в начале и конце сегмента (WDTH)

    dRoadSegmentBase() {
        mFlags        = 0;
        mRoadIdx      = -1;
        mSegIdx       = -1;
        mTrafficClass = 0;
        mSideMargin   = 1.0;
    }
    // Точка геометрии (лерп ребра полилинии / Горнер кривой).
    virtual dVector3 GetPointAt(double t, int id) = 0;
    // Касательная (у A double-параметр телом игнорируется).
    virtual dVector3 GetTangentAt(double t, int id) = 0;
    // Ближайшая к v точка сегмента в диапазоне [tLo,vecLo..tHi,vecHi]:
    // при улучшении *ioMinDist пишет *outT/*outVectorId и возвращает 1.
    virtual int FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) = 0;
    // То же по всему сегменту.
    virtual int FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) = 0;
    // Продвинуть (t, vectorId), съедая знаковый *offset (метры);
    // возврат != 0 = упёрлись в границу сегмента (offset не дожёван). Третий
    // double* телом A не читается, телом B - шаг.
    virtual int GetNearestVector(double* t, double* offset, double* accuracy, int* vectorId) = 0;
    // Шаг (t, vectorId) к границе соседнего ребра/кривой по знаку
    // dir; возврат 1 = граница сегмента.
    virtual int StepVector(double* t, double dir, int* vectorId) = 0;
    // Число рёбер полилинии (A: точек - 1) / кривых (B: без -1).
    virtual int VectorCount() = 0;
    // Реверс сегмента: свап битов 4<->8 в mFlags + разворот геометрии
    // (вызыватель - сборщик дорог Way::BuildRoadFromAnchors для сегментов
    // против направления дороги).
    virtual void Reverse() = 0;
    // Длина от (t0, вектор i0) до (t1, i1).
    virtual double PartialLength(double t0, int i0, double t1, int i1) = 0;
    // Полная длина сегмента.
    virtual double TotalLength() = 0;
    virtual ~dRoadSegmentBase() {}
};
