#pragma once
#include "core/common.h"
#include "game/core/PoseInterpolation.h"

class ColPoint;
class Vector3;

// Тень объекта по точкам контакта с землёй: квад corners[4] (мир) проецируется
// на опоры contacts[count] блоком gBlockShadowObj. extentZ - высота кузова,
// treeMaterial != 0 - материал тени дерева вместо обычного.

// 0x4BB3D0 - качество сетки по gShadowDetail (0..3, грубее при меньшей настройке)
// и дальности от cameraPos, BlockShadowObj::RenderShadow и запись опор в статическую зону брызг
void RenderContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial, const Vector3& cameraPos, const PoseInterpolation::Anchor& anchor = {});

// 0x4BB4B0 - BlockShadowObj::RenderMeshShadow: сетка без выбора качества
// (машина, чьё состояние приходит по сети)
void RenderRemoteContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial);
