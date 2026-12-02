#pragma once
#include "Device.h"
#include <string>

class Motor : public Device {
private:
	int rpm;
public:
	Motor(int i, std::string n, int r);

	void setRPM(int r);
	void showRPM() const;
	bool start() override;
	std::string serialize() const override;


};

