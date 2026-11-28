#pragma once

class Vector3;

// Случайные примитивы эффектов, поток VisualRand

// 0x4B86D0 - равномерная случайная точка в треугольнике (a, b, c)
// барицентрическим сэмплом с отражением пары (u, v) при u + v > 1
Vector3 RandomPointInTriangle(const Vector3* a, const Vector3* b, const Vector3* c);
