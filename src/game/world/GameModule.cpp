#include "game/world/GameModule.h"

#include "audio/Sound.h"
#include "audio/SoundFile.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockLoad.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockRoomDesc.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/SceneElement.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/OffscreenLamps.h"
#include "game/world/OverlayModule.h"
#include "game/world/Room.h"
#include "game/world/RoomRenderParams.h"
#include "game/world/RoomRoad.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/Renderer.h"
#include "graphics/Texture.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "io/FileManager.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/StreamManager.h"
#ifdef KING_TEST_HARNESS
#include "test/harness/SoundJournal.h"
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Осушить список блоков модуля: пока у головы есть наследник - снять его из списка и удалить,
// затем удалить саму голову
static void DrainBlockList(DoubleLinkedNode* head) {
    if (!head) {
        return;
    }
    while (head->mNext) {
        DoubleLinkedNode* next = head->mNext;
        next->Remove();
        delete next;
    }
    delete head;
}

// 0x5EA950 - освобождает все массивы-ресурсы, цепочки блоков, overlay и файловые дескрипторы
GameModule::~GameModule() {
    OffscreenLamps::Invalidate();
    gNamedResourceStorage.RemoveByModule(this);
    delete mStaticMeshes;

    delete[] mModuleName;

    // Материалы: массив new Material[count]
    delete[] mMaterials;

    // Текстуры: элемент и массив
    for (int32 i = 0; i < mTextureFilesCount; ++i) {
        delete mTextureFiles[i];
    }
    delete[] mTextureFiles;

    // Back-файлы
    for (int32 i = 0; i < mBackFileCount; ++i) {
        delete mBackFiles[i];
    }
    delete[] mBackFiles;

    // Палитры: ~GraphicsPalette освобождает LUT'ы
    for (int32 i = 0; i < mPaletteFileCount; ++i) {
        delete mPaletteTextures[i];
    }
    delete[] mPaletteTextures;

    // Маски: ~Mask освобождает mDataOffset, mName и поверхность
    for (int32 i = 0; i < mMaskCount; ++i) {
        delete mMasks[i];
    }
    delete[] mMasks;

    // Звуки: ~Sound освобождает mName
    for (int32 i = 0; i < mSoundCount; ++i) {
        delete mSounds[i];
    }
    delete[] mSounds;

    // Эффекты: строка-имя и вторая строка на элемент, затем сами массивы
    for (int32 i = 0; i < mEffectCount; ++i) {
        delete[] mEffectsNames[i];
        delete[] mEffects2[i];
    }
    delete[] mEffectsNames;
    delete[] mEffects2;

    // Цепочки блоков модуля: mRooms, space, room-blocks
    DrainBlockList(reinterpret_cast<DoubleLinkedNode*>(mRooms));
    DrainBlockList(reinterpret_cast<DoubleLinkedNode*>(mSpaceBlocks));
    DrainBlockList(reinterpret_cast<DoubleLinkedNode*>(mRoomBlocks));

    // Overlay: ~OverlayModule осушает списки, delete освобождает объект
    delete mOvlFile;

    // Файл, stream-manager, memory-mapping
    if (mFile) {
        fclose(mFile);
        if (mStreamManager) {
            mStreamManager->Close();
            delete mStreamManager;
        }
    }
    mPackedFile.Close();
}

// 0x5EA820
GameModule::GameModule(const char* name) {
    OffscreenLamps::Invalidate();
    mModuleName = new char[strlen(name) + 1];
    strcpy(mModuleName, name);
}

// 0x5EF4F0 - outIndex пишется только при успехе; при неудаче nullptr, outIndex не трогается
Material* FindModuleMaterial(const char* name, GameModule* module, int* outIndex) {
    int count           = module->mMaterialCount;
    Material* materials = module->mMaterials;
    int i               = 0;
    for (; i < count; ++i) {
        if (!strcmp(name, materials[i].mName)) {
            break;
        }
    }
    if (i >= count) {
        return nullptr;
    }
    *outIndex = i;
    return &materials[i];
}

// 0x4C4860 - count беззнаковый
Material* GetMaterialByName(const char* name, GameModule* module) {
    const uint32 count = (uint32)module->mMaterialCount;
    for (uint32 i = 0; i < count; ++i) {
        Material* const material = &module->mMaterials[i];
        if (!strcmp(material->mName, name)) {
            return material;
        }
    }
    return nullptr;
}

// 0x5EACA0 - callback возвращает id списка детей для обхода, отрицательный - все списки
int GameModule::TraverseTree(int (*callback)(BlockBase*, void*), void* context) {
    int result = 0;
    for (BlockBase* i = mRoomBlocks; i; i = (BlockBase*)i->mNext) {
        result = i->TraverseTree(callback, context);
    }
    for (BlockBase* j = (BlockBase*)mSpaceBlocks; j; j = (BlockBase*)j->mNext) {
        result = j->TraverseTree(callback, context);
    }
    return result;
}

// 0x5EF340
BlockBase* GameModule::FindBlockByName(const char* name) {
    BlockSearchData search {name, -1, nullptr};
    TraverseTree(FindBlockByNameCallback, &search);
    return search.found;
}

// 0x723AC0 - дорога комнаты, которую стыкует текущий обход
static RoomRoad* sLinkingRoad = nullptr;

// 0x5FC6F0 - callback TraverseTree: портал в соседнюю комнату - стыковать sLinkingRoad
// с каждой дорогой той комнаты по четырём комбинациям концов (порог 1.0). Связь пишется только
// у sLinkingRoad, возврат всегда -1
static int LinkRoadsCallback(BlockBase* block, void* /*data*/) {
    if (block->mType != BlockType::RoomDesc) {
        return -1;
    }
    BlockRoom* const linked = static_cast<BlockRoom*>(static_cast<BlockRoomDesc*>(block)->mLinkedBlock);
    if (!linked || !linked->GetRoads()) {
        return -1;
    }
    for (RoomRoad* other = linked->GetRoads()->mFirst; other; other = other->GetNext()) {
        RoomRoad* const road     = sLinkingRoad;
        const Vector3 roadFirst  = road->mPointMatrices[0].pos;
        const Vector3 roadLast   = road->mPointMatrices[road->mPointCount - 1].pos;
        const Vector3 otherFirst = other->mPointMatrices[0].pos;
        const Vector3 otherLast  = other->mPointMatrices[other->mPointCount - 1].pos;

        // NaN-длина тоже стыкует
        if (!((roadFirst - otherFirst).Length() >= 1.0f) || !((roadFirst - otherLast).Length() >= 1.0f)) {
            road->mStartLinks[road->mStartLinkCount++] = other;
        } else if (!((roadLast - otherLast).Length() >= 1.0f) || !((roadLast - otherFirst).Length() >= 1.0f)) {
            road->mEndLinks[road->mEndLinkCount++] = other;
        }
    }
    return -1;
}

