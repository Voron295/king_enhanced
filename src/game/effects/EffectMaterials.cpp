#include "EffectMaterials.h"

#include "AEffects.h"
#include "core/Log.h"
#include "game/core/TheGame.h"
#include "game/world/GameModule.h"
#include "graphics/Material.h"

#include <stdio.h>
#include <string.h>

// Шесть циклических наполнителей: sprintf имени, поиск в модуле, запись результата
// в таблицу до проверки на NULL (неудачный поиск сам кладёт терминатор), выход по первому
// ненайденному имени

namespace {

// ReportError только логирует и возвращает управление: каждая ветка ошибки ниже
// проваливается дальше
const KingReportErrorFn ReportError = KingReportError;

const int32 kAppErrAssert     = static_cast<int32>(0x88762715);
const char* const kAssertFmt  = " File = %s, Line = #%ld, Date = %s ";
const char* const kAssertFile = "C:\\Nek\\VRAPPLVS\\TRUCK\\aeffects.cpp";
const char* const kAssertDate = "Dec  4 2007";

// 0x200 = MATERIAL_NOTILE, 0x20 = MATERIAL_IS_TRANSPARENT, 0x1000 = MATERIAL_USE_COL;
// 0x40000 имени не имеет
const int32 kEffectMaterialFlags = 0x40220; // msmoke/mvapor/dust/burn/leave/noise
const int32 kShadowMaterialFlags = 0x40200; // effect_Shadow + shadtree0
const int32 kCrPartColorId       = 0xF9;

const char* const kFmtPadded = "%s%2.2d";
const char* const kFmtPlain  = "%s%d";
const char* const kFmtZero   = "%s0%d";

} // namespace

// 0x4B8DA0 - "msmoke00".."msmoke09", далее "msmoke10".. (дым повреждений)
void InitMsmokeMaterials() {
    gMsmokeMaterialsCount = 0;

    int32 index     = 0;
    int32 alive     = 1;
    Material** slot = gMsmokeMaterials;
    do {
        char name[256];
        // Граница таблицы не проверяется: цикл кончается только ненайденным именем
        sprintf(name, (index <= 9) ? kFmtZero : kFmtPlain, "msmoke", index);

        Material* const material = GetMaterialByName(name, gModuleCommon);
        *slot                    = material;
        if (material) {
            ++gMsmokeMaterialsCount;
            material->mTransparency = 1.0f;
            (*slot)->mFlags |= kEffectMaterialFlags;
        } else {
            alive = 0;
        }
        ++index;
        ++slot;
    } while (alive);

    if (gMsmokeMaterialsCount == 0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 622, kAssertDate);
    }
}

// 0x4B9110 - "mvapor00".. (выхлопной пар); счётчик растёт после записи полей
void InitMvaporMaterials() {
    gMvaporMaterialsCount = 0;

    int32 index     = 0;
    int32 alive     = 1;
    Material** slot = gMvaporMaterials;
    do {
        char name[256];
        sprintf(name, (index <= 9) ? kFmtZero : kFmtPlain, "mvapor", index);

        Material* const material = GetMaterialByName(name, gModuleCommon);
        *slot                    = material;
        if (material) {
            material->mTransparency = 1.0f;
            (*slot)->mFlags |= kEffectMaterialFlags;
            ++gMvaporMaterialsCount;
        } else {
            alive = 0;
        }
        ++index;
        ++slot;
    } while (alive);

    if (gMvaporMaterialsCount == 0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 726, kAssertDate);
    }
}

// 0x4B8CE0 - "crPart1".. (осколки): индекс и указатель двигаются только на успехе,
// проверка стоит внутри цикла и идёт через LogError
void InitCrPartMaterials() {
    gCrPartMaterialsCount = 0;

    int32 index     = 1;
    int32 alive     = 1;
    Material** slot = gCrPartMaterials;
    do {
        char name[256];
        // Префикс с заглавной P - "crPart"; в тексте ошибки он строчный
        sprintf(name, kFmtPlain, "crPart", index);

        Material* const material = GetMaterialByName(name, gModuleCommon);
        *slot                    = material;
        if (material) {
            ++gCrPartMaterialsCount;
            material->mColorId = kCrPartColorId;
            (*slot)->mFlags |= MATERIAL_USE_COL;
            (*slot)->mFlags |= MATERIAL_NOZWRITE;
            (*slot)->mFlags |= MATERIAL_NOTILE;
            ++index;
            ++slot;
        } else {
            alive = 0;
        }

        // Пока не найден ни один материал, проверка бьёт на каждой итерации
        if (gCrPartMaterialsCount == 0) {
            LogError("Can't find material crpart in module \"common\"", nullptr);
        }
    } while (alive);
}

