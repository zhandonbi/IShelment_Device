#ifndef __ENV
#define __ENV
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include "../Module/Fun_JSD.h"
#include "../Module/Fun_MQ2.h"
#include "../Module/Fun_SHT11.h"

#define JSD_CATCH_DATA_NUM 10

using namespace std;

class envListen {
   private:
    static const int DEVNUM = 3;
    Fun_WSD wsd;
    Fun_JSD jsd;
    Fun_MQ2 yw;
    short *jsdData;
    double wsdData[2];
    bool ywStatus[2];
    Device dev[DEVNUM] = {wsd, jsd, yw};
    bool linkStatus[DEVNUM] = {false};

   public:
    envListen(/* args */);
    void update();
    void updateWSD();
    void updateJSD();
    void updateYW();
    void updateGPS();
    double getWD();
    double *getWSD();
    short *getJSD();
    bool getYW();
    bool getYWReady();
    bool getYWSmoke();
    string output();
    string outputJSD();
    string outputGPS();
    string outputWSD();
    ~envListen();
};

envListen::envListen(/* args */) {}

void envListen::update() {
    updateYW();
    updateJSD();
    updateWSD();
}
void envListen::updateWSD() {
    wsdData[0] = wsd.humidity();
    wsdData[1] = wsd.temperature();
}
void envListen::updateJSD() { jsdData = jsd.getData(); }

void envListen::updateYW() {
    yw.update();
    ywStatus[0] = yw.getReady();
    ywStatus[1] = yw.getSmoke();
}

double envListen::getWD() { return wsdData[1]; }
double *envListen::getWSD() { return wsdData; }
short *envListen::getJSD() { return jsdData; }
bool envListen::getYWReady() { return ywStatus[0]; }
bool envListen::getYWSmoke() { return ywStatus[1]; }

string envListen::output() {
    string res;
    std::ostringstream ostr;
    ostr << "WSD=" << wsdData[1] << ";" << wsdData[0] << "&JSD=" << jsdData[0]
         << ";" << jsdData[1] << ";" << jsdData[2] << "&YW=" << ywStatus[1];
    std::string str = ostr.str();
    res += str;
    return res;
}

string envListen::outputWSD() {
    string res;
    std::ostringstream ostr;
    ostr << "T:" << wsdData[1] << "  H:" << wsdData[0];
    std::string str = ostr.str();
    res += str;
    return res;
}

string envListen::outputJSD() {
    string res;
    std::ostringstream ostr;
    ostr << "XY:" << jsdData[1] / 1000 << " Z:" << jsdData[2] / 1000;
    std::string str = ostr.str();
    res += str;
    return res;
}

envListen::~envListen() {
    for (int i = 0; i < DEVNUM; i++) {
        dev[i].linkClose();
    }
}

#endif
