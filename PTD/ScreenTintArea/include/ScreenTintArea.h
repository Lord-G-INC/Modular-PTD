#pragma once

#include "syati.h"

namespace krp {
    class ScreenTintArea : public AreaObj {
    public:
        ScreenTintArea(const char* pName);

        virtual void init(const JMapInfoIter& rIter);
        virtual void movement();
        virtual void draw() const;
        virtual const char* getManagerName() const;

        f32 mCurrTime;
        f32 mFadeTime;
        Color8 mTintColor;
        bool mUseCameraPos;
    };
}; // namespace krp
