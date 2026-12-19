#include "Device.h"
#include <iostream>
#include <iomanip>
#include <string>


using namespace std;


Device::Device(int i, string n) : id(i), name(n) {}

void Device::Trigger_error(FaultType type,const string& reason) {
	
	if (state == status::RUNNING) {
		state = status::ERROR;
		faultType = type;


		faultStats.totalFaultCount++;
		if (type == FaultType::OVERHEAT) {
			faultStats.overheatCount++;
		}
		else if (type == FaultType::MANUAL) {
			faultStats.manualFaultCount++;
		}

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		// 記錄最近一次成功觸發異常的時間點
		faultTime = endTime;
		totalRunTime += elapsed;

		

		logevent(LogLevel::ERROR, "機台發生異常，原因: " + reason);
	}
	else {
		logevent(LogLevel::WARNING, "因為不是在RUNNING，所以目前不會出現異常狀態");
	}

}

void Device::reset() {
	
	if (state == status::IDLE) {
		logevent(LogLevel::WARNING, "目前正在idle，不須再次reset");
	}
	else if (state == status::ERROR) {
		state = status::IDLE;
		faultType = FaultType::NONE;
		logevent(LogLevel::INFO, "機台重置成功");
	}
	else {
		logevent(LogLevel::WARNING, "可以RUNNING代表不須reset");
	}

}

bool Device::start() {
	
	if (state == status::ERROR) {
		logevent(LogLevel::WARNING, "機台發生異常，無法啟動，請先 Reset");
		return false;
	}
	else if (state == status::RUNNING) {

		logevent(LogLevel::WARNING, "目前正在RUNNING，不須再次start");
		return false;
	}
	else {
		startTime = chrono::steady_clock::now();
		state = status::RUNNING;
		logevent(LogLevel::INFO, "開始運轉");
		return true;
	}
}
void Device::stop() {
	
	if (state == status::ERROR) {
		logevent(LogLevel::WARNING, "機台發生異常，無法執行停止操作，請先 Reset");
	}
	else if (state == status::RUNNING) {
		state = status::IDLE;

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		totalRunTime += elapsed;

		logevent(LogLevel::INFO, "暫時停止");
	}
	else {
		logevent(LogLevel::WARNING, "目前就正在IDLE");
	}

}
void Device::show_status() const { //代表此成員函式不能修改物件的一般成員變數
	switch (state) {
	case status::IDLE:
		cout << "目前狀態: IDLE" << endl;

		break;
	case status::RUNNING:
		cout << "目前狀態: RUNNING" << endl;

		break;
	case status::ERROR:
		cout << "目前狀態: ERROR" << endl;
		break;
	}
}

void Device::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	cout << left << setw(8) << id
		<< setw(22) << name;
}

void Device::logevent (LogLevel level, const string& message) const {
	string log = "Device " + to_string(id) + " - " + name + " " + message;
	cout << log << endl;
	writeLog(level, log);
}

status Device::getState() const {
	return state;
}

double Device::getTotalRunTime() const {

	auto total = totalRunTime;

	if (state == status::RUNNING) {

		auto endTime = chrono::steady_clock::now();
		auto elapsed = endTime - startTime;

		total += elapsed;


	}
	return chrono::duration<double>(total).count();
}

FaultType Device::getFaultType() const {

	return faultType;

}

void Device::setAutoRecoveryEnabled(bool enabled) {

	recoveryPolicy.enabled = enabled;
}

bool Device::isAutoRecoveryEnabled() const {
	
	return recoveryPolicy.enabled;
}

int Device::getRetryCount() const {

	return retryCount;
}

bool Device::canAutoRecover() const {

	return recoveryPolicy.maxRetries > retryCount &&
		recoveryPolicy.enabled &&
		state == status::ERROR &&
		faultType == FaultType::OVERHEAT&&
		isCooldownComplete()&&
		isRecoveryConditionMet()&&
		!recoveryCancelled;
}

bool Device::isCooldownComplete() const {

	auto now = chrono::steady_clock::now();
	auto elapsed = now - faultTime;

	auto seconds = chrono::duration_cast<chrono::seconds>(elapsed).count();

	return seconds >= recoveryPolicy.retryIntervalSeconds;

}

bool Device::tryAutoRecover() {

	if (!canAutoRecover()) {

		checkRetryExhausted();
		return false;
	}
	retryCount++;
	auto type = faultType;
	logevent(LogLevel::INFO, "正在嘗試自動恢復");

	reset();
	
	if (start()) {
		faultStats.recoverySuccessCount++;
		logevent(LogLevel::INFO, "自動恢復成功");
		return true;
	}

	//啟動不成功->原本的異常資訊已消失 回到IDLE 
	//不需要再增加 totalFaultCount，因為這仍然是同一次異常(ERROR)
	state = status::ERROR;
	faultStats.recoveryFailureCount++;
	faultType = type;

	// 更新異常時間，重新計算等待時間
	faultTime = chrono::steady_clock::now();

	logevent(LogLevel::WARNING, "自動恢復失敗");

	checkRetryExhausted();

	return false;
}

void Device::resetRetryCount() {

	retryCount = 0;
	retryExhaustedNotified = false;
	logevent(LogLevel::INFO, "重試次數目前歸零");

}

void Device::checkRetryExhausted() {

	/*
	等價於
	if (!recoveryPolicy.enabled ||
		state != status::ERROR ||
		faultType != FaultType::OVERHEAT ||
		retryCount < recoveryPolicy.maxRetries ||
		retryExhaustedNotified) 
	*/


	if (recoveryPolicy.enabled &&
		state == status::ERROR &&
		faultType == FaultType::OVERHEAT &&
		retryCount >= recoveryPolicy.maxRetries &&
		!retryExhaustedNotified) 
	{
		logevent(LogLevel::WARNING, "重試次數已達最大");
		retryExhaustedNotified = true;
	}
		
	
}


void Device::cancelAutoRecovery() {

	recoveryCancelled = true;
	logevent(LogLevel::INFO, "取消自動恢復");

}

void Device::resumeAutoRecovery() {
	recoveryCancelled = false;
	logevent(LogLevel::INFO, "已解除自動恢復取消狀態");
}

bool Device::isRecoveryCancelled() const {

	return recoveryCancelled;
	

}

int Device::getMaxRetries() const {

	return recoveryPolicy.maxRetries;

}

string Device::getFaultTypeString() const {

	switch (faultType) {
	case FaultType::MANUAL:
		return "MANUAL";
	case FaultType::NONE:
		return "NONE";
	case FaultType::OVERHEAT:
		return "OVERHEAT";
	default:
		return "UNKNOWN";
	}
}

string Device::getRecoveryStatusString() const {


	if (!recoveryPolicy.enabled) return "OFF";

	if (recoveryCancelled) return "CANCELLED";

	return "ON";

}

FaultStatistics Device::getFaultStatistics() const {

	return faultStats;
}

bool Device::isMaintenanceRequired() const {

	return getTotalRunTime() >= maintenancePolicy.maxRunTimeSeconds ||
		faultStats.overheatCount >= maintenancePolicy.maxOverheatCount ||
		faultStats.recoveryFailureCount >= maintenancePolicy.maxRecoveryFailureCount;
}

void Device::checkMaintenance() {

	if (!isMaintenanceRequired() || maintenanceNotified) return;

	logevent(LogLevel::WARNING, "設備需要維護");

	maintenanceNotified = true;

}