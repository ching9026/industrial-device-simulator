#pragma once
#include <string>
#include "Logger.h"
enum status {
	IDLE,
	RUNNING,
	ERROR
};

class Device {

private:
	status state = status::IDLE;

public:
	int id;
	std::string name;
	Device(int i, std::string n);

	virtual ~Device() = default;

	void Trigger_error();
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


protected:
	//因為未來 Motor 和 Camera 可能也會需要記錄自己的事件，所以 protected 比較適合
	void logevent(LogLevel level, const std::string& message) const;

};