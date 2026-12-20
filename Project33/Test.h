#pragma once
#include <string>

class TestRunner {
private:
    int passed = 0;
    int failed = 0;

public:
    void check(bool condition, const std::string& name);

    int getPassed() const;
    int getFailed() const;
    int getTotal() const;

    bool allPassed() const;

    void printSummary() const;
};

bool runDeviceTests();
bool runDeviceManagerTests();
bool runSimulationTests();
bool runRecoveryTests();
bool runMaintenanceTests();
bool runEmergencyStopTests();

bool runStorageTests();
bool runAllTests();