#include "game/world/OverlayModule.h"

#include "audio/Sound.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/ovl/Cluster.h"
#include "game/ovl/Overlay.h"
#include "game/ovl/OvlRoom.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static char sLineBuf[70];

// 0x5EF020 - читает следующую строку файла, определяет тип ресурса по расширению
// и пишет указатель на токен в *outToken
static OverayModuleSection GetFileTypeInFileLine(FILE* file, char** outToken) {
    fgetsLine(sLineBuf, 70, file);
    if (feof(file)) {
        return OverayModuleSection::None; // конец файла - как "END", запускает создание кластера
    }

    char* linePtr = sLineBuf;
    char* token   = GameStrtok(&linePtr);
    *outToken     = token;

    if (!token) {
        return OverayModuleSection::EndOfFile; // пустая строка - пропустить и читать дальше
    }

    if (!strcmp(token, "END")) {
        return OverayModuleSection::None;
    }

    // Последняя '.' в токене - начало расширения
    char* p = token;
    while (*p)
        ++p;

    while (p > token) {
        --p;
        if (*p == '.') {
            if (p == token) {
                return OverayModuleSection::InvalidName1; // точка в начале - имени перед расширением нет
            }
            const char* ext = p + 1;
            if (!strcmp(ext, "txr") || !strcmp(ext, "tga")) {
                return OverayModuleSection::Image;
            }
            if (!strcmp(ext, "msk")) {
                return OverayModuleSection::Mask;
            }
            if (!strcmp(ext, "wav")) {
                return OverayModuleSection::Audio;
            }
            if (!strcmp(ext, "plm")) {
                return OverayModuleSection::Plm;
            }
            return OverayModuleSection::InvalidExtension;
        }
    }
    return OverayModuleSection::InvalidName1; // '.' нет - это имя кластера
}

// Общий буфер для sprintf/fgets всего разборщика
static char tmpString[256]     = {}; // 0x722990
static const char* emptyString = "";

// Временные массивы построения кластеров, оверлеев и комнат (переиспользуются на каждой секции)
static constexpr int32 kMaxTmpClusters = 500;
static constexpr int32 kMaxTmpImages   = 500;
static constexpr int32 kMaxTmpMasks    = 500;
static constexpr int32 kMaxTmpAudio    = 500;

static OvlBase* gClustersListTmp[kMaxTmpClusters];
static Texture* gImageListTmp[kMaxTmpImages];
static Mask* gMaskListTmp[kMaxTmpMasks];
static SoundFile* gAudioListTmp[kMaxTmpAudio];

// 0x5EE3A0
void OverlayModule::ApplyActivePalette(Renderer* renderer) {
    if (!mRoomList) {
        return;
    }
    uint32 mask        = static_cast<uint32>(mActivePaletteMask);
    mActivePaletteMask = -1;
    if (!mask) {
        return;
    }
    int32 index = 0;
    while (!(mask & 1)) {
        mask >>= 1;
        ++index;
    }
    GameModule* const module = mResModule;
    if (module->mMainPaletteId != index && module->mPaletteFileCount > index) {
        module->mMainPaletteId = index;
        renderer->mSurface->SetPalette(mResModule->mPaletteTextures[index]);
    }
}

// 0x5EE420 - осушает два верхнеуровневых списка модуля - overlay'и (mOverlayList) и ovl-комнаты
// (mRoomList), удаляя каждый узел. Кластеры (mClusterList) не трогаются: они живут в дереве overlay
// как дети и в NamedResourceStorage
OverlayModule::~OverlayModule() {
    for (Overlay* node = mOverlayList; node;) {
        Overlay* next = (Overlay*)node->mNext;
        if (node->mParent) {
            LogError("Root OVL used as child");
        }
        delete node;
        node = next;
    }
    for (OvlRoom* room = mRoomList; room;) {
        OvlRoom* next = (OvlRoom*)room->mNext;
        delete room;
        room = next;
    }
}