// 0x4B9060 - "dust00".. (пыль): единственный стартует с нуля и использует padded-формат
void InitDustMaterials() {
    gDustMaterialsCount = 0;

    int32 index     = 0;
    int32 alive     = 1;
    Material** slot = gDustMaterials;
    do {
        char name[256];
        sprintf(name, kFmtPadded, "dust", index);

        Material* const material = GetMaterialByName(name, gModuleCommon);
        *slot                    = material;
        if (material) {
            ++gDustMaterialsCount;
            material->mTransparency = 1.0f;
            (*slot)->mFlags |= kEffectMaterialFlags;
        } else {
            alive = 0;
        }
        ++index;
        ++slot;
    } while (alive);

    if (gDustMaterialsCount == 0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 698, kAssertDate);
    }
}

// 0x4B8C30 - "burn01".. (следы гари)
void InitBurnMaterials() {
    gBurnMaterialsCount = 0;

    int32 index     = 1;
    int32 alive     = 1;
    Material** slot = gBurnMaterials;
    do {
        char name[256];
        sprintf(name, kFmtPadded, "burn", index);

        Material* const material = GetMaterialByName(name, gModuleCommon);
        *slot                    = material;
        if (material) {
            ++gBurnMaterialsCount;
            material->mTransparency = 1.0f;
            (*slot)->mFlags |= kEffectMaterialFlags;
        } else {
            alive = 0;
        }
        ++index;
        ++slot;
    } while (alive);
    if (gBurnMaterialsCount == 0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 568, kAssertDate);
    }
}

// 0x4B8B70 - "leave01".. (листва): таблица индексируется самим счётчиком
void InitLeaveMaterials() {
    gLeaveMaterialsCount = 0;

    int32 index = 1;
    int32 alive = 1;
    do {
        char name[256];
        sprintf(name, kFmtPadded, "leave", index);

        // Счётчик растёт только на успехе, поэтому NULL ложится в текущий слот и остаётся терминатором
        gLeaveMaterials[gLeaveMaterialsCount] = GetMaterialByName(name, gModuleCommon);
        if (gLeaveMaterials[gLeaveMaterialsCount]) {
            gLeaveMaterials[gLeaveMaterialsCount]->mTransparency = 1.0f;
            gLeaveMaterials[gLeaveMaterialsCount]->mFlags |= kEffectMaterialFlags;
            ++gLeaveMaterialsCount;
        } else {
            alive = 0;
        }
        ++index;
    } while (alive);
    if (gLeaveMaterialsCount == 0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 544, kAssertDate);
    }
}

// 0x4B8E60 - шесть отдельных материалов огней тягача из ModuleTrucks
namespace {

// Разыменование безусловное: ненайденный материал даёт разыменование NULL
void InitNoiseMaterial(Material*& dest, const char* name, int32 assertLine) {
    dest = GetMaterialByName(name, gModuleTrucks);
    if (!dest) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, assertLine, kAssertDate);
    }
    dest->mTransparency = 1.0f;
    dest->mFlags |= kEffectMaterialFlags;
}

} // namespace

void InitNoiseMaterials() {
    InitNoiseMaterial(gMatLNoiseHead, "mat_l_noiseHEAD", 630);
    InitNoiseMaterial(gMatLgHead, "mat_lg_head", 639);
    InitNoiseMaterial(gMatLgRvrs, "mat_lg_rvrs", 647);
    InitNoiseMaterial(gMatLgStop, "mat_lg_stop", 655);
    InitNoiseMaterial(gMatLNoiseStop, "mat_l_noiseSTOP", 663);
    InitNoiseMaterial(gMatLNoiseRvrs, "mat_l_noiseRVRS", 671);
}

// 0x4B91E0 - материал тени эффектов и материал тени деревьев
void InitEffectShadowMaterials() {
    GameModule* const module = gTheGamePtr->FindGameModule("trucks");

    gShadTree0            = nullptr;
    gEffectShadowMaterial = nullptr;

    // Имя с заглавной "S": "effect_Shadow", сравнение регистрозависимое
    const int32 count = module->mMaterialCount;
    for (int32 i = 0; i < count; ++i) {
        if (!strcmp(module->mMaterials[i].mName, "effect_Shadow")) {
            gEffectShadowMaterial = &module->mMaterials[i];
            break;
        }
    }
    if (!gEffectShadowMaterial) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 744, kAssertDate);
    }

    gShadTree0 = GetMaterialByName("shadtree0", gModuleCommon);
    if (!gShadTree0) {
        ReportError(kAppErrAssert, kAssertFmt, kAssertFile, 750, kAssertDate);
    }

    // Обе ветки ошибки только логируют: ненайденный материал даёт разыменование NULL
    gEffectShadowMaterial->mFlags |= kShadowMaterialFlags;
    gShadTree0->mFlags |= kShadowMaterialFlags;
}
