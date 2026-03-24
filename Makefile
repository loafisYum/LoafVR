CXX=g++
CXXFLAGS=-std=c++17 -pthread

all:
	$(CXX) $(CXXFLAGS) main.cpp vr_controller.cpp hertz_manager.cpp smoothing.cpp -o LoafVR_Windows