#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <stddef.h>

// Состояние груза машины. Конструктор копирует в него две характеристики
// техники, остальные поля зануляет.
struct VehicleCargoState {
    Vector3 mCargoBottomCenter;      // копия techData.mCargoBottomCenter
    float mCargoPickLoad;            // копия techData.mCargoPickLoad
    float mMassCapacity;             // она же (второй слот; вероятно текущий остаток);
                                     //         делитель D в makeVehI
    float mVolumeCapacity {};        // база отношения загрузки (A в makeVehI)
    float mLoadedMass {};            // множитель отношения (C в makeVehI)
    float mMinLoadMass {};           // UpdateCargoLoad: mMassCapacity / 7
    float mBallastMass {};           // то же значение (двойной стор)
    float mLoadedVolume {};          // текущая загрузка (B в makeVehI;
                                     //         клампится к mVolumeCapacity)
    float mReservedSnapshotValue {}; // всегда 0; ходит через слот 13 снимка износа
                                     //         (VehicleStateRecord и сохранение), поэтому
                                     //         остаётся. Геттер и сеттер - слоты 46/47
    int mHasMassData {};             // гейт "масс-данные груза заданы": пока 0,
                                     //         все четыре геттера отдают фолбэк
    float mBodyMass {};              // вторая доля нагрузки (вес wB) в
                                     //         Vehicle::ApplyCargoTransfer: входит и в
                                     //         суммарную массу, и в развесовку центра.
    int mIsCabView {};               // пишут слоты 25/26

    // 0x556600
    explicit VehicleCargoState(int32 techId);

    // 0x556710 - перенос нагрузки из пары внешних счётчиков
    // (pA - "сколько дают", pB - "сколько влезает") в поля груза. Считает две
    // доли (mVolumeCapacity/(*pA) и mMassCapacity/pool), берёт меньшую, но не больше
    // 1.0, раскладывает по mLoadedVolume/mLoadedMass с клампами и вычитает перенесённое
    // из *pA/*pB. Возврат: 0 - ограничения не было, 1 - ограничила доля A,
    // 2 - доля B; при неположительных входах ранний выход с нулями.
    // Vehicle::ApplyCargoTransfer зовёт её с pA = &mLoadedVolume, pB = &mLoadedMass:
    // указатели алиасят её же поля, и вычитание в хвосте обнуляет обе.
    int32 TransferLoad(float* pA, float* pB);

    // 0x556820 - вторая форма переноса (вход слота 39). От
    // TransferLoad отличается тремя вещами: при неположительном входе просто
    // выходит с нулём, ничего не обнуляя; сначала перекладывает *pB и mBallastMass
    // друг в друга (сравнение с mMinLoadMass); доли считает от остатка
    // (mVolumeCapacity - mLoadedVolume и mMassCapacity - mLoadedMass), а результат
    // прибавляет к mLoadedVolume/mLoadedMass, а не присваивает. Возврат тот же:
    // 0 - ограничения не было, 1 - ограничила доля A, 2 - доля B.
    int32 TransferLoadB(float* pA, float* pB);

    // 0x556950 - третья форма: доля задана числом, а не
    // парой счётчиков. Клампит долю сверху единицей, выдаёт наружу снятые
    // порции (fraction*mLoadedVolume и fraction*mLoadedMass) и вычитает их из полей;
    // при "недоборе" до mMinLoadMass дополняет mBallastMass разницей.
    void TransferLoadFraction(float fraction, float* outA, float* outB);

    // 0x556670 - принять масс-данные кузова: сбросить
    // прежнюю нагрузку (если была), запомнить массу/высоту/площадь и выставить
    // производные поля.
    void SetMassDataFields(float mass, float height, float square);

    // 0x5566D0 - обнулить нагрузку: при положительном mLoadedMass
    // сперва ClearActiveLoad, затем зануление mHasMassData/mBodyMass/mVolumeCapacity/mMassCapacity.
    void ClearLoad();

    // 0x5569C0 - обнулить рабочую четвёрку mLoadedMass/mBallastMass/mLoadedVolume/mReservedSnapshotValue.
    void ClearActiveLoad();
};
