#pragma once
#include "core/common.h"
#include "game/economy/ParkingPoint.h"
#include "game/scheme/SchemeValue.h"
#include "math/dVector3.h"

#include <vector>

class ParkingData {
public:
    // mName и оба вектора пусты, mId = -1, mOccupiedCount = 0, mCarCount = 0.0, mPos = 0.
    ParkingData();

    SchemeValue mName;                 // ключ записи (символ конфига)
    std::vector<char> mDisplayName;    // вторая строка записи
    int32 mId {-1};                    // init -1, затем id из конфига;
                                       // уезжает в dNode::mDataId
    std::vector<ParkingPoint> mPoints; // точки парковки
    // Сколько игроков числится на парковке: растёт при постановке и загрузке,
    // убывает при уходе; при выборе парковки берётся наименее занятая.
    int32 mOccupiedCount {};
    // Класс парковки, двойная роль: и число машин, которые тут выкладываются, и
    // (x 50000/11) целевая цена подбираемой модели. Конструктор кладёт 0.0,
    // разборщик перед чтением конфига ставит 4.0, необязательный последний
    // элемент записи перекрывает.
    double mCarCount {};
    // Позиция парковки = координаты узла первой точки (разборщик копирует их в
    // самом конце, если список точек не пуст; иначе остаётся нулём).
    dVector3 mPos {};

    // 0x404570
    ~ParkingData();
};
