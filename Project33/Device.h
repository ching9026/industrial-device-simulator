#pragma once
#include <string>
#include <chrono>
#include "Logger.h"
enum status {
	IDLE,
	RUNNING,
	ERROR
};

class Device {

private:
	status state = status::IDLE;

	//本次開始運轉的時間點
	std::chrono::steady_clock::time_point startTime;

	//儲存之前已經累積的運轉時間
	std::chrono::steady_clock::duration totalRunTime{};

protected:
	//因為未來 Motor 和 Camera 可能也會需要記錄自己的事件，所以 protected 比較適合
	void logevent(LogLevel level, const std::string& message) const;


public:
	int id;
	std::string name;
	Device(int i, std::string n);

	virtual ~Device() = default;

	void Trigger_error(const std::string& reason = "手動觸發異常");
	void reset();
	virtual bool start();
	virtual void stop();
	void show_status() const;
	//因為看不到value(rpm,resolution)
	//void show() const;
	virtual void show() const;
	//pure vitrual function
	virtual std::string serialize() const = 0;

	status getState() const;

	double getTotalRunTime() const;

	virtual void simulate() = 0;

};