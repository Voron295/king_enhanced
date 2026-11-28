#include "ui/sprite/SpriteData.h"

// 0x5BD530
void SpriteData::Copy(const SpriteData& src) {
    mFillColor              = src.mFillColor;
    mTextColor              = src.mTextColor;
    mBorderColorLeftTop     = src.mBorderColorLeftTop;
    mBorderColorRightBottom = src.mBorderColorRightBottom;
    mOffsetX                = src.mOffsetX;
    mOffsetY                = src.mOffsetY;
    mOpacity                = src.mOpacity;
    mTexture                = src.mTexture;
    mMask                   = src.mMask;
}
