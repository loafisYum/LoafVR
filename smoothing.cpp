#include "smoothing.h"

std::array<float,3> MotionSmoothing::smoothPosition(const std::array<float,3>& pos) {
    for(int i=0;i<3;i++)
        lastPos[i] = alpha*pos[i] + (1-alpha)*lastPos[i];
    return lastPos;
}

std::array<float,4> MotionSmoothing::smoothRotation(const std::array<float,4>& rot) {
    for(int i=0;i<4;i++)
        lastRot[i] = alpha*rot[i] + (1-alpha)*lastRot[i];
    return lastRot;
}