// 0x5FC6B0 - межкомнатная стыковка дорог комнаты: для каждой её дороги обойти дерево
// комнаты callback по порталам
static void LinkRoadsToOtherRooms(BlockRoom* room) {
    if (!room->GetRoads()) {
        return;
    }
    sLinkingRoad = room->GetRoads()->mFirst;
    while (sLinkingRoad) {
        room->TraverseTree(LinkRoadsCallback, nullptr);
        sLinkingRoad = sLinkingRoad->GetNext();
    }
}

// 0x5EA930
void GameModule::LinkRoadsInAllRooms() {
    for (BlockBase* block = mRoomBlocks; block; block = static_cast<BlockBase*>(block->mNext)) {
        if (block->mType == BlockType::Room) {
            LinkRoadsToOtherRooms(static_cast<BlockRoom*>(block));
        }
    }
}

// 0x5EB220
Room* GameModule::RenderRoom(Room* room, RoomRenderParams* ini, int32 pass, Renderer* renderer) {
    Room* const result = ApplyIniParams(room, room->GetRoom(), ini, pass, renderer);
    if (mOvlFile) {
        mOvlFile->ApplyActivePalette(renderer);
    }
    return result;
}

// 0x5EACF0 - вертикальная полоса шириной width back-текстуры с горизонтальным заворотом
// по texX; над и под текстурой - заливка цветом fillTop/fillBottom (-1 - нет, 0 - пиксель края)
static void DrawTerrainStrip(GfxSurface* surface, Texture* texture, int32 texX, int32 width, int32 x, int32 y, int32 fillTop, int32 fillBottom) {
    const int32 texWidth  = texture->mWidth;
    const int32 texHeight = texture->mHeight;
    const int32 u         = texX % texWidth;
    const int32 dstY      = y - texHeight;
    Rect rect;
    if (u < 0) {
        rect.left  = texWidth + u;
        rect.right = texWidth - 1;
        if (rect.right - rect.left > width) {
            rect.right = rect.left + width - 1;
        }
        rect.top    = 0;
        rect.bottom = texHeight;
        DrawTextureRect(surface, texture, &rect, x, dstY);
        rect.right = u + width - 1;
        rect.left  = 0;
        DrawTextureRect(surface, texture, &rect, x - u, dstY);
    } else if (width + u > texWidth) {
        rect.left   = u;
        rect.bottom = texHeight;
        rect.top    = 0;
        rect.right  = texWidth - 1;
        DrawTextureRect(surface, texture, &rect, x, dstY);
        rect.right = u - texWidth + width - 1;
        rect.left  = 0;
        DrawTextureRect(surface, texture, &rect, texWidth - u + x, dstY);
    } else {
        rect.left   = u;
        rect.bottom = texHeight;
        rect.top    = 0;
        rect.right  = width + u - 1;
        DrawTextureRect(surface, texture, &rect, x, dstY);
    }

    // Цвет заливки - значение пикселя в формате кадра, 0 - пиксель края текстуры
    auto fillColor = [texture](int32 fill, int32 edgeRow) {
        if (fill) {
            return SurfaceColor::Pixel(static_cast<uint32>(fill));
        }
        const uint32 pixel = texture->GetPixel(0, edgeRow);
        return texture->mDepth == 4 ? SurfaceColor::Argb(0xFF000000u | pixel) : SurfaceColor::Pixel(pixel);
    };
    if (fillTop >= 0 && dstY > 0) {
        DrawFillRect(surface, {x, 0, x + width, dstY}, fillColor(fillTop, 0));
    }
    if (fillBottom >= 0 && y < surface->mHeight) {
        DrawFillRect(surface, {x, y, x + width, surface->mHeight}, fillColor(fillBottom, texHeight - 1));
    }
}

// 0x5EAEE0 - back-текстура разворачивается по углам вида: горизонтальный сдвиг из yaw и FOV
// по X, высота горизонта из pitch и FOV по Y. Полосы шириной step идут от центра экрана вправо
// и влево, при ненулевом наклоне каждая следующая полоса сдвинута по вертикали на dir
void GameModule::RenderTerrainLayer(Room* room, float yaw, float pitch, float fov, Renderer* renderer, RoomRenderParams* ini) {
    const int32 backFile = ini->mBackFile;
    if (!mBackFiles || backFile < 0 || backFile >= mBackFileCount) {
        return;
    }
    Texture* const texture = mBackFiles[backFile];
    if (!texture) {
        return;
    }
    GfxSurface* const surface = renderer->mSurface;
    const int32 width         = surface->mWidth;
    const int32 height        = surface->mHeight;

    const double halfFovX = std::atan(static_cast<double>(room->GetViewScaleX()) * 0.5);
    const double halfFovY = std::atan(static_cast<double>(room->GetViewScaleY()) * 0.5);
    // Округление до float
    const float horizonY = static_cast<float>(height * static_cast<double>(pitch) / (halfFovY + halfFovY) + height / 2 + ini->mBackOffsetY);

    double turn = -static_cast<double>(yaw);
    if (!(turn >= 0.0)) {
        turn += 6.2831852;
    }
    const int32 texX = static_cast<int32>(width * turn / (halfFovX + halfFovX)) % texture->mWidth;

    int32 half = 0;
    int32 step = 0;
    if (!(std::fabs(fov) >= 0.001)) {
        half = width / 2;
        step = half;
    } else {
        step = static_cast<int32>((width * 3) / (std::tan(static_cast<double>(fov)) * height * 4.0));
        if (step < 4 && step >= 0) {
            step = 4;
        } else if (step > -4 && step <= 0) {
            step = -4;
        }
        half = width / 2;
        if (step > half) {
            step = half;
        }
        if (step < -half) {
            step = -half;
        }
    }

    int32 dir = 0;
    if (step > 0) {
        dir = 1;
    } else {
        dir  = -1;
        step = -step;
    }
    if (std::abs(step) >= half) {
        dir = 0;
    }

    int32 stripY = static_cast<int32>(horizonY);
    int32 x      = half;
    int32 u      = texX;
    while (x < width) {
        DrawTerrainStrip(surface, texture, u, step, x, stripY, ini->mBackFillColorTop, ini->mBackFillColorBottom);
        stripY += dir;
        x += step;
        u += step;
    }

    stripY          = static_cast<int32>(horizonY - static_cast<double>(dir));
    x               = half - step;
    u               = texX - step;
    int32 remaining = half;
    while (remaining > 0) {
        DrawTerrainStrip(surface, texture, u, step, x, stripY, ini->mBackFillColorTop, ini->mBackFillColorBottom);
        remaining -= step;
        x -= step;
        u -= step;
        stripY -= dir;
    }
}

// Счётчик загруженных блоков для тика прогресс-бара
static uint32 gBlocksLoadedCount = 0; // 0x7239A8

