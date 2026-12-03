#pragma once

#include "syati.h"

namespace krp {
    class ScreenTintArea : public AreaObj {
    public:
        enum BlendMode {
            BlendMode_Mult = 0,
            BlendMode_Add,
            BlendMode_Sub,
            BlendMode_Screen,
        };

        ScreenTintArea(const char* pName);

        virtual void init(const JMapInfoIter& rIter);
        virtual void movement();
        virtual void draw() const;
        virtual const char* getManagerName() const;

        f32 mCurrTime;
        f32 mFadeTime;
        BlendMode mBlendMode;
        Color8 mTintColor;
        Color8 mFadeColor;
        bool mUseCameraPos;
    };
}; // namespace krp
