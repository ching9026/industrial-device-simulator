#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <mutex> //可能有兩個 Thread 同時呼叫 writeLog()。

#include "Logger.h"

using namespace std;

static mutex logMutex; //static 是為了讓這個 Mutex 的名稱只在 Logger.cpp 所屬的 Translation Unit 內可見，其他模組不需要直接操作它。

//LogLevel這次不用call by reference ，因為資料量小，複製成本低
void writeLog(LogLevel level,const string& message) {
	lock_guard<mutex> guard(logMutex);

	//system_clock::now()：取得系統目前時間，回傳 time_point。
	auto now = chrono::system_clock::now();
	//to_time_t(now)：將 time_point 轉成 time_t
	time_t currentTime = chrono::system_clock::to_time_t(now);
	//tm是struct裡面包含了日期與時間的各個欄位。 
	tm localTime{}; 
	//將 time_t 轉換為本地日期時間，寫入 tm 結構。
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
	lock_guard<mutex> guard(logMutex);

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