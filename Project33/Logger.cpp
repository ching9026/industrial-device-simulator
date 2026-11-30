#include <iostream>
#include <fstream>

#include "Logger.h"

using namespace std;

void writeLog(const string& message) {
	
	ofstream file("device.log", ios::app);
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}

	file << message << endl;

	file.close();
}