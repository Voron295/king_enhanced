#pragma once
#include "game/blocks/collision/BlockCollisionShape.h"

#include <atomic>

class BlockGenerator;
class Material;

// Колбэки генератора регистрирует TheGame::InitInternalTasks в gNamedResourceStorage ("$$TreeGenerator",
// "$$TreeGenerator1", "$$SeaGenerator"); разрешаются через SetLink/ProcessLink
typedef int (*GeneratorRenderCallback)(int renderFlags, Renderer* renderer, BlockGenerator* block);
typedef int (*GeneratorColPointCallback)(int flags, ColPoint* point, BlockGenerator* block);

// Блок-генератор (файловый тип 40, внутренний 24): область, которая при коллизионном запросе либо
// делегирует его связанному блоку (mCollisionBlock), либо зовёт колбэк "$$...", создающий геометрию
// на лету (деревья)
class BlockGenerator : public BlockBase {
public:
    // Колбэк отрисовки - второе имя из файла
    GeneratorRenderCallback mRenderCallback;
    // Первое имя из файла: "$$..." -> mColPointCallback, иначе -> mCollisionBlock.
    // Поля взаимоисключающие - второе всегда обнуляется
    GeneratorColPointCallback mColPointCallback;
    BlockBase* mCollisionBlock;
    // Параметры области генерации
    ShapeParams mParams;
    // Материал, найденный по имени из параметров (свечение, фигурки людей)
    Material* mCachedMaterial = nullptr;
    // Дерево, построенное генератором: материалы ствола и кроны, блок
    // коллизии ствола и блок тени
    Material* mTreeTrunkMaterial = nullptr;
    Material* mTreeCrownMaterial = nullptr;
    BlockBase* mTreeSharpBlock   = nullptr;
    BlockBase* mTreeShadow       = nullptr;
    // Место в списке построенных деревьев TreeRender, -1 - не дерево или не построено
    int32 mLiveTreeIndex = -1;
    // Номер вида отложенного освещения (DeferredRenderer::GetViewSerial), в котором
    // главный вид в последний раз нарисовал дерево
    uint32 mMainViewSerial = 0;
    // Крона дерева: нужна какому-то виду кадра (отмечает сбор, он идёт в заданиях) и
    // готовая крона TreeRender - номер кадра и место
    std::atomic<bool> mCrownWanted {false};
    uint32 mCrownFrame = 0;
    uint32 mCrownIndex = 0;

    BlockGenerator(const char* name);
    ~BlockGenerator() override;                                   // 0x57C2B0 - освобождение mParams.mValues

    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5F35E0
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5F3530
    void Collect(int renderFlags, RenderCollector& collector) override;
    void PrepareListed(int renderFlags, Renderer* renderer) override;
    int ProcessColPoint(int flags, ColPoint& point) override; // 0x5F3580
    BlockBase* GetLinkedBlock() override;                     // 0x5F0670 - возвращает mCollisionBlock

    // Колбэк подготовки генератора с колбэком отрисовки render: выпуск в сцену после сбора
    // вида, до его отрисовки
    static void SetPrepareCallback(GeneratorRenderCallback render, GeneratorRenderCallback prepare);

private:
    GeneratorRenderCallback FindPrepareCallback() const;
};
