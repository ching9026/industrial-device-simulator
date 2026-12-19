#include <iostream>
#include <sstream>
#include <memory>
#include "DeviceManager.h"
#include "Motor.h"

using namespace std;

int main() {
    DeviceManager manager;

    manager.addDevice(
        make_unique<Motor>(9001, "TestMotor", 3000));

    auto testStatus = [&](const string& expected) {
        stringstream ss;

        auto* original = cout.rdbuf(ss.rdbuf());

        manager.showDevices();

        cout.rdbuf(original);

        // 顯示實際擷取到的內容
        cout << ss.str() << endl;

        if (ss.str().find(expected) != string::npos) {
            cout << "[PASS] " << expected << endl;
        }
        else {
            cout << "[FAIL] " << expected << endl;
        }
        };

    manager.activateEmergencyStop();

    testStatus("System Status: EMERGENCY STOP");

    manager.releaseEmergencyStop();

    testStatus("System Status: NORMAL");

    return 0;
}