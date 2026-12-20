#include "Test.h"
#include "Storage.h"
#include "Motor.h"
#include "Camera.h"
#include "DeviceManager.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include <filesystem>
#include <chrono>
#include <thread>
using namespace std;

bool runStorageTests() {
    TestRunner runner;

    auto check = [&](bool condition, const string& name) {
            runner.check(condition, name);
        };

    cout << "\n========== Storage Tests ==========\n";

    // 建立獨立的測試資料夾
    namespace fs = std::filesystem;

    string folder = "storage_test_" +
        to_string(chrono::steady_clock::now()
            .time_since_epoch().count());

    if (!fs::create_directory(folder)) {
        cout << "無法建立測試資料夾" << endl;
        return false;
    }

    string inputFile = folder + "/input.txt";
    string outputFile = folder + "/output.txt";

    vector<unique_ptr<Device>> devices;

    // =====================================
    // Test Group 1：舊版格式相容性
    // =====================================

    cout << "\n--- Legacy Format Tests ---\n";

    {
        ofstream file(inputFile);

        if (!file) return false;

        file << "Motor,101,OldMotor,3000\n";
        file << "Camera,102,OldCamera,1920x1080\n";
    }

    loadDevices(devices, inputFile);

    check(devices.size() == 2,
        "Load legacy format");

    check(devices.size() == 2 &&
        devices[0] &&
        dynamic_cast<Motor*>(devices[0].get()) != nullptr &&
        devices[0]->getId() == 101,
        "Legacy Motor");

    check(devices.size() == 2 &&
        devices[1] &&
        dynamic_cast<Camera*>(devices[1].get()) != nullptr &&
        devices[1]->getId() == 102,
        "Legacy Camera");

    check(devices.size() == 2 &&
        devices[0] &&
        devices[0]->getTotalRunTime() == 0.0 &&
        devices[0]->getFaultStatistics().totalFaultCount == 0 &&
        !devices[0]->isAutoRecoveryEnabled(),
        "Legacy default history");

    devices.clear();

    // =====================================
    // Test Group 2：新版格式與歷史資料
    // =====================================

    cout << "\n--- History Restoration Tests ---\n";

    {
        ofstream file(inputFile);

        if (!file) return false;

        file << "Motor,201,NewMotor,4500,150.5,6,5,1,3,1,1\n";
        file << "Camera,202,NewCamera,3840x2160,80.5,2,2,0,1,0,0\n";
    }

    loadDevices(devices, inputFile);

    check(devices.size() == 2,
        "Load extended format");

    if (devices.size() != 2 ||
        !devices[0] || !devices[1]) {

        cout << "新版資料載入失敗，停止後續測試" << endl;
        return false;
    }

    DeviceHistory motorHistory = devices[0]->getHistory();
    DeviceHistory cameraHistory = devices[1]->getHistory();

    check(abs(motorHistory.totalRunTimeSeconds - 150.5) < 0.001,
        "Restore Motor runtime");

    check(motorHistory.faultStats.totalFaultCount == 6 &&
        motorHistory.faultStats.overheatCount == 5 &&
        motorHistory.faultStats.manualFaultCount == 1,
        "Restore fault statistics");

    check(motorHistory.faultStats.recoverySuccessCount == 3 &&
        motorHistory.faultStats.recoveryFailureCount == 1,
        "Restore recovery statistics");

    check(motorHistory.autoRecoveryEnabled &&
        !cameraHistory.autoRecoveryEnabled,
        "Restore auto recovery setting");

    check(devices[0]->isMaintenanceRequired() &&
        !devices[1]->isMaintenanceRequired(),
        "Restore maintenance requirement");

    check(devices[0]->getState() == status::IDLE &&
        devices[1]->getState() == status::IDLE,
        "Restored devices remain IDLE");

    // =====================================
    // Test Group 3：不合法資料
    // =====================================

    cout << "\n--- Invalid Data Tests ---\n";

    auto testInvalid = [&](const string& data,
        const string& testName) {

            vector<unique_ptr<Device>> tempDevices;

            {
                ofstream file(inputFile);

                if (!file) {
                    check(false, testName);
                    return;
                }

                file << data << '\n';

                // 加入一筆合法資料，確認錯誤後仍能繼續讀取
                file << "Motor,9999,ValidMotor,1000\n";

                if (!file) {
                    check(false, testName);
                    return;
                }
            }

            loadDevices(tempDevices, inputFile);

            check(tempDevices.size() == 1 &&
                tempDevices[0] &&
                tempDevices[0]->getId() == 9999,
                testName);
        };

    testInvalid(
        "Motor,301,InvalidMotor,3000,100",
        "Reject invalid field count");

    testInvalid(
        "Motor,302,InvalidMotor,-3000",
        "Reject negative RPM");

    testInvalid(
        "Robot,303,InvalidRobot,3000",
        "Reject unknown device type");

    testInvalid(
        "Motor,304,InvalidMotor,3000,-50,1,1,0,0,0,1",
        "Reject negative runtime");

    testInvalid(
        "Motor,305,InvalidMotor,3000,100,1,1,0,0,0,2",
        "Reject invalid recovery flag");

    // =====================================
    // Test Group 4：Round-trip Test
    // =====================================

    cout << "\n--- Round-trip Tests ---\n";

    saveDevices(devices, outputFile);

    check(fs::exists(outputFile) &&
        fs::file_size(outputFile) > 0,
        "Save to custom filename");

    vector<unique_ptr<Device>> reloaded;

    loadDevices(reloaded, outputFile);

    check(reloaded.size() == devices.size(),
        "Reload device count");

    check(reloaded.size() == 2 &&
        reloaded[0] &&
        reloaded[0]->serialize() == devices[0]->serialize(),
        "Motor round-trip consistency");

    check(reloaded.size() == 2 &&
        reloaded[1] &&
        reloaded[1]->serialize() == devices[1]->serialize(),
        "Camera round-trip consistency");

    // =====================================
    // 清理測試檔案
    // =====================================

    fs::remove(inputFile);
    fs::remove(outputFile);
    fs::remove(folder);

    runner.printSummary();

    return runner.allPassed();
}

