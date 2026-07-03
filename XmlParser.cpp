#include"XmlParser.h"
#include<iostream>
#include<thread>
#include<chrono>
#include"DataCenter.h"
#include"Logger.h"
extern DataCenter center;
extern Logger logger;
#include<mutex>
mutex mtx;
ofstream outFile("output.txt");
int LD0Num = 0;
void XmlParser::parse(const string file){
    if (!outFile.is_open()) {
        // 处理错误
        return;
    }
    XMLDocument doc;
    const char* p = file.c_str();
    //
    doc.LoadFile(p);
    lock_guard<mutex> lock(mtx);
    //const char* title = doc.FirstChildElement("PLAY")->FirstChildElement("PERSONAE")->FirstChildElement("TITLE")->GetText();
    //const char* FM=doc.FirstChildElement
    //vector<const char*> VecInclass;
    XMLElement* root = doc.RootElement();
    if (root){
        XMLElement* IED = root->FirstChildElement("IED");
        if (IED) {
            XMLElement* AccessPoint = IED->FirstChildElement("AccessPoint");
            if (AccessPoint) {
                XMLElement* Server = AccessPoint->FirstChildElement("Server");
                if (Server) {
                    XMLElement* LDevice = Server->FirstChildElement("LDevice");
                    while (LDevice) {
                        if (strcmp(LDevice->Attribute("inst"), "LD0") == 0){//解析LD0
                            cout << "included LD0" << endl;
                            XMLElement* LN0 = LDevice->FirstChildElement("LN0");
                            if (LN0) {
                                XMLElement* DataSet = LN0->FirstChildElement("DataSet");
                                while (DataSet) {
                                    XMLElement* FCDA = DataSet->FirstChildElement("FCDA");
                                    while (FCDA) {

                                        const char* lnClassEle=FCDA->Attribute("lnClass");
                                        const char* lnInst = FCDA->Attribute("lnInst");
                                        const char* doName = FCDA->Attribute("doName");
                                        getYxNameByFCDA(LDevice,lnClassEle, lnInst, doName);
                                       
                                        FCDA = FCDA->NextSiblingElement();
                                    }
                                    DataSet = DataSet->NextSiblingElement();
                                }
                            }
                        }
                        if (strcmp(LDevice->Attribute("inst"), "PROT") == 0){
                            cout << "included PROT" << endl;
                        }
                        if (strcmp(LDevice->Attribute("inst"), "RCD") == 0){
                            cout << "included RCD" << endl;
                        }
                        LDevice = LDevice->NextSiblingElement();
                    }
                }
               
            }
        }
    }
    
   
   /*
   * NextSibling()‌：返回当前节点的‌下一个兄弟节点‌（XMLNode*），不区分类型。返回值可能是‌元素节点、文本节点、注释节点或声明节点‌。若 XML 中存在换行、空格等空白字符，它们会被解析为文本节点，导致该函数直接返回这些空白节点而非下一个元素 。
‌NextSiblingElement()‌：仅返回当前节点的‌下一个兄弟元素节点
   */
    logger.write(
        "开始解析:"
        
    );

    outFile.close();

    //模拟XML DLL解析

    /*std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );*/

}

void XmlParser::getYxNameByFCDA(XMLElement *xmlElement,const char* lnClassEle, const char* lnInst, const char* doName)
{
    //xmlElemet是LDevice
    XMLElement* LN = xmlElement->FirstChildElement("LN");
    while (LN) {
        //cout << LN->Attribute("desc") << endl;
        const char* desc = LN->Attribute("desc");
        const char* inst = LN->Attribute("inst");
        const char* lnClass = LN->Attribute("lnClass");
        XMLElement* DOI = LN->FirstChildElement("DOI");
        if (strcmp(lnInst, inst) == 0 && strcmp(lnClassEle, lnClass) == 0) {
            // 根据DOI的name（Ind1/2/3）节点进行查找
            while (DOI) {
                if (strcmp(doName,DOI->Attribute("name"))==0) {
                    outFile <<++LD0Num<<":"<< DOI->Attribute("desc") << endl;
                }
                DOI = DOI->NextSiblingElement();
            }
            //
            
        }
       
       
        LN = LN->NextSiblingElement();
    }
}
