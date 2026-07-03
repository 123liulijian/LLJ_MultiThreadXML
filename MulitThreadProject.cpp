// MulitThreadProject.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include"TaskManager.h"
#include"Logger.h"
#include"DataCenter.h"
#include<chrono>
DataCenter center;
Logger logger;
int main()
{
	auto start = chrono::steady_clock().now();
	logger.start();
	TaskManager manager;
	manager.addTask("PQ1001.cid");
	//manager.addTask("PQ1001.cid");
	//manager.addTask("SL1001.cid");
	/*manager.addTask(name1);
	manager.addTask(name1);*/
	cout << "主线程继续工作" << endl;
	manager.wait();
	logger.stop();
	cout << "全部完成" << endl;
	auto end = chrono::steady_clock().now();
	cout << "run time is " << std::chrono::duration_cast
		<std::chrono::milliseconds>
		(end - start).count() << endl;
}

