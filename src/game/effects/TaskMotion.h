#pragma once
#include "game/blocks/BlockGlow.h"
#include "game/tasks/Task.h"
#include "math/Vector3.h"

class Material;
class TheGame;

// Анимированный billboard-столб "motion": задача, которая сама является блоком свечения.
// Обе базы происходят от DoubleLinkedNode, поэтому обращения к унаследованному оттуда квалифицированы.
// Геометрия: mElementCount квадов с UV-кольцом на полуокружности радиуса width*0.5 (угол e*PI/count),
// высота столба - height; UV каждый кадр переставляется по атласу, кадр = mElapsed / mFrameDuration.
// Блок рождается спрятанным, Process показывает его и снимает задачу, когда mElapsed перевалит mLifeTime
class TaskMotion : public Task, public BlockGlow {
public:
    TheGame* mTheGame;
    // Блок-родитель, к которому цепляется наша блочная сторона
    BlockBase* mHostBlock;
    int32 mFrameCount;     // число кадров анимации в атласе
    int32 mAtlasColumns;   // кадров по горизонтали
    int32 mAtlasRows;      // кадров по вертикали
    int32 mFrameIndex;     // текущий кадр
    int32 mElementCount;   // число элементов свечения (= число квадов)
    double mFrameDuration; // длительность кадра, сек
    double mLifeTime;      // время жизни, сек (<= 0 - бессмертна)
    double mElapsed;       // накопленное время (+= mGlobalRate за кадр)
    double mInvColumns;    // 1.0 / mAtlasColumns
    double mInvRows;       // 1.0 / mAtlasRows
    Material* mMaterial;   // материал из NamedResourceStorage
    // Бит 0 - анимация не зациклена (кадр клампится последним); ctor кладёт 0, писателя единицы нет
    int32 mAnimFlags;

    // 0x5A4800
    TaskMotion(TheGame* game, BlockBase* host, Vector3 pos, float width, float height, const char* materialName, int32 frameCount, int32 atlasColumns, int32 atlasRows, float frameDuration, float lifeTime, int32 taskId, int32 elementCount);
    // 0x5A4E10
    ~TaskMotion() override;

    // 0x5A4C20
    void Process() override;
};
