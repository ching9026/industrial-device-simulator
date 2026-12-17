#pragma once
#include "Device.h"
#include <string>
#include <random>
class Camera :public Device {
private:
	std::string resolution;
	double baseFPS = 30.0;
	double actualFPS= 0.0;
	double temperature= 30.0;
	double maxTemperature = 80.0;
	const double minTemperature = 30.0;
	const double coolingRate = 0.5;
	const double restartTemperature = 60.0;

	std::mt19937 gen{ 42 };
	std::uniform_real_distribution<double> fpsDist{ -2.0, 2.0 };
	std::uniform_real_distribution<double> tempDist{ 0.1, 0.5 };
public:
	Camera(int i, std::string n, std::string s);

	bool setResolution(const std::string& c);
	void capture() const;
	bool start() override;
	std::string serialize() const override;
	void show() const override;

	double getActualFPS() const;
	double getTemperature() const;

	void simulate() override ;

	bool isRecoveryConditionMet() const override;
};