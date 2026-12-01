#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include "Logger.h"

using namespace std;



//LogLevel這次不用call by reference ，因為資料量小，複製成本低
void writeLog(LogLevel level,const string& message) {
	
	
	auto now = chrono::system_clock::now();
	time_t currentTime = chrono::system_clock::to_time_t(now);
	//tm是struct裡面包含了日期與時間的各個欄位。
	tm localTime{};
	localtime_s(&localTime, &currentTime);
	
	string level_str;
	switch (level) {
	case LogLevel::INFO:
		level_str= "INFO";
		break;
	case LogLevel::WARNING:
		level_str = "WARNING";
		break;
	case LogLevel::ERROR:
		level_str = "ERROR";
		break;
	}



	ofstream file("device.log", ios::app);
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}

	file <<"[" 
		 << put_time(&localTime, "%Y-%m-%d %H:%M:%S")
		 <<"] [" <<level_str <<"] "
		<< message << endl;

	file.close();
}

void showLogs() {
	string message;

	ifstream file("device.log");
	if (!file.is_open()) {
		cout << "檔案無法開啟" << endl;
		return;
	}

	//每次讀取都會用新的一行內容取代 message 原本的內容。
	while (getline(file, message)) {
		cout << message << endl;

	}

	file.close();

}