#pragma once
#include <string>
#include <chrono>
#include "Logger.h"
enum status {
	IDLE,
	RUNNING,
	ERROR
};

enum class FaultType {
	NONE,
	OVERHEAT,
	MANUAL
};

struct RecoveryPolicy {
	bool enabled = false;
	int maxRetries = 3;
	int retryIntervalSeconds = 10;
};

struct FaultStatistics {
	int totalFaultCount = 0;
	int overheatCount = 0;
	int manualFaultCount = 0;
	int recoverySuccessCount = 0;
	int recoveryFailureCount = 0;
};

struct MaintenancePolicy {
	double maxRunTimeSeconds = 120;
	int maxOverheatCount = 5;
	int maxRecoveryFailureCount = 3;
};

struct DeviceHistory {
	double totalRunTimeSeconds = 0.0;
	FaultStatistics faultStats;
	bool autoRecoveryEnabled = false;
};
class Device {

private:
	int id;
	std::string name;

	status state = status::IDLE;

	//本次開始運轉的時間點
	std::chrono::steady_clock::time_point startTime;
	
	std::chrono::steady_clock::time_point faultTime{};
	
	//儲存之前已經累積的運轉時間
	std::chrono::steady_clock::duration totalRunTime{};

	FaultType faultType = FaultType::NONE;

	RecoveryPolicy recoveryPolicy;
	int retryCount = 0;

	bool isCooldownComplete() const;

	bool retryExhaustedNotified = false;
	
	void checkRetryExhausted();

	bool recoveryCancelled = false;

	FaultStatistics faultStats;

	MaintenancePolicy maintenancePolicy;
	bool maintenanceNotified = false;

protected:
	//因為未來 Motor 和 Camera 可能也會需要記錄自己的事件，所以 protected 比較適合
	void logEvent(LogLevel level, const std::string& message) const;

	std::string serializeHistory() const;


public:

	Device(int i, std::string n);

	virtual ~Device() = default;

	void triggerError(
		FaultType type = FaultType::MANUAL,
		const std::string& reason = "手動觸發異常"
	);
	int getId() const;
	const std::string& getName() const;

	void reset();
	virtual bool start();
	virtual void stop();
	void showStatus() const;
	virtual void show() const;
	//pure vitrual function
	virtual std::string serialize() const = 0;

	status getState() const;

	double getTotalRunTime() const;

	virtual void simulate() = 0;

	FaultType getFaultType() const;

	void setAutoRecoveryEnabled(bool enabled);
	bool isAutoRecoveryEnabled() const;
	int getRetryCount() const;

	bool canAutoRecover() const;
	virtual bool isRecoveryConditionMet() const = 0;

	bool tryAutoRecover();

	void resetRetryCount();
	void cancelAutoRecovery();
	void resumeAutoRecovery();

	bool isRecoveryCancelled() const;
	int getMaxRetries() const;

	std::string getFaultTypeString() const;

	std::string getRecoveryStatusString() const;

	FaultStatistics getFaultStatistics() const;

	bool isMaintenanceRequired() const;
	
	void checkMaintenance();

	DeviceHistory getHistory() const;

	bool restoreHistory(const DeviceHistory& history);
};