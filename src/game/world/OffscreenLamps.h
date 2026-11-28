#pragma once
#include "core/common.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <atomic>
#include <vector>

class BlockBase;
class BlockLamp;
class BlockSpace;
class GameModule;
class Renderer;

// Неподвижные лампы комнат для отложенного освещения с глобальными лампами
// ([RENDER] offscreenlamps). Лампа попадает в список вида, только когда обход
// главного вида доходит до её блока, а глобальный свет выходит за модель: при
// отсечённом узле модели свет пропадал бы с освещённой земли. Список ламп всех
// комнат загруженных модулей строится заново после загрузки, выгрузки модуля и
// разрешения ссылок; каждый кадр главного вида в список вида идут лампы, которых
// обход не застал, если путь к ним открыт (ключи, LOD, скрытие) и сфера света
// пересекает пирамиду вида. Лампы на движущихся пространствах (паром, ворота во
// время хода) ждут остановки; предметы и машины в список не входят
class OffscreenLamps {
public:
    // Деревья модулей или ссылки между ними изменились: список строится заново
    // перед следующим кадром. Потокобезопасно; вызывается до того, как блоки
    // выгружаемого модуля могут быть удалены
    static void Invalidate() { mGeneration.fetch_add(1, std::memory_order_acq_rel); }

    // Обход главного вида дошёл до лампы: её свет в мире в точке position
    void NoteVisited(const BlockLamp* lamp, const Vector3& position);
    // После обхода комнат главного вида, в G-фазе, до выбора теней
    void Submit(GameModule* modules, Renderer* renderer);

    size_t GetLampCount() const { return mEntries.size(); }

private:
    // Условие пути: что должно быть верно у предка, чтобы обход дошёл до лампы
    enum class StepKind : uint8 {
        // Блок не скрыт
        Visible,
        // Ключ: активный список - mList
        RefList,
        // LOD: список mList выбран по положению камеры в объёме
        LodList,
        // Лампа-предок не скрыта: иначе её поддерево не рисуется
        Lamp,
    };
    struct Step {
        BlockBase* mBlock {};
        StepKind mKind {};
        int16 mList {};
        // Сколько пространств пути уже применено к мировой матрице у этого блока
        uint16 mSpaces {};
    };
    struct Entry {
        BlockLamp* mLamp {};
        uint32 mStepBegin {};
        uint32 mStepCount {};
        uint32 mSpaceBegin {};
        uint32 mSpaceCount {};
        Matrix mWorld;
        // Кадр Submit, в котором мировая матрица лампы последний раз сдвинулась
        uint32 mMovedFrame {};
    };
    struct Visit {
        const BlockLamp* mLamp {};
        Vector3 mPosition {};
    };

    void Rebuild(GameModule* modules);
    void Walk(BlockBase* block, uint32 depth);
    void WalkList(BlockBase* block, int32 list, StepKind kind, uint32 depth);
    bool IsKeptModule(const BlockBase* block) const;
    void AddEntry(BlockLamp* lamp);
    // Путь открыт, мировая матрица лампы в world
    bool EvaluatePath(const Entry& entry, Renderer* renderer, const Vector3& camera, Matrix& world) const;
    bool WasVisited(const BlockLamp* lamp, const Vector3& position) const;

    static inline std::atomic<uint32> mGeneration {1};

    uint32 mBuiltGeneration {};
    std::vector<Entry> mEntries;
    std::vector<Step> mSteps;
    std::vector<BlockSpace*> mSpaces;
    // Обход при построении: путь и пространства текущего блока, модуль комнаты и
    // базовый модуль списка
    std::vector<Step> mWalkSteps;
    std::vector<BlockSpace*> mWalkSpaces;
    const GameModule* mWalkModule {};
    const GameModule* mBaseModule {};
    std::vector<Visit> mVisits;
    uint32 mVisitSerial {};
    uint32 mFrame {};
};

extern OffscreenLamps gOffscreenLamps;
