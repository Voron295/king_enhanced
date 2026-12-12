#pragma once
#include "BlockContainer.h"
#include "game/blocks/ModelInstanceState.h"
#include "graphics/LightData.h"

// Контейнер-светильник (файловый тип 33 и тип 5 с именем "lamp*"; внутренний 21). Свет действует только на
// собственное поддерево: Render делает ApplyLight -> дети -> PopLight. Тип 33 читает все параметры света
// из файла; тип 5 "lamp*" ("освещение неба") - только ключевое слово направления, остальное выводится
// (направление = -saddleCoeff)
class BlockLamp : public BlockContainer {
public:
    LightData mLight;
    // Излучает ли свет (по умолчанию 1)
    int32 mEmitsLight;
    // Скрыт: Render/PushBlock пропускаются целиком (по умолчанию 0)
    int32 mHidden;
    // Светит только своему поддереву и при глобальных лампах deferred
    bool mKeepScoped = false;
    // Лампа под ключом фар модели техники: в deferred при gDeferredHeadlightCones
    // вместо неё светят лучи от фар машины
    bool mVehicleHeadlight = false;
    // Прочитана из .b3d и живёт, пока жив модуль; лампы эффектов создаются в игре
    // и удаляются ею
    bool mFromFile = false;

    BlockLamp(const char* name);

    // Убрать лампу из сцены и удалить её в конце кадра: до тех пор её свет
    // числится в списке источников LightManager
    static void Retire(BlockLamp* lamp);
    // Удалить отложенные лампы; пока список источников не пуст - ничего не делает
    static void DeleteRetired();

    int PushBlock(BlockBase* block) override;                                                            // 0x5F3980
    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5F39D0
    int Render(int renderFlags, Renderer* renderer) override;                                            // 0x5F3890
    void Collect(int renderFlags, RenderCollector& collector) override;
    int ProcessColPoint(int flags, ColPoint& point) override;                                            // 0x5F3D10
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5F3910

    // Не виртуальный: прямой ридер для файлового типа 5 с именем "lamp*"
    int CreateFromFile(FILE* f, void* data1, void* data2); // 0x5F3B30

private:
    // Запись этой лампы у экземпляра, чья модель обходится
    const ModelInstanceState::LampState* FindInstanceLamp(const RenderCollector& collector) const;
};
