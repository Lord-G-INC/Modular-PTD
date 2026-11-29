#pragma once

#include "syati.h"

namespace krp {
    class SpikeStick : public LiveActor {
    public:
        enum MovementEasing {
            MovementEasing_None,
            MovementEasing_In,
            MovementEasing_InOut,
        };

        SpikeStick(const char* pName);

        virtual void init(const JMapInfoIter& rIter);
        virtual void calcAndSetBaseMtx();

        void updateMove(s32 end, f32 minMove, f32 maxMove, MovementEasing easingMove, f32 minRot, f32 maxRot, MovementEasing easingRot);
        void updateMoveSound();

        void exeWait();
        void exeMoveStart();
        void exeMove();
        void exeMoveEnd();
        void exeMoveBack();

        static f32 calcCoord(f32 step, f32 end, f32 min, f32 max, MovementEasing easing);

        TVec3f mUp;
        TVec3f mFront;
        TVec3f mHomePosition;
        TVec3f mStopPosition;
        f32 mCoordMove;
        f32 mCoordRotate;

        s32 mStepDelay;
        s32 mStepWait;
        s32 mStepMove;
        s32 mStepMoveWait;
        s32 mStepMoveBack;
        f32 mMoveDistance;
    };
};
