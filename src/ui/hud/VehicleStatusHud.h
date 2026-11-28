#pragma once
#include "core/common.h"

class GfxSurface;

// 0x5748E0 - лампы состояния машины игрока поверх её схемы. Сначала блитится подложка-схема
// ("serv*" при serviceMode != 0, "upgrade*" при 0), затем поверх неё до тридцати масок:
// девятнадцать ламп "система установлена" по снимку GetVehicleSystemsState плюс хвост ламп
// износа (двигатель / тормоза / колёса / КПП / руль / шасси / перёд).
// Раскладок две, и они зеркальны: легковая (техкласс CARS - маски "*c" из mUpgradeMaskB, две
// колёсные позиции) и грузовая (mUpgradeMaskA, три позиции). Ветку выбирает mTechId
// прикреплённой машины по границам gTechClassFirst.
void DrawVehicleStatusHud(GfxSurface* surface, int x, int y, int serviceMode);
