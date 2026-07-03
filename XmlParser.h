#pragma once
#include<string>
using namespace std;
#include<cstdio>
#include"tinyxml2.h"
#pragma comment(lib,"TinyXML2_DLL.lib")
using namespace tinyxml2;
#include <fstream>
class XmlParser
{
public:
	void parse(const string file);
	void getYxNameByFCDA(XMLElement *xmlDocument,const char* lnClassEle, const char* lnInst, const char* doName);
};