#ifndef ___WSDMain
#define ___WSDMain
/*温湿度传感器应用程序*/
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "Device.h"

class Fun_WSD : public Device {
   private:
    int ret;
    int data[2];  // 0:temp_value;	1:humi_value
    void loadData();

   public:
    Fun_WSD();
    float humidity();
    float temperature();
    void closeLink();
    ~Fun_WSD();
};
Fun_WSD::Fun_WSD(/* args */) {
    if (linkOpen("/dev/SHT11",0)) {
        printf("open /dev/SHT11 error!\n");
    }
}
/**
 * @brief 读取数据
 *
 */
void Fun_WSD::loadData() {
    ret = read(fd, data, sizeof(data));
}
/**
 * @brief 读取湿度
 *
 * @return float
 */
float Fun_WSD::temperature() {
    this->loadData();
    return data[0] / 1000;
}
/**
 * @brief 读取温度
 *
 * @return float
 */
float Fun_WSD::humidity() {
    this->loadData();
    return (float)data[1] / 1000;
}
Fun_WSD::~Fun_WSD() { linkClose(); }
#endif
