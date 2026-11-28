#pragma once
#include "core/common.h"
#include "math/BoundSphere.h"
#include "math/Vector3.h"
#include "math/Vector4.h"

// Описание источника света. Его собирает Renderer::ApplyLight и передаёт в слот через
// менеджер света (до 255 узлов, приоритет mPriority). Используется BlockLamp (свет
// поддерева).
struct LightData {
    enum : int32 {
        kTypeNone        = 0,
        kTypeDirectional = 1,
        kTypePoint       = 2,
        kTypeSpot        = 3,
    };
    int32 mType {};
    Vector3 mPosition;
    // По умолчанию - gWorldRight {1,0,0}. ApplyLight трансформирует mPosition (полная матрица) и
    // mDirection (только вращение) текущей мировой матрицей.
    Vector3 mDirection;
    float mAttenuation0 {1.0f};
    float mAttenuation1 {};
    // Для точечного/прожектора также дает дальность: range = 4 / sqrt(a2);
    // у направленного range = 10000
    float mAttenuation2 {};
    // Множитель RGB для diffuse и specular (ambient всегда 0)
    float mIntensity {1.0f};
    // Внутренний конус (радианы, mTheta)
    float mInnerCone {3.1415925f};
    // Дельта внешнего конуса (mPhi = mInnerCone + mOuterConeDelta)
    float mOuterConeDelta {};
    float mColorR {1.0f};
    float mColorG {1.0f};
    float mColorB {1.0f};
    // 0x40 - уровень фейда [0..1] (множитель цвета для kFlickerFadeOut/kFlickerFadeIn); гоняет его
    // flicker-машина менеджера света
    float mFadeLevel {1.0f};
    // 0x44 - метка кадра (GameBase::mPreparedFrame), когда источник последний раз обрабатывался;
    // flicker-машина по ней определяет edge (этот кадр / прошлый кадр / устарел)
    int32 mLastFrameStamp {-1};
    // 210 - направленный, 130 - прожектор, 70 - по умолчанию. Приоритет <= 130 включается только
    // по дистанции, > 130 всегда
    int32 mPriority {70};
    // 0x4C - режим flicker/fade
    enum : int32 {
        kFlickerOff       = 0,
        kFlickerOn        = 1,
        kFlickerDelayedOn = 2, // выкл, со следующего кадра разгорается
        kFlickerFadeOut   = 3,
        kFlickerFadeIn    = 4,
        kFlickerInitial   = 5, // первый шаг включает или выключает без fade
    };
    int32 mFlickerMode {kFlickerInitial};
    // Кадр (rhi::gCounterFrame), в котором источник учтён счётчиками света: подан
    // в менеджер и попал в слоты шейдера
    uint32 mStatFrame {};
    uint32 mStatLitFrame {};

    LightData(); // 0x5AD450

    // --- Flicker/fade стейт-машина источника (менеджер света, LightManager.cpp).
    //     Гоняет mFlickerMode(0-5)/mFadeLevel[0,1]/mLastFrameStamp по кадрам
    //     (счётчик кадров GameBase::mPreparedFrame: шаг один на кадр во всех видах) ---
    // 0x4CCEB0 - продвинуть на кадр, вернуть "источник включён"; turnOn - желаемое
    int TickFlicker(int turnOn);
    // 0x4CCD00 - штамп текущего кадра в mLastFrameStamp
    void StampFrame();
    // 0x4CCCD0 - фаза кадра
    enum : int32 {
        kEdgeSameFrame = 0, // уже обработан в этом кадре
        kEdgePrevFrame = 1,
        kEdgeStale     = 2, // устарел или первый кадр
    };
    int FlickerFrameEdge();

private:
    int FlickerFade();                // 0x4CCC50 - плавный fade
    int FlickerStepSameFrame(int on); // 0x4CCD20
    int FlickerStepPrevFrame(int on); // 0x4CCDD0
    int FlickerStepStale(int on);     // 0x4CCE80
};
