#pragma once
#include "core/common.h"

struct BeamSettings;

// Луч фары, выведенный из BeamSettings: конус с рисунком (LightPatterns). Ось
// наклонена вниз на mTilt; h - тангенс отклонения вправо, v - вверх
struct BeamShape {
    float mIntensity {};
    float mColor[3] {};
    float mRange {};
    // Затухание 1 / (1 + d^2 * mAttenuation)
    float mAttenuation {};
    // Начало света вдоль оси и участок нарастания за ним
    float mStart {};
    float mStartFade {};
    // Обёртка Ламберта (n.l + w) / (1 + w): луч падает на землю почти по касательной
    float mWrap {};
    float mTilt {}; // радианы
    // Тангенс половины угла конуса
    float mTangent {};
    int32 mPattern {}; // LightPatterns::Pattern
    // Срез сверху: выше mCutHeight над фарой в осях машины света нет, под этой
    // высотой он набирает силу на участке mCutFade
    float mCutHeight {};
    float mCutFade {};

    static BeamShape From(const BeamSettings& beam, int32 pattern);
    // Множитель силы в доле radius от оси до края конуса, 0..1. Картинка есть только
    // на видеокарте: вместо неё - плавный спад от оси к краю
    static float Profile(int32 pattern, float radius);
    // Затухание и окно дальности на расстоянии dist
    float Falloff(float dist) const;
    // Множитель начала света на расстоянии along вдоль оси, 0..1
    float Onset(float along) const;
    // Множитель среза сверху в направлении с тангенсом v, 0..1
    float Cut(float along, float v) const;
};
