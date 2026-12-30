#pragma once
#include "game/blocks/model/ModelElement.h"
#include "game/core/Filter.h"
#include "game/core/SceneElement.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "math/Matrix.h"

#include <memory>
#include <vector>

class BlockBase;
class BlockContainer;
class BlockSpace;
class BlockAnmObj;
class TheGame;
class Vehicle;

// Штатный обзор кабины в заезде у кадра 4:3: ширина и высота пирамиды вида на единице
// расстояния. По нему размечены места зеркал на кабине
inline constexpr float kCabViewScaleX = 1.6f;
inline constexpr float kCabViewScaleY = 1.2f;

class CabChan : public SceneElement {
private:
    BlockBase* Cab {};
    BlockAnmObj* callCabNode {};
    BlockSpace* CabSpace {};
    BlockSpace* RuleSpace {};
    // Пер-tech кэш матрицы RuleSpace кабины (80 - по числу типов техники в gVehicleNodes), до первой съёмки
    // identity. Пишет InitCabSpaces, читает UpdateCabView
    Matrix mRuleSpaceMatrix[80];
    // Флаги "матрица RuleSpace этого tech-а уже снята"; индекс - m_dwTechId
    int32 mRuleSpaceMatrixValid[80] {};
    int m_dwTechId {};
    Filter mTiltFilter;
    Filter mSeatVertFilter;
    Filter mSeatSideFilter;
    TheGame* m_pTheGame;
    Filter mHeadTurnFilter;
    BlockContainer* Panel {};
    BlockSpace* PanelSpace {};
    BlockSpace* TachoSpace {};
    BlockSpace* SpeedSpace {};
    BlockSpace* FuelArrowSpace {};
    BlockSpace* GearKey {};
    BlockSpace* AvtoKey {};
    BlockSpace* ParkKey {};
    BlockSpace* FuelLampKey {};
    BlockSpace* KMeterKey[5] {};
    Matrix TachoSpaceMatrix;
    Matrix SpeedSpaceMatrix;
    Matrix FuelArrowSpaceMatrix;
    float cabRWindowAngle_ {};
    // Сглаженные угловые накопители тряски кабины (радианы): экспоненциальное сглаживание боковых ускорений
    // машины с коэффициентом pow(0.8, dt*10). mCabShakeRotX уходит в Matrix::RotationX, mCabShakeRotY -
    // в Matrix::RotationY
    float mCabShakeRotX {};
    float mCabShakeRotY {};
    Vector3 DriverSeatIni;
    float mLookStartTime {};
    float mLookLeftDuration {};
    float mLookRightDuration {};
    float mLookRightLastTime {-1000.0f};
    float mLookLeftLastTime {-1000.0f};
    // Семь углов поворота головы водителя (tech-ключ "Drivers_neck_Angles", градусы) для текущего tech-а.
    // UpdateViewAngle читает [0] (правый предел), [3] (центр) и [6] (левый)
    float mDriversNeckAngles[7] {};
    // Радиус цилиндра, на который натянута кабина, вокруг глаза водителя
    float mCabRadius {};
    // Во сколько раз настоящий капот ближе к глазу, чем нарисованный в кабине
    float mHoodScale {1.0f};
    // Игровое время прошлого кадра кабины; отрицательное - кабина в прошлом кадре не рисовалась
    double mLightTime {-1.0};
    // Лобовое стекло - плоская модель на настоящей глубине, а кабина нарисована
    // на цилиндре: при сдвиге глаза (крен, ход сиденья) плоскость уезжает
    // относительно нарисованных стоек. В виде кабины элемент стекла рисует
    // сетку, лежащую на цилиндре
    ModelElement* mGlassElement {};
    ModelFaceRun mGlassRun;
    std::unique_ptr<StaticMeshArena> mGlassArena;
    // Модель стекла: углы по развёртке (u0, v0), (u1, v0), (u0, v1), (u1, v1) и
    // матрица пространства стекла на момент сборки сетки
    Vector3 mGlassCorners[4];
    Matrix mGlassToCab;
    Matrix mGlassFromCab;

    void InitCylinderGlass(const char* prefix);
    void InitHoodScale();
    void ReleaseGlass();
    // Точка сетки стекла с долями развёртки (a, b) в пространстве стекла:
    // plane - на плоской модели, cylinder - на стенке цилиндра
    bool GetCylinderGlassPoint(float a, float b, Vector3* plane, Vector3* cylinder) const;

