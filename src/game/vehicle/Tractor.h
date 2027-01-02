#pragma once
#include "game/vehicle/Vehicle.h"

class Trailer;

// Тягач: держит сцепленный полуприцеп и автомат сцепки. Большинство
// переопределений опрашивают тот же слот и у полуприцепа.
class Tractor : public Vehicle {
public:
    // 0x5578 - сцепленный полуприцеп.
    Trailer* mTrailer {};
    // 0x557C - пока != 0, RunTractorTick каждый кадр пересчитывает расхождение
    // седловых точек; сойдясь ближе 0.01, обнуляет поле и ставит
    // vehin-состояние 1 вместо 3. Сцепка ставит 0, Move при контакте - 1.
    uint32 mIsSaddleAligning {};
    enum {
        kHitchPulling          = -1,
        kHitchSeated           = 0,
        kHitchReleaseRequested = 1,
        kHitchReleasing        = 2,
    };
    // 0x5584 - автомат сцепки; читается только при сцепленном полуприцепе.
    int32 mHitchState {kHitchSeated};
    // 0x55AC / 0x55B8 - скорости тягача на момент сцепки; при расцепке
    // возвращаются машине.
    Vector3 mSavedVelocity;
    Vector3 mSavedAngVelocity;

    // 0x558680 - масс-данные тягач, в отличие от Truck и PassCar, не считает.
    Tractor(TheGame* game, Car_V* cv, PlayerId playerId);

    // 0x558760 - расцепляет полуприцеп.
    ~Tractor() override;

    // 0x5588C0 - снять сцепку со стороны тягача. В отличие от
    // Trailer::ReleaseTractor, газ не сбрасывается и SetCaseSwitch не зовётся.
    void ReleaseTrailer();

    // 0x5587E0 - сцепить со стороны тягача: взаимная ссылка, нагрузка седла в
    // Car_V тягача (режим 1), масса бокса полуприцепа в добавку, автомат сцепки
    // в kHitchPulling.
    void AttachTrailer(Trailer* trailer);

    // 0x55F470 - подцепить к тягачу первый подходящий полуприцеп из списка
    // машин; place != 0 - сразу посадить его на седло.
    static int32 AttachSemiTrailer(Vehicle* tractor, int32 place);
    // 0x55EF90 - проверка пары перед сцепкой, 0 - годится.
    static int32 CheckCouplingFit(Vehicle* tractor, Vehicle* trailer);
    // 0x55F580 - сцепка пары после повторной проверки.
    static int32 CoupleSemiTrailer(Vehicle* tractor, Vehicle* trailer, int32 place);

    // Переопределения главной ветки, в порядке слотов vtable. Вызов базового
    // тела на себе должен быть квалифицированным (Vehicle::X()), иначе вернётся
    // в переопределение тягача; полуприцеп опрашивается виртуально.

    // 0x604060 - тег ветки: 1 у тягача, 0 у голого Vehicle, 2 у прицепной
    // ветки. Смысл признака не установлен.
    int GetTowRole() override;

    // "Восстановить" по категории: базовое тело на себе, затем тот же слот у
    // полуприцепа.
    int RestoreWearBody(float& budget) override;       // 0x55E1A0
    int RestoreWearSteering(float& budget) override;   // 0x55E1D0
    int RestoreWearWheels(float& budget) override;     // 0x55E200
    int RestoreWearDrivetrain(float& budget) override; // 0x55E230
    int RestoreWearDriveMode(float& budget) override;  // 0x55E260
    int RestoreWearEngine(float& budget) override;     // 0x55E290
    int RestoreWearAllZones(float& budget) override;   // 0x55E2C0

    // Геттеры износа: свой износ плюс такой же у полуприцепа.
    double GetWearBody() override;       // 0x55E2F0
    double GetWearSteering() override;   // 0x55E320
    double GetWearWheels() override;     // 0x55E350
    double GetWearDrivetrain() override; // 0x55E380
    double GetWearDriveMode() override;  // 0x55E3B0
    double GetWearEngine() override;     // 0x55E3E0
    double GetWearAllZones() override;   // 0x55E410

    // 0x55E440 - сумма уровней повреждения: своя плюс прицепа.
    int GetTotalDamageLevel() override;
    // 0x55E470 - прицеп не опрашивается.
    int IsFrontDamaged() override;

    // 0x55DE10 - раздача позы с учётом сцепки: поза полуприцепа - поза тягача,
    // сдвинутая на разность кузовных седловых точек.
    void PlaceAtPose(void* room, const Matrix* pose, int32 a3) override;
    // 0x55E170 - "полное ТО": сперва прицеп, затем база.
    void RestoreAllWear(float fraction) override;
    // 0x55E480 - суммарный износ: свой плюс прицепа.
    double GetTotalWear() override;

    // В отличие от соседних слотов, сперва прицеп, затем база.
    void SetVelocity(Vector3* v) override;        // 0x55E4B0
    void SetAngularVelocity(Vector3* w) override; // 0x55E4E0
    // База, затем тот же слот прицепа.
    void LeaveCabView() override; // 0x55E510
    Vehicle* GetCoupledVehicle() override;
    void EnterCabView() override; // 0x55E530
    // 0x55E550 - база, слот прицепа и сброс флага в Car_V прицепа. Наличие
    // Car_V у прицепа не проверяется.
    void SetViewerAttached(int32 a1) override;
    // 0x55E590 - база плюс слот прицепа.
    void SetVehinStateRaw(int32 a1) override;

