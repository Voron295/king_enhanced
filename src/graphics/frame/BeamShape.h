#pragma once
#include "core/common.h"

struct BeamSettings;
struct LowBeamSettings;

// Профиль луча, выведенный из BeamSettings: тангенсы углов от оси, как их читает
// шейдер. Ось наклонена вниз на mTilt; h - отклонение вправо, v - вверх
struct BeamShape {
    float mIntensity {};
    float mColor[3] {};
    float mRange {};
    // Второй член знаменателя затухания: 1 / (1 + mAttenuation2 d^2)
    float mAttenuation2 {};
    // Расстояние, на котором середина луча ложится на дорогу, м
    float mAim {};
    // Начало света вдоль оси и участок нарастания за ним
    float mStart {};
    float mStartFade {};
    // Обёртка Ламберта (n.l + w) / (1 + w): луч падает на землю почти по касательной
    float mWrap {};
    float mTilt {}; // радианы
    float mInnerWidth {};
    float mOuterWidth {};
    float mCutoff {};
    float mCutoffSoftness {};
    float mRightRaise {};
    float mRightRaiseWidth {};
    float mBottomInner {};
    float mBottomOuter {};
    float mHotPosition {};
    float mHotWidth {};
    // Доля силы вне горячей полосы
    float mOutsideHot {};
    bool mCutTop {};

    static BeamShape From(const BeamSettings& beam);
    static BeamShape From(const LowBeamSettings& beam);
    // Множитель силы по направлению (h, v), 0..1
    float Profile(float h, float v) const;
    // Середина верхней границы при отклонении h
    float Top(float h) const;
    // Затухание и окно дальности на расстоянии dist
    float Falloff(float dist) const;
    // Множитель начала света на расстоянии along вдоль оси, 0..1
    float Onset(float along) const;
};