// 0x5ED650
int GameModule::LoadB3D(FILE* f) {
    gFacesCount = 0;

    // Сигнатура "b3d" читается, но не проверяется
    char sig[4];
    sig[0] = (char)getc(f);
    sig[1] = (char)getc(f);
    sig[2] = (char)getc(f);
    getc(f);
    sig[3] = 0;

    // Заголовок: 5 int, из них значимы два смещения секций (в DWORD-единицах)
    ReadIntFromFile(f);
    int32 matOffset = ReadIntFromFile(f);
    ReadIntFromFile(f);
    int32 blockOffset = ReadIntFromFile(f);
    ReadIntFromFile(f);

    if (matOffset) {
        fseek(f, 4 * matOffset, SEEK_SET);
        int32 count = ReadIntFromFile(f);

        // Массив материалов; ~GameModule освобождает его delete[]
        Material* materials = new Material[count];
        mMaterials          = materials;
        mMaterialCount      = count;

        char name[64];
        for (int32 i = 0; i < count; ++i) {
            ReadNameFromFile(name, f);
            strcpy(mMaterials[i].mName, name);
        }
    }

    if (blockOffset) {
        fseek(f, 4 * blockOffset, SEEK_SET);
        if (ReadIntFromFile(f) != kB3dSectionBegin) {
            return 0;
        }

        while (true) {
            int32 marker;
            do {
                marker = ReadIntFromFile(f);
            } while (marker == kB3dListEnd);

            if (marker == kB3dSectionEnd) {
                break;
            }
            if (marker != kB3dBlockBegin) {
                return 0;
            }

            int32 fileType   = 0;
            char* blockName  = nullptr;
            BlockBase* block = LoadBlock(f, this, &fileType, nullptr, nullptr, &blockName);

            if (!(++gBlocksLoadedCount % 5) && mLoadProgressCallback) {
                mLoadProgressCallback();
            }

            if (block) {
                AddBlockSpace(block);
            } else if (static_cast<FileBlockType>(fileType) == FileBlockType::Base) {
                // Спец-тип 0: содержимое (44 байта) просто пропускается
                fseek(f, 0x2C, SEEK_CUR);
            } else if (static_cast<FileBlockType>(fileType) == FileBlockType::Base1) {
                // Спец-тип 1: Room-наблюдатель; регистрация имени ДО чтения
                Room* room = new Room();
                if (*blockName) {
                    gNamedResourceStorage.AddResource(blockName, room);
                }
                room->LoadFromFile(f);
                if (mRooms) {
                    // Новая комната становится головой списка
                    mRooms->InsertAfter(room);
                }
                mRooms = room;
            } else {
                return 0;
            }

            if (ReadIntFromFile(f) != kB3dBlockEnd) {
                return 0;
            }
        }
    }
    return 1;
}

// 0x5ED600 - блоки Space - в mSpaceBlocks, остальные - в mRoomBlocks; новый блок вставляется
// после головы. mModule присваивается только не-Space блокам
void GameModule::AddBlockSpace(BlockBase* block) {
    if (block->mType == BlockType::Space) {
        if (mSpaceBlocks) {
            block->InsertAfter(mSpaceBlocks);
        } else {
            mSpaceBlocks = (BlockSpace*)block;
        }
    } else {
        if (mRoomBlocks) {
            block->InsertAfter(mRoomBlocks);
        } else {
            mRoomBlocks = (BlockRoom*)block;
        }
        block->mModule = this;
    }
}

// --- Globals ---

static char resBuff[80]     = {}; // 0x7220C4
static char matLineBuf[256] = {}; // 0x722970

// --- Texture ---

static bool ReadTextureHeaderFromFile(Texture* tex, FILE* File, char* fileMap);

// 0x5E7880 - открыть .txr по имени и вычитать только заголовок; результат разбора,
// 0 при неудачном открытии
static int TextureReadOnlyHeader(Texture* tex, const char* name) {
    FILE* f = FileManager::OpenFile(name, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return 0;
    }
    int result = ReadTextureHeaderFromFile(tex, f, nullptr);
    fclose(f);
    return result;
}

