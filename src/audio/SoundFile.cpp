#include "SoundFile.h"

#include "Sound.h"        // gAudioInitialized
#include "SoundChannel.h" // SoundChannel::ParseInto
#include "SoundVoice.h"   // SoundVoice_UnloadFile
#include "audio/SoundGlobals.h"
#include "game/world/GameModule.h"
#include "io/FileManager.h"
#include "io/FilePath.h"
#include "io/GameFile.h"

#include <cctype>
#include <cstring>
#include <string>

// 0x5FD190 - конструктор с именем файла (для отложенной загрузки).
SoundFile::SoundFile(const char* name) {
    mName = new char[strlen(name) + 1];
    strcpy(mName, name);
}

// 0x5FD210 - деструктор: PCM освободить, если он не kSoundExternalData.
SoundFile::~SoundFile() {
    if (!(mFlags & kSoundExternalData)) {
        delete[] (char*)mData;
    }
    delete[] mName;
}

// 0x5E9960 - вычитать PCM из файла в mData: при kSoundWholeFile с offset, иначе с offset+44.
static int LoadSoundFromFile(SoundFile* sf, FILE* f, int offset) {
    int adj = (sf->mFlags & SoundFile::kSoundWholeFile) ? -44 : 0;
    fseek(f, offset + adj + 44, 0);
    fread(sf->mData, sf->mSize, 1, f);
    sf->mFlags |= SoundFile::kSoundLoaded;
    return 1;
}

// 0x5E9940 - записать размер и пометить kSoundWholeFile.
static int SetSoundFileSize(SoundFile* sf, int size) {
    sf->mSize = size;
    sf->mFlags |= SoundFile::kSoundWholeFile;
    return 1;
}

// 0x5E98B0 - создать SoundFile и сразу вычитать PCM.
static SoundFile* CreateAndLoadSoundFile(FILE* f, int size) {
    int pos       = ftell(f);
    SoundFile* sf = new SoundFile();
    SetSoundFileSize(sf, size);
    sf->mData = new char[sf->mSize];
    if (LoadSoundFromFile(sf, f, pos)) {
        return sf;
    }
    delete sf;
    return nullptr;
}

// 0x5E97A0 - открыть файл по имени, вычитать PCM целиком.
static SoundFile* LoadSoundFileFromPath(const char* name) {
    FILE* f = FileManager::OpenFile(name, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return nullptr;
    }
    int64 size = 0;
    FilePath::GetFileInfo(gLastOpenedFile.c_str(), &size, nullptr);
    SoundFile* sf = CreateAndLoadSoundFile(f, static_cast<int32>(size));
    fclose(f);
    return sf;
}

// 0x5E9800 - открыть по имени, записать только размер (отложенная загрузка).
static int LoadDeferredSize(SoundFile* sf, const char* name) {
    FILE* f = FileManager::OpenFile(name, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return 0;
    }
    int64 size = 0;
    FilePath::GetFileInfo(gLastOpenedFile.c_str(), &size, nullptr);
    int r = SetSoundFileSize(sf, static_cast<int32>(size));
    fclose(f);
    return r;
}

// 0x5E9860 - открыть по имени и вычитать PCM (для отложенной догрузки).
static int LoadFromNamedFile(SoundFile* sf, const char* name) {
    FILE* f = FileManager::OpenFile(name, "rb");
    if (!f) {
        gModuleLoadingError = kLoadErrorFileNotFound;
        return 0;
    }
    int r = LoadSoundFromFile(sf, f, 0);
    fclose(f);
    return r;
}

// 0x5FD1F0 - инициализировать SoundFile отложенным хэндлом файла.
static SoundFile* InitSoundFileDeferred(SoundFile* sf, FILE* f, int offset) {
    sf->mName       = nullptr;
    sf->mData       = nullptr;
    sf->mSize       = 0;
    sf->mFlags      = 0;
    sf->mFileOffset = offset;
    sf->mFileHandle = f;
    return sf;
}

// 0x5FD2A0 - догрузить PCM отложенного звука.
bool SoundFile::Load() {
    if (!gAudioInitialized) {
        return false;
    }
    if (!(mFlags & kSoundExternalData)) {
        return true;
    }
    if (mFlags & kSoundLoaded) {
        return true;
    }
    if (mName) {
        LoadFromNamedFile(this, mName);
        mFlags |= kSoundLoaded;
        return true;
    }
    if (!mFileHandle) {
        return false;
    }
    LoadSoundFromFile(this, mFileHandle, mFileOffset);
    mFlags |= kSoundLoaded;
    return true;
}

