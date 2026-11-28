#pragma once
#include "BlockBase.h"
#include "game/blocks/BlockGlowElement.h"

// Glow/corona-эффект - набор billboard-слоёв свечения в общей позиции (файловый тип 28, внутренний 11),
// vtable 0x652D10. В рантайме создаётся и кодом игры под именами "GlowNode" и "motionTexture"
class BlockGlow : public BlockBase {
public:
    int32 mCount;
    // Массив элементов (new[])
    BlockGlowElement* mElements;
    // Общая позиция эффекта (GetPos возвращает ее, а не mPos)
    Vector3 mPosition;

    BlockGlow(const char* name);
    ~BlockGlow() override; // 0x5FA660

    // 0x5FA480 - подменить массив элементов. Старый массив не освобождается: рантайм-создатели
    // ("GlowNode"/"motionTexture") строят элементы сами и отдают их сюда
    void SetElements(BlockGlowElement* elements, int32 count) {
        mCount    = count;
        mElements = elements;
    }

    bool GetPos(Vector3& pos) override;                           // 0x5FA560
    int ReadFromFile(FILE* f, void* data1, void* data2) override; // 0x5FA4A0
    int Render(int renderFlags, Renderer* renderer) override;     // 0x5FA720
    void UpdateBoundingSphere() override;                         // 0x5FA580
};
