#ifndef __SCREEN__
#define __SCREEN__

#define MENU_NUMBER 5

#include <sstream>
#include <string>

#include "../Module/Fun_KeyModule.h"
#include "../Module/Fun_LEDBuzzer.h"
#include "../net/user.h"
#include "../valueListen/envListen.h"

using namespace std;

string statusLine(User& nowUser) {
    string res;
    std::ostringstream ostr;
    string LS;
    if (nowUser.getLinkStatus()) {
        LS = "OK";
    } else {
        LS = "NO";
    }
    ostr << "W<" << LS << ">ID<" << 1 << "><2:QD>";
    std::string str = ostr.str();
    return str;
}

string mainMenu(int select) {
    string list[] = {"3<---WELCOME-->4", "3<----Phone--->4", "3<-Check Env-->4",
                     "3<--Position-->4", "3<-close warn->4"};
    return list[select];
}

string env(envListen env) {
    double* wsd = env.getWSD();
    std::ostringstream ostr;
    ostr << "T:" << wsd[1] << "  H:" << wsd[0];
    std::string WSD = ostr.str();
   return WSD;
}

string speedOut(envListen env){
    short* jsd = env.getJSD();
    std::ostringstream ostr2;
    ostr2 <<"X:" << jsd[0] << "  Z:" << jsd[2];
    std::string JSD = ostr2.str();
    return JSD;
}

string phoneCall() {
    string res = "2<-ACC || CLO->3";
    return res;
}

string phoneMenu(int select) {
    string res[] = {"3<----Call---->4"};
    return res[0];
}

void NewLedBuzzer(int counts, int sleepMS, int operatorMethod = 0) {
    LEDBuzzerReset();
    int led = 0;
    int buzzer = 0;
    if (sleepMS < 200) {
        sleepMS = 200;
    }
    if (operatorMethod == -1) {
        led = 1;
        buzzer = 0;
    } else if (operatorMethod == 1) {
        led = 0;
        buzzer = 1;
    } else {
        led = 1;
        buzzer = 1;
    }
    for (int i = 0; i < counts; i++) {
        LEDBuzzer(led, buzzer);
        usleep(sleepMS * 1000);
        LEDBuzzerReset();
    }
    LEDBuzzerReset();
}

#endif