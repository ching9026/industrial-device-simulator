#include "ApiClient.h"
#include "httplib.h"
#include "json.hpp"

#include <iostream>
#include <string>
using namespace std;

using json = nlohmann::json;

void getDevicesFromServer() {
	httplib::Client client("127.0.0.1", 8000);
	auto response = client.Get("/device");
	if (response && response->status == 200) {
		cout << "HTTP Status: " << response->status << endl;

		json data = json::parse(response->body);

		for (const auto& item : data) {
			int id = item["id"].get<int>();
			string name = item["name"].get<string>();
			int rpm = item["rpm"].get<int>();
			string status = item["status"].get<string>();

			cout << "ID: " << id << endl;
			cout << "Name: " << name << endl;
			cout << "RPM: " << rpm << endl;
			cout << "Status: " << status << endl;
		}
	}
	else {
		cout << "Request failed" << endl;
	}
}

void addDeviceToServer(int id, const string& name, int rpm) {
	httplib::Client client("127.0.0.1", 8000);
	json device = {
		{ "id",id },
		{ "name",name },
		{ "rpm", rpm }
	};

	string body = device.dump();

	auto response = client.Post(
		"/device",
		body,
		"application/json"
	);
	if (response) {
		if (response->status == 200) {
			cout << "新增設備成功" << endl;
		}
		else if (response->status == 409) {
			cout << "設備ID已存在" << endl;
		}
		else if (response->status == 422) {
			cout << "設備資料不合法" << endl;
		}
		else {
			cout << "其他HTTP錯誤" << endl;
		}


		cout << response->body << endl;

	}
	else {
		cout << "無有效 Response" << endl;
	}

}

void updateDeviceStatus(int id, const string& status) {
	
	
	httplib::Client client("127.0.0.1", 8000);
	string path = "/device/" + to_string(id) + "/status";
	
	json device = {
		{"status",status}
	};
	string body = device.dump();
	

	auto response = client.Patch(
		path,
		body,
		"application/json"
	);
	if (response) {
		if (response->status == 200) {
			cout << "設備狀態更新成功" << endl;
		}
		else if (response->status == 404) {
			cout << "設備ID已存在" << endl;
		}
		else if (response->status == 422) {
			cout << "設備資料不合法" << endl;
		}
		else {
			cout << "其他HTTP錯誤" << endl;
		}

		cout << response->status << endl;
		cout << response->body << endl;
	}
	else {
		cout << "無有效 Response" << endl;
	}

	
}