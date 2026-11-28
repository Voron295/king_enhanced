#pragma once
#include "core/common.h"

// Пространство группы элементов интерфейса заезда: группа разложена в кадре
// mWidth x mHeight и выводится в mScale раз крупнее от точки (mOriginX, mOriginY)
// кадра. Вне заезда в разрешении экрана это сам кадр без масштаба.
struct HudSpace {
    float mScale;
    int32 mOriginX;
    int32 mOriginY;
    int32 mWidth;
    int32 mHeight;
};

// Боковые панели и меню заезда: штатный кадр их набора графики, растянутый на высоту кадра
HudSpace GetSideHudSpace();
// Строка сообщений внизу: растянута на ширину кадра
HudSpace GetBottomHudSpace();
// Приборная строка вверху: по центру кадра без масштаба
HudSpace GetTopHudSpace();
// Экран загрузки с картинкой imageWidth x imageHeight: картинка закрывает кадр целиком
HudSpace GetLoadingScreenSpace(int32 imageWidth, int32 imageHeight);
