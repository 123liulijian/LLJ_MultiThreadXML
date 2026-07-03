#pragma once
#include<vector>
#include<thread>
#include<string>
using namespace std;
class TaskManager
{

private:
	vector<thread> threads;
public:
	void addTask(const string file);
	void wait();
};