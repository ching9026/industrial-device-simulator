#pragma once
#include <string>

//GET
void getDevicesFromServer();

//POST
void addDeviceToServer(int id, const std::string& name, int rpm);