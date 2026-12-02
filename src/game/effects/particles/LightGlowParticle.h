#pragma once
#include "game/core/PoseInterpolation.h"
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class ColPoint;
class NodePool;

// Ореол фары, стопа или заднего хода: спрайт живёт ровно один кадр - его рисуют все виды
// кадра, следующий тик убивает узел. Variant 0 - круглый ореол с вращающимися UV, variant 1 -
// вертикальный штрих, наклон которого растёт с углом к камере вида
class LightGlowParticle : public ScaledParticle {
public:
    // 0x5A1560 - узел буфера пула (Preallocate)
    LightGlowParticle() = default;
    // 0x5A0C20 - shiftLevel 0/1/2 - сдвиг к камере 0.1/0.2/0.3
    LightGlowParticle(const Vector3* pos, float size, int32 variant, Material** frames, int32 shiftLevel, const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick);

    // Огонь lamp той же машины (пространство привязки) поставлен в тике tick: ореолы, поставленные
    // раньше, погаснут при следующем Update. Новое поколение заменяет прежнее, у остальных огней
    // ореолы живут своей жизнью
    static void MarkLatest(const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick);
    // Начало сессии и выход из фиксированного шага: записи прежних тиков не нужны
    static void ClearLatest();

    // Возраст и кадр стоят. Первый Update - в тике рождения (TaskDelayEff идёт раньше
    // TaskUnManager), второй убивает
    void Update() override;

    // 0x5A0F70
    int Render(int renderFlags, Renderer* renderer) override;

private:
    // При фиксированном шаге ореол живёт, пока его не заменит ореол того же огня из более
    // позднего прохода: очередь исполняется не в каждом проходе расчёта, и кадр без свежей
    // выдачи рисует прежний. Огонь, который перестали ставить, гаснет через glowGraceTicks тиков
    bool IsStale() const;
    // Огонь поставлен ореолом из более позднего тика
    bool IsSuperseded() const;

    int32 mVariant {};
    int32 mShiftLevel {}; // читает только ctor
    Vector3 mEmitPos;
    float mYawSpin {};    // множитель курса камеры
    float mYawPhase {};
    float mSize {};       // полуразмер квада
    float mUvRadiusU {};  // 0.70710677f
    float mUvRadiusV {};  // 0.70710677f

    // Огонь машины: номер, по которому ореол заменяется, и тик задач, в котором ореол поставлен в очередь
    int32 mLamp {};
    uint32 mTick {};
    // Место ореола при позе привязки; на отрисовке едет с кузовом
    Vector3 mBasePosition;
    PoseInterpolation::Anchor mAnchor;
};

// 0x6F6ADC - пул ореолов (создаёт InitUnManager)
extern NodePool* gLightGlowPool;

// 0x4CB6C0 - два спрайта (ореол и штрих) на огонь, если огонь смотрит на камеру.
// Размер растёт с дистанцией от size*2 до высоты над точкой контакта (не больше size*4)
void EmitLightGlow(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor, int32 lamp, uint32 tick);
