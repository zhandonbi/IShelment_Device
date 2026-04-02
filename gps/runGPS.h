#ifndef __mainGPS__
#define __mainGPS__
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/signal.h>
#include <termios.h>
#include <unistd.h>

#include <sstream>
#include <string>

#include "./gps.h"

#define BAUDRATE B9600
#define COM2 "/dev/ttymxc4"
#define FALSE 0
#define TRUE 1

volatile int fd_gps;
GPS_INFO gps_info;
int GET_GPS_OK = FALSE;
char GPS_BUF[1024];
static int baud = BAUDRATE;

// int get_baudrate(int argc,char** argv);

// void child_handler(int s) {
//     printf("stop!!!\n");
//     STOP = TRUE;
// }

// /*--------------------------------------------------------*/
// void* keyboard(void* data) {
//     int c;
//     for (;;) {
//         if ((c = getchar()) == 10) {
//             STOP = TRUE;
//             break;
//         }
//         //		printf("key=%d\n",c);
//     }
//     return NULL;
// }
/*--------------------------------------------------------*/
void* show_gps_info(void* data) {
    // printf("type time status latitude hemisphere longitude hemisphere v
    // orientation data pole degree checksum \n");
    while (1) {
        if (GET_GPS_OK) {
            GET_GPS_OK = FALSE;
            gps_parse(GPS_BUF, &gps_info);
        }
        usleep(100);
    }
}

/*--------------------------------------------------------*/
/*
        READ GPS information handler
        f receive the enter char ,then copy the line to GPS_BUF.
*/
void* receive(void* data) {
    int i = 0;
    char c;
    char buf[1024];
    // GPS_INFO GPS;
    printf("read modem\n");
    while (true) {
        read(fd_gps, &c, 1); /* com port */
        buf[i++] = c;
        if (c == '\n') {
            strncpy(GPS_BUF, buf, i);
            i = 0;
            GET_GPS_OK = TRUE;
        }
    }
    printf("exit from reading modem\n");
    return NULL;
}
/*--------------------------------------------------------*/
void runGPS() {
    struct termios oldtio_gps, newtio_gps, oldstdtio_gps, newstdtio_gps;
    pthread_t th_a, th_b, th_show;
    fd_gps = open(COM2, O_RDWR);
    if (fd_gps < 0) {
        perror(COM2);
        exit(-1);
    }

    tcgetattr(0, &oldstdtio_gps);
    tcgetattr(fd_gps, &oldtio_gps);    /* save current modem settings */
    tcgetattr(fd_gps, &newstdtio_gps); /* get working stdtio */
    newtio_gps.c_cflag = baud | CRTSCTS | CS8 | CLOCAL | CREAD; /*ctrol flag*/
    newtio_gps.c_iflag = IGNPAR;                                /*input flag*/
    newtio_gps.c_oflag = 0;                                     /*output flag*/
    newtio_gps.c_lflag = 0;
    newtio_gps.c_cc[VMIN] = 1;
    newtio_gps.c_cc[VTIME] = 0;
    /* now clean the modem line and activate the settings for modem */
    tcflush(fd_gps, TCIFLUSH);
    tcsetattr(fd_gps, TCSANOW, &newtio_gps); /*set attrib	  */

    // pthread_create(&th_a, NULL, keyboard, 0);
    pthread_create(&th_b, NULL, receive, 0);
    pthread_create(&th_show, NULL, show_gps_info, 0);

    while (true) {
        usleep(100000);
    }
    /*
            pthread_join(th_a, &retval);
            pthread_join(th_b, &retval);
            pthread_join(th_show, &retval);
    */
    tcsetattr(fd_gps, TCSANOW, &oldtio_gps);   /* restore old modem setings */
    tcsetattr(0, TCSANOW, &oldstdtio_gps); /* restore old tty setings */
    close(fd_gps);
    exit(0);
}

std::string getPOS() {
    std::string POS[3];
    std::ostringstream ostr1, ostr2, ostr3;
    ostr1 << gps_info.latitude / 100 << " " << gps_info.NS;
    ostr2 << gps_info.longitude / 100 << " " << gps_info.EW;
    ostr3 << gps_info.high;
    POS[0] = ostr1.str();
    POS[1] = ostr2.str();
    POS[2] = ostr3.str();
    std::string res = "&NS=" + POS[0] + "&WE=" + POS[1] + "&HIGH=" + POS[2];
    return res;
}

std::string getLCDValue(){
    std::string POS_NS;
    std::string POS_EW;
    std::ostringstream ostr1, ostr2;
    ostr1 << gps_info.latitude / 100 << "" << gps_info.NS;
    ostr2 << gps_info.longitude / 100 << "" << gps_info.EW;
    POS_NS = ostr1.str();
    POS_EW = ostr2.str();
    std::string res = POS_NS + " " + POS_EW;
    return res;
}

/*int get_baudrate(int argc,char** argv)
{
        int v=atoi(argv[1]);
         switch(v){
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
} */
#endif