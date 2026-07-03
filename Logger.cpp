#include"Logger.h"
#include<iostream>
Logger::Logger()
{
	running = false;
}
void Logger::start()
{
	running = true;
	worker = thread(&Logger::run, this);
}
void Logger::write(const string& msg)
{
	{
		lock_guard<mutex> lock(mtx);
		logs.push(msg);
		cout << "write" << msg << endl;
	}
	cv.notify_one();
}
void Logger::run()
{
	while (running) {
		unique_lock<mutex> lock(mtx);
		cv.wait(lock,
			[this] {
				return !logs.empty() || !running;
			}
		);//防止虚假唤醒
		while (!logs.empty())
		{
			auto msg = logs.front();
			logs.pop();
			lock.unlock();
			cout << "LOG:" << msg << endl;
			//this_thread::sleep_for(chrono::seconds(5));
			lock.lock();
		}
	}
}
void Logger::stop()
{

	running = false;


	cv.notify_all();


	if (worker.joinable())
		worker.join();

}



Logger::~Logger()
{
	stop();
}