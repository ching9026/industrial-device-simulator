#pragma once
#include "Device.h"
#include <string>
#include <random>
class Motor : public Device {
private:
	int rpm;
	int actualRPM = 0;
	double temperature = 30.0;
	const double maxTemperature = 80.0;
	const double minTemperature = 30.0;
	const double coolingRate = 1.0;
	const double restartTemperature = 60.0;

	std::mt19937 gen{ 42 };
	std::uniform_int_distribution<int> dist{ -50, 50 };
	std::uniform_real_distribution<double> temp{0.5, 1.5};

public:
	Motor(int i, std::string n, int r);

	bool setRPM(int r);
	void showRPM() const;
	bool start() override;
	std::string serialize() const override;
	void show() const override;

	int getActualRPM() const;
	double getTemperature() const;

	void simulate() override;

	bool isRecoveryConditionMet() const override;


};