// 0x5FD310 - снять бит загрузки у отложенного звука (выгрузка CPU-ресурса).
void SoundFile::Unload() {
    if (gAudioInitialized && (mFlags & kSoundExternalData)) {
        mFlags &= ~kSoundLoaded;
    }
}

// 0x5FD240 - привязать PCM из памяти и распарсить в канал.
int32 SoundFile::InitAtMemory(void* ptr) {
    if (!gAudioInitialized) {
        return 0;
    }
    if (mData && mData != ptr) {
        return 0;
    }
    mFlags |= kSoundExternalData;
    mData = ptr;
    SoundVoice_UnloadFile(mId);
    SoundChannel::ParseInto(mId, mData, mSize);
    return 1;
}

// Загрузчики; зовутся GameModule::LoadRES.
// 0x5FCF40 - загрузить звук из внешнего файла (noload -> только размер).
SoundFile* SoundFile::LoadExt(const char* name, int id, bool noload) {
    if (!gAudioInitialized) {
        return nullptr;
    }
    SoundFile* sf;
    if (noload) {
        sf = new SoundFile(name);
        LoadDeferredSize(sf, name);
    } else {
        sf = LoadSoundFileFromPath(name);
    }
    if (!sf) {
        return nullptr;
    }
    gSoundFiles[id] = sf;
    sf->mId         = id;
    SoundChannel::ParseInto(id, sf->mData, sf->mSize);
    return sf;
}

// 0x5FD020 - загрузить звук из открытого бинарного файла (noload -> отложенно).
SoundFile* SoundFile::LoadBin(FILE* f, int fileid, int size, bool noload) {
    if (!gAudioInitialized) {
        return nullptr;
    }
    SoundFile* sf;
    if (noload) {
        sf      = new SoundFile();
        int pos = ftell(f);
        InitSoundFileDeferred(sf, f, pos);
        SetSoundFileSize(sf, size);
    } else {
        sf = CreateAndLoadSoundFile(f, size);
    }
    if (!sf) {
        return nullptr;
    }
    gSoundFiles[fileid] = sf;
    sf->mId             = fileid;
    SoundChannel::ParseInto(fileid, sf->mData, sf->mSize);
    return sf;
}

// 0x5FCE60 - аллок массива gSoundFiles[count] + таблицы каналов.
void SoundFile::InitArray(int count) {
    if (!gAudioInitialized) {
        return;
    }
    gSoundFilesCount = count;
    gSoundFiles      = new SoundFile*[count];
    for (int i = 0; i < count; ++i) {
        gSoundFiles[i] = nullptr;
    }
    SoundChannel::TableAlloc(count);
}

namespace {

// Файлы SOUNDFILES без отражений: сигналы меню и заданий, приборы кабины, погода и море
const char* const kUnreflectedFiles[] = {
    "pager",
    "start",
    "timeout",
    "photo",
    "order",
    "order1",
    "youlost",
    "youwin",
    "applause",
    "ovation",
    "ovation1",
    "antiradar",
    "alarm",
    "emptytank",
    "repair",
    "refuel",
    "gear",
    "wipers",
    "shield",
    "hornupgr",
    "hitme",
    "rain",
    "wind",
    "sea",
    "thunder",
};
// Голоса раций: driver1_m, police2_f, mafia3_m, oponent1_f, police_01 и 01m .. 24f
const char* const kRadioVoicePrefixes[] = {"driver", "police_", "police1", "police2", "mafia", "oponent"};

} // namespace

bool SoundFile::IsReflectedFile(const char* path) {
    if (!path) {
        return false;
    }
    std::string name(path);
    const size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) {
        name.erase(0, slash + 1);
    }
    const size_t dot = name.rfind('.');
    if (dot != std::string::npos) {
        name.erase(dot);
    }
    for (char& c : name) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (name.empty()) {
        return false;
    }
    const bool numberedVoice = name.size() == 3 && std::isdigit(static_cast<unsigned char>(name[0])) && std::isdigit(static_cast<unsigned char>(name[1])) && (name[2] == 'm' || name[2] == 'f');
    if (numberedVoice) {
        return false;
    }
    for (const char* prefix : kRadioVoicePrefixes) {
        if (name.compare(0, strlen(prefix), prefix) == 0) {
            return false;
        }
    }
    for (const char* file : kUnreflectedFiles) {
        if (name == file) {
            return false;
        }
    }
    return true;
}