void TestRunner::check(bool condition, const string& name) {
    if (condition) {
        cout << "[PASS] " << name << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << name << endl;
        failed++;
    }
}

int TestRunner::getPassed() const {
    return passed;
}

int TestRunner::getFailed() const {
    return failed;
}

int TestRunner::getTotal() const {
    return passed + failed;
}

bool TestRunner::allPassed() const {
    return failed == 0 && getTotal() > 0;
}

void TestRunner::printSummary() const {
    cout << "\n================================\n";
    cout << "Passed: " << getPassed() << endl;
    cout << "Failed: " << getFailed() << endl;
    cout << "Total: " << getTotal() << endl;

    if (allPassed()) {
        cout << "Result: ALL TESTS PASSED" << endl;
    }
    else if (getTotal() == 0) {
        cout << "Result: NO TESTS EXECUTED" << endl;
    }
    else {
        cout << "Result: TESTS FAILED" << endl;
    }

    cout << "================================\n";
}

bool runDeviceTests() {
    TestRunner runner;

    cout << "\n========== Device Tests ==========\n";

    Motor motor(9001, "TestMotor", 3000);

    runner.check(motor.getId() == 9001,
        "Device ID");

    runner.check(motor.getName() == "TestMotor",
        "Device name");

    runner.check(motor.getState() == status::IDLE,
        "Initial state");

    runner.check(motor.getTotalRunTime() == 0,
        "Initial runtime");

    runner.check(motor.start(),
        "Start device");

    runner.check(motor.getState() == status::RUNNING,
        "Running state");

    runner.check(!motor.start(),
        "Reject repeated start");

    this_thread::sleep_for(chrono::milliseconds(100));

    motor.stop();

    runner.check(motor.getState() == status::IDLE,
        "Stop device");

    runner.check(motor.getTotalRunTime() > 0,
        "Runtime accumulation");

    double runtime = motor.getTotalRunTime();

    this_thread::sleep_for(chrono::milliseconds(100));

    runner.check(motor.getTotalRunTime() == runtime,
        "Stopped runtime remains unchanged");

    runner.printSummary();

    return runner.allPassed();
}

