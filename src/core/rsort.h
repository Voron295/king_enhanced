#pragma once
#include <stddef.h>

// rsort - introsort из SGI STL (медиана из трёх, разбиение Хоара, порог 16). Порядок равных ключей у
// `std::sort` не специфицирован и у разных библиотек разный, а он наблюдаем: индекс в gParkings лежит
// в сохранении. Heap-путь на исчерпании depth-limit на стоковых данных не достигается

namespace rsort_detail {

// SGI __stl_threshold
const ptrdiff_t kThreshold = 16;

// SGI __lg
inline int Lg(ptrdiff_t n) {
    int k = 0;
    while (n != 1) {
        n >>= 1;
        ++k;
    }
    return k;
}

// 0x464F70 - медиана из трёх; возвращает указатель, а вызыватель копирует опорное значение, чтобы
// оно не уехало при свопах разбиения
template <class T, class Compare>
T* Median(T* a, T* b, T* c, Compare comp) {
    if (comp(*a, *b)) {
        if (comp(*b, *c)) {
            return b;
        }
        if (comp(*a, *c)) {
            return c;
        }
        return a;
    }
    if (comp(*a, *c)) {
        return a;
    }
    if (comp(*b, *c)) {
        return c;
    }
    return b;
}

// 0x464FB0 - разбиение Хоара. Здесь перемешиваются ничьи: оба скана идут по строгому `<` и
// останавливаются на элементе, равном опорному
template <class T, class Compare>
T* UnguardedPartition(T* first, T* last, T pivot, Compare comp) {
    for (;;) {
        while (comp(*first, pivot)) {
            ++first;
        }
        --last;
        while (comp(pivot, *last)) {
            --last;
        }
        if (!(first < last)) {
            return first;
        }
        const T tmp = *first;
        *first      = *last;
        *last       = tmp;
        ++first;
    }
}

// SGI __unguarded_linear_insert - сдвиг по строгому `<`, вставочная фаза стабильна
template <class T, class Compare>
void UnguardedLinearInsert(T* last, T value, Compare comp) {
    T* next = last - 1;
    while (comp(value, *next)) {
        *last = *next;
        last  = next;
        --next;
    }
    *last = value;
}

// 0x464D60
template <class T, class Compare>
void InsertionSort(T* first, T* last, Compare comp) {
    if (first == last) {
        return;
    }
    for (T* i = first + 1; i != last; ++i) {
        const T value = *i;
        if (comp(value, *first)) {
            // copy_backward(first, i, i + 1)
            for (T* p = i; p != first; --p) {
                *p = *(p - 1);
            }
            *first = value;
        } else {
            UnguardedLinearInsert(i, value, comp);
        }
    }
}

// 0x467D20
template <class T, class Compare>
void UnguardedInsertionSort(T* first, T* last, Compare comp) {
    for (T* i = first; i != last; ++i) {
        UnguardedLinearInsert(i, *i, comp);
    }
}

// 0x45C5F0
template <class T, class Compare>
void FinalInsertionSort(T* first, T* last, Compare comp) {
    if (last - first > kThreshold) {
        InsertionSort(first, first + kThreshold, comp);
        UnguardedInsertionSort(first + kThreshold, last, comp);
    } else {
        InsertionSort(first, last, comp);
    }
}

// -- heap-путь: достигается только на исчерпании depth-limit --

// 0x46D090
template <class T, class Compare>
void PushHeap(T* first, ptrdiff_t holeIndex, ptrdiff_t topIndex, T value, Compare comp) {
    ptrdiff_t parent = (holeIndex - 1) / 2;
    while (holeIndex > topIndex && comp(first[parent], value)) {
        first[holeIndex] = first[parent];
        holeIndex        = parent;
        parent           = (holeIndex - 1) / 2;
    }
    first[holeIndex] = value;
}

// 0x46BB50
template <class T, class Compare>
void AdjustHeap(T* first, ptrdiff_t holeIndex, ptrdiff_t len, T value, Compare comp) {
    const ptrdiff_t topIndex = holeIndex;
    ptrdiff_t secondChild    = 2 * holeIndex + 2;
    while (secondChild < len) {
        if (comp(first[secondChild], first[secondChild - 1])) {
            --secondChild;
        }
        first[holeIndex] = first[secondChild];
        holeIndex        = secondChild;
        secondChild      = 2 * (secondChild + 1);
    }
    if (secondChild == len) {
        first[holeIndex] = first[secondChild - 1];
        holeIndex        = secondChild - 1;
    }
    PushHeap(first, holeIndex, topIndex, value, comp);
}

template <class T, class Compare>
void MakeHeap(T* first, T* last, Compare comp) {
    if (last - first < 2) {
        return;
    }
    const ptrdiff_t len = last - first;
    ptrdiff_t parent    = (len - 2) / 2;
    for (;;) {
        AdjustHeap(first, parent, len, first[parent], comp);
        if (parent == 0) {
            return;
        }
        --parent;
    }
}

template <class T, class Compare>
void SortHeap(T* first, T* last, Compare comp) {
    while (last - first > 1) {
        // pop_heap: значение читается ДО перезаписи хвоста
        const T value = *(last - 1);
        *(last - 1)   = *first;
        --last;
        AdjustHeap(first, static_cast<ptrdiff_t>(0), last - first, value, comp);
    }
}

// SGI __partial_sort(first, last, last) - средний цикл пуст, когда middle == last.
template <class T, class Compare>
void PartialSortAll(T* first, T* last, Compare comp) {
    MakeHeap(first, last, comp);
    SortHeap(first, last, comp);
}

template <class T, class Compare>
void IntrosortLoop(T* first, T* last, int depthLimit, Compare comp) {
    while (last - first > kThreshold) {
        if (depthLimit == 0) {
            PartialSortAll(first, last, comp);
            return;
        }
        --depthLimit;
        T* cut = UnguardedPartition(
            first, last, *Median(first, first + (last - first) / 2, last - 1, comp), comp);
        IntrosortLoop(cut, last, depthLimit, comp);
        last = cut;
    }
}

} // namespace rsort_detail

// SGI `sort`: introsort до диапазонов <= 16, затем один проход вставками по всему диапазону
template <class T, class Compare>
void rsort(T* first, T* last, Compare comp) {
    if (first != last) {
        rsort_detail::IntrosortLoop(first, last, 2 * rsort_detail::Lg(last - first), comp);
        rsort_detail::FinalInsertionSort(first, last, comp);
    }
}
