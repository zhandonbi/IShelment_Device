#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/signal.h>
#include <unistd.h>

#define USE_BEIJING_TIMEZONE

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} date_time;

typedef struct {
    date_time D;       //时间
    char status;       //接收状态
    double latitude;   //纬度
    double longitude;  //经度
    char NS;           //南北极
    char EW;           //东西
    double speed;      //速度
    double high;       //高度
} GPS_INFO;

#define DEBUG
#ifdef DEBUG
#define DPRINTF(x...) \
    { printf(x); }
#else
#define DPRINTF(x...) (void)(0)
#endif

static int GetComma(int num, char *str);
static void UTC2BTC(date_time *GPS);
static double get_double_number(char *s);


unsigned char Data_CalcFCS(char *msg_ptr, unsigned char len) {
    unsigned char x;
    unsigned char xorResult;

    xorResult = 0;

    for (x = 0; x < len; x++, msg_ptr++) xorResult = xorResult ^ *msg_ptr;

    return (xorResult);
}

void gps_parse(char *line, GPS_INFO *GPS) {
    int tmp;
    unsigned char status, fcs = 0;
    char *ptr = NULL;
    char *buf = line;

    if (strncmp(buf + 3, "RMC", 3) == 0 || strncmp(buf + 3, "GGA", 3) == 0) {
        if (strncmp(buf + 3, "RMC", 3) == 0) {
            status = buf[GetComma(2, buf)];
            if (status == 'A') {
                GPS->D.hour = (buf[7] - '0') * 10 + (buf[8] - '0');
                GPS->D.minute = (buf[9] - '0') * 10 + (buf[10] - '0');
                GPS->D.second = (buf[11] - '0') * 10 + (buf[12] - '0');
                tmp = GetComma(9, buf);
                GPS->D.day = (buf[tmp + 0] - '0') * 10 + (buf[tmp + 1] - '0');
                GPS->D.month = (buf[tmp + 2] - '0') * 10 + (buf[tmp + 3] - '0');
                GPS->D.year =
                    (buf[tmp + 4] - '0') * 10 + (buf[tmp + 5] - '0') + 2000;

                GPS->status = buf[GetComma(2, buf)];
                GPS->latitude = get_double_number(&buf[GetComma(3, buf)]);
                GPS->NS = buf[GetComma(4, buf)];
                GPS->longitude = get_double_number(&buf[GetComma(5, buf)]);
                GPS->EW = buf[GetComma(6, buf)];
            }
        }

        if (strncmp(buf + 3, "GGA", 3) == 0) {
            ptr = strchr(buf, '*');
            if (ptr != NULL) {
                fcs = strtoul(ptr + 1, NULL, 16);
                if (fcs ==
                    Data_CalcFCS(buf + 1, (unsigned char)(ptr - buf - 1))) {
                    GPS->D.hour = (buf[7] - '0') * 10 + (buf[8] - '0');
                    GPS->D.minute = (buf[9] - '0') * 10 + (buf[10] - '0');
                    GPS->D.second = (buf[11] - '0') * 10 + (buf[12] - '0');

                    GPS->latitude = get_double_number(&buf[GetComma(2, buf)]);
                    GPS->NS = buf[GetComma(3, buf)];
                    GPS->longitude = get_double_number(&buf[GetComma(4, buf)]);
                    GPS->EW = buf[GetComma(5, buf)];
                    GPS->high = get_double_number(&buf[GetComma(9, buf)]);
                }
            }
        }
#ifdef USE_BEIJING_TIMEZONE
        UTC2BTC(&GPS->D);
#endif
    }
}

static double get_double_number(char *s) {
    char buf[128];
    int i;
    double rev;
    i = GetComma(1, s);
    strncpy(buf, s, i);
    buf[i] = 0;
    rev = atof(buf);
    // printf("s=%s ,buf= %s,val= %f\n",s,buf,rev);
    return rev;
}

static int GetComma(int num, char *str) {
    int i, j = 0;
    int len = strlen(str);
    for (i = 0; i < len; i++) {
        if (str[i] == ',') j++;
        if (j == num) return i + 1;
    }
    return 0;
}

static void UTC2BTC(date_time *GPS) {
    GPS->second++;
    if (GPS->second > 59) {
        GPS->second = 0;
        GPS->minute++;
        if (GPS->minute > 59) {
            GPS->minute = 0;
            GPS->hour++;
        }
    }

    GPS->hour += 8;
    if (GPS->hour > 23) {
        GPS->hour -= 24;
        GPS->day += 1;
        if (GPS->month == 2 || GPS->month == 4 || GPS->month == 6 ||
            GPS->month == 9 || GPS->month == 11) {
            if (GPS->day > 30) {
                GPS->day = 1;
                GPS->month++;
            }
        } else {
            if (GPS->day > 31) {
                GPS->day = 1;
                GPS->month++;
            }
        }
        if (GPS->year % 4 == 0) {
            if (GPS->day > 29 && GPS->month == 2) {
                GPS->day = 1;
                GPS->month++;
            }
        } else {
            if (GPS->day > 28 && GPS->month == 2) {
                GPS->day = 1;
                GPS->month++;
            }
        }
        if (GPS->month > 12) {
            GPS->month -= 12;
            GPS->year++;
        }
    }
}
