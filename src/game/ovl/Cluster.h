#pragma once
#include "OvlBase.h"

class Texture;
class Mask;
class SoundFile;

class Cluster : public OvlBase {
protected:
    int mTexturesMaxCount;
    int mTexturesCount;
    int mMaskMaxCount;
    int mMaskCount;
    int mSoundMaxCount;
    int mSoundCount;
    Texture** mTextures;
    Mask** mMasks;
    SoundFile** mSounds;

public:
    Cluster(int32 maxTextures, int32 maxMasks, int32 maxSounds, int32 childrenCount, GameModule* module);
    // Освобождает массивы указателей на текстуры/маски/звуки, затем база OvlBase
    // (дети + имя). Сами ресурсы принадлежат GameModule.
    ~Cluster() override;

    bool Reinit() override;
    bool AddChild(OvlBase* child) override;
    void InitAtMemory(void* ptr) override;
    void OnChildReinit(OvlBase* child) override;
    bool Deinit() override;
    bool ReleaseSurfaces() override;
    bool AllocSurfaces() override;

    bool AddTexture(Texture* tex);
    bool AddMask(Mask* mask);
    bool AddSound(SoundFile* sound);
};
