#include "Cluster.h"

#include "audio/SoundFile.h"
#include "core/Log.h"
#include "game/world/GameModule.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"

#include <cstdint>
#include <cstdio>

// 0x5EDB70
Cluster::Cluster(int32 maxTextures, int32 maxMasks, int32 maxSounds, int32 childrenCount, GameModule* module)
    : OvlBase(childrenCount, module) {
    mTexturesCount    = 0;
    mTexturesMaxCount = maxTextures;
    if (maxTextures) {
        mTextures = new Texture*[maxTextures];
        for (int32 i = 0; i < mTexturesMaxCount; ++i) {
            mTextures[i] = nullptr;
        }
    } else {
        mTextures = nullptr;
    }

    mMaskCount    = 0;
    mMaskMaxCount = maxMasks;
    if (maxMasks) {
        mMasks = new Mask*[maxMasks];
        for (int32 i = 0; i < mMaskMaxCount; ++i) {
            mMasks[i] = nullptr;
        }
    } else {
        mMasks = nullptr;
    }

    mSoundCount    = 0;
    mSoundMaxCount = maxSounds;
    if (maxSounds) {
        mSounds = new SoundFile*[maxSounds];
        for (int32 i = 0; i < mSoundMaxCount; ++i) {
            mSounds[i] = nullptr;
        }
    } else {
        mSounds = nullptr;
    }
}

// 0x5EDAC0. Освобождает только массивы указателей (сами Texture/Mask/SoundFile
// принадлежат GameModule и осушаются им). База ~OvlBase запускается автоматически
// после этого тела - она удаляет детей и строку имени.
Cluster::~Cluster() {
    delete[] mTextures;
    delete[] mMasks;
    delete[] mSounds;
}

// 0x5EE300
bool Cluster::AddChild(OvlBase* child) {
    auto result = OvlBase::AddChild(child);
    if (result) {
        mTotalSizeCPU += child->GetCpuSize();
    }
    return true;
}

// 0x5EDC80
// Оверлей выгружает прежний кластер по уведомлению. Оно идёт после загрузки ресурсов:
// общие с прежним кластером ресурсы держит счётчик ссылок, и с диска они не перечитываются.
// При общем блоке памяти детей прежний выгружается до загрузки: иначе новый его затрёт
bool Cluster::Reinit() {
    if (!MarkLoaded()) {
        return false;
    }
    const bool evictFirst = mParent && mParent->SharesChildMemory();
    if (evictFirst) {
        NotifyLoaded();
    }
    const auto reportProgress = [this] {
        if (mGameModule->mLoadProgressCallback) {
            mGameModule->mLoadProgressCallback();
        }
    };
    for (int i = 0; i < mTexturesMaxCount; ++i) {
        mTextures[i]->Load();
        reportProgress();
    }
    for (int j = 0; j < mMaskMaxCount; ++j) {
        mMasks[j]->Load();
        reportProgress();
    }
    for (int k = 0; k < mSoundMaxCount; ++k) {
        mSounds[k]->Load();
        reportProgress();
    }
    if (!evictFirst) {
        NotifyLoaded();
    }
    return true;
}

// 0x5EE000. Ресурсы и дети ложатся подряд с адреса ptr; при ptr == nullptr все
// получают нулевой адрес.
void Cluster::InitAtMemory(void* ptr) {
    char* const base = static_cast<char*>(ptr);
    char* cur        = base;
    char msg[84];
    for (int32 i = 0; i < mTexturesMaxCount; ++i) {
        if (!mTextures[i]->InitAtMemory(cur, nullptr, 0)) {
            sprintf(msg, "Twice mapped image.Image %d in cluster %s.", i, mName);
            LogError(msg, nullptr);
        }
        if (base) {
            cur += mTextures[i]->GetSize();
        }
    }
    for (int32 i = 0; i < mMaskMaxCount; ++i) {
        if (!mMasks[i]->InitAtMemory(cur, 0)) {
            sprintf(msg, "Twice mapped mask.Mask %d in cluster %s.", i, mName);
            LogError(msg, nullptr);
        }
        if (base) {
            cur += mMasks[i]->GetSize();
        }
    }
    for (int32 i = 0; i < mSoundMaxCount; ++i) {
        if (!mSounds[i]->InitAtMemory(cur)) {
            sprintf(msg, "Twice mapped wav.Wav %d in cluster %s.", i, mName);
            LogError(msg, nullptr);
        }
        if (base) {
            cur += mSounds[i]->GetSize();
        }
    }
    const int32 childCount = mChildrenCount;
    for (int32 i = 0; i < childCount; ++i) {
        mChildren[i]->InitAtMemory(cur);
        if (base) {
            cur += mChildren[i]->GetCpuSize();
        }
    }
    if (reinterpret_cast<uintptr_t>(cur) > reinterpret_cast<uintptr_t>(base) + static_cast<uint32>(mTotalSizeCPU)) {
        LogError("Incorrect attach.", nullptr);
    }
}

// 0x5EE280 - при реините дочернего узла кластер реинициализирует сам себя
void Cluster::OnChildReinit(OvlBase* child) {
    if (child) {
        Reinit();
    }
}

// 0x5EDC10 - деинит кластера: базовый Deinit (снять flag1 вниз), затем
// освободить все CPU-ресурсы (текстуры/маски/звуки)
bool Cluster::Deinit() {
    if (!OvlBase::Deinit()) {
        return false;
    }
    for (int32 i = 0; i < mTexturesMaxCount; ++i) {
        mTextures[i]->InternalDestroy();
    }
    for (int32 i = 0; i < mMaskMaxCount; ++i) {
        mMasks[i]->Unload();
    }
    for (int32 i = 0; i < mSoundMaxCount; ++i) {
        mSounds[i]->Unload();
    }
    return true;
}

// 0x5EDD10 - освободить поверхности текстур кластера (базовый + release)
bool Cluster::ReleaseSurfaces() {
    if (!OvlBase::ReleaseSurfaces()) {
        return false;
    }
    for (int32 i = 0; i < mTexturesMaxCount; ++i) {
        mTextures[i]->ReleaseSurface();
    }
    return true;
}

// 0x5EDD50 - выделить поверхности текстур кластера (базовый + alloc)
bool Cluster::AllocSurfaces() {
    if (!OvlBase::AllocSurfaces()) {
        return false;
    }
    for (int32 i = 0; i < mTexturesMaxCount; ++i) {
        mTextures[i]->AllocSurface(0);
    }
    return true;
}

// 0x5EDB30
bool Cluster::AddTexture(Texture* tex) {
    if (mTexturesCount >= mTexturesMaxCount) {
        return false;
    }

    mTotalSizeCPU += tex->GetSize();
    mTextures[mTexturesCount++] = tex;
    return true;
}

// 0x5EDB80
bool Cluster::AddMask(Mask* mask) {
    if (mMaskCount >= mMaskMaxCount) {
        return false;
    }

    mTotalSizeCPU += mask->GetSize();
    mMasks[mMaskCount++] = mask;
    return true;
}

// 0x5EDBD0
bool Cluster::AddSound(SoundFile* sound) {
    if (mSoundCount >= mSoundMaxCount) {
        return false;
    }

    mTotalSizeCPU += sound->GetSize();
    mSounds[mSoundCount++] = sound;
    return true;
}