    // 0x55E660 - ClearCargoLoad у себя, затем слот у прицепа и пересчёт
    // нагрузки на седло. Возврат не читается.
    int SetupMassData() override;
    // 0x55E5C0 - тот же каркас; аргументы уходят прицепу без изменений.
    void SetMassData(float mass, float height, float square) override;
    // 0x55E6F0 - слот прицепа, затем база.
    void ClearCargoLoad() override;

    // Геттеры груза: значение полуприцепа, без него - константа.
    float GetCargoPickLoadCur() const override;    // 0x55E710
    float GetCargoVolumeCapacity() const override; // 0x55E730
    float GetCargoMass() const override;           // 0x55E750
    float GetCargoVolume() const override;         // 0x55E770

    // Перенос нагрузки целиком отдаётся прицепу, свой груз тягач не трогает;
    // затем нагрузка на седло ложится добавочной осевой нагрузкой в Car_V
    // тягача. Без прицепа - выход без работы.
    int32 ApplyCargoTransfer(float* pA, float* pB) override;                       // 0x55E790
    int32 ApplyCargoTransferAdd(float* pA, float* pB) override;                    // 0x55E840
    int32 ApplyCargoUnloadFraction(float fraction, float* pB, float* pC) override; // 0x55E8F0
    // 0x55E990 - удвоенная масса груза прицепа; без прицепа - константа.
    float GetTrainCargoWeight() override;
    // Обёртки: половинят последний бюджет, зовут перенос у себя и возвращают
    // удвоенный остаток.
    int32 ApplyTrainCargoTransfer(float* pA, float* pB) override;                       // 0x55E9B0
    int32 ApplyTrainCargoTransferAdd(float* pA, float* pB) override;                    // 0x55E9E0
    int32 ApplyTrainCargoUnloadFraction(float fraction, float* pB, float* pC) override; // 0x55EA10
    // 0x55EA50 - значение прицепа, иначе константа. Сеттер не переопределён.
    float GetCargoReservedSnapshotValue() override;

    // Переопределения Task-стороны (подобъект MovingBox).

    // 0x4D2710
    void OnPhysics() override;
    // Общие с Trailer форвардеры в базовые тела.
    void SetV(const Vector3* v, const char* context) override;
    void SetIW(const Vector3* w, const char* context) override;
    void SetWMP(const Vector3* w, const char* context) override;
    // 0x4D0F70 - по режиму сессии или реплея и роду водителя выбирает между
    // привязкой через реестр модулей и прямым вписыванием блока машины в
    // блок-приёмник. Общее тело с Truck и PassCar.
    void AttachToContainer(void* a1, const char* moduleName) override;

    // Переопределение блочной ветки (подобъект BlockAnmObj).

    // 0x4D11C0 - общее тело Truck/PassCar/Tractor: оверлей carshow, затем метки машины
    bool HasDebugOverlay() const override;
    void DrawDebugMarkers(Renderer* renderer) override;

    // Тик сцепки и тела, которые зовёт только он.

    // 0x55D5A0 - собственный per-frame тик тягача ("_VEH_Tractor::run()").
    void RunTractorTick();

    // 0x558920 - раздать полуприцепу водительский ввод тягача: восемь полей
    // cab-состояния Car_V плюс mIsReverseLightOn и mIsMarkerLightsOn; вне
    // kHitchSeated дополнительно отпускает тормоз полуприцепа.
    void MirrorCabInputToTrailer();

    // 0x5589C0 - жёсткая посадка полуприцепа на седло: рассогласование седловых
    // точек, масса бокса полуприцепа в добавку к тягачу, физика тягача,
    // скорости тягача полуприцепу, распутывание пары и поза полуприцепа с
    // совмещённым седлом через Car_V::SettlePoseOnGround. Возврат всегда 0 -
    // код ветки vehin.
    int32 PlaceTrailerOnSaddle();

    // 0x558EB0 - физика связанной пары, ветка vehin-состояния 3: цикл
    // суб-шагов, в котором обе машины интегрируются вместе, связь седла
    // раздаёт импульсы, а хвост распутывает пару.
    int32 RunCoupledTrailerPhysics();

    // 0x55B520 - хвост суб-шага сцепки. Матрицы - позы колеса 0 тягача и
    // полуприцепа. Для каждой машины определяет комнату по отрезку "кузов ->
    // колесо 0" и переключает vehin-режим: при mSaddleOverload в 4 с
    // запоминанием позы в mInPose, иначе в 1 с коммитом позы в солвер.
    void CommitCoupledSubstepPose(Matrix* tractorPose, Matrix* trailerPose);

    // 0x55B680 - распутать сложившуюся пару: снять рыскание сверх 3pi/4
    // поворотом обеих поз вокруг сёдел и разложить скорости солвера
    // относительно центра масс. 1 - пара сложилась безнадёжно, позы не тронуты.
    int32 UnTangleSemiTrailer(Matrix* tractorPose, Matrix* trailerPose);
    // 0x55D110 - совместный цикл под-шагов пары ("_VEH_Tractor::Move()");
    // аргументы - флаги шага тягача и полуприцепа.
    void Move(int32 flags, int32 trailerFlags);
};
