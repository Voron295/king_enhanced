#pragma once
#include "BlockBase.h"

// Звуковой эмиттер (файловый тип 25, внутренний 16), невидим. Слышен звук, до которого дошёл обход света
// главного вида: PreRender его отмечает, UpdateHeardVoices после обхода обновляет голоса. Стерео-панорама по двум
// "ушам" слушателя (мировая ось X gWorldRight, разведённая поворотами на +-22.5 гр.: правое ухо +X, левое -X),
// затухание по режиму
class BlockSound : public BlockBase {
public:
    enum class Mode : int32 {
        Flat2D          = 0, // без позиционирования, L = R = mVolume
        Directional     = 1, // панорама по направлению, без затухания
        PointAttenuated = 2, // точка + линейное затухание mMinDistance..mMaxDistance
        Cone            = 3  // точка + направление + конус mConeInnerAngle..mConeOuterAngle
    };

    Mode mMode;
    // Частота: голосу передается (L + R) * mFrequency * 0.5
    int32 mFrequency;
    // Читается из файла, в апдейте не используется
    int32 mSoundFlags;
    // Базовая громкость, множитель обоих каналов
    float mVolume;
    // Углы конуса в радианах (режим Cone)
    float mConeInnerAngle;
    float mConeOuterAngle;
    // Радиусы полной громкости и тишины (режимы PointAttenuated/Cone)
    float mMinDistance;
    float mMaxDistance;
    // Именованный звуковой ресурс, разрешается через gNamedResourceStorage
    void* mSound;
    Vector3 mPosition;
    Vector3 mDirection;

    BlockSound(const char* name);

    int ReadFromFile(FILE* f, void* data1, void* data2) override;                                        // 0x5FAD50
    int PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) override; // 0x5FADF0

    // Голоса звуков, отмеченных обходом
    static void UpdateHeardVoices();

private:
    void UpdateVoice(const Matrix& m);
};
