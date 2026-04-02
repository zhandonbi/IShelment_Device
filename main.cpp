#include <pthread.h>

#include <iostream>

#include "./Module/Fun_KeyModule.h"
#include "./Module/Fun_LCD1602.h"
#include "./Module/Fun_SHT11.h"
#include "./Phone/Person.h"
#include "./Phone/Phone.h"
#include "./gps/runGPS.h"
#include "./net/httplib.h"
#include "./net/user.h"
#include "./outPut/OutPut.h"
#include "./valueListen/envListen.h"

using namespace std;

void daCall(string line1);
void inFun(int select, string statusLine);
// 线程函数初始化
void* postStatus(void* args);
void* screenListen(void* args);
void* updateGPS(void* args);
void* updatePhone(void* args);
void* __UPDATE__ENV(void* args);

// 定义多线程用全局变量
Fun_LCD1602 lcd = Fun_LCD1602();
Fun_KeyModule keys = Fun_KeyModule();
User user = User();
envListen al = envListen();
Person person = Person();

int main(int argc, char const* argv[]) {
    try {
        pthread_t spp, screenThread, gpsUpdate, envUpdateThread, phoneThread;
        int userID = 0;
        // pthread_create(&test, NULL, test2, NULL);
        cout << "start load thread" << endl;
        pthread_create(&gpsUpdate, NULL, updateGPS, NULL);
        pthread_create(&gpsUpdate, NULL, updatePhone, NULL);
        pthread_create(&envUpdateThread, NULL, __UPDATE__ENV, NULL);
        pthread_create(&screenThread, NULL, screenListen, NULL);
        pthread_create(&spp, NULL, postStatus, NULL);
        cout << "RUNNING" << endl;
        while (true) {
            sleep(10);
        }
    } catch (const std::exception& e) {
        std::cout << e.what() << '\n';
    }
    return 0;
}

void* screenListen(void* args) {
    string line1;
    int select = 0;
    while (true) {
        line1 = statusLine(user);
        if (!orBUSY) {
            lcd.reset();
            cout << "selsect " << select << endl;
            lcd.DisplayListChar(0, 0, line1.data(), 0);
            lcd.DisplayListChar(0, 5, mainMenu(select).data(), 0);
            cout << mainMenu(select) << endl;
            const int input = keys.getVailInput();
            switch (input) {
                case 1:  //取消
                    break;
                case 2:  //确定
                    inFun(select, line1);
                    break;
                case 3:  //左移菜单
                    if (select == 0) {
                        select = MENU_NUMBER - 1;
                    } else {
                        select--;
                    }
                    NewLedBuzzer(1, 100, -1);
                    break;
                case 4:  //右移菜单
                    if (select == MENU_NUMBER - 1) {
                        select = 0;
                    } else {
                        select++;
                    }
                    NewLedBuzzer(1, 100, -1);
                    break;
                default:
                    break;
            }
        } else {
            sleep(1);
            lcd.reset();
            cout << "GET CALLING" << endl;
            line1 = "NOW<" + telephoneNumber + ">";
            lcd.DisplayListChar(0, 0, line1.data(), 0);
            lcd.DisplayListChar(0, 5, "2<-ACC   HOLD->1", 0);
            int input = -1;
            while (orBUSY) {
                input = keys.getInput();
                if (input > 0 && input != 3 && input != 4) {
                    break;
                }
            }
            if (input == 2 && orRING) {
                gprs_ans();
            } else if (input == 1) {
                gprs_hold();
            }
        }
    }
}
void* postStatus(void* args) {
    HttpRequest* Http;
    char http_return[4096] = {0};
    char http_msg[4096] = {0};
    string host = "http://101.200.143.70:11331";
    while (true) {
        sleep(2);
        string request = host + "/upload_data/";
        if (al.getWD() >= 28 || al.getYWSmoke()) {
            NewLedBuzzer(3, 500, 0);
        } else {
            LEDBuzzerReset();
        }
        string form = al.output() + getPOS();
        bool linkStatus =
            Http->HttpPost(request.data(), form.data(), http_return);
        // user.setLinkStatus(linkStatus);
        if (linkStatus) {
            user.setlink(true);
            string requestValue = http_return;
        }
    }
}

void* __UPDATE__ENV(void* args) {
    while (true) {
        al.update();
        usleep(10000);
    }
}

void inFun(int select, string statusLine) {
    switch (select) {
        case 1:  // Phone
            lcd.reset();
            lcd.DisplayListChar(0, 0, statusLine.data(), 0);
            lcd.DisplayListChar(0, 5, "2<----CALL---->1", 0);
            while (true) {
                const int input = keys.getVailInput();
                if (orBUSY || input != 2) {
                    break;
                } else if (input == 2) {
                    daCall(statusLine);
                    break;
                }
            }
            break;
        case 2:  // CheckEnv
            lcd.reset();
            while (true) {
                const int input = keys.getInput();
                if (input >= 0 || orBUSY) {
                    break;
                }
                lcd.DisplayListChar(0, 0, statusLine.data(), 0);
                lcd.DisplayListChar(0, 5, al.outputWSD().data(), 0);
            }
            break;
        case 3:  // pos
            lcd.reset();
            while (true) {
                const int input = keys.getInput();
                if (input >= 0 || orBUSY) {
                    break;
                }
                lcd.DisplayListChar(0, 0, statusLine.data(), 0);
                lcd.DisplayListChar(0, 5, getLCDValue().data(), 0);
            }
            break;
        case 4:
            LEDBuzzerReset();
        default:
            break;
    }
}

void* updateGPS(void* args) {
    cout << "GPS IS RUNNING" << endl;
    runGPS();
}

void* updatePhone(void* args) {
    cout << "PHONE IS RUNNING" << endl;
    Phone();
}

void daCall(string line1) {
    lcd.reset();
    string line2 = "INPUT_NUM_>";
    lcd.DisplayListChar(0, 0, line1, 0);
    lcd.DisplayListChar(0, 5, line2, 0);
    string key;
    int exitCounts = 0; 
    bool orcancle = false;
    for (int i = 0; i < 3 || orBUSY; i++) {
        int input = keys.getVailInput();
        if (input == 2) {
            orcancle = true;
            break;
        }else if(input == 1){
            exitCounts ++;
            if(exitCounts == 3){
                exit(0);
            }
        }
        char a = 48 + input - 3;
        key += a;
        line2 += a;
        lcd.DisplayListChar(0, 5, line2, 0);
    }
    if (!orBUSY && !orcancle) {
        const char* getNum = person.numberGet(key);
        if (getNum) {
            gprs_call(getNum,strlen(getNum));
        } else {
            lcd.reset();
            lcd.DisplayListChar(0, 0, line1, 0);
            lcd.DisplayListChar(0, 5, "    NO Person   ", 0);
            sleep(2);
        }
    }
}