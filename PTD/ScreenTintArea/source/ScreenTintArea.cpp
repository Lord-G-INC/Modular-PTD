#include "ScreenTintArea.h"

namespace {
    void fillScreenSetup(const GXColor& rColor) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        TMtx34f mtxImm;
        mtxImm.identity();
        GXLoadPosMtxImm(mtxImm, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        Mtx44 projMtx;
        C_MTXOrtho(projMtx, 0.0f, MR::getScreenHeight(), 0.0f, MR::getFrameBufferWidth(), -1.0f, 1.0f);
        GXSetProjection(projMtx, GX_ORTHOGRAPHIC);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetZCompLoc(GX_FALSE);
        GXSetCullMode(GX_CULL_NONE);
        GXSetDither(GX_FALSE);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, rColor);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }

    void fillScreen(const GXColor& color) {
        ::fillScreenSetup(color);
        u16 width = MR::getFrameBufferWidth();
        u16 height = MR::getScreenHeight();
        MR::fillScreenArea(TVec2s(0, 0), TVec2s(width, height));
    }

    Color8 getDefaultColor(krp::ScreenTintArea::BlendMode mode) {
        switch (mode) {
        case krp::ScreenTintArea::BlendMode_Mult:
            return Color8(255, 255, 255, 255);
        default:
            return Color8(0, 0, 0, 0);
        }
    }
}; // namespace

namespace krp {
    ScreenTintArea::ScreenTintArea(const char* pName)
        : AreaObj(pName), mCurrTime(), mFadeTime(15.0f), mBlendMode(BlendMode_Mult), mTintColor(), mFadeColor(), mUseCameraPos(false) {
        }

    void ScreenTintArea::init(const JMapInfoIter& rIter) {
        AreaObj::init(rIter);

        if (mObjArg6 != -1) {
            mBlendMode = static_cast< BlendMode>(mObjArg6);
        }

        mFadeColor = mTintColor = getDefaultColor(mBlendMode);

        if (mObjArg0 != -1) {
            mTintColor.r = mObjArg0 & 0xFF;
        }

        if (mObjArg1 != -1) {
            mTintColor.g = mObjArg1 & 0xFF;
        }

        if (mObjArg2 != -1) {
            mTintColor.b = mObjArg2 & 0xFF;
        }

        if (mObjArg3 != -1) {
            mTintColor.a = mObjArg3 & 0xFF;
        }

        if (mObjArg4 != -1) {
            mFadeTime = static_cast< f32 >(mObjArg4);
        }

        mUseCameraPos = mObjArg5 != -1;
        MR::connectToScene(this, MR::MovementType_AreaObj, -1, -1, MR::DrawType_CometScreenFilter);
    }

    void ScreenTintArea::movement() {
        TVec3f pos = mUseCameraPos ? MR::getCamPos() : *MR::getPlayerPos();

        if ((!isValidSwitchA() || isOnSwitchA()) && isInVolume(pos)) {
            mCurrTime = MR::min(mCurrTime + 1.0f, mFadeTime);
        } else {
            mCurrTime = MR::max(mCurrTime - 1.0f, 0);
        }
    }

    void ScreenTintArea::draw() const {
        if (mCurrTime == 0) {
            return;
        }

        switch (mBlendMode) {
        case BlendMode_Mult:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ZERO, GX_LO_CLEAR);
            break;
        case BlendMode_Add:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
            break;
        case BlendMode_Sub:
            GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
            break;
        case BlendMode_Screen:
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCCLR, GX_LO_CLEAR);
            break;
        default:
            break;
        }

        GXSetColorUpdate(GX_TRUE);

        f32 t = mCurrTime / mFadeTime;

        GXColor tintColor;
        tintColor.r = MR::lerp(mFadeColor.r, mTintColor.r, t);
        tintColor.g = MR::lerp(mFadeColor.g, mTintColor.g, t);
        tintColor.b = MR::lerp(mFadeColor.b, mTintColor.b, t);
        tintColor.a = MR::lerp(mFadeColor.a, mTintColor.a, t);
        ::fillScreen(tintColor);
    }

    const char* ScreenTintArea::getManagerName() const {
        return "ScreenTintArea";
    }
}; // namespace krp
