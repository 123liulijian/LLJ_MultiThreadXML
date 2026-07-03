#include"DataCenter.h"
void DataCenter::update(const string& key, const string& value)
{
	lock_guard<mutex> lock(mtx);
	data[key] = value;
}
string DataCenter::get(const string& key)
{
	lock_guard<mutex> lock(mtx);
	if (data.count(key)) {
		return data[key];
	}
	return "";
}