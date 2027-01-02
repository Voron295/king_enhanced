#pragma once
#include "core/common.h"

class ColPoint;
class Vector3;

// Тень объекта по точкам контакта с землёй: квад corners[4] (мир) проецируется
// на опоры contacts[count] блоком gBlockShadowObj. extentZ - высота кузова,
// treeMaterial != 0 - материал тени дерева вместо обычного.

// 0x4BB3D0 - тень в список кадра; качество сетки по gShadowDetail (0..3, грубее при меньшей
// настройке) и дальности от cameraPos
void AddContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial, const Vector3& cameraPos);

// Опоры объекта - в статическую зону брызг дождя
void RecordSplashContacts(const ColPoint* contacts, int32 count);

// 0x4BB4B0 - BlockShadowObj::AddMeshShadow: сетка без выбора качества
// (машина, чьё состояние приходит по сети)
void AddRemoteContactShadow(ColPoint* contacts, int32 count, Vector3* corners, float extentZ, int32 treeMaterial);
