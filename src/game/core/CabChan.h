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
struct GlassCapture;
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
    // Ключ кэша "какой класс кабины сейчас загружен в кластер"; -1 - форсировать перезагрузку
    int mLoadedCabClusterKey {-1};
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
    // Лобовое стекло - плоская модель на настоящей глубине, а кабина нарисована
    // на цилиндре: при сдвиге глаза (крен, ход сиденья) плоскость уезжает
    // относительно нарисованных стоек. На время вида кабины элемент стекла
    // рисует сетку, лежащую на цилиндре. Модуль кабин выгружается раньше конца
    // сессии, поэтому данные модуля вне вида кабины не меняются
    ModelElement* mGlassElement {};
    ModelElement::FaceRun mGlassRun;
    std::unique_ptr<StaticMeshArena> mGlassArena;
    // Модель стекла: углы по развёртке (u0, v0), (u1, v0), (u0, v1), (u1, v1) и
    // матрица пространства стекла на момент сборки сетки
    BlockSpace* mGlassSpace {};
    Vector3 mGlassCorners[4];
    float mGlassU[2] {};
    float mGlassV[2] {};
    Matrix mGlassToCab;
    Matrix mGlassFromCab;
    // Точки сетки захвата преломления в пространстве стекла по периодам развёртки:
    // от камеры они не зависят и считаются при сборке стекла
    int32 mCaptureFirstPeriod {};
    int32 mCapturePeriods {};
    std::vector<Vector3> mCaptureCenters;
    std::vector<uint8> mCaptureCenterInGlass;
    std::vector<Vector3> mCaptureCorners;

    void InitCylinderGlass(const char* prefix);
    void ReleaseGlass();
    // Точка сетки стекла с долями развёртки (a, b) в пространстве стекла:
    // plane - на плоской модели, cylinder - на стенке цилиндра
    bool GetCylinderGlassPoint(float a, float b, Vector3* plane, Vector3* cylinder) const;
    // Точка стекла с развёрткой (u, v) на цилиндре, вне цилиндра - на плоскости
    Vector3 GetGlassGridPoint(float u, float v) const;
    void BuildGlassCaptureGrid();

    // Пределы поворота головы из техданных, сжатые под ширину кадра
    void InitNeckAngles();

    // Вид кабины и вид игры занимают кадр под верхней полосой приборов
    void SyncViewRects();
    // Геометрия повреждений и кластер кабины по машине наблюдателя
    void ApplyVehicleLook(const Vehicle* vehicle);

public:
    // Накопители тряски кабины пишет и читает только Viewer::UpdateCabShake
    float GetCabShakeRotX() const { return mCabShakeRotX; }
    void SetCabShakeRotX(float v) { mCabShakeRotX = v; }
    float GetCabShakeRotY() const { return mCabShakeRotY; }
    void SetCabShakeRotY(float v) { mCabShakeRotY = v; }
    float GetCabRadius() const { return mCabRadius; }
    // Сетка захвата преломления: куда камера кабины проецирует видимое стекло.
    // false - стекла нет
    bool GetGlassCaptureGrid(GlassCapture* capture);

    CabChan(Rect rect);

    // 0x4DE310 - вход игровой сессии: сброс пер-tech кэша матриц RuleSpace, приём списка модулей у TheGame,
    // чтение позиции сиденья из truck.ini, FOV корневой комнаты под вид из кабины и разбор дерева блоков
    // приборной панели
    void Init(TheGame* game);

    void Render() override;
    // Вид не из кабины: модель кабины скрыта, тряска кабины и фильтры наклона и сиденья гаснут
    void ResetCabView();
    // Кабина отдельным видом сцены, под эмбиентом от времени суток
    void RenderCabView();
    // 0x4DDE50 (слот 17) - сброс call-cab узла и блока панели, затем SetActive
    int EndLevel() override;

    // 0x4DDEF0 - привязка кабины к tech-у машины: блок модели кабины и его callCab-обёртка, пространства
    // CabSpace/RuleSpace, пер-tech снимок матрицы RuleSpace, углы поворота головы, ключ повреждений
    // и пересборка render-данных элемента
    void InitCabSpaces(Vehicle* veh);
    // Обзор кабины под форму вида после смены размера кадра или полосы приборов;
    // previousFactor - GetRaceViewWideScreenFactor до смены
    void UpdateWideScreen(float previousFactor);

    // 0x4DE2B0 - перезагрузить CPU-данные кластера кабины при смене класса кабины. Зовут InitCabSpaces
    // и Render как ReinitCabCluster(veh->mCarClassSlot + 1)
    void ReinitCabCluster(int32 cabClassSlot);

    // 0x4DDE90 - сброс call-cab узла: удалить BlockSpace узла и сам BlockAnmObj, включить элемент (SetActive).
    // Зовут Viewer::DetachVehicle и EndLevel
    void ReleaseCallCab();

    // 0x4DE590 - сброс рантайм-состояния кабины (накопители тряски, маркеры -1000.0 и фильтр) на конец сессии
    void ResetSessionState();

    // 0x4DE5D0 - шаг доводки угла бокового обзора кабины к цели над синглтоном gCabChan. Результат и ложится
    // в gCabViewAngle, и возвращается
    static double UpdateViewAngle();

    // 0x4DED40 - вид из кабины: показать модель кабины, снять из пер-tech кэша матрицу RuleSpace и довернуть её
    // по углу руля, отметить времена переключения бокового обзора, собрать базис камеры (GetCabCameraBasis
    // с noPitch = 1), добавить ход амортизатора сиденья (два фильтра) и крен/тангаж корпуса, затем подменить
    // пространства корневой комнаты и RuleSpace. Гейт: наблюдатель, привязанная машина и Viewer::mCameraMode == 0
    void UpdateCabView();
};

extern CabChan* gCabChan;

// 0x696D30 - накопленный угол бокового обзора кабины (радианы). Пишет только CabChan::UpdateViewAngle,
// читают GetCabCameraBasis, UpdateCabView и Viewer::OnCamera
extern float gCabViewAngle;

// 0x696D34 - флаг "боковой обзор надо сбросить": ставит Viewer::OnCamera при переключении вида, снимает
// CabChan::UpdateViewAngle, когда |gFloat6D1BB8| падает ниже 0.01. Обнуляют Viewer::OnCamera и Viewer::AttachVehicle
extern int gCabViewAngleReset;
// 0x6D1BB8 - величина, по которой снимается gCabViewAngleReset. Назначение не установлено; единственный
// писатель - Viewer::AttachVehicle
extern float& gFloat6D1BB8;

// 0x4DEA10 - базис камеры: тряска машины вдоль gWorldUp, поворот бокового обзора (RotationZ, угол
// gCabViewAngle) и поза наблюдателя (Viewer::mViewerTangent и Viewer::mCabShakeMatrix). Нет наблюдателя
// или машины - identity. noPitch != 0 отменяет только наклон по тангенсу обзора
Matrix GetCabCameraBasis(int32 noPitch);
