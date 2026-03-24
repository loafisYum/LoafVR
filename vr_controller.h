#pragma once
#include <vector>
#include <array>
#include <chrono>

struct ControllerInput {
    std::array<float, 3> pos;
    std::array<float, 4> rot; // quaternion
    bool triggerPressed;
    std::chrono::steady_clock::time_point timestamp;
};

class VRController {
public:
    void addInput(const ControllerInput& input);
    ControllerInput getPredictedInput();
private:
    std::vector<ControllerInput> history;
    bool isRepeated(const ControllerInput& current);
};