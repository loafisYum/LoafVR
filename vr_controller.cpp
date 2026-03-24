#include "vr_controller.h"
#include <cmath>
#include <iostream>

void VRController::addInput(const ControllerInput& input) {
    history.push_back(input);
    if(history.size() > 60) history.erase(history.begin());

    if(isRepeated(input)) {
        ControllerInput predicted = getPredictedInput();
        // Feed predicted input to SteamVR via input injection
        // Example placeholder:
        std::cout << "[LoafVR] Replaying predicted motion\n";
    } else {
        // Feed current input to SteamVR normally
    }
}

bool VRController::isRepeated(const ControllerInput& current) {
    int repeats = 0;
    for(auto it = history.rbegin(); it != history.rend(); ++it){
        float dist = std::sqrt(
            std::pow(current.pos[0]-it->pos[0],2) +
            std::pow(current.pos[1]-it->pos[1],2) +
            std::pow(current.pos[2]-it->pos[2],2)
        );
        if(dist < 0.05f) repeats++;
        if(repeats >= 2) return true;
    }
    return false;
}

ControllerInput VRController::getPredictedInput() {
    ControllerInput last = history.back();
    ControllerInput predicted = last;
    for(int i=0;i<3;i++) predicted.pos[i] += (last.pos[i]-predicted.pos[i])*2.0f;
    return predicted;
}