    // Пределы поворота головы из техданных, сжатые под ширину кадра
    void InitNeckAngles();

public:
    // Элемент лобового стекла кабины и прогон, которым его рисует вид кабины; nullptr - стекло модуля
    const ModelElement* GetGlassElement() const { return mGlassElement; }
    const ModelFaceRun& GetGlassRun() const { return mGlassRun; }

    // Накопители тряски кабины пишет и читает только Viewer::UpdateCabShake
    float GetCabShakeRotX() const { return mCabShakeRotX; }
    void SetCabShakeRotX(float v) { mCabShakeRotX = v; }
    float GetCabShakeRotY() const { return mCabShakeRotY; }
    void SetCabShakeRotY(float v) { mCabShakeRotY = v; }
    float GetCabRadius() const { return mCabRadius; }

    CabChan(Rect rect);

    // 0x4DE310 - вход игровой сессии: сброс пер-tech кэша матриц RuleSpace, приём списка модулей у TheGame,
    // чтение позиции сиденья из truck.ini, FOV корневой комнаты под вид из кабины и разбор дерева блоков
    // приборной панели
    void Init(TheGame* game);

    // Сбор кабины отдельным видом сцены, под эмбиентом от времени суток: только в виде из кабины
    void PrepareRender() override;
    void Render() override;
    // Вид не из кабины: модель кабины скрыта, тряска кабины и фильтры наклона и сиденья гаснут
    void ResetCabView();
    // 0x4DDE50 (слот 17) - сброс call-cab узла и блока панели, затем SetActive
    int EndLevel() override;

    // 0x4DDEF0 - привязка кабины к tech-у машины: блок модели кабины и его callCab-обёртка, пространства
    // CabSpace/RuleSpace, пер-tech снимок матрицы RuleSpace, углы поворота головы, ключ повреждений
    // и пересборка render-данных элемента
    void InitCabSpaces(Vehicle* veh);
    // Обзор кабины под форму вида после смены размера кадра или полосы приборов;
    // previousFactor - GetRaceViewWideScreenFactor до смены
    void UpdateWideScreen(float previousFactor);

    // 0x4DE2B0 - загрузить кластер текстур кабины машины наблюдателя; зовёт InitCabSpaces
    void LoadCabCluster();

    // 0x4DDE90 - сброс call-cab узла: удалить BlockSpace узла и сам BlockAnmObj, включить элемент (SetActive).
    // Зовут Viewer::DetachVehicle и EndLevel
    void ReleaseCallCab();

    // 0x4DE590 - сброс рантайм-состояния кабины (накопители тряски, маркеры -1000.0 и фильтр) на конец сессии
    void ResetSessionState();

    // 0x4DE5D0 - шаг доводки угла бокового обзора кабины к цели над синглтоном gCabChan. Результат и ложится
    // в gCabViewAngle, и возвращается
    static double UpdateViewAngle();

    // 0x4DED40 - вид из кабины: показать модель кабины, снять из пер-tech кэша матрицу RuleSpace и довернуть её
    // по углу руля, отметить времена переключения бокового обзора, собрать базис камеры салона
    // (GetCabCameraBasis), добавить ход амортизатора сиденья (два фильтра) и крен/тангаж корпуса, затем подменить
    // пространства корневой комнаты и RuleSpace. Гейт: наблюдатель, привязанная машина и Viewer::mCameraMode == 0
    void UpdateCabView();
};

extern CabChan* gCabChan;

// 0x696D30 - накопленный угол бокового обзора кабины (радианы). Пишет только CabChan::UpdateViewAngle,
// читают GetCabCameraBasis, UpdateCabView и Viewer::OnCamera
extern float gCabViewAngle;

// 0x696D34 - флаг "боковой обзор надо сбросить": ставит Viewer::OnPlayer при переключении вида, снимает
// CabChan::UpdateViewAngle, когда |gFloat6D1BB8| падает ниже 0.01. Обнуляют Viewer::OnPlayer и Viewer::AttachVehicle
extern int gCabViewAngleReset;
// 0x6D1BB8 - величина, по которой снимается gCabViewAngleReset. Назначение не установлено; единственный
// писатель - Viewer::AttachVehicle
extern float& gFloat6D1BB8;

// 0x4DEA10 - базис камеры: тряска машины вдоль gWorldUp, поворот бокового обзора (RotationZ, угол
// gCabViewAngle) и поза наблюдателя (Viewer::mViewerTangent и Viewer::mCabShakeMatrix). Нет наблюдателя
// или машины - identity. cabRoom - камера комнаты салона, иначе камера мира
Matrix GetCabCameraBasis(bool cabRoom);
