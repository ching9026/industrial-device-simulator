#include "Simulation.h"


#include <iostream>
#include <atomic>
#include <vector>
#include <memory>
#include <mutex>
#include <thread>
#include <chrono>

using namespace std;



void simulationTask(
    atomic<bool>& running,
    vector<unique_ptr<Device>>& devices,
    mutex& deviceMutex) {

    while (running.load()) {
        
        {
            lock_guard <mutex> guard(deviceMutex);
            for (const auto& c : devices) {
                c->simulate();
            }
        }
   
        this_thread::sleep_for(chrono::milliseconds(1000));
    }
}