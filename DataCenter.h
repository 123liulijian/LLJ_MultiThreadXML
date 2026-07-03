#pragma once
#include<map>
#include<mutex>
#include<string>
using namespace std;
class DataCenter
{
private:
	map<string, string> data;
	mutex mtx;
public:
	void update(const string& key, const string& value);
	string get(const string& key);
};