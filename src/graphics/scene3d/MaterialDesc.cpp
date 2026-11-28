#include "graphics/scene3d/MaterialDesc.h"

namespace scene3d {

void ScaleAlpha(MaterialDesc& desc, float alpha) {
    desc.mMaterial.mDiffuse.mA *= alpha;
    desc.mBlend          = true;
    desc.mBlendLayerOnly = false;
    StageDesc& stage     = desc.mStages[0];
    if (stage.mKind == StageKind::Texture && stage.mAlphaOp == TEXOP_SELECTARG1 && stage.mAlphaArg1 == TEXARG_TEXTURE && stage.mAlphaArg2 != TEXARG_DIFFUSE) {
        stage.mAlphaOp   = TEXOP_MODULATE;
        stage.mAlphaArg2 = TEXARG_DIFFUSE;
    }
}

} // namespace scene3d
