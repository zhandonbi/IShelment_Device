
#ifndef __GPRS_H__
#define __GPRS_H__

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
//#include <sys/signal.h>
#include "gprs.h"
#include "tty.h"

extern char *cmd[];

void gprs_init() {
    int i;
    for (i = 0; i < 5; i++) {
        tty_writecmd(cmd[i], strlen(cmd[i]));
    }
}

void gprs_hold() {
    tty_writecmd("AT", strlen("AT"));
    tty_writecmd("ATH", strlen("ATH"));              //发送挂机命令ATH
    tty_writecmd("AT+CHUP\r", strlen("AT+CHUP\r"));  //发送挂机命令ATH
}

void gprs_ans() {
    tty_writecmd("AT", strlen("AT"));
    tty_writecmd("ATA", strlen("ATA"));  //发送接听命令ATA
}

//拨叫
void gprs_call(const char *number, int num) {
    tty_writecmd("AT", strlen("AT"));
    tty_writecmd("ATH", strlen("ATH"));
    tty_writecmd("AT", strlen("AT"));
    tty_write("ATD", strlen("ATD"));  //发送拨打命令ATD
    tty_write(number, num);
    tty_write(";\r", strlen(";\r"));
    usleep(200000);
}

void gprs_baud(char *baud, int num) {
    tty_write("AT+IPR=", strlen("AT+IPR="));
    tty_writecmd(baud, strlen(baud));
    usleep(200000);
}

#endif