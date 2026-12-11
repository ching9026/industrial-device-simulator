#include <iostream>
#include <cassert>
#include "Motor.h"
#include "Camera.h"

using namespace std;

template <typename T, typename F>
void testDevice(T& device, F getActual) {

    cout << "\n===== Testing " << device.name << " =====" << endl;

    // Test 1：初始狀態
    assert(device.getState() == status::IDLE);
    assert(device.getTemperature() == 30.0);
    assert(getActual() == 0);
    cout << "[PASS] Initial State" << endl;

    // Test 2：啟動設備
    bool started = device.start();
    assert(started);
    cout << "[PASS] Start Device" << endl;

    // Test 3：持續模擬，直到超溫
    for (int i = 0; i < 1000; i++) {
        device.simulate();

        if (device.getState() == status::ERROR) {
            break;
        }
    }

    assert(device.getState() == status::ERROR);
    assert(device.getTemperature() >= 80.0);
    assert(getActual() == 0);
    cout << "[PASS] Automatic Overheat Detection" << endl;

    // Test 4：ERROR 時降溫、停止累計運轉時間
    double oldTemp = device.getTemperature();
    double oldRuntime = device.getTotalRunTime();

    device.simulate();

    assert(device.getTemperature() < oldTemp);
    assert(device.getTotalRunTime() == oldRuntime);
    cout << "[PASS] Error Cooling and Runtime" << endl;

    // Test 5：Reset 後嘗試在高溫下啟動
    device.reset();

    assert(device.getState() == status::IDLE);
    assert(device.getTemperature() > 60.0);

    started = device.start();
    assert(!started);
    assert(device.getState() == status::IDLE);
    cout << "[PASS] Restart Protection" << endl;

    // Test 6：冷卻至安全溫度
    for (int i = 0; i < 1000; i++) {
        if (device.getTemperature() <= 60.0) {
            break;
        }

        device.simulate();
    }

    assert(device.getTemperature() <= 60.0);

    started = device.start();
    assert(started);
    assert(device.getState() == status::RUNNING);
    cout << "[PASS] Safe Restart" << endl;

    // Test 7：停止設備並持續降溫
    device.stop();

    for (int i = 0; i < 1000; i++) {
        device.simulate();
    }

    assert(device.getTemperature() == 30.0);
    assert(getActual() == 0);
    cout << "[PASS] Minimum Temperature" << endl;

    // Test 8：手動觸發異常
    started = device.start();
    assert(started);

    device.Trigger_error();
    device.simulate();

    assert(device.getState() == status::ERROR);
    assert(getActual() == 0);
    cout << "[PASS] Manual Error" << endl;

    cout << "===== ALL TESTS PASSED =====" << endl;
}

int main() {

    Motor motor(9001, "TestMotor", 3000);
    Camera camera(9002, "TestCamera", "1920x1080");

    testDevice(motor, [&]() {
        return motor.getActualRPM();
        });

    testDevice(camera, [&]() {
        return camera.getActualFPS();
        });

    return 0;
}