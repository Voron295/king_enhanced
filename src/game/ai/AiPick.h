#pragma once
#include "game/core/Ran3.h"

#include <vector>

// Жребий AI-мира: случайный элемент диапазона. Генератор - параметр: разные
// сайты тянут разные экземпляры, и от этого зависит последовательность.
// При одном кандидате PickRandomIf всё равно тянет ran3, а PickWeighted - нет;
// перепутать - значит сдвинуть всю последующую случайность сессии.

// Равновероятный элемент, прошедший предикат. Набор пуст -> last.
template <typename It, typename Pred>
It PickRandomIf(It first, It last, Pred pred, Ran3State& gen) {
    std::vector<It> candidates;

    for (It it = first; it != last; ++it) {
        if (pred(*it)) {
            candidates.push_back(it);
        }
    }

    if (candidates.empty()) {
        return last;
    }
    const uint32 pick = gen.Next() % static_cast<uint32>(candidates.size());
    return candidates[pick];
}

// Взвешенная рулетка по элементам с положительным весом (NaN отсеивается);
// цель - ran3 % 1e6, отмасштабированный на сумму весов. Набор пуст -> last.
template <typename It, typename WeightFn>
It PickWeighted(It first, It last, WeightFn weight, Ran3State& gen) {
    std::vector<It> candidates;
    std::vector<double> weights;
    double sum = 0.0;

    for (It it = first; it != last; ++it) {
        const double w = weight(*it);
        if (w > 0.0) {
            sum = w + sum;
            candidates.push_back(it);
            weights.push_back(w);
        }
    }

    if (candidates.empty()) {
        return last;
    }
    if (candidates.size() == 1) {
        return candidates[0];
    }

    const double target =
        static_cast<double>(gen.Next() % 1000000u) * sum * 0.000001;

    double acc = 0.0;
    for (size_t i = 0; i < candidates.size(); ++i) {
        const double w = weights[i];
        if (target >= acc && acc + w >= target) {
            return candidates[i];
        }
        acc = acc + w;
    }
    return last;
}
