#pragma once

#include <string>
enum class LogLevel {
	INFO,
	WARNING,
	ERROR
};

void writeLog(LogLevel level,const std::string& message);

void showLogs();