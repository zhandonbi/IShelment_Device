#ifndef ___LEDMain
#define ___LEDMain
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <fcntl.h>

//打开模块设备文件，0为O_RDONLY

/**
 * @brief 操作LEDBuzzer
 * @author zhandonbi
 * @param LEDOperatoe LED灯操作码 0->OFF,1->ON
 * @param SoundOperator 鸣笛声音操作 0->OFF,1->ON
 * @return ** void
 */
int LEDBuzzer(int LEDOperatoe, int SoundOperator) {
    /*ioctl操作命令*/
    int IOCTL_LED_ON = 0;      //灯开
    int IOCTL_LED_OFF = 1;     //灯灭
    int IOCTL_BUZZER_OFF = 3;  //蜂鸣器关
    int IOCTL_BUZZER_ON = 4;   //蜂鸣器开
    int fd = open("/dev/LEDBuzzer", 0);
    if (fd < 0) {
        printf("Can't open /dev/LEDBuzzer\n");
        return -1;
    }
    if (LEDOperatoe == 0) {
        ioctl(fd, IOCTL_LED_OFF);
    } else {
        ioctl(fd, IOCTL_LED_ON);
    }
    if (SoundOperator == 0) {
        ioctl(fd, IOCTL_BUZZER_OFF);
    } else {
        ioctl(fd, IOCTL_BUZZER_ON);
    }
    return 0;
}
void LEDBuzzerReset(){
    LEDBuzzer(0,0);
}
#endif