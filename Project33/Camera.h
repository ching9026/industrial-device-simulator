#pragma once
#include "Device.h"
#include <string>

class Camera :public Device {
private:
	std::string resolution;
public:
	Camera(int i, std::string n, std::string s);

	bool setResolution(const std::string& c);
	void capture() const;
	bool start() override;
	std::string serialize() const override;
	void show() const override;
};