// 0x5E78D0 - разбор заголовка .txr из открытого файла: базовый заголовок (размеры, глубина,
// число палитровых цветов), опциональная секция чанков LOFF -> {LVLS, LVMP, PFRM, ENDR} (mip-mapping
// и формат по маскам каналов), опциональная 24-битная палитра. Пиксели не читает; при fileMap
// привязывает mImageData к отображению файла. Формат по умолчанию - из GetCurrentDepthMode,
// маски PFRM уточняют; 24- и 32-битные - 888 и 8888 по глубине источника. 1 - успех, 0 -
// неподдерживаемая палитра, формат или EOF
static bool ReadTextureHeaderFromFile(Texture* tex, FILE* File, char* fileMap) {
    int fileStart      = ftell(File);
    int extSectionSize = getc(File); // размер секции чанков (обычно 0xC)
    int hasPalette     = getc(File);
    int imageType      = getc(File);
    ReadShortFromFile(File);                    // пропуск
    int colorCount   = ReadShortFromFile(File); // число палитровых цветов
    int oneColorSize = getc(File);              // бит на цвет палитры (16/24)
    ReadShortFromFile(File);                    // пропуск
    ReadShortFromFile(File);                    // пропуск
    int width       = ReadShortFromFile(File);
    int Width       = width;
    int height      = ReadShortFromFile(File);
    int bitMode     = getc(File); // реальная глубина
    int descriptor  = getc(File);
    int endOfHeader = ftell(File);
    int lvmpOffset  = 0;
    // Маски PFRM 888: у 32-битного источника четвёртый байт не альфа
    bool opaqueMasks = false;

    switch (GetCurrentDepthMode()) {
        case kDepth8:
            tex->mTextureFormat = Texture8;
            break;
        case kDepth16:
            tex->mTextureFormat = Texture555;
            break;
        case kDepth24:
            tex->mTextureFormat = (bitMode == 32) ? Texture8888 : Texture888;
            break;
        case kDepth32:
            tex->mTextureFormat = Texture8888;
            break;
        default:
            tex->mTextureFormat = TextureFormatInvalid;
            break;
    }

    if (extSectionSize > 0) {
        char magic[4];
        magic[0] = (char)getc(File);
        magic[1] = (char)getc(File);
        magic[2] = (char)getc(File);
        magic[3] = (char)getc(File);
        if (!strncmp(magic, "LOFF", 4)) {
            if (ReadIntFromFile(File) != 4) {
                return false;
            }
            int endOfBlock = ReadIntFromFile(File);
            fseek(File, fileStart + endOfBlock, SEEK_SET);

            while (true) {
                magic[0]           = (char)getc(File);
                magic[1]           = (char)getc(File);
                magic[2]           = (char)getc(File);
                magic[3]           = (char)getc(File);
                int offsetToTheEnd = ReadIntFromFile(File);
                int startOfBlock   = ftell(File);

                if (!strncmp(magic, "LVLS", 4)) {
                    tex->mFlags |= TEXTURE_LV_MAPPED;
                    if (fileMap) {
                        LogError("Mapped file can't be used", nullptr);
                    }
                } else if (!strncmp(magic, "LVMP", 4)) {
                    tex->mFlags |= TEXTURE_LV_MAPPED;
                    ReadIntFromFile(File); // число уровней: мипы строит видеокарта
                    lvmpOffset             = ftell(File) + 0xC;
                    tex->mLvmpStructOffset = lvmpOffset - fileStart;
                } else if (!strncmp(magic, "PFRM", 4)) {
                    int rMask = ReadIntFromFile(File);
                    int gMask = ReadIntFromFile(File);
                    int bMask = ReadIntFromFile(File);
                    int aMask = ReadIntFromFile(File);
                    // Доп. маски читаются только у расширенного PFRM (> 0x10), иначе 0
                    int extMask1 = 0;
                    int extMask2 = 0;
                    if (offsetToTheEnd > 0x10) {
                        extMask1 = ReadIntFromFile(File);
                        extMask2 = ReadIntFromFile(File);
                        ReadIntFromFile(File); // пропуск
                    }

                    bool matched = true;
                    opaqueMasks  = false;
                    if (bMask == 0x1F && gMask == 0x3E0 && rMask == 0x7C00 && !aMask) {
                        tex->mTextureFormat = Texture555;
                    } else if (bMask == 0x1F && gMask == 0x7E0 && rMask == 0xF800 && !aMask) {
                        tex->mTextureFormat = Texture565;
                    } else if (bMask == 0xF && gMask == 0xF0 && rMask == 0xF00 && aMask == 0xF000) {
                        tex->mTextureFormat = Texture4444;
                    } else if (bMask == 0xFF && gMask == 0xFF00 && rMask == 0xFF0000 && !aMask) {
                        tex->mTextureFormat = Texture888;
                        opaqueMasks         = true;
                    } else if (bMask == 0xFF && gMask == 0xFF00 && rMask == 0xFF0000 && aMask == 0xFF000000) {
                        tex->mTextureFormat = Texture8888;
                    } else {
                        matched = false;
                    }
                    if (!matched) {
                        if (extMask1 == 0xFF00 && extMask2 == 0xFF) {
                            tex->mTextureFormat = TextureBump;
                        } else {
                            LogError(tex->mName, " - unsupported texture format");
                        }
                    }
                } else {
                    break; // ENDR или неизвестный чанк - конец секции
                }

                // К следующему чанку: offsetToTheEnd, выровненный вверх до 4
                fseek(File, startOfBlock + ((offsetToTheEnd + 3) & ~3), SEEK_SET);
                width = Width;
            }
        }
        // На начало пиксельных данных: за базовым заголовком и секцией чанков
        fseek(File, extSectionSize + endOfHeader, SEEK_SET);
    }

    int paletteStride = 0;
    if (hasPalette) {
        if (oneColorSize == 16) {
            return false;
        }
        if (oneColorSize != 24) {
            return false;
        }
        paletteStride = 3;
        if (colorCount > 256) {
            return false;
        }
        if (!tex->mPalette) {
            tex->mPalette = new GraphicsPalette;
        }
        for (int i = 0; i < colorCount; ++i) {
            tex->mPalette->mColors[i].b = (uint8)getc(File);
            tex->mPalette->mColors[i].g = (uint8)getc(File);
            tex->mPalette->mColors[i].r = (uint8)getc(File);
        }
        if (feof(File)) {
            return false;
        }
    }

    tex->mWidth  = (uint16)Width;
    tex->mHeight = (uint16)height;
    // 24- и 32-битные текстуры хранятся в BGRA при любом режиме кадра, 16-битные - в формате режима
    if (imageType == kTgaTrueColor && (bitMode == 24 || bitMode == 32)) {
        if (tex->mTextureFormat != TextureBump) {
            tex->mTextureFormat = (bitMode == 32 && !opaqueMasks) ? Texture8888 : Texture888;
        }
        tex->mDepth               = 4;
        tex->mSourceBytesPerPixel = static_cast<uint8>(bitMode / 8);
        tex->mSourceBottomUp      = (descriptor & kTgaTopOrigin) == 0;
    } else {
        uint16 depthMode = (uint16)GetCurrentDepthMode();
        tex->mDepth      = depthMode;
        if (depthMode == 3 && (tex->mTextureFormat == Texture8888 || tex->mTextureFormat == Texture4444)) {
            tex->mDepth = 4;
        }
    }
    tex->mImageData    = nullptr;
    tex->mMaxMipLevels = 0;
    for (int size = std::max(Width, height); size > 1; size >>= 1) {
        ++tex->mMaxMipLevels;
    }
    int dataOffset    = extSectionSize + endOfHeader + colorCount * paletteStride;
    tex->sectionStart = reinterpret_cast<char*>(static_cast<intptr_t>(dataOffset - fileStart));
    if (fileMap) {
        tex->InitAtMemory(&fileMap[dataOffset], &fileMap[lvmpOffset], 1);
        tex->mFlags |= TEXTURE_MMAPPED;
    }
    return true;
}

// --- Material ---

// Игровое приближение PI/180, не точное значение: бит-в-бит то, что в данных оригинала
static constexpr double kDegToRad = 0.017453292222222944;

