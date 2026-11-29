#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <unordered_map>
#include <unordered_set>
#include <vector>

class GameModule;
class Material;
class ModelElement;
class Renderer;

// Лампа, нарисованная на грани элемента модели: точка и нормаль грани в осях модели
struct PaintedLampPoint {
    Vector3 mPos {};
    Vector3 mNormal {};
};

// Лампы, нарисованные на текстурах тоннелей (TunnelLampTextures). Точки ламп
// находятся по текстуре: элемент модели при сборке отмечает места граней, где
// развёртка показывает центр нарисованной лампы; при отрисовке главного вида они
// переводятся в мир и входят в список. Каждый кадр лампы впереди камеры светят
// точечными источниками отложенного освещения
class PaintedLamps {
public:
    // Сборка элемента модели, пока его грани не освобождены: точки ламп его граней
    static void Scan(ModelElement& element, const Material* materials);

    // Элемент с лампами рисуется: в главном виде его лампы входят в список
    void NoteDrawn(const ModelElement& element, const Renderer& renderer);
    // Модуль выгружается: его лампы забываются (главный поток)
    void ForgetModule(const GameModule* module);
    // Конец игровой сессии: лампы и экземпляры забываются, их найдёт следующая отрисовка
    void Reset();
    // После обхода комнат главного вида, в G-фазе: лампы впереди камеры - в список вида
    void Submit();

    size_t GetLampCount() const { return mLamps.size(); }
    uint32 GetLitCount() const { return mLitCount; }

private:
    struct Lamp {
        Vector3 mPos {};
        const GameModule* mModule {};
    };
    // Лампа-кандидат отбора кадра: квадрат расстояния до камеры и номер в mLamps
    struct Candidate {
        float mDistance2;
        uint32 mIndex;
    };
    bool IsNearKnown(const Vector3& pos) const;
    void AddLamp(const Vector3& pos, const GameModule* module);
    static int64 CellKey(const Vector3& pos);

    std::vector<Lamp> mLamps;
    // Сетка ламп с шагом kMergeDistance: лампы ближе этого сливаются в одну
    std::unordered_map<int64, std::vector<uint32>> mGrid;
    // Экземпляры элементов (элемент и мировая матрица), чьи лампы уже в списке. Секции тоннелей неподвижны:
    // элемент с меняющейся матрицей добавлял бы ключ каждый кадр
    std::unordered_set<uint64> mSeen;
    // Кандидаты отбора кадра: хранятся здесь, чтобы не выделять память каждый кадр
    std::vector<Candidate> mCandidates;
    uint32 mLitCount {};
};

extern PaintedLamps gPaintedLamps;