bool runDeviceManagerTests() {
    TestRunner runner;

    cout << "\n========== DeviceManager Tests ==========\n";

    DeviceManager manager;

    runner.check(manager.getStatistics().totalCount == 0,
        "Initial device count");

    runner.check(
        manager.addDevice(
            make_unique<Motor>(9001, "Motor", 3000)),
        "Add Motor");

    runner.check(
        manager.addDevice(
            make_unique<Camera>(9002, "Camera", "1920x1080")),
        "Add Camera");

    runner.check(
        !manager.addDevice(
            make_unique<Motor>(9001, "Duplicate", 1000)),
        "Reject duplicate ID");

    runner.check(!manager.addDevice(nullptr),
        "Reject nullptr");

    runner.check(manager.getStatistics().totalCount == 2,
        "Device count");

    runner.check(
        manager.getDeviceType(9001) == DeviceType::MOTOR,
        "Motor type");

    runner.check(
        manager.getDeviceType(9002) == DeviceType::CAMERA,
        "Camera type");

    runner.check(
        manager.getDeviceType(9999) == DeviceType::NOT_FOUND,
        "Unknown device ID");

    runner.check(manager.startDevice(9001),
        "Start Motor");

    runner.check(manager.getStatistics().runningCount == 1,
        "Running statistics");

    manager.stopDevice(9001);

    runner.check(manager.getStatistics().idleCount == 2,
        "Idle statistics");

    manager.startDevice(9002);
    manager.triggerError(9002);

    runner.check(manager.getStatistics().errorCount == 1,
        "Manual error");

    manager.resetDevice(9002);

    runner.check(manager.getStatistics().errorCount == 0,
        "Reset device");

    runner.check(manager.updateMotorRPM(9001, 4500),
        "Update RPM");

    runner.check(!manager.updateMotorRPM(9001, -100),
        "Reject negative RPM");

    runner.check(!manager.updateMotorRPM(9002, 3000),
        "Reject incorrect Motor type");

    runner.check(
        manager.updateCameraResolution(9002, "3840x2160"),
        "Update resolution");

    runner.check(
        !manager.updateCameraResolution(9002, ""),
        "Reject empty resolution");

    runner.check(manager.sortDevices(SortOrder::ID_ASC),
        "Accept ID ascending sort");

    runner.check(manager.sortDevices(SortOrder::ID_DESC),
        "Accept ID descending sort");

    runner.check(manager.sortDevices(SortOrder::NAME_ASC),
        "Accept name ascending sort");

    runner.check(manager.sortDevices(SortOrder::NAME_DESC),
        "Accept name descending sort");

    runner.check(manager.deleteDevice(9001),
        "Delete device");

    runner.check(!manager.deleteDevice(9001),
        "Reject repeated deletion");

    runner.check(manager.getStatistics().totalCount == 1,
        "Remaining device count");

    runner.printSummary();

    return runner.allPassed();
}

bool runSimulationTests() {
    TestRunner runner;

    cout << "\n========== Simulation Tests ==========\n";

    Motor motor(9001, "TestMotor", 3000);
    Camera camera(9002, "TestCamera", "1920x1080");

    runner.check(motor.getActualRPM() == 0,
        "Initial RPM");

    runner.check(camera.getActualFPS() == 0,
        "Initial FPS");

    motor.start();
    camera.start();

    motor.simulate();
    camera.simulate();

    runner.check(
        motor.getActualRPM() >= 2950 &&
        motor.getActualRPM() <= 3050,
        "RPM simulation range");

    runner.check(
        camera.getActualFPS() >= 28.0 &&
        camera.getActualFPS() <= 32.0,
        "FPS simulation range");

    runner.check(motor.getTemperature() > 30.0,
        "Motor heating");

    runner.check(camera.getTemperature() > 30.0,
        "Camera heating");

    for (int i = 0; i < 1000 &&
        motor.getState() == status::RUNNING; i++) {
        motor.simulate();
    }

    for (int i = 0; i < 1000 &&
        camera.getState() == status::RUNNING; i++) {
        camera.simulate();
    }

    runner.check(motor.getState() == status::ERROR,
        "Motor overheat");

    runner.check(camera.getState() == status::ERROR,
        "Camera overheat");

    runner.check(motor.getFaultType() == FaultType::OVERHEAT,
        "Motor fault type");

    runner.check(camera.getFaultType() == FaultType::OVERHEAT,
        "Camera fault type");

    runner.check(motor.getActualRPM() == 0,
        "RPM stops after overheat");

    runner.check(camera.getActualFPS() == 0,
        "FPS stops after overheat");

    double motorTemp = motor.getTemperature();
    double cameraTemp = camera.getTemperature();

    motor.simulate();
    camera.simulate();

    runner.check(motor.getTemperature() < motorTemp,
        "Motor cooling");

    runner.check(camera.getTemperature() < cameraTemp,
        "Camera cooling");

    for (int i = 0; i < 1000; i++) {
        motor.simulate();
        camera.simulate();
    }

    runner.check(abs(motor.getTemperature() - 30.0) < 0.001,
        "Motor minimum temperature");

    runner.check(abs(camera.getTemperature() - 30.0) < 0.001,
        "Camera minimum temperature");

    runner.printSummary();

    return runner.allPassed();
}

