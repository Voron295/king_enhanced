#pragma once
#include "BlockContainer.h"

// Зона окружения - туман и ambient (файловый тип 39 и тип 5 с именем "env*"; внутренний 23). В поставке
// одна - sky_env в фоне: её параметры (mFogColorIndex < 0 выключает туман, G/B = -1 - серый по R)
// вид фона ставит целиком (SceneElement::WithSkyEnvironment), обход их не применяет
class BlockEnv : public BlockContainer {
public:
    double mFogStart; // по умолчанию 100
    double mFogEnd;   // по умолчанию 1000
    double mAmbientR; // по умолчанию 0.3
    double mAmbientG; // -1 = взять R
    double mAmbientB; // -1 = взять R
    // Индекс цвета тумана в палитре (+8 при выборе), < 0 - туман выключен
    int32 mFogColorIndex; // по умолчанию 8

    BlockEnv(const char* name);

    int PushBlock(BlockBase* block) override;                                                            // 0x5F3E80
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F3FC0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F3D30
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FCBE0

    // Не виртуальный: прямой ридер для файлового типа 5 с именем "env*"
    // (текстовая строка из 4 токенов, дефолты 300/3000/8/0.3)
    int CreateFromFile(FILE* f, void* data1, void* data2); // 0x5F3EC0
};