// 0x5EB740 - разбор строки параметров материала (MATERIALS-строка .res после имени). Кавычки
// заменяются пробелами, строка токенизируется, каждый ключ выставляет поля и флаги; mFlags/mTexture/mMask
// сбрасываются в начале, числовые id идут как atoi()-1. Ключи specular/reflect/power/env/coord/att/par
// без значения поле не трогают, col/tex/transp/move/rot/... зовут atoi/atof без проверки. Возврат всегда 1
static bool ProcessBufToMaterial(char* buf, Material* mat) {
    for (int32 i = 0; buf[i]; ++i) {
        if (buf[i] == '"') {
            buf[i] = ' ';
        }
    }

    char* cursor  = buf;
    char* tok     = GameStrtok(&cursor);
    mat->mFlags   = 0;
    mat->mTexture = nullptr;
    mat->mMask    = nullptr;

    while (tok) {
        if (!strcmp(tok, "col")) {
            mat->mColorId = atoi(GameStrtok(&cursor)) - 1;
        } else if (!strcmp(tok, "tex")) {
            mat->mFlags |= MATERIAL_HAS_TEXTURE;
            mat->mTextureId = atoi(GameStrtok(&cursor)) - 1;
        } else if (!strcmp(tok, "ttx")) {
            mat->mFlags |= MATERIAL_HAS_TEXTURE | MATERIAL_HAS_TTX;
            mat->mTextureId = atoi(GameStrtok(&cursor)) - 1;
        } else if (!strcmp(tok, "itx")) {
            mat->mFlags |= MATERIAL_HAS_TEXTURE | MATERIAL_HAS_ITX;
            mat->mTextureId = atoi(GameStrtok(&cursor)) - 1;
        } else if (!strcmp(tok, "msk")) {
            mat->mFlags |= MATERIAL_HAS_MASK;
            mat->mMaskId = atoi(GameStrtok(&cursor)) - 1;
        } else if (!strcmp(tok, "transp")) {
            mat->mFlags |= MATERIAL_IS_TRANSPARENT;
            mat->mTransparency = (float)atof(GameStrtok(&cursor));
        } else if (!strcmp(tok, "specular")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mSpecular = (float)atof(v);
            }
        } else if (!strcmp(tok, "reflect")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mReflection = (float)atof(v);
            }
            mat->mFlags |= MATERIAL_HAS_REFLECTION;
        } else if (!strcmp(tok, "alphamirr")) {
            mat->mFlags |= MATERIAL_HAS_ALPHAMIR;
        } else if (!strcmp(tok, "wave")) {
            mat->mFlags |= MATERIAL_HAS_WAVE;
        } else if (!strcmp(tok, "bumpcoord")) {
            mat->mFlags |= MATERIAL_HAS_BUMP;
        } else if (!strcmp(tok, "power")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mPower = atoi(v);
            }
        } else if (!strcmp(tok, "usecol")) {
            mat->mFlags |= MATERIAL_USE_COL;
        } else if (!strcmp(tok, "env")) {
            char* e1 = GameStrtok(&cursor);
            if (e1) {
                mat->mEnv1 = (float)atof(e1);
            }
            char* e2 = GameStrtok(&cursor);
            if (e2) {
                mat->mEnv2 = (float)atof(e2);
            }
            mat->mEnvId = Material::kEnvPlanar;
            mat->mFlags |= MATERIAL_ENV;
        } else if (!strncmp(tok, "env", 3)) {
            char c      = tok[3];
            mat->mEnvId = c ? (c - '0') : 0;
            char* e1    = GameStrtok(&cursor);
            if (e1) {
                mat->mEnv1 = (float)atof(e1);
            }
            char* e2 = GameStrtok(&cursor);
            if (e2) {
                mat->mEnv2 = (float)atof(e2);
            }
            mat->mFlags |= MATERIAL_ENV;
        } else if (!strcmp(tok, "coord")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mInternalTexCoordsId = atoi(v) - 1;
            }
        } else if (!strcmp(tok, "att")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mInternalId = atoi(v) - 1;
                mat->mFlags |= MATERIAL_ATT;
            }
        } else if (!strcmp(tok, "par")) {
            char* v = GameStrtok(&cursor);
            if (v) {
                mat->mParentId = atoi(v) - 1;
            }
        } else if (!strcmp(tok, "move")) {
            mat->mFlags |= MATERIAL_MOVE;
            mat->mMoveX = (float)atof(GameStrtok(&cursor));
            mat->mMoveY = (float)atof(GameStrtok(&cursor));
        } else if (!strcmp(tok, "RotPoint")) {
            mat->mRotationPointX = (float)atof(GameStrtok(&cursor));
            mat->mRotationPointY = (float)atof(GameStrtok(&cursor));
        } else if (!strcmp(tok, "rot")) {
            mat->mFlags |= MATERIAL_HAS_ROTATION;
            mat->mRotation = (float)(atof(GameStrtok(&cursor)) * kDegToRad);
        } else if (!strcmp(tok, "noz")) {
            mat->mFlags |= MATERIAL_NOZ;
        } else if (!strcmp(tok, "nof")) {
            mat->mFlags |= MATERIAL_NOF;
        } else if (!strcmp(tok, "notile")) {
            mat->mFlags |= MATERIAL_NOTILE;
        } else if (!strcmp(tok, "notileu")) {
            mat->mFlags |= MATERIAL_NOTILEU;
        } else if (!strcmp(tok, "notilev")) {
            mat->mFlags |= MATERIAL_NOTILEV;
        }
        // Неизвестный ключ пропускается

        tok = GameStrtok(&cursor);
    }
    return true;
}