bool runRecoveryTests() {
    TestRunner runner;

    cout << "\n========== Recovery Tests ==========\n";

    Motor motor(9001, "RecoveryMotor", 3000);

    runner.check(!motor.isAutoRecoveryEnabled(),
        "Recovery disabled by default");

    runner.check(motor.getRetryCount() == 0,
        "Initial retry count");

    motor.setAutoRecoveryEnabled(true);

    runner.check(motor.isAutoRecoveryEnabled(),
        "Enable auto recovery");

    runner.check(!motor.canAutoRecover(),
        "IDLE cannot recover");

    motor.start();

    for (int i = 0; i < 1000 &&
        motor.getState() == status::RUNNING; i++) {
        motor.simulate();
    }

    runner.check(motor.getState() == status::ERROR,
        "Overheat detected");

    runner.check(!motor.tryAutoRecover(),
        "Reject premature recovery");

    runner.check(motor.getRetryCount() == 0,
        "Blocked recovery consumes no retry");

    for (int i = 0; i < 1000; i++) {
        motor.simulate();
    }

    cout << "Waiting for cooldown..." << endl;

    this_thread::sleep_for(chrono::seconds(11));

    runner.check(motor.canAutoRecover(),
        "Recovery conditions satisfied");

    motor.cancelAutoRecovery();

    runner.check(!motor.canAutoRecover(),
        "Cancelled recovery blocked");

    motor.resumeAutoRecovery();

    runner.check(motor.canAutoRecover(),
        "Resume recovery");

    runner.check(motor.tryAutoRecover(),
        "Automatic recovery succeeds");

    runner.check(motor.getState() == status::RUNNING,
        "Return to RUNNING");

    runner.check(motor.getFaultType() == FaultType::NONE,
        "Clear fault type");

    runner.check(motor.getRetryCount() == 1,
        "Retry count increases");

    runner.check(
        motor.getFaultStatistics().recoverySuccessCount == 1,
        "Recovery success statistics");

    motor.resetRetryCount();

    runner.check(motor.getRetryCount() == 0,
        "Reset retry count");

    runner.printSummary();

    return runner.allPassed();
}

bool runMaintenanceTests() {
    TestRunner runner;

    cout << "\n========== Maintenance Tests ==========\n";

    Motor motor(9001, "MaintenanceMotor", 3000);

    runner.check(!motor.isMaintenanceRequired(),
        "Initial maintenance state");

    DeviceHistory history{};

    history.totalRunTimeSeconds = 119.0;

    runner.check(motor.restoreHistory(history),
        "Restore runtime history");

    runner.check(!motor.isMaintenanceRequired(),
        "Below runtime threshold");

    history.totalRunTimeSeconds = 120.0;

    runner.check(
        motor.restoreHistory(history) &&
        motor.isMaintenanceRequired(),
        "Runtime threshold reached");

    history = DeviceHistory{};

    history.faultStats.totalFaultCount = 4;
    history.faultStats.overheatCount = 4;

    runner.check(
        motor.restoreHistory(history) &&
        !motor.isMaintenanceRequired(),
        "Below overheat threshold");

    history.faultStats.totalFaultCount = 5;
    history.faultStats.overheatCount = 5;

    runner.check(
        motor.restoreHistory(history) &&
        motor.isMaintenanceRequired(),
        "Overheat threshold reached");

    history = DeviceHistory{};

    history.faultStats.totalFaultCount = 1;
    history.faultStats.overheatCount = 1;
    history.faultStats.recoveryFailureCount = 2;

    runner.check(
        motor.restoreHistory(history) &&
        !motor.isMaintenanceRequired(),
        "Below recovery failure threshold");

    history.faultStats.recoveryFailureCount = 3;

    runner.check(
        motor.restoreHistory(history) &&
        motor.isMaintenanceRequired(),
        "Recovery failure threshold reached");

    motor.resetRetryCount();

    runner.check(motor.isMaintenanceRequired(),
        "Retry reset preserves maintenance");

    history.totalRunTimeSeconds = -100;

    runner.check(!motor.restoreHistory(history),
        "Reject negative runtime");

    runner.check(motor.isMaintenanceRequired(),
        "Invalid history preserves existing data");

    runner.printSummary();

    return runner.allPassed();
}