// 0x5EE510
OverlayModule::OverlayModule(const char* filename, GameModule* res, bool useCommonMem) {
    mResModule         = res;
    mOverlayList       = nullptr;
    mClusterList       = nullptr;
    mRoomList          = nullptr;
    mActivePaletteMask = -1;

    if (!filename)
        return;

    FILE* file = FilePath::OpenFile(filename, "r");
    if (!file)
        return;

    while (fgetsLine(tmpString, 70, file)) {
        char* linePos       = tmpString;
        const char* keyword = GameStrtok(&linePos);
        if (!keyword) {
            continue;
        }

        if (!strcmp(keyword, "CLUSTER")) {
            int32 clusterChildCount = 0;
            int32 maxSounds         = 0;
            int32 maxMasks          = 0;
            int32 maxTextures       = 0;

            char* clusterNameTok = GameStrtok(&linePos);
            if (!clusterNameTok) {
                LogError("Cluster have not name.");
            }
            char* clusterName = new char[strlen(clusterNameTok) + 1];
            strcpy(clusterName, clusterNameTok);

            OvlBase** clusterSlot = gClustersListTmp;
            SoundFile** audioSlot = gAudioListTmp;
            Mask** maskSlot       = gMaskListTmp;
            Texture** imageSlot   = gImageListTmp;

            while (true) {
                char* tok                = nullptr;
                OverayModuleSection type = GetFileTypeInFileLine(file, &tok);

                switch (type) {
                    case OverayModuleSection::None:
                    case OverayModuleSection::EndOfFile:
                        if (type != OverayModuleSection::None) {
                            continue; // пустая строка внутри блока - читать дальше
                        }
                        {
                            Cluster* cluster = new Cluster(maxTextures, maxMasks, maxSounds, clusterChildCount, res);
                            cluster->mName   = clusterName;

                            for (int32 i = 0; i < maxTextures; ++i) {
                                cluster->AddTexture(gImageListTmp[i]);
                            }
                            for (int32 i = 0; i < maxMasks; ++i) {
                                cluster->AddMask(gMaskListTmp[i]);
                            }
                            for (int32 i = 0; i < maxSounds; ++i) {
                                cluster->AddSound(gAudioListTmp[i]);
                            }
                            for (int32 i = 0; i < clusterChildCount; ++i) {
                                if (!cluster->AddChild(gClustersListTmp[i])) {
                                    sprintf(tmpString, "Error in using %d overlay in cluster %s.", i, clusterName);
                                    LogError(tmpString);
                                }
                            }

                            if (mClusterList) {
                                cluster->InsertAfter(mClusterList);
                            } else {
                                mClusterList = cluster;
                            }
                            gNamedResourceStorage.AddResource(clusterName, cluster);
                        }
                        break; // выход из внутреннего while(true)

                    case OverayModuleSection::Image:
                        if (imageSlot >= gImageListTmp + kMaxTmpImages) {
                            sprintf(tmpString, "Too many images in cluster %s.", clusterName);
                            LogError(tmpString);
                        }
                        {
                            Texture* tex = NamedResourceStorage::GetByName<Texture>(tok);
                            *imageSlot   = tex;
                            ++imageSlot;
                            ++maxTextures;
                            if (!tex) {
                                sprintf(tmpString, "Not found %s image in cluster %s.", tok, clusterName);
                                LogError(tmpString);
                            } else if ((tex->mFlags & TEXTURE_INITIALIZED) == 0) {
                                sprintf(tmpString, "Image %s in cluster %s has not \"noload\".", tok, clusterName);
                                LogError(tmpString);
                            }
                        }
                        continue;

                    case OverayModuleSection::Mask:
                        if (maskSlot >= gMaskListTmp + kMaxTmpMasks) {
                            sprintf(tmpString, "Too many masks in cluster %s.", clusterName);
                            LogError(tmpString);
                        }
                        {
                            Mask* mask = NamedResourceStorage::GetByName<Mask>(tok);
                            *maskSlot  = mask;
                            ++maskSlot;
                            ++maxMasks;
                            if (!mask) {
                                sprintf(tmpString, "Not found %s mask in cluster %s.", tok, clusterName);
                                LogError(tmpString);
                            }
                        }
                        continue;

                    case OverayModuleSection::Audio:
                        if (!IsAudioActive()) {
                            continue;
                        }
                        if (audioSlot >= gAudioListTmp + kMaxTmpAudio) {
                            sprintf(tmpString, "Too many sounds in cluster %s.", clusterName);
                            LogError(tmpString);
                        }
                        {
                            SoundFile* snd = NamedResourceStorage::GetByName<SoundFile>(tok);
                            *audioSlot     = snd;
                            ++audioSlot;
                            ++maxSounds;
                            if (!snd) {
                                sprintf(tmpString, "Not found %s sound in cluster %s.", tok, clusterName);
                                LogError(tmpString);
                            }
                        }
                        continue;

                    case OverayModuleSection::InvalidName1: // подкластер внутри кластера
                        if (clusterSlot >= gClustersListTmp + kMaxTmpClusters) {
                            sprintf(tmpString, "Too many clasters in overlay.");
                            LogError(tmpString);
                        }
                        gNamedResourceStorage.Get(tok, reinterpret_cast<void**>(clusterSlot));
                        if (!*clusterSlot) {
                            sprintf(tmpString, "Not found %s cluster.", tok);
                            LogError(tmpString);
                        }
                        if ((*clusterSlot)->mParent) {
                            sprintf(tmpString, "Twice using cluster %s.", tok);
                            LogError(tmpString);
                        }
                        ++clusterSlot;
                        ++clusterChildCount;
                        continue;

                    default:
                        sprintf(tmpString, "Unrecognize error in cluster %s.", clusterName);
                        LogError(tmpString);
                        continue;
                }
                break; // сюда приходит ветка None после создания кластера
            }

        } else if (!strcmp(keyword, "OVERLAY")) {
            int32 count   = 0;
            char* nameTok = GameStrtok(&linePos);
            if (!nameTok) {
                nameTok = const_cast<char*>(emptyString);
            }
            char* overlayName = new char[strlen(nameTok) + 1];
            strcpy(overlayName, nameTok);

            OvlBase** clusterSlot = gClustersListTmp;
            OverayModuleSection lastType;
            do {
                char* tok = nullptr;
                lastType  = GetFileTypeInFileLine(file, &tok);
                if (lastType == OverayModuleSection::None) {
                    break;
                }
                if (lastType == OverayModuleSection::EndOfFile) {
                    break;
                }
                if (lastType != OverayModuleSection::InvalidName1) { // кластер
                    sprintf(tmpString, "Unrecognize error in overlay %s.", overlayName);
                    LogError(tmpString);
                    continue;
                }
                if (clusterSlot >= gClustersListTmp + kMaxTmpClusters) {
                    sprintf(tmpString, "Too many clasters in overlay.");
                    LogError(tmpString);
                }
                gNamedResourceStorage.Get(tok, reinterpret_cast<void**>(clusterSlot));
                if (!*clusterSlot) {
                    sprintf(tmpString, "Not found %s cluster.", tok);
                    LogError(tmpString);
                }
                if ((*clusterSlot)->mParent) {
                    sprintf(tmpString, "Twice using cluster %s.", tok);
                    LogError(tmpString);
                }
                ++count;
                ++clusterSlot;
            } while (lastType != OverayModuleSection::None);

            Overlay* overlay = new Overlay(count, res);
            overlay->mName   = overlayName;

            for (int32 i = 0; i < count; ++i) {
                if (!overlay->AddChild(gClustersListTmp[i])) {
                    sprintf(tmpString, "Error in using cluster in overlay %s.", overlayName);
                    LogError(tmpString);
                }
            }

            if (!strcmp(overlayName, emptyString)) {
                if (mOverlayList) {
                    overlay->InsertAfter(mOverlayList);
                } else {
                    mOverlayList = overlay;
                }
            } else {
                gNamedResourceStorage.AddResource(overlayName, overlay);
            }

        } else if (!strcmp(keyword, "ROOM")) {
            char* roomNameTok = GameStrtok(&linePos);
            if (!roomNameTok) {
                LogError("Room have not name.");
            }
            char* roomName = new char[strlen(roomNameTok) + 1];
            strcpy(roomName, roomNameTok);

            BlockRoom* block = BlockContainer::FindBlockByName<BlockRoom>(nullptr, roomNameTok);
            if (!block) {
                char dest[80];
                snprintf(dest, sizeof(dest), "Not found room %s.", roomNameTok);
                LogError(dest);
            }

            Cluster* roomCluster = nullptr;
            Texture* backTex     = (res->mBackFileCount > 0) ? res->mBackFiles[0] : nullptr;
            uint32 paletteMask   = 0;

            while (true) {
                char* tok                = nullptr;
                OverayModuleSection type = GetFileTypeInFileLine(file, &tok);

                switch (type) {
                    case OverayModuleSection::None:
                    case OverayModuleSection::EndOfFile:
                        if (type != OverayModuleSection::None) {
                            continue;
                        }
                        {
                            delete[] roomName;

                            int32 backFileId;
                            if (res->mBackFileCount > 0) {
                                backFileId = -1;
                                for (int32 i = 0; i < res->mBackFileCount; ++i) {
                                    if (backTex == res->mBackFiles[i]) {
                                        backFileId = i;
                                        break;
                                    }
                                }
                            } else {
                                backFileId = -2;
                            }

                            OvlRoom* room      = new OvlRoom();
                            room->mRoomBlock   = block;
                            room->mPaletteMask = static_cast<int>(paletteMask);
                            room->mCluster     = roomCluster;
                            room->mBackFileId  = backFileId;
                            block->SetOvlRoom(room);

                            if (mRoomList) {
                                room->InsertAfter(mRoomList);
                            } else {
                                mRoomList = room;
                            }
                        }
                        break;

                    case OverayModuleSection::Image:
                        backTex = NamedResourceStorage::GetByName<Texture>(tok);
                        if (!backTex && strcmp(tok, "null.txr") != 0) {
                            sprintf(tmpString, "Not found %s image", tok);
                            LogError(tmpString);
                        }
                        continue;

                    case OverayModuleSection::InvalidName1: // кластер
                        gNamedResourceStorage.Get(tok, reinterpret_cast<void**>(&roomCluster));
                        if (!roomCluster) {
                            sprintf(tmpString, "Not found cluster %s.", tok);
                            LogError(tmpString);
                        }
                        continue;

                    case OverayModuleSection::Plm: {
                        void* palette = nullptr;
                        gNamedResourceStorage.Get(tok, &palette);
                        if (!palette) {
                            sprintf(tmpString, "Not found Palette %s.", tok);
                            LogError(tmpString);
                        }
                        int32 paletteIdx = 0;
                        for (; paletteIdx < res->mPaletteFileCount; ++paletteIdx) {
                            if (palette == res->mPaletteTextures[paletteIdx]) {
                                break;
                            }
                        }
                        paletteMask = (1u << paletteIdx) | paletteMask;
                    }
                        continue;

                    default:
                        sprintf(tmpString, "Unrecognize error in ROOM OVL DESCRIPTION %s.", roomName);
                        LogError(tmpString);
                        continue;
                }
                break;
            }
        }
    }

    if (!Allocate(useCommonMem)) {
        LogError("Not enough memory for Overlay System.");
    }
    fclose(file);
}

// 0x5EE480 - каждому оверлею свой блок памяти размером с его крупнейшего ребёнка,
// затем оверлей раскладывает детей по этому блоку
bool OverlayModule::Allocate(bool useCommonMem) {
    if (!useCommonMem) {
        return true;
    }
    for (Overlay* ovl = mOverlayList; ovl; ovl = static_cast<Overlay*>(ovl->mNext)) {
        void* data = std::malloc(ovl->GetCpuSize());
        ovl->SetDataPtr(data);
        if (!data) {
            LogError("Not enough memory for overlay system.", nullptr);
        }
    }
    for (Overlay* ovl = mOverlayList; ovl; ovl = static_cast<Overlay*>(ovl->mNext)) {
        ovl->InitAtMemory(ovl->GetDataPtr());
    }
    return true;
}
