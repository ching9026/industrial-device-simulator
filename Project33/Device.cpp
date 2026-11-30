#include "Device.h"
#include <iostream>
#include <iomanip>

using namespace std;


Device::Device(int i, string n) : id(i), name(n) {}

void Device::Trigger_error() {
	if (state == status::RUNNING) {
		cout << "機台發生異常" << endl;
		state = status::ERROR;
	}
	else {
		cout << "因為不是在RUNNING，所以目前不會出現異常狀態" << endl;
	}

}

void Device::reset() {
	if (state == status::IDLE) {
		cout << "目前正在idle，不須再次reset" << endl;
	}
	else if (state == status::ERROR) {
		state = status::IDLE;
		cout << "機台重置成功" << endl;
	}
	else {
		cout << "可以RUNNING代表不須reset" << endl;
	}

}
bool Device::start() {
	if (state == status::ERROR) {
		cout << "機台發生異常，無法啟動，請先 Reset" << endl;
		return false;
	}
	else if (state == status::RUNNING) {
		cout << "目前正在RUNNING，不須再次start" << endl;
		return false;
	}
	else {
		state = status::RUNNING;
		cout << name << " 開始運轉" << endl;
		return true;
	}
}
void Device::stop() {
	if (state == status::ERROR) {
		cout << "機台發生異常，無法停止，請先 Reset" << endl;
	}
	else if (state == status::RUNNING) {
		state = status::IDLE;
		cout << "暫時停止" << endl;
	}
	else {
		cout << "目前就正在IDLE" << endl;
	}

}
void Device::show_status() const { //代表此成員函式不能修改物件的一般成員變數
	switch (state) {
	case status::IDLE:
		cout << "目前狀態: IDLE" << endl;

		break;
	case status::RUNNING:
		cout << "目前狀態: RUNNING" << endl;

		break;
	case status::ERROR:
		cout << "目前狀態: ERROR" << endl;
		break;
	}
}

void Device::show() const { //拿掉 endl，改用 setw 對齊欄位，讓游標停在同一行
	cout << left << setw(6) << id
		<< setw(15) << name;
}