bool runEmergencyStopTests() {
    TestRunner runner;

    cout << "\n========== Emergency Stop Tests ==========\n";

    DeviceManager manager;

    runner.check(!manager.isEmergencyStopActive(),
        "Initial emergency stop state");

    manager.addDevice(
        make_unique<Motor>(9001, "Motor", 3000));

    manager.addDevice(
        make_unique<Camera>(9002, "Camera", "1920x1080"));

    manager.startDevice(9001);
    manager.startDevice(9002);

    runner.check(manager.getStatistics().runningCount == 2,
        "Initial running devices");

    runner.check(manager.activateEmergencyStop(),
        "Activate emergency stop");

    runner.check(manager.isEmergencyStopActive(),
        "Emergency stop active");

    runner.check(manager.getStatistics().runningCount == 0,
        "All devices stopped");

    runner.check(manager.getStatistics().idleCount == 2,
        "Devices return to IDLE");

    runner.check(!manager.activateEmergencyStop(),
        "Reject repeated emergency stop");

    runner.check(!manager.startDevice(9001),
        "Block manual start");

    runner.check(
        !manager.addDevice(
            make_unique<Motor>(9003, "BlockedMotor", 1000)),
        "Block device addition");

    manager.simulateAll();

    runner.check(manager.getStatistics().runningCount == 0,
        "Simulation does not restart stopped devices");

    runner.check(manager.releaseEmergencyStop(),
        "Release emergency stop");

    runner.check(!manager.isEmergencyStopActive(),
        "Return to normal system state");

    runner.check(!manager.releaseEmergencyStop(),
        "Reject repeated release");

    runner.check(manager.getStatistics().runningCount == 0,
        "Release does not restart devices");

    runner.check(manager.startDevice(9001),
        "Allow manual restart");

    runner.printSummary();

    return runner.allPassed();
}

bool runAllTests() {

    int passedGroups = 0;
    int failedGroups = 0;

    auto runGroup = [&](bool result) {
        if (result) {
            passedGroups++;
        }
        else {
            failedGroups++;
        }
        };

    cout << "\n========================================\n";
    cout << "   DEVICE MANAGEMENT REGRESSION TESTS\n";
    cout << "========================================\n";

    auto startTime = chrono::steady_clock::now();

    runGroup(runDeviceTests());
    runGroup(runDeviceManagerTests());
    runGroup(runSimulationTests());
    runGroup(runRecoveryTests());
    runGroup(runMaintenanceTests());
    runGroup(runEmergencyStopTests());
    runGroup(runStorageTests());

    auto endTime = chrono::steady_clock::now();

    double elapsed =
        chrono::duration<double>(endTime - startTime).count();

    cout << "\n========================================\n";
    cout << "          FINAL TEST REPORT\n";
    cout << "========================================\n";

    cout << "Passed Groups : " << passedGroups << endl;
    cout << "Failed Groups : " << failedGroups << endl;
    cout << "Total Groups  : "
        << passedGroups + failedGroups << endl;

    cout << "Execution Time: " << elapsed << " seconds" << endl;

    if (failedGroups == 0 && passedGroups > 0) {
        cout << "\nALL REGRESSION TESTS PASSED\n";
    }
    else {
        cout << "\nREGRESSION TESTS FAILED\n";
    }

    cout << "========================================\n";

    return failedGroups == 0 && passedGroups > 0;
}