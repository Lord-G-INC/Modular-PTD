#include "SpikeStick.h"

namespace {
    const f32 sCoordMoveStart = 0.05f;

    FULL_NERVE(SpikeStickNrvWait, krp::SpikeStick, Wait);
    FULL_NERVE(SpikeStickNrvMoveStart, krp::SpikeStick, MoveStart);
    FULL_NERVE(SpikeStickNrvMove, krp::SpikeStick, Move);
    FULL_NERVE(SpikeStickNrvMoveEnd, krp::SpikeStick, MoveEnd);
    FULL_NERVE(SpikeStickNrvMoveBack, krp::SpikeStick, MoveBack);
}; // namespace

namespace krp {
    SpikeStick::SpikeStick(const char* pName)
        : LiveActor(pName), mUp(0.0f), mFront(0.0f), mHomePosition(0.0f), mStopPosition(0.0f), mCoordMove(), mCoordRotate(), mStepDelay(),
          mStepWait(90), mStepMove(60), mStepMoveWait(60), mStepMoveBack(210), mMoveDistance(2000.0f) {}

    void SpikeStick::init(const JMapInfoIter& rIter) {
        MR::processInitFunction(this, rIter, false);
        
        MR::getJMapInfoArg0NoInit(rIter, &mStepDelay);
        MR::getJMapInfoArg1NoInit(rIter, &mStepWait);
        MR::getJMapInfoArg2NoInit(rIter, &mStepMove);
        MR::getJMapInfoArg3NoInit(rIter, &mStepMoveWait);
        MR::getJMapInfoArg4NoInit(rIter, &mStepMoveBack);
        MR::getJMapInfoArg5NoInit(rIter, &mMoveDistance);

        initHitSensor(1);
        MR::initCollisionParts(this, "SpikeStick", MR::addBodyMessageSensorMapObj(this), nullptr);

        TPos3f mtx;
        MR::makeMtxTR(mtx, this);

        mtx.getYDir(mUp);
        mtx.getZDir(mFront);
        mHomePosition = mTranslation - mUp * mMoveDistance;
        mStopPosition = mTranslation;

        initNerve(&SpikeStickNrvWait::sInstance, 0);
        makeActorAppeared();
    }

    void SpikeStick::calcAndSetBaseMtx() {
        TPos3f mtx;
        MR::makeMtxUpFrontPos(&mtx, mUp, mFront, mHomePosition + (mStopPosition - mHomePosition) * mCoordMove);
        MR::rotateMtxLocalY(mtx, mCoordRotate * PI);
        MR::setBaseTRMtx(this, mtx);
    }

    void SpikeStick::updateMove(s32 end, f32 minMove, f32 maxMove, MovementEasing easingMove, f32 minRot, f32 maxRot, MovementEasing easingRot) {
        f32 step = static_cast< f32 >(getNerveStep());
        f32 stepEnd = static_cast< f32 >(end);

        mCoordMove = calcCoord(step, stepEnd, minMove, maxMove, easingMove);
        mCoordRotate = calcCoord(step, stepEnd, minRot, maxRot, easingRot);
    }

    void SpikeStick::updateMoveSound() {
        MR::startActionSound(this, "Move", -1, -1, -1);
    }

    void SpikeStick::exeWait() {
        if (mStepDelay > 0) {
            mStepDelay--;
            mSpine->mStep = 0;
            return;
        }

        if (MR::isStep(this, mStepWait)) {
            setNerve(&SpikeStickNrvMoveStart::sInstance);
        }
    }

    void SpikeStick::exeMoveStart() {
        if (MR::isFirstStep(this)) {
            MR::startActionSound(this, "MoveStart", -1, -1, -1);
        }

        if (MR::isLessEqualStep(this, 30)) {
            updateMove(30, 0.0f, ::sCoordMoveStart, MovementEasing_None, 0.0f, 0.5f, MovementEasing_InOut);
        }

        if (MR::isStep(this, 60)) {
            setNerve(&SpikeStickNrvMove::sInstance);
        }
    }

    void SpikeStick::exeMove() {
        updateMove(mStepMove, ::sCoordMoveStart, 1.0f, MovementEasing_In, 0.5f, 2.0f, MovementEasing_In);
        updateMoveSound();

        if (MR::isStep(this, mStepMove)) {
            setNerve(&SpikeStickNrvMoveEnd::sInstance);
        }
    }

    void SpikeStick::exeMoveEnd() {
        if (MR::isFirstStep(this)) {
            MR::startActionSound(this, "MoveEnd", -1, -1, -1);
            MR::shakeCameraNormal();
        }

        if (MR::isStep(this, mStepMoveWait)) {
            setNerve(&SpikeStickNrvMoveBack::sInstance);
        }
    }

    void SpikeStick::exeMoveBack() {
        updateMove(mStepMoveBack, 1.0f, 0.0f, MovementEasing_InOut, 2.0f, 0.0f, MovementEasing_InOut);
        updateMoveSound();

        if (MR::isStep(this, mStepMoveBack)) {
            setNerve(&SpikeStickNrvWait::sInstance);
        }
    }

    f32 SpikeStick::calcCoord(f32 step, f32 end, f32 min, f32 max, MovementEasing easing) {
        bool isReverse;

        if (min < max) {
            isReverse = false;
        } else {
            step = end - step;
            f32 tmp = max;
            max = min;
            min = tmp;
            isReverse = true;
        }

        f32 coord = MR::getInterpolateValue(step / end, min, max);

        switch (easing) {
        case MovementEasing_In:
            coord = MR::getEaseInValue(coord - min, min, max, max - min);
            break;
        case MovementEasing_InOut:
            coord = MR::getEaseInOutValue(coord - min, min, max, max - min);
            break;
        default:
            break;
        }

        return coord;
    }
}; // namespace krp
