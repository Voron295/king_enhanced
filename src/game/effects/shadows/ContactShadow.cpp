#include "game/effects/shadows/ContactShadow.h"

#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/drops/DropEmitterSurface.h"
#include "game/effects/drops/DropZoneTraceList.h"
#include "game/effects/drops/TaskDrops.h"
#include "game/effects/shadows/BlockShadowObj.h"
#include "game/world/Room.h"
#include "math/Vector3.h"

// 0x4C44C0 - опоры на поверхностях с mHitShapeParams {1, 1/5/8/9/10} записать
// в статическую зону брызг (mSurfaceEmitter->mZoneStatic), пропуская уже записанные
void RecordSplashContacts(const ColPoint* contacts, int32 contactCount) {
    // Зоны шага снимает начало кадра, перерисовка их не пополняет
    if (!gTaskDrops || gTheGamePtr->IsRedrawFrame()) {
        return;
    }
    TaskDrops* const drops   = static_cast<TaskDrops*>(gTaskDrops);
    DropZoneTraceList& zones = drops->mSurfaceEmitter->mZoneStatic;
    const uint32 count       = static_cast<uint32>(contactCount);
    for (uint32 i = 0; i < count; ++i) {
        const ColPoint& contact   = contacts[i];
        const ShapeParams* params = contact.mHitShapeParams;
        if (!params || params->mFlags != 1) {
            continue;
        }
        const int32 kind = params->mParam;
        if (kind != 1 && kind != 5 && kind != 8 && kind != 9 && kind != 10) {
            continue;
        }

        uint32 used = static_cast<uint32>(zones.mCount);
        if (used > 50) {
            used = 50;
        }
        uint32 j = 0;
        for (; j < used; ++j) {
            const TraceGroundRef& zone = zones.mZones[j];
            const void* geometry       = contact.mHitShapeData ? contact.mHitShapeData->mData : nullptr;
            if (zone.mShapeGeometry == geometry && zone.mHitFaceId == contact.mHitFaceId) {
                break;
            }
        }
        if (j != used) {
            continue;
        }

        const uint32 idx = static_cast<uint32>(zones.mCount) % 50u;
        TraceGroundRef ref;
        ref.SetFromContact(&contact);
        zones.mZones[idx] = ref;
        if (!zones.mZones[idx].mRoomBlock) {
            Room* const room             = gTheGamePtr->mCurrentRoom;
            BlockRoom* const roomBlock   = room ? room->GetRoom() : nullptr;
            zones.mZones[idx].mRoomBlock = roomBlock;
            // Без комнаты вида здесь разыменовывается NULL
            zones.mZones[idx].mRoomModule = roomBlock->mModule;
        }
        ++zones.mCount;
    }
}

void AddContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial, const Vector3& cameraPos) {
    // Тени кадра снимает AEffectsBeginFrame, при перерисовке в списке тени прошлого кадра
    if (gTheGamePtr->IsRedrawFrame()) {
        return;
    }
    uint32 quality;
    // NaN-настройка даёт самую грубую сетку
    if (!(gShadowDetail > 0.25f)) {
        quality = BlockShadowObj::kShadowCoarsest;
    } else if (!(gShadowDetail > 0.5f)) {
        quality = BlockShadowObj::kShadowCoarse;
    } else if (!(gShadowDetail > 0.75f)) {
        quality = BlockShadowObj::kShadowMedium;
    } else {
        quality = BlockShadowObj::kShadowFine;
    }
    Material* const material = treeMaterial ? gShadTree0 : gEffectShadowMaterial;
    GameModule* const module = treeMaterial ? gModuleCommon : gModuleTrucks;
    gBlockShadowObj->AddShadow(contacts, static_cast<uint32>(count), corners, quality, extentZ, material, module, cameraPos);
}

void AddRemoteContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial) {
    Material* const material = treeMaterial ? gShadTree0 : gEffectShadowMaterial;
    GameModule* const module = treeMaterial ? gModuleCommon : gModuleTrucks;
    gBlockShadowObj->AddMeshShadow(contacts, static_cast<uint32>(count), corners, extentZ, material, module);
}
