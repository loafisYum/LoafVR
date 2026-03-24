#pragma once
#include <array>

class MotionSmoothing {
public:
    std::array<float,3> smoothPosition(const std::array<float,3>& pos);
    std::array<float,4> smoothRotation(const std::array<float,4>& rot);
private:
    std::array<float,3> lastPos{0,0,0};
    std::array<float,4> lastRot{0,0,0,1};
    float alpha = 0.5f;
};