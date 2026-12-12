#include <thread>
#include <chrono>

#include "Simulation.h"
using namespace std;



void simulationTask(
    std::atomic<bool>& running,
    DeviceManager& manager) {

    while (running.load()) {

        manager.simulateAll();
        
        this_thread::sleep_for(chrono::milliseconds(1000));
    }
}