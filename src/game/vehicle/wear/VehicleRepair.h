#pragma once
#include "core/common.h"

struct ResponseCurve;

// Курсорные операции ResponseCurve; возврат всегда 0
int32 CurveSetCursor(ResponseCurve* curve, float value);
int32 CurveDecayCursor(ResponseCurve* curve, float value);
int32 CurveDecayCursorFromOne(ResponseCurve* curve, float value);
