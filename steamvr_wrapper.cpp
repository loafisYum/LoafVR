#include "steamvr_wrapper.h"
#include <iostream>

bool SteamVRWrapper::init() {
    vr::EVRInitError eError = vr::VRInitError_None;
    vrSystem = vr::VR_Init(&eError, vr::VRApplication_Background);
    if(eError != vr::VRInitError_None) {
        std::cout << "[LoafVR] SteamVR init failed: "
                  << vr::VR_GetVRInitErrorAsEnglishDescription(eError) << std::endl;
        return false;
    }
    return true;
}

void SteamVRWrapper::update(VRController& controller) {
    vr::TrackedDevicePose_t poses[vr::k_unMaxTrackedDeviceCount];
    vrSystem->GetDeviceToAbsoluteTrackingPose(vr::TrackingUniverseStanding, 0, poses, vr::k_unMaxTrackedDeviceCount);

    for(vr::TrackedDeviceIndex_t i=0;i<vr::k_unMaxTrackedDeviceCount;i++){
        vr::VRControllerState_t state;
        if(vrSystem->GetControllerState(i, &state, sizeof(state))) {
            ControllerInput input{};
            // Extract position & rotation from poses[i].mDeviceToAbsoluteTracking
            // For now placeholder values:
            input.pos = {0.0f,0.0f,0.0f};
            input.rot = {0.0f,0.0f,0.0f,1.0f};
            input.triggerPressed = (state.ulButtonPressed & vr::ButtonMaskFromId(vr::k_EButton_SteamVR_Trigger)) != 0;

            controller.addInput(input);
        }
    }
}