// 0x5EC090 - парсер .res/.rmp: грузит ресурсы (текстуры, маски, звуки, эффекты, палитры,
// back-файлы) и связывает текстуры и маски с материалами (материалы аллоцирует LoadB3D).
// Используется для mLoadScreenModule (GameApp) и для модулей
const char* GameModule::LoadRes(const char* subFolder, FILE* File, int flags, const char* path) {
    // Папка
    const char* folder = strcmp(subFolder, ".\\") == 0 ? "" : subFolder;
    FileManager::SetFolder(folder);

    int32 isBinary = flags;

    // Пакованный файл через отображение в память (kResFormatPacked)
    if (flags == kResFormatPacked) {
        mFileSystemFlags |= kFsMapped;
        if (!mPackedFile.OpenReadOnly(FilePath::ResolvePath(path).c_str())) {
            LogError("Cannot open *.rmp");
        }
        isBinary = kResFormatBinary;
    } else {
        mFileSystemFlags &= ~kFsMapped;
    }

    // Бинарный режим: StreamManager
    if (isBinary == kResFormatBinary) {
        mFile          = File;
        mStreamManager = new StreamManager();
        mStreamManager->Open(path);
    }

    isBinary--; // 1 - пакованный бинарный, 0 - текст

    // --- Главный цикл разбора ключевых слов ---
    while (true) {
        // Следующая непустая строка
        char* line;
        char* token;
        do {
            if (isBinary) {
                fgets0(resBuff, sizeof(resBuff), File);
            } else {
                fgetsLine(resBuff, 70, File);
            }
            line  = resBuff;
            token = GameStrtok(&line);
        } while (!token && !feof(File));

        if (feof(File)) {
            break;
        }

        if (mLoadProgressCallback) {
            mLoadProgressCallback();
        }

        // ---- COLORS ----
        if (!strcmp(token, "COLORS")) {
            int32 count = atoi(GameStrtok(&line));
            int32 read  = 0;
            while (read < count) {
                if (isBinary) {
                    fgets0(resBuff, sizeof(resBuff), File);
                } else {
                    fgetsLine(resBuff, 80, File);
                }
                char* colorLine = resBuff;
                if (GameStrtok(&colorLine)) {
                    ++read;
                }
            }
        }

        // ---- EFFECTS ----
        else if (!strcmp(token, "EFFECTS")) {
            int32 count  = atoi(GameStrtok(&line));
            mEffectCount = count;
            if (count) {
                mEffectsNames = new char*[count];
                mEffects2     = new char*[count];
                for (int32 i = 0; i < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* eLine = resBuff;
                    char* name  = GameStrtok(&eLine);
                    if (name) {
                        mEffectsNames[i] = new char[strlen(name) + 1];
                        strcpy(mEffectsNames[i], name);
                        if (eLine) {
                            mEffects2[i] = new char[strlen(eLine) + 1];
                            strcpy(mEffects2[i], eLine);
                        } else {
                            mEffects2[i] = nullptr;
                        }
                        ++i;
                    }
                }
            }
        }

        // ---- SOUNDFILES ----
        else if (!strcmp(token, "SOUNDFILES")) {
            int32 count = atoi(GameStrtok(&line));
            if (count) {
                SoundFile::InitArray(count);
                int32 idx = 0;
                for (int32 i = 0; i < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* sLine = resBuff;
                    char* name  = GameStrtok(&sLine);
                    if (name) {
                        char* flagStr     = GameStrtok(&sLine);
                        const bool noload = flagStr && !strcmp(flagStr, "noload");
                        SoundFile* snd;
                        if (isBinary) {
                            int32 size = ReadIntFromFile(File);
                            int32 pos  = ftell(File);
                            snd        = SoundFile::LoadBin(File, idx, size, noload);
                            fseek(File, size + pos, 0);
                        } else {
                            snd = SoundFile::LoadExt(name, idx, noload);
                        }
                        if (snd) {
                            snd->mReflected = SoundFile::IsReflectedFile(name);
#ifdef KING_TEST_HARNESS
                            harness::LogSoundNote("class %s %s", name, snd->mReflected ? "reflected" : "direct");
#endif
                        }
                        ++idx;
                        gNamedResourceStorage.AddResource(name, snd);
                        ++i;
                    }
                }
            }
        }

        // ---- SOUNDS ----
        else if (!strcmp(token, "SOUNDS")) {
            int32 count = atoi(GameStrtok(&line));
            mSoundCount = count;
            if (count) {
                mSounds = new Sound*[count];
                for (int32 i = 0; i < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* sLine = resBuff;
                    char* name  = GameStrtok(&sLine);
                    if (name) {
                        int32 soundIdx = atoi(GameStrtok(&sLine));
                        mSounds[i]     = new Sound(name, soundIdx - 1, 1);
                        gNamedResourceStorage.AddResource(name, mSounds[i]);
                        ++i;
                    }
                }
            }
        }

        // ---- MASKFILES ----
        else if (!strcmp(token, "MASKFILES")) {
            int32 count = atoi(GameStrtok(&line));
            mMaskCount  = count;
            if (count) {
                mMasks = new Mask*[count];
                for (int32 i = 0; i < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* mLine   = resBuff;
                    char* name    = GameStrtok(&mLine);
                    char* flagStr = GameStrtok(&mLine);
                    bool noload   = flagStr && !strcmp(flagStr, "noload");

                    if (!isBinary) {
                        if (noload) {
                            mMasks[i] = new Mask(name);
                            LoadMaskFromFile(mMasks[i], name);
                        } else {
                            mMasks[i] = CreateMaskNoLoad(name);
                        }
                    } else {
                        int32 size = ReadIntFromFile(File);
                        int32 pos  = ftell(File);
                        if (noload) {
                            mMasks[i] = new Mask(File, pos, size);
                            if (!(mFileSystemFlags & kFsMapped)) {
                                LoadMaskFromFile(mMasks[i], File, size, nullptr);
                                mMasks[i]->mFlags |= 4u;
                                mMasks[i]->mFlags &= ~1u;
                            } else {
                                LoadMaskFromFile(mMasks[i], File, size, static_cast<char*>(mPackedFile.Data()));
                            }
                        } else {
                            if (!(mFileSystemFlags & kFsMapped)) {
                                mMasks[i] = CreateMask(File, size);
                            } else {
                                mMasks[i] = new Mask(File, pos, size);
                                LoadMaskFromFile(mMasks[i], File, size, static_cast<char*>(mPackedFile.Data()));
                            }
                        }
                        fseek(File, size + pos, 0);
                    }

                    gNamedResourceStorage.AddResource(name, mMasks[i]);
                    if (name) {
                        ++i;
                    }
                }
            }
        }

        // ---- TEXTUREFILES ----
        else if (!strcmp(token, "TEXTUREFILES")) {
            int32 count        = atoi(GameStrtok(&line));
            mTextureFilesCount = count;
            if (count) {
                mTextureFiles = new Texture*[count];
                for (int32 i = 0; i < count;) {
                    // Прогресс каждые 10 текстур
                    if (!(i % 10) && mLoadProgressCallback) {
                        mLoadProgressCallback();
                    }

                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* tLine   = resBuff;
                    char* name    = GameStrtok(&tLine);
                    char* flagStr = GameStrtok(&tLine);

                    if (isBinary) {
                        int32 size = ReadIntFromFile(File);
                        int32 pos  = ftell(File);

                        if (flagStr && !strcmp(flagStr, "noload")) {
                            // Отложенная загрузка: только заголовок
                            mTextureFiles[i] = new Texture(name, File, pos);
                            if (mFileSystemFlags & kFsMapped) {
                                ReadTextureHeaderFromFile(mTextureFiles[i], File, static_cast<char*>(mPackedFile.Data()));
                                mTextureFiles[i]->mFlags &= ~TEXTURE_LOADED;
                            } else {
                                ReadTextureHeaderFromFile(mTextureFiles[i], File, nullptr);
                            }
                            // Необязательный флаг "memfix"
                            char* extra = GameStrtok(&tLine);
                            if (!extra || strcmp(extra, "memfix")) {
                                mTextureFiles[i]->mFlags |= TEXTURE_STREAMED;
                            }
                            if (extra) {
                                GameStrtok(&tLine); // съесть следующий токен, если он есть
                            }
                            mTextureFiles[i]->mFlags |= TEXTURE_INITIALIZED;
                        } else {
                            // Полная загрузка
                            int32 texFlags = TEXTURE_LOADED;
                            if (!flagStr || strcmp(flagStr, "memfix")) {
                                texFlags |= TEXTURE_STREAMED | TEXTURE_INITIALIZED;
                            }
                            if (mFileSystemFlags & kFsMapped) {
                                mTextureFiles[i] = new Texture(name, File, pos);
                                ReadTextureHeaderFromFile(mTextureFiles[i], File, static_cast<char*>(mPackedFile.Data()));
                                mTextureFiles[i]->mFlags |= static_cast<uint32>(texFlags);
                            } else {
                                mTextureFiles[i] = LoadTextureFromFile(File, name, texFlags);
                            }
                            if (flagStr) {
                                if (!strcmp(flagStr, "bumpcoord")) {
                                    mTextureFiles[i]->mTextureFormat = TextureFormat::TextureBump;
                                } else {
                                    mTextureFiles[i]->mDdCaps = atoi(flagStr);
                                }
                            }
                        }
                        fseek(File, size + pos, 0);
                    } else {
                        // Текстовый режим
                        if (flagStr && !strcmp(flagStr, "noload")) {
                            mTextureFiles[i] = new Texture(name);
                            TextureReadOnlyHeader(mTextureFiles[i], name);
                        } else {
                            mTextureFiles[i] = LoadTextureFromFile(name);
                            if (flagStr && !strcmp(flagStr, "bumpcoord")) {
                                mTextureFiles[i]->mTextureFormat = TextureBump;
                            }
                        }
                    }

                    gNamedResourceStorage.AddResource(name, mTextureFiles[i]);
                    if (!mTextureFiles[i]) {
                        return name;
                    }
                    mTextureFiles[i]->mStreamManager = mStreamManager;
                    if (name) {
                        ++i;
                    }
                }
            }
        }

        // ---- MATERIALS ----
        else if (!strcmp(token, "MATERIALS")) {
            int32 count = atoi(GameStrtok(&line));
            if (count) {
                if (count != mMaterialCount) {
                    return "num materials";
                }
                for (int32 fileEntry = 0; fileEntry < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* mLine = resBuff;
                    char* name  = GameStrtok(&mLine);
                    if (name) {
                        for (int32 matIdx = 0; matIdx < count; ++matIdx) {
                            if (!strcmp(name, mMaterials[matIdx].mName)) {
                                if (!mLine) {
                                    LogError("Incorrect material", name);
                                }
                                strcpy(matLineBuf, mLine);
                                if (!ProcessBufToMaterial(matLineBuf, &mMaterials[matIdx])) {
                                    return name;
                                }
                                // Индексы материалов дорожного покрытия в mRoadSurfaceMat[0..5]
                                if (!strncmp(name, "mat_road", 8u)) {
                                    int32 c = static_cast<int32>(static_cast<uint8>(name[8]));
                                    if (c > 0) {
                                        c -= 0x2F;
                                    }
                                    if (c >= 0 && c < 6) {
                                        mRoadSurfaceMat[c] = matIdx;
                                    }
                                }
                                gNamedResourceStorage.AddResource(name, &mMaterials[matIdx]);
                            }
                        }
                        ++fileEntry;
                    }
                }
            }
        }

        // ---- PALETTEFILES ----
        else if (!strcmp(token, "PALETTEFILES")) {
            int32 count       = atoi(GameStrtok(&line));
            mPaletteFileCount = count;
            if (!count) {
                continue;
            }
            mPaletteTextures = new GraphicsPalette*[count];
            int32 i          = 0;
            while (i < count) {
                if (isBinary) {
                    fgets0(resBuff, sizeof(resBuff), File);
                } else {
                    fgetsLine(resBuff, 80, File);
                }
                char* pLine = resBuff;
                char* name  = GameStrtok(&pLine);
                if (isBinary) {
                    int32 size          = ReadIntFromFile(File);
                    int32 pos           = ftell(File);
                    mPaletteTextures[i] = LoadPaletteFromFile(File);
                    fseek(File, size + pos, 0);
                } else {
                    mPaletteTextures[i] = LoadPaletteFromFile(name);
                }
                gNamedResourceStorage.AddResource(name, mPaletteTextures[i]);
                if (!mPaletteTextures[i]) {
                    break;
                }
                if (name) {
                    ++i;
                }
            }
        }

        // ---- BACKFILES ----
        else if (!strcmp(token, "BACKFILES")) {
            int32 count    = atoi(GameStrtok(&line));
            mBackFileCount = count;
            if (count) {
                mBackFiles = new Texture*[count];
                for (int32 i = 0; i < count;) {
                    if (isBinary) {
                        fgets0(resBuff, sizeof(resBuff), File);
                    } else {
                        fgetsLine(resBuff, 80, File);
                    }
                    char* bLine   = resBuff;
                    char* name    = GameStrtok(&bLine);
                    char* flagStr = GameStrtok(&bLine);

                    if (isBinary) {
                        int32 size = ReadIntFromFile(File);
                        int32 pos  = ftell(File);
                        if (flagStr && !strcmp(flagStr, "noload")) {
                            mBackFiles[i] = new Texture(name, File, pos);
                            ReadTextureHeaderFromFile(mBackFiles[i], File, nullptr);
                        } else {
                            mBackFiles[i] = LoadTextureFromFile(File, nullptr, 0);
                        }
                        fseek(File, size + pos, 0);
                    } else {
                        if (flagStr && !strcmp(flagStr, "noload")) {
                            mBackFiles[i] = new Texture(name);
                            TextureReadOnlyHeader(mBackFiles[i], name);
                        } else {
                            mBackFiles[i] = LoadTextureFromFile(name);
                        }
                    }

                    gNamedResourceStorage.AddResource(name, mBackFiles[i]);
                    if (!mBackFiles[i]) {
                        return name;
                    }
                    if (name) {
                        ++i;
                    }
                }
            }
        }

        // ---- Неизвестный ключ ----
        else {
            // token указывает внутрь resBuff - формат идёт через отдельный буфер
            char message[sizeof(resBuff)];
            snprintf(message, sizeof(message), "illegal keyword %s", token);
            strcpy(resBuff, message);
            return resBuff;
        }

        if (feof(File)) {
            break;
        }
    }

    // --- Связать текстуры, маски и цвета палитры с материалами ---
    RGB* palette = nullptr;
    if (mPaletteTextures && mPaletteTextures[0]) {
        palette = mPaletteTextures[0]->mColors;
    }

    for (int32 i = 0; i < mMaterialCount; ++i) {
        Material& mat = mMaterials[i];
        if (mat.mFlags & MATERIAL_HAS_TEXTURE) {
            mat.mTexture = mTextureFiles[mat.mTextureId];
        }
        if (mat.mFlags & MATERIAL_HAS_MASK) {
            mat.mMask = mMasks[mat.mMaskId];
        }
        if (palette) {
            uint8 r    = palette[mat.mColorId].r;
            mat.mColor = r | (r << 8) | (r << 16);
        }
    }
    return nullptr;
}

