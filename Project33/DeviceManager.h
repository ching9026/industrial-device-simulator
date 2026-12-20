#pragma once
#include <vector>
#include <memory>
#include <mutex>

#include "Device.h"

enum class SortOrder {
	ID_ASC,
	ID_DESC,
	NAME_ASC,
	NAME_DESC
};
//使用 struct 回傳多個資料，.size() 回傳的是 size_t
struct DeviceStatistics {
	std::size_t totalCount = 0;
	std::size_t idleCount = 0;
	std::size_t runningCount = 0;
	std::size_t errorCount = 0;
};

enum class DeviceType {
	MOTOR,
	CAMERA,
	NOT_FOUND,
	UNKNOWN
};

class DeviceManager {
	private:

		std::vector<std::unique_ptr<Device>> devices;

		//普通的 deviceMutex 在 const Member Function 中會被視為 const，而上鎖需要修改 Mutex 的內部狀態。
		mutable std::mutex deviceMutex;

		bool emergencyStopped = false;

		Device* findDevice(int id);

		const Device* findDevice(int id) const;
	public:
		//讓編譯器產生預設建構子
		DeviceManager() = default;

		
		bool startDevice(int id);
		void stopDevice(int id);
		void resetDevice(int id);
		void triggerError(int id);
		void showDeviceStatus(int id) const;

		bool addDevice(std::unique_ptr<Device> newDevice);
		bool deleteDevice(int id);
		bool sortDevices(SortOrder order);

		bool updateMotorRPM(int id, int rpm);
		bool updateCameraResolution(int id, const std::string& resolution);

		void showDevices() const;

		void simulateAll();

		DeviceStatistics getStatistics() const;

		void load();
		void save() const;

		DeviceType getDeviceType(int id) const;

		bool setAutoRecoveryEnabled(int id, bool enabled);
		bool resetDeviceRetryCount(int id);

		bool activateEmergencyStop();
		bool releaseEmergencyStop();
		bool isEmergencyStopActive() const;

		void showDeviceHealth(int id) const;
};