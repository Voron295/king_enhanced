#pragma once
#include "core/common.h"
#include "graphics/LightData.h"
#include "graphics/scene3d/MaterialDesc.h"

// Менеджер света ламп: держит массив LightNode, считает каждому приоритет (люминанс +
// дистанция до комнаты), сортирует, программирует топ-mCapacity источников в слоты, остальные
// гасит. Шейдер получает первые rhi::kSceneMaxLights включённых слотов по номеру слота. Вход -
// Renderer::SubmitLight/RemoveTopLight. Flicker/fade-состояние источника живёт в полях
// LightData (mFlickerMode/mFadeLevel/mLastFrameStamp).

class Renderer;
struct LightManager;

// Тип источника света
enum : uint32 {
    LIGHT_POINT       = 1,
    LIGHT_SPOT        = 2,
    LIGHT_DIRECTIONAL = 3,
};

struct RenderVector {
    float x;
    float y;
    float z;
};

struct RenderLight {
    uint32 mType;
    RenderColor mDiffuse;
    RenderColor mSpecular;
    RenderColor mAmbient;
    RenderVector mPosition;
    RenderVector mDirection;
    float mRange;
    float mFalloff;
    float mAttenuation0;
    float mAttenuation1;
    float mAttenuation2;
    float mTheta;
    float mPhi;
};

// Один управляемый источник света
struct LightNode {
    RenderLight mLight {};    // 0x00 - данные источника для слота
    LightData* mLightData {}; // 0x68 - обратная ссылка на дескриптор
    float mSortKey {};        // 0x6C - ключ приоритетной сортировки (убыв.)
    int32 mEnabled {};        // 0x70 - включён ли слот
    int32 mLightIndex {-1};   // 0x74 - номер слота
    // Приоритет источника на момент добавления: блок лампы фар один на модель
    // машины, и следующая машина той же модели перезаписывает его приоритет
    int32 mPriority {};
    // Порядок добавления: снимается последний добавленный источник
    uint32 mSequence {};
    // Лампа под ключом фар модели техники
    bool mVehicleHeadlight {};

    // 0x4CD3B0 - запрограммировать/включить/выключить слот узла.
    // enable - желаемое состояние; arg3 - гейт (в единственном вызывающем 0)
    void Program(LightManager& owner, int enable, int arg3);
};

struct LightManager {
    // По числу узлов: FindFreeSlot выдаёт номера до 254
    static constexpr int32 kLightSlots = 255;

    int32 mCapacity {};        // 0x00 - макс. одновременно включённых слотов
    int32 mLightCount {};      // 0x04 - текущее число источников
    int32 mActiveCount {};     // 0x08 - число реально запрограммированных
    LightNode* mLightNodes {}; // 0x0C - массив узлов
    uint32 mNextSequence {};
    // Публикация без ламп фар: грани куба окружения рисуются до снятия света главного
    // вида, а его пятна фар в deferred заменены лучами
    bool mHideHeadlights {};
    // Слоты: данные последнего SetSlotLight и включение
    RenderLight mSlotLights[kLightSlots] {};
    bool mSlotEnabled[kLightSlots] {};

    // 0x4CD5B0 - добавить источник (копия RenderLight в узел). Если слоты полны -
    // ресортировка/перепрограмма, иначе инкрементальная программа. false - все узлы заняты
    // или игры нет: узел не добавлен, и снимать его RemoveTopLight нельзя
    bool AddLight(const RenderLight* light, Renderer* renderer, LightData* data, bool vehicleHeadlight);
    // 0x4CD500 - снять последний добавленный источник + погасить его слот, затем ресорт
    void RemoveTopLight(Renderer* renderer);
    // 0x4CD070 - пересчитать приоритеты, отсортировать, запрограммировать топ
    // mCapacity узлов, остальные погасить
    void ResortAndReprogram(Renderer* renderer);
    // Наименьший номер слота, не занятый ни одним узлом
    int32 FindFreeSlot() const;
    // Число включённых слотов
    int32 CountEnabled() const;
    void SetSlotLight(int32 slot, const RenderLight& light);
    void EnableSlot(int32 slot, bool enable);
    // Первые rhi::kSceneMaxLights включённых слотов по номеру - в Scene3D
    void PublishLights() const;
    // Включить или снять mHideHeadlights и перепубликовать слоты
    void SetHideHeadlights(bool hide);

    // 0x4CCFD0 - конструктор менеджера: mCapacity (кламп до 8), 255 узлов,
    // все слоты погашены
    explicit LightManager(uint32 capacity);

    // 0x60D310
    ~LightManager();
};

// 0x6CE540 - экземпляр менеджера света: создаёт PrepareStartGame, сносит
// RestoreGraphicsForMainMenu при выходе в меню. Вне игровой сессии его нет.
extern LightManager* gLightManager;