// 0x5E93C0 - открыть маску по имени и вычитать её заголовок. Размер файла - по полному пути
// из FileManager::OpenFile (gLastOpenedFile), при отказе чтения размера - ноль
int GameModule::LoadMaskFromFile(Mask* mask, const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return 0;
    }
    int64 size = 0;
    FilePath::GetFileInfo(gLastOpenedFile.c_str(), &size, nullptr);
    int result = LoadMaskFromFile(mask, f, static_cast<int32>(size), nullptr);
    fclose(f);
    return result;
}

// 0x5E9470 - разбор заголовка маски из открытого файла: магия (MASK/MSKR/MS16/MSK8) задаёт
// mDepth (1 или 2) и BIT8, далее ширина и высота (short), mBlockSize = size - 0x308 (x2 в 16-битном
// depthMode). Пиксели не читает; при mappedFile привязывает mDataOffset к отображению (+0x300 от
// текущей позиции) и ставит MMAPPED. 0 - магия не распознана
bool GameModule::LoadMaskFromFile(Mask* mask, FILE* File, int size, char* mappedFile) {
    char magic[8];
    fread(magic, 4, 1, File);
    magic[4] = 0;

    if (!strcmp(magic, "MASK")) {
        mask->mDepth = 1;
    } else if (!strcmp(magic, "MSKR")) {
        mask->mDepth = 1;
        mask->mFlags |= MASK_BIT8;
    } else if (!strcmp(magic, "MS16")) {
        mask->mDepth = 2;
    } else if (!strcmp(magic, "MSK8")) {
        mask->mDepth = 1;
        mask->mFlags |= MASK_BIT8;
    } else {
        return false;
    }

    mask->mWidth     = (int16)ReadShortFromFile(File);
    mask->mHeight    = (int16)ReadShortFromFile(File);
    mask->mBlockSize = size - 0x308;
    if (GetCurrentDepthMode() == kDepth16) {
        mask->mBlockSize *= 2;
    }
    mask->mDataOffset = nullptr;
    if (mappedFile) {
        int pos = ftell(File);
        mask->InitAtMemory(&mappedFile[pos + 0x300], 1);
        mask->mFlags |= MASK_MMAPPED;
    }
    return true;
}

