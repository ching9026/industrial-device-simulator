#include <vector>
#include <memory>
#include <mutex>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>

#include "DeviceManager.h"
#include "Motor.h"
#include "Camera.h"
#include "Storage.h"
#include "Logger.h"
using namespace std;

const Device* DeviceManager::findDevice(int id) const {
	auto it = find_if(devices.begin(),devices.end(),[id](const unique_ptr<Device>& c) {
		 return c->getId() == id;
		}
	);

	if (it != devices.end()) return it->get();

	return nullptr;
}


Device* DeviceManager::findDevice(int id) {

	auto it = find_if(devices.begin(), devices.end(),
		[id](const unique_ptr<Device>& c) {
			return c->getId() == id;
		}
	);
	if (it != devices.end()) {
		return it->get();
	}
	return nullptr;
}


bool DeviceManager::startDevice(int id) {
	lock_guard<mutex> guard(deviceMutex);
	if (emergencyStopped) {
		writeLog(LogLevel::WARNING, "目前仍在緊急制動狀態");
		return false;
	}

	Device* target = findDevice(id);

	if (target == nullptr) {
		return false;
	}


	if (target->start()) {
		target->resumeAutoRecovery();
		return true;
	}
	
	return false;
}

void DeviceManager::stopDevice(int id) {
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}

	target->stop();
	target->cancelAutoRecovery();
}
void DeviceManager::resetDevice(int id) {
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}

	target->reset();
}
void DeviceManager::triggerError(int id) {

	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}

	target->triggerError();
	target->cancelAutoRecovery();
}

void DeviceManager::showDeviceStatus(int id) const {

	lock_guard<mutex> guard(deviceMutex);

	const Device* target = findDevice(id);

	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}

	target->showStatus();
}

bool DeviceManager::addDevice(unique_ptr<Device> newDevice){
	
	if (newDevice == nullptr) {
		return false;
	}
	int id = newDevice->getId();
	string name = newDevice->getName();

	{
		lock_guard<mutex> guard(deviceMutex);
		if (emergencyStopped) {
			writeLog(LogLevel::WARNING, "目前仍在緊急制動狀態");
			return false;
		}

		Device* target = findDevice(id);

		if (target != nullptr) {
			cout << "id已存在" << endl;
			writeLog(LogLevel::WARNING,
				"Device ID " + to_string(id) + " 已存在");
			return false;
		}

		devices.push_back(move(newDevice));
	}
	
	string log = "Device " + to_string(id) + " - " + name + " " + "新增成功";
	cout << "新增設備成功" << endl;
	writeLog(LogLevel::INFO, log);
	return true;
}

bool DeviceManager::deleteDevice(int id) {
	string name;

	{
		lock_guard<mutex> guard(deviceMutex);

		auto it = find_if(devices.begin(), devices.end(),
			[id](const unique_ptr<Device>& c) {
				return c->getId() == id;
			}
		);

		if (it == devices.end()) {
			cout << "找不到設備" << endl;
			return false;
		}
	
		name = (*it)->getName();
		devices.erase(it);
	}
		cout << id << "刪除成功" << endl;
		writeLog(LogLevel::INFO, "Device " + to_string(id) + " - " + name + " 刪除成功");
	
		return true;

}

bool DeviceManager::sortDevices(SortOrder order) {

	lock_guard<mutex> guard(deviceMutex);

	switch (order) {

	case SortOrder::ID_ASC:
		sort(devices.begin(), devices.end(), 
			[](const unique_ptr<Device>& a, 
			   const unique_ptr<Device>& b) {
				return a->getId() < b->getId();
			});
		break;
	case SortOrder::ID_DESC:
		sort(devices.begin(), devices.end(), 
			[](const unique_ptr<Device>& a, 
			   const unique_ptr<Device>& b) {
				return a->getId() > b->getId();
			});
		break;

	case SortOrder::NAME_ASC:
		sort(devices.begin(), devices.end(), 
			[](const unique_ptr<Device>& a,
			   const unique_ptr<Device>& b) {
				return (a->getName()) < (b->getName());
			});
		break;
	case SortOrder::NAME_DESC:
		sort(devices.begin(), devices.end(), 
			[](const unique_ptr<Device>& a,
			   const unique_ptr<Device>& b) {
				return (a->getName()) > (b->getName());
			});
		break;
	default:
		cout << "不合法的選項" << endl;
		return false;
	}

	return true;
}

bool DeviceManager::updateMotorRPM(int id, int rpm) {
	string log;
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) return false;

	Motor* motor = dynamic_cast<Motor*> (target);

	if (motor == nullptr) return false;

	if (!motor->setRPM(rpm)) {
		log = "Device " + to_string(id)
			+ " - " + target->getName()
			+ " RPM 參數不合法: " + to_string(rpm);
		writeLog(LogLevel::WARNING, log);
		return false;
	}


	log = "Device " + to_string(id)
		+ " - " + target->getName()
		+ " RPM 修改為 : " + to_string(rpm);
	writeLog(LogLevel::INFO, log);
	return true;

}

bool DeviceManager::updateCameraResolution(int id, const std::string& resolution) {

	string log;
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) return false;

	Camera* camera = dynamic_cast<Camera*> (target);

	if (camera == nullptr) return false;

	if (!camera->setResolution(resolution) ) {
		log = "Device " + to_string(id)
			+ " - " + target->getName()
			+ " 解析度參數不合法: " + resolution;
		writeLog(LogLevel::WARNING, log);
		return false;
	}


	log = "Device " + to_string(id)
		+ " - " + target->getName()
		+ " 解析度修改為 : " + resolution;
	writeLog(LogLevel::INFO, log);
	return true;

}

