#ifndef __PHONE_RUN__
#define __PHONE_RUN__

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#include <string>
//#include <sys/signal.h>
#include <pthread.h>

#include "gprs.h"
#include "tty.h"

using namespace std;
/*--------------------------------------------------------*/
#define FALSE 0
#define TRUE 1

#define COME_CALL '4'
#define TO_CALL '2'
#define ACC_CALL '3'
#define HOLD_CALL '6'

/*--------------------------------------------------------*/
int GET_GPRS_OK = FALSE;
volatile int baud2 = B9600;
static bool orBUSY = false;
static bool orRING = false;
static std::string telephoneNumber;

char* cmd[20] = {
    "AT", "ATE1",
    "AT+CHFA=1",  //设置通话通道为1,AT+CHFA 命令切换主副音频通道
    "AT+CLVL=100",  //设置受话器音量最大, AT+CLVL 命令可以调节输出音频信号增益
    "AT+CMIC=1,10"  //设置通道1的话筒增益
};

// void* keyshell (void *args);

/* modem input handler */
void* gprs_read(void* data) {
    int i = 0;
    const int telPOS = 4;
    const int callPos = 2;
    int spNUM = 0;
    char c;
    char command;
    // char buf[1024];
    string listenInput;
    bool orREC = false;
    int signalPhone = 0;
    printf("\nread modem\n");
    while (true) {
        tty_read(&c, 1);
        if (c != '\n') {
            listenInput += c;
            if (orREC && c == ',') {
                spNUM += 1;
            } else if (orREC && spNUM == callPos) {
                command = c;
                printf("Call Commond Code_>%c\n", command);
            } else if (orREC && spNUM == telPOS) {
                telephoneNumber += c;
            }
        } else {
            listenInput = "";
            spNUM = 0;
            orREC = false;
            command = ' ';
        }
        if (listenInput == "^DSCI") {
            orREC = true;
        }
        if (command == COME_CALL || command == TO_CALL) {
            printf("IN BUSY\n");
            orBUSY = true;
        } else if (command == HOLD_CALL) {
            printf("IN FREE\n");
            orBUSY = false;
            telephoneNumber = "";
        }
    }
}

int get_baudrate(int argc, char** argv) {
    int v = atoi(argv[1]);
    switch (v) {
        case 4800:
            return B4800;
        case 9600:
            return B9600;
        case 19200:
            return B19200;
        case 38400:
            return B38400;
        case 57600:
            return B57600;
        case 115200:
            return B115200;
        default:
            return -1;
    }
}

/*--------------------------------------------------------*/
void Phone() {
    int ok;
    pthread_t th_a, th_b;
    void* retval;
    tty_init(baud2);

    pthread_create(&th_b, NULL, gprs_read, 0);
    // pthread_create(&th_a, NULL, keyshell, 0);

    while (true) {
        usleep(100000);
    }
    tty_end();
}

#endif