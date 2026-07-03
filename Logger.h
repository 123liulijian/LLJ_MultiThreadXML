#pragma once
#include<thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include<chrono>
using namespace std;
class Logger
{
private:
	queue<string> logs;
	mutex mtx;
	condition_variable cv;
	atomic<bool> running;
	thread worker;
	void run();
public:
	Logger();
	~Logger();
	void start();
	void stop();
	void write(const string& msg);
};