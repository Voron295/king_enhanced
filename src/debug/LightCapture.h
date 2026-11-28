#pragma once
#include "core/common.h"
#include "graphics/rhi/FrameCounters.h"
#include "math/Vector3.h"

#include <vector>

class BlockLamp;
class Vehicle;
struct LightData;

// Откуда источник в сцене
enum class LightOrigin : uint8 {
    Lamp,
    Sun,
    Moon,
    Sky,
    Headlight,
    IllumLevel,
    Effect,
    // Источники машины, поданные в отложенное освещение напрямую
    VehicleBeam,
    VehicleStop,
    VehicleReverse,
};

enum class LightFate : uint8 {
    // Отложенное освещение: в списке источников вида
    Deferred,
    // Отложенное освещение: список источников вида полон
    DeferredDropped,
    // Отложенное освещение: прожектор фар модели заменён лучами от фар машины
    DeferredReplaced,
    // Прямое освещение: менеджер света полон, источник не подан
    ManagerDropped,
    // Прямое освещение: подан менеджеру света
    Forward,
};

// Что ApplyLight сделал с источником
struct LightOutcome {
    LightFate mFate {};
    bool mMainView {};
    bool mSubtree {};
    bool mLimited {};
    // Неподвижная лампа, до которой обход главного вида не дошёл
    bool mOffscreen {};
    // Номер в списке отложенного освещения, если источник светит только своим наборам
    int32 mDeferredId {-1};
    // Дальность по затуханию и дальность, урезанная сферой поддерева
    float mRange {};
    float mLimitedRange {};
    // Сфера поддерева в мире
    Vector3 mSubtreeCenter {};
    float mSubtreeRadius {};
};

// Источник света, поданный в кадре; строки скопированы - блок лампы может
// быть удалён в конце кадра
struct LightRecord {
    char mName[48] {};
    char mPath[160] {};
    char mModule[48] {};
    char mOwner[96] {};
    LightOrigin mOrigin {};
    LightOutcome mOutcome;
    uint8 mView {};
    uint8 mPass {};
    int32 mType {};
    float mColor[3] {};
    float mIntensity {};
    float mFadeLevel {};
    int32 mFlickerMode {};
    int32 mPriority {};
    float mAttenuation[3] {};
    float mInnerCone {};
    float mOuterCone {};
    Vector3 mPosition {};
    Vector3 mDirection {};
    bool mHidden {};
    bool mEmits {};
    // Набор ламп, которым рисуется поддерево лампы при отложенном освещении
    int32 mLightSet {-1};
    // Слот менеджера света, когда источник хотя бы раз за кадр ушёл в шейдер; -1 - не ушёл
    int32 mForwardSlot {-1};
    // Идентичность между кадрами: дескриптор света и номер его подачи в кадре
    const void* mKey {};
    uint32 mOccurrence {};
};

// Сбор источников света кадра для раздела "Свет" отладочной панели. Пишет,
// только пока раздел рисуется: в остальное время проверка одного сравнения
class LightCapture {
public:
    // Раздел нарисован в этом кадре: следующий кадр собирается
    void Request() { mRequestFrame = rhi::gCounterFrame; }
    bool IsCapturing() const { return mRequestFrame != 0 && rhi::gCounterFrame - mRequestFrame <= 1; }

    // p, d - позиция и направление в мире. Возврат действителен до следующей подачи
    LightRecord* Record(const LightData& light, const BlockLamp* lamp, const Vector3& p, const Vector3& d, const LightOutcome& outcome, uint8 pass);
    // Источник машины в списке отложенного освещения: index - номер в списке
    // вида, -1 - список полон; name - какой огонь
    void RecordVehicleLight(const Vehicle* vehicle, LightOrigin origin, const char* name, int32 index, const Vector3& p, const Vector3& d);
    // Источник data ушёл в слот шейдера прямого освещения
    void MarkLit(const LightData* data, int32 slot);

    // Источники текущего кадра; пусто, если кадр не собирался
    const std::vector<LightRecord>& GetFrame() const;

private:
    void Describe(LightRecord& record, const BlockLamp* lamp, const Vector3& p) const;

    uint32 mRequestFrame {};
    uint32 mFrame {};
    std::vector<LightRecord> mRecords;
};

extern LightCapture gLightCapture;

// Модель, водитель и пометка "(игрок)"
void DescribeVehicle(const Vehicle* vehicle, char* out, size_t size);