// 0x5E92A0 - открыть маску по имени и создать объект целиком (заголовок и пиксели)
Mask* GameModule::CreateMaskNoLoad(const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return nullptr;
    }
    int64 size = 0;
    FilePath::GetFileInfo(gLastOpenedFile.c_str(), &size, nullptr);
    Mask* mask = CreateMask(f, static_cast<int32>(size));
    fclose(f);
    return mask;
}

// 0x5E9300 - создать маску, дочитать заголовок и пиксели. При нехватке памяти
// gModuleLoadingError = kLoadErrorNoMemory; при любой ошибке объект удаляется и возвращается null.
// startPos запоминается до чтения заголовка: данные читаются от него же (startPos+0x308)
Mask* GameModule::CreateMask(FILE* f, int size) {
    Mask* mask = new Mask();
    if (!mask) {
        return nullptr;
    }
    int startPos = ftell(f);
    LoadMaskFromFile(mask, f, size, nullptr);
    mask->mDataOffset = new char[mask->mBlockSize];
    if (!mask->mDataOffset) {
        delete mask;
        gModuleLoadingError = kLoadErrorNoMemory;
        return nullptr;
    }
    if (!Mask::LoadFromFile(mask, f, startPos)) {
        delete mask;
        return nullptr;
    }
    return mask;
}

// 0x5E76D0 - открыть .txr по имени и создать текстуру целиком; имя объекту не передаётся
Texture* GameModule::LoadTextureFromFile(const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return nullptr;
    }
    Texture* tex = LoadTextureFromFile(f, nullptr, 0);
    fclose(f);
    return tex;
}

// 0x5E7710 - текстура из открытого .txr-потока: заголовок -> буферы -> пиксели.
// TEXTURE_STREAMED - отложенная загрузка: текстура запоминает поток и позицию (mFile/mOffset),
// сбрасывает TEXTURE_LOADED/TEXTURE_HAS_SURFACE, пиксели дочитает Texture::Load. Иначе выделяет
// mImageData (w*h*depth) и при LV_MAPPED буфер mip-цепочки (половина размера), затем читает данные
Texture* GameModule::LoadTextureFromFile(FILE* f, const char* name, int flags) {
    Texture* tex = new Texture(name);
    tex->mFlags |= flags;
    if (!tex) {
        return nullptr;
    }

    int start = ftell(f);
    ReadTextureHeaderFromFile(tex, f, nullptr);

    int texFlags = tex->mFlags;
    if ((texFlags & TEXTURE_STREAMED) != 0) {
        tex->mOffset = start;
        tex->mFile   = f;
        tex->mFlags  = (texFlags & ~(TEXTURE_LOADED | TEXTURE_HAS_SURFACE)) | flags;
        return tex;
    }

    int size        = tex->mDepth * tex->mWidth * tex->mHeight;
    tex->mImageData = new char[size];
    if ((tex->mFlags & TEXTURE_LV_MAPPED) != 0) {
        tex->mMapEndOfFileAddress = new char[size / 2];
    }
    if (!tex->mImageData ||
        ((tex->mFlags & TEXTURE_LV_MAPPED) != 0 && !tex->mMapEndOfFileAddress)) {
        delete tex;
        gModuleLoadingError = kLoadErrorNoMemory;
        return nullptr;
    }

    if (Texture::LoadTextureFromFile(tex, f, start)) {
        return tex;
    }
    delete tex;
    return nullptr;
}

// 0x5E6DF0 - открыть .plm по имени и разобрать
GraphicsPalette* GameModule::LoadPaletteFromFile(const char* path) {
    FILE* f = FileManager::OpenFile(path, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return nullptr;
    }
    GraphicsPalette* palette = LoadPaletteFromFile(f);
    fclose(f);
    return palette;
}

// 0x5E6E30 - загрузка палитры (.plm): магия "PLM", размер секции, затем чанки {тег[4],
// размер(int), данные}, данные выровнены вверх до 4 байт. PALT - цвета (RGB по байту, число = размер/3),
// число цветов не ограничено 256: длинный PALT пишет за mColors. Таблицы OPAC/OP16, FOG/FO16,
// INTE/IN16 пропускаются, как неизвестные чанки
GraphicsPalette* GameModule::LoadPaletteFromFile(FILE* f) {
    char tag[8];
    tag[0] = (char)getc(f);
    tag[1] = (char)getc(f);
    tag[2] = (char)getc(f);
    tag[3] = (char)getc(f);
    tag[4] = 0;
    if (strcmp(tag, "PLM")) {
        return nullptr;
    }

    GraphicsPalette* pal = new GraphicsPalette;

    int sectionEnd = ReadIntFromFile(f);
    sectionEnd += ftell(f);

    while (ftell(f) < sectionEnd) {
        tag[0]          = (char)getc(f);
        tag[1]          = (char)getc(f);
        tag[2]          = (char)getc(f);
        tag[3]          = (char)getc(f);
        int chunkSize   = ReadIntFromFile(f);
        int alignedSize = (chunkSize + 3) & ~3;

        if (!strcmp(tag, "PALT")) {
            int count = chunkSize / 3;
            for (int i = 0; i < count; ++i) {
                pal->mColors[i].r = (uint8)getc(f);
                pal->mColors[i].g = (uint8)getc(f);
                pal->mColors[i].b = (uint8)getc(f);
            }
        } else {
            fseek(f, chunkSize, SEEK_CUR);
        }

        for (int i = alignedSize - chunkSize; i != 0; --i) { // выравнивающий хвост
            getc(f);
        }
    }

    pal->mDepthMode = GetCurrentDepthMode();
    return pal;
}
