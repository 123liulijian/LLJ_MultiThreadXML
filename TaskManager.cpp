#include"TaskManager.h"
#include"XmlParser.h"
void TaskManager::addTask(const string file)
{
	threads.emplace_back(
		[file]()
		{
			XmlParser parser;
			parser.parse(file);
		}
	);
}
void TaskManager::wait()
{
	for (auto& t : threads) {
		if (t.joinable()) t.join();
	}
}