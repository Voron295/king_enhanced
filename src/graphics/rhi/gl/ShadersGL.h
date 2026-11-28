#pragma once
#include "graphics/rhi/SceneShaderKey.h"

// Исходник GLSL программы: файлы shaders/generated/*.glsl, вшитые в exe, под GLSL 330
// или GLSL ES 300. Номера атрибутов вершин: позиция 0, нормаль 1, цвета 2 и 3, наборы
// координат текстур 4..7. Пиксельная стадия Scene3D собирается с константами
// специализации SceneShaderKey
struct ShaderSourceGL {
    const char* mVertex {};
    const char* mFragment {};
    // Scene3D: пиксельная стадия с discard, под цветовой ключ или альфа-тест
    const char* mFragmentDiscard {};
};

// nullptr в полях - такого файла нет в exe
ShaderSourceGL GetShaderSourceGL(rhi::ProgramId id, bool es);
// Программа Scene3D* с пиксельной стадией варианта поверхности
ShaderSourceGL GetSceneShaderSourceGL(rhi::ProgramId id, rhi::SceneSurface surface, bool es);