void DeviceManager::showDevices() const{
	lock_guard<mutex> guard(deviceMutex);

	cout << "\nSystem Status: "
		<< (emergencyStopped ? "EMERGENCY STOP" : "NORMAL")
		<< endl;

	cout << "所有的設備" << endl;

	cout << left
		<< setw(8) << "ID"
		<< setw(22) << "Name"
		<< setw(15) << "Target"
		<< setw(15) << "Actual"
		<< setw(12) << "Temp"
		<< setw(14) << "Runtime(s)"
		<< setw(12) << "Fault"
		<< setw(14) << "Recovery"
		<< setw(10) << "Retry"
		<< setw(15) << "Maintenance"
		<< "Status" << endl;

	cout << string(132, '-') << endl;

	for (const auto& c : devices) {

		c->show();

		// 運轉時間
		stringstream ss;
		ss << fixed << setprecision(2)
			<< c->getTotalRunTime() << " s";

		// 重試次數
		string retry = to_string(c->getRetryCount())
			+ "/"
			+ to_string(c->getMaxRetries());

		string maintenance = c->isMaintenanceRequired()
			? "REQUIRED"
			: "NORMAL";

		cout << left
			<< setw(14) << ss.str()
			<< setw(12) << c->getFaultTypeString()
			<< setw(14) << c->getRecoveryStatusString()
			<< setw(10) << retry
			<< setw(15) << maintenance;
			
		c->showStatus();
	}
}

void DeviceManager::simulateAll() {
	lock_guard<mutex> guard(deviceMutex);

	for (const auto& c : devices) {
		c->simulate();
		if (!emergencyStopped) {
			c->tryAutoRecover();
		}
		
		c->checkMaintenance();
	}
}

DeviceStatistics DeviceManager::getStatistics() const {

	DeviceStatistics stats;

	{
		lock_guard<mutex> guard(deviceMutex);

		stats.totalCount = devices.size();

		for (const auto& c : devices) {
			switch (c->getState()) {
			case IDLE:
				stats.idleCount++;
				break;
			case RUNNING:
				stats.runningCount++;
				break;
			case ERROR:
				stats.errorCount++;
				break;
			}
		}
	}

	return stats;
}

void DeviceManager::load() {
	lock_guard<mutex> guard(deviceMutex);
	loadDevices(devices);
}

void DeviceManager::save() const {
	lock_guard<mutex> guard(deviceMutex);
	saveDevices(devices);
}

DeviceType DeviceManager::getDeviceType(int id) const{
	lock_guard<mutex> guard(deviceMutex);

	const Device* target = findDevice(id);
	
	if (target == nullptr) return DeviceType::NOT_FOUND;

	const Motor* motor = dynamic_cast<const Motor*> (target);
	if (motor != nullptr) return DeviceType::MOTOR;
	const Camera* camera = dynamic_cast<const Camera*> (target);
	if (camera != nullptr) return DeviceType::CAMERA;

	return DeviceType::UNKNOWN;

}

bool DeviceManager::setAutoRecoveryEnabled(int id, bool enabled) {
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) return false;

	target->setAutoRecoveryEnabled(enabled);

	return true;
}

bool DeviceManager::resetDeviceRetryCount(int id) {
	lock_guard<mutex> guard(deviceMutex);

	Device* target = findDevice(id);

	if (target == nullptr) return false;

	target->resetRetryCount();
	return true;
}

bool DeviceManager::activateEmergencyStop() {
	lock_guard<mutex> guard(deviceMutex);

	if (emergencyStopped) return false;

	emergencyStopped = true;
	for (const auto& c : devices) {
		if (c->getState() == status::RUNNING) {
			c->stop();
		}
		c->cancelAutoRecovery();
	}
	writeLog(LogLevel::WARNING, "已啟用緊急停止");
	return true;
}

bool DeviceManager::releaseEmergencyStop() {
	lock_guard<mutex> guard(deviceMutex);

	if (!emergencyStopped) return false;

	emergencyStopped = false;

	writeLog(LogLevel::INFO, "目前將緊急停止取消");
	return true;
}

bool DeviceManager::isEmergencyStopActive() const {
	lock_guard<mutex> guard(deviceMutex);
	return emergencyStopped;

}

void DeviceManager::showDeviceHealth(int id) const {
	lock_guard<mutex> guard(deviceMutex);

	const Device* target = findDevice(id);
	if (target == nullptr) {
		cout << "找不到設備" << endl;
		return;
	}
	
	FaultStatistics stats = target->getFaultStatistics();

	cout << "\n========== Device Health ==========" << endl;

	cout << left
		<< setw(24) << "Device ID" << ": " << target->getId() << endl
		<< setw(24) << "Device Name" << ": " << target->getName() << endl;

	cout << string(45, '-') << endl;

	cout << left
		<< setw(24) << "Total Faults" << ": " << stats.totalFaultCount << endl
		<< setw(24) << "Overheat Faults" << ": " << stats.overheatCount << endl
		<< setw(24) << "Manual Faults" << ": " << stats.manualFaultCount << endl
		<< setw(24) << "Recovery Success" << ": " << stats.recoverySuccessCount << endl
		<< setw(24) << "Recovery Failure" << ": " << stats.recoveryFailureCount << endl;

	cout << string(45, '-') << endl;

	cout << setw(24) << "Maintenance Status" << ": "
		<< (target->isMaintenanceRequired()
			? "REQUIRED"
			: "NORMAL")
		<< endl;

	cout << string(45, '=') << endl;

}