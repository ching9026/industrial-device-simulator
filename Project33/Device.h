#pragma once
#include <string>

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
	void show() const;



};