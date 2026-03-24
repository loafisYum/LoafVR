#include "pico_spoof.h"
#include <iostream>

void PicoSpoof::start() {
    std::cout << "[LoafVR] Spoofing PC as Pico Connect..." << std::endl;
    // Simple placeholder: in a full implementation, send UDP discovery responses
    // so your Pico 4 sees this PC as “LoafVR_PC”
}

std::string PicoSpoof::getSpoofName() {
    return "LoafVR